// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "ParserState.hpp"

#include "../Limits.hpp"

namespace erbsland::re::impl::parser {

inline auto isAtPatternStart(ParserState &state) noexcept -> bool {
    return state.currentGroup() == state.rootNode() && state.currentGroup()->size() == 1U &&
        state.currentSequence()->isEmpty();
}

inline void handleGroupFlags(ParserState &state) {
    auto flags = state.inheritGroupFlags();
    bool isMinus = false;
    std::size_t flagsCount = 0;
    while (state.currentChar().isGroupFlag()) {
        if (flagsCount > limits::maximumFlagCount) {
            state.throwParsingError("Too many group flags");
        }
        // clang-format off
        if (isMinus) {
            switch (state.currentChar().raw()) {
            case U'i': flags.clear(GroupFlag::IgnoreCase); break;
            case U'm': flags.clear(GroupFlag::Multiline); break;
            case U's': flags.clear(GroupFlag::DotAll); break;
            case U'x': flags.clear(GroupFlag::Verbose); break;
            case U'a': state.throwParsingError("Invalid group flag '-a', use 'u' to switch back to Unicode mode");
            case U'u': state.throwParsingError("Invalid group flag '-u', use 'a' to switch back to ASCII mode");
            case U'-': state.throwParsingError("Repeated '-' in group flags");
            default: throwInternalError("Unexpected group flag");
            }
        } else {
            switch (state.currentChar().raw()) {
            case U'a': flags.set(GroupFlag::Ascii); break;
            case U'u': flags.clear(GroupFlag::Ascii); break;
            case U'i': flags.set(GroupFlag::IgnoreCase); break;
            case U'm': flags.set(GroupFlag::Multiline); break;
            case U's': flags.set(GroupFlag::DotAll); break;
            case U'x': flags.set(GroupFlag::Verbose); break;
            case U'-': isMinus = true; break;
            default: throwInternalError("Unexpected group flag");
            }
        }
        // clang-format on

        state.readNext();
        flagsCount += 1;
    }
    if (state.currentChar() == U')') {
        // The `(?i)` syntax is only allowed at the start of a pattern.
        if (!isAtPatternStart(state)) {
            state.throwParsingError("Flags '(?...)' are only allowed at the start of a pattern");
        }
        if (isMinus) {
            state.throwParsingError("A minus '(?-i:...)' is only allowed in group flags");
        }
        // Overwrite the flags of the root group.
        std::get<node_data::Group>(state.currentGroup()->data()).flags = flags;
        state.readNext(); // consume the closing parenthesis
    } else if (state.currentChar() == U':') {
        state.readNext(); // consume the colon
        state.pushGroup(node_data::Group::createNonCapturing(flags));
    } else if (isAtPatternStart(state)) {
        state.throwParsingError("Expected ')' after the flags, or ':' to create a new group");
    } else {
        state.throwParsingError("Expected ':' after the group flags");
    }
}

inline void handleAtomicGroup(ParserState &state) {
    state.readNext(); // consume '>'
    state.pushGroup(node_data::Group::createAtomic(state.inheritGroupFlags(), state.nextAtomicGroupId()));
}

inline void handleGroupComment(ParserState &state) {
    while (state.currentChar() != U')') {
        if (state.isAtEnd()) {
            state.throwParsingError("Unexpected pattern end in comment");
        }
        if (state.currentChar() == U'\\') { // Just handle the case of an escaped closing ')'.
            state.readNext();
            if (state.currentChar() == U')') {
                state.readNext();
            }
        } else {
            state.readNext();
        }
    }
    state.readNext(); // consume the closing ')'
}

inline void handleNonCapturingGroup(ParserState &state) {
    state.readNext(); // consume ':'
    state.pushGroup(node_data::Group::createNonCapturing(state.inheritGroupFlags()));
}

inline void handleCapturingGroup(ParserState &state) {
    state.pushGroup(node_data::Group::createCapture(state.inheritGroupFlags(), state.nextCaptureGroupIndex()));
}

inline void handleNamedGroup(ParserState &state) {
    const auto openChar = state.readNextAndExchange();
    if (state.currentChar().isDigit()) {
        state.throwParsingError("A group name must not start with a digit");
    }
    String name;
    while (state.currentChar().isGroupNameChar()) {
        if (name.size() > limits::maximumGroupNameLength) {
            state.throwParsingError(
                std::format("The group name exceeds {} characters", limits::maximumGroupNameLength));
        }
        state.currentChar().toCaseFolded().appendTo(name);
        state.readNext();
    }
    if (state.isAtEnd()) {
        state.throwParsingError("Unexpected end of pattern in group name");
    }
    if (openChar == U'\'' && state.currentChar() != U'\'') {
        state.throwParsingError("Expected closing quote after group name");
    }
    if (openChar == U'<' && state.currentChar() != U'>') {
        state.throwParsingError("Expected closing angle bracket after group name");
    }
    state.readNext();         // consume the closing character ('>' or '\'')
    state.addGroupName(name); // Check for duplicates
    state.pushGroup(
        node_data::Group::createCapture(state.inheritGroupFlags(), state.nextCaptureGroupIndex(), std::move(name)));
}

inline void handleGroupOpen(ParserState &state) {
    state.readNext(); // consume the open parenthesis
    // check if this is an advanced group.
    if (state.currentChar() == U'?') {
        state.readNext();
        // clang-format off
        switch (state.currentChar().raw()) {
        case U'i': case U'm': case U's': case U'x': case U'a': case U'u': case U'-':
            handleGroupFlags(state);
            break;
        case U'>':
            handleAtomicGroup(state);
            break;
        case U'#':
            handleGroupComment(state);
            break;
        case U':':
            handleNonCapturingGroup(state);
            break;
        case U'P':
            state.readNext();
            if (state.currentChar() == U'=') {
                state.throwParsingError("Backreferences are not supported");
            }
            if (state.currentChar() != U'<') {
                state.throwParsingError("Expected '<' after 'P' to define a named group");
            }
            handleNamedGroup(state);
            break;
        case U'<':
        case U'\'':
            handleNamedGroup(state);
            break;
        case U'R':
            state.throwParsingError("Recursive groups are not supported");
        case U'0': case U'1': case U'2': case U'3': case U'4': case U'5': case U'6': case U'7': case U'8': case U'9':
        case U'+': case U'&':
            state.throwParsingError("Subpattern calls are not supported");
        case U'(':
            state.throwParsingError("Conditional patterns are not supported");
        default:
            state.throwParsingError("Unexpected character after advanced group open sequence");
        }
        // clang-format on

        return;
    }
    handleCapturingGroup(state);
}

inline void handleAlternative(ParserState &state) {
    state.checkEmptyAlternative();

    state.readNext(); // consume the '|' character introducing a new alternative
    if (state.currentGroup()->size() >= state.settings().maximumAlternativeCount()) {
        state.throwParsingError(
            std::format(
                "Too many alternatives. Maximum is {} alternatives", state.settings().maximumAlternativeCount()));
    }
    state.addSequence();
}

inline void handleGroupClose(ParserState &state) {
    state.checkEmptyGroup();
    state.checkEmptyAlternative(true);

    state.readNext(); // consume `)`
    if (state.currentGroup() == state.rootNode()) {
        state.throwParsingError("Unexpected closing parenthesis. There is no open group at this point");
    }
    const auto closedGroup = state.popGroup();
    state.replaceLastNode(handleQuantifier(state, closedGroup));
}

}
