// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "PatternNode.hpp"

#include "../Definitions.hpp"

#include "../../Error.hpp"
#include "../../Settings.hpp"

#include <format>
#include <iostream>
#include <type_traits>
#include <unordered_set>

namespace erbsland::re::impl {

/// A class with the parser state to allow splitting the implementation into regular functions.
class ParserState {
public:
    /// Create a new parser state for the given pattern.
    explicit ParserState(const StringView pattern, const GroupFlags flags, Settings &&settings) :
        _pattern{pattern}, _settings{std::move(settings)} {

        // Create the root structure with a group and sequence.
        _rootNode = std::make_shared<PatternNode>(0, node_data::Group::createNonCapturing(flags));
        pushNode(_rootNode);
    }

    // defaults: allow move, disallow copy.
    ParserState(const ParserState &) = delete;
    ParserState(ParserState &&) = default;
    auto operator=(const ParserState &) -> ParserState & = delete;
    auto operator=(ParserState &&) -> ParserState & = default;
    ~ParserState() = default;

public: // accessors
    /// Access the pattern.
    [[nodiscard]] auto pattern() const noexcept -> const StringView & { return _pattern; }

    /// Access the settings.
    [[nodiscard]] auto settings() const noexcept -> const Settings & { return _settings; }

    /// Test if a feature is enabled.
    [[nodiscard]] auto hasFeature(const Feature feature) const noexcept -> bool {
        return _settings.hasFeature(feature);
    }

public: // reading characters
    /// Throw a parsing error.
    template <typename Fwd>
    [[noreturn]] void throwParsingError(Fwd &&message) const {
        throw Error{ErrorCategory::Parser, std::forward<Fwd>(message), {.index = _currentCharPosition}};
    }

    /// Get the next character from the pattern.
    [[nodiscard]] auto next() -> Char {
        if (_currentCharPosition >= _settings.maximumPatternLength()) {
            // Enforce the limit incrementally to avoid a separate full UTF scan before parsing.
            throwParsingError(
                std::format(
                    "The pattern exceeds the maximum length of {} characters", _settings.maximumPatternLength()));
        }
        const auto result = StringDecoder::decodeChar(_pattern, _readIndex);
        _currentCharPosition += 1;
        return result;
    }

    /// Read the next character and make it the current one.
    void readNext() { _currentChar = next(); }

    /// Read the next character, returning the current one.
    [[nodiscard]] auto readNextAndExchange() -> Char {
        const auto result = _currentChar;
        readNext();
        return result;
    }

    /// Access the current character.
    [[nodiscard]] auto currentChar() const noexcept -> Char { return _currentChar; }

    /// Access the current character position
    [[nodiscard]] auto currentCharPosition() const noexcept -> std::size_t { return _currentCharPosition; }

    /// Access the current sequence.
    [[nodiscard]] auto currentSequence() const noexcept -> const PatternNodePtr & { return _currentSequence; }

    /// Access the current group.
    [[nodiscard]] auto currentGroup() const noexcept -> const PatternNodePtr & { return _groupStack.back(); }

    /// Access the current active flags.
    [[nodiscard]] auto currentFlags() const noexcept -> GroupFlags {
        return std::get<node_data::Group>(currentGroup()->data()).flags;
    }

    // Inherit the group flags for a nested group.
    [[nodiscard]] auto inheritGroupFlags() const noexcept -> GroupFlags {
        auto flags = currentFlags();
        flags.clear(GroupFlag::Atomic);
        return flags;
    }

    /// Access the root node.
    [[nodiscard]] auto rootNode() const noexcept -> const PatternNodePtr & { return _rootNode; }

    /// Test if we reached the end.
    [[nodiscard]] auto isAtEnd() const noexcept -> bool { return _currentChar.isEndOfData(); }

public: // Node and group handling.
    /// Get the next capture group index.
    /// @return The capture group index (starting at 1).
    [[nodiscard]] auto nextCaptureGroupIndex() -> uint32_t {
        // Capture group indices start at 1. Index 0 in node_data::Group means "no capture".
        _groupIndex += 1;
        if (_groupIndex > _settings.maximumCaptureGroupCount()) {
            throwParsingError(
                std::format("Maximum capture group count of {} exceeded", _settings.maximumCaptureGroupCount()));
        }
        return _groupIndex;
    }

    /// Get the next available atomic group index.
    auto nextAtomicGroupId() -> AtomicGroupId {
        if (_atomicGroupIndex == cNoAtomicGroupId) {
            _atomicGroupIndex = 0;
        } else {
            _atomicGroupIndex += 1;
        }

        if (_atomicGroupIndex >= limits::maximumAtomicGroupCount) {
            throwParsingError(
                std::format(
                    "Maximum atomic group count of {} exceeded. Please reduce the complexity of the pattern.",
                    limits::maximumAtomicGroupCount));
        }
        return _atomicGroupIndex;
    }

    /// Add a group name and throw an error on duplicates.
    void addGroupName(const String &name) {
        if (_groupNames.contains(name)) {
            throwParsingError("Duplicate group name");
        }
        _groupNames.insert(name);
    }

    // The low-level method to push a node on the group stack.
    void pushNode(const PatternNodePtr &node) {
        // As _groupStack also contains the implicit root group, add one to the maximum.
        if (_groupStack.size() >= (_settings.maximumGroupNestingDepth() + 1)) {
            throwParsingError(
                std::format("Maximum group nesting depth of {} levels exceeded", _settings.maximumGroupNestingDepth()));
        }
        _groupStack.push_back(node);
        if (_currentSequence != nullptr) {
            _currentSequence->addChild(node);
        }
        // Add the first sequence to the new group.
        _currentSequence = createNode(node_data::Sequence{});
        node->addChild(_currentSequence);
    }

    /// Push a new group to the stack and add it to the current sequence.
    template <typename Fwd>
        requires std::derived_from<std::remove_cvref_t<Fwd>, node_data::Group>
    void pushGroup(Fwd &&groupData) {
        pushNode(createNode(std::forward<Fwd>(groupData)));
    }

    auto popGroup() -> PatternNodePtr {
        ERBSLAND_RE_REQUIRE_SAFETY(!_groupStack.empty(), "Popping group from empty group stack");
        auto result = currentGroup();
        _groupStack.pop_back();
        _currentSequence = currentGroup()->children().back();
        return result;
    }

    /// Access the last added node of the sequence.
    [[nodiscard]] auto lastNode() const noexcept -> PatternNodePtr {
        if (_currentSequence->isEmpty()) {
            return nullptr;
        }
        return _currentSequence->children().back();
    }

    /// Replace the last node
    void replaceLastNode(const PatternNodePtr &node) {
        ERBSLAND_RE_REQUIRE_SAFETY(lastNode() != nullptr, "Cannot replace last node in empty sequence");
        if (lastNode() != node) {
            _currentSequence->replaceLastChild(node);
        }
    }

    /// Add a node to the current sequence
    void addNode(const PatternNodePtr &node) { _currentSequence->addChild(node); }

    template <typename Fwd>
        requires std::derived_from<std::remove_cvref_t<Fwd>, node_data::NodeData>
    [[nodiscard]] auto createNode(Fwd &&data) -> PatternNodePtr {
        _nextNodeId += 1;
        return std::make_shared<PatternNode>(_nextNodeId, PatternNode::Data{std::forward<Fwd>(data)});
    }

    /// Add data to the current sequence.
    template <typename Fwd>
        requires std::derived_from<std::remove_cvref_t<Fwd>, node_data::NodeData>
    void addNodeData(Fwd &&data) {
        addNode(createNode(std::forward<Fwd>(data)));
    }

    /// Add a new sequence to the current group
    void addSequence() {
        _currentSequence = createNode(node_data::Sequence{});
        currentGroup()->addChild(_currentSequence);
    }

    /// Check if the current alternative is empty and throw an error if not allowed.
    /// @param allowEmptyGroup If true, an empty alternative is allowed if it is the only one in the group (empty
    /// group).
    void checkEmptyAlternative(bool allowEmptyGroup = false) const {
        if (_currentSequence->isEmpty() && !hasFeature(Feature::EmptyAlternatives)) {
            if (allowEmptyGroup && currentGroup()->size() == 1) {
                return;
            }
            throwParsingError("Empty alternatives are not allowed. Use '?' for optionality instead (e.g., '(?:a|b)?')");
        }
    }

    /// Check if the current group is empty and throw an error if not allowed.
    void checkEmptyGroup() const {
        if (currentGroup()->size() == 1 && _currentSequence->isEmpty() && !hasFeature(Feature::EmptyGroups)) {
            throwParsingError("Empty groups are not allowed");
        }
    }

private:
    PatternNodeId _nextNodeId{0};
    StringView _pattern;
    Settings _settings;
    String::size_type _readIndex{0};
    Char _currentChar{0};
    String::size_type _currentCharPosition{0};
    PatternNodePtr _rootNode;                          ///< The root node of the parsed pattern.
    PatternNodePtr _currentSequence;                   ///< The current sequence.
    std::vector<PatternNodePtr> _groupStack;           ///< A stack with all open groups.
    uint32_t _groupIndex{0};                           ///< The current group index.
    AtomicGroupId _atomicGroupIndex{cNoAtomicGroupId}; ///< The current atomic group index.
    std::unordered_set<String> _groupNames;            ///< All group names.
};

}
