// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "Assembler.hpp"

#include "../Limits.hpp"
#include "../text/U8Decoder.hpp"
#include "../utilities/StringHelper.hpp"

#include <format>
#include <set>

namespace erbsland::re::impl {

void Assembler::processCommandLine() {
    const auto &command = currentToken().getText();
    nextToken();
    if (command == "section") {
        processSectionCommand();
    } else if (command == "data") {
        processDataCommand();
    } else if (command == "groups") {
        processGroupsCommand();
    } else if (command == "group") {
        processGroupCommand();
    } else if (command == "class") {
        processClassCommand();
    } else {
        throwAssemblerError(std::format("Unknown command '{}'", command), currentToken().column());
    }
}

void Assembler::processSectionCommand() {
    // Switches the current section.
    // .section &program
    if (!hasCurrentToken() || !currentToken().isIdentifier()) {
        throwAssemblerError("Expected section identifier after the command");
    }
    static const auto validSections = std::set<std::string_view>{"program", "sequence", "class"};
    if (!validSections.contains(currentToken().getText())) {
        throwAssemblerError(
            std::format("Invalid section identifier '{}'", currentToken().getText()), currentToken().column());
    }
    closeCurrentClass(); // close any previously started character class.
    const auto dataSection = toDataSection(currentToken().getText());
    _currentSection = dataSection;
    nextToken();
    if (hasCurrentToken()) {
        throwAssemblerError("Unexpected token after section identifier", currentToken().column());
    }
}

void Assembler::processDataCommand() {
    // Writes data into a sequence section.
    // .data "text" or .data 'a' or .data 123 or .data $12ab
    if (_currentSection != DataSection::Sequence && _currentSection != DataSection::Class) {
        throwAssemblerError("The '.data' command can only be used in a sequence section");
    }
    if (!hasCurrentToken()) {
        throwAssemblerError("Expected the data after the '.data' command");
    }
    if (!(currentToken().isText() || currentToken().isChar() || currentToken().isInteger() ||
            currentToken().isOffset())) {

        throwAssemblerError("Expected a text, char, integer or offset expression after the '.data' command");
    }
    if (_currentSection == DataSection::Sequence) {
        if (currentToken().isText()) {
            U8Decoder(currentToken().getText()).decodeAll([this](const Char character) -> void {
                _data->sequenceData.emplace_back(character);
            });
        } else {
            _data->sequenceData.emplace_back(static_cast<char32_t>(currentToken().getInteger()));
        }
        if (_data->sequenceData.size() >= limits::maximumCharacterSequenceLength) {
            throwAssemblerError("Character sequence gets too long");
        }
        nextToken();
    } else { // class
        if (currentToken().isText()) {
            U8Decoder(currentToken().getText()).decodeAll([this](const Char character) -> void {
                _charRanges.emplace_back(character, character);
            });
            nextToken();
        } else {
            const auto startCharacter = currentToken().getInteger();
            nextToken();
            if (hasCurrentToken()) {
                if (!currentToken().isMinus()) {
                    throwAssemblerError("Expected end of line or '-' after the character value");
                }
                nextToken();
                if (!hasCurrentToken()) {
                    throwAssemblerError("Expected a second character after '-' in a range expression");
                }
                if (!(currentToken().isChar() || currentToken().isInteger() || currentToken().isOffset())) {
                    throwAssemblerError(
                        "Expected a character, integer or offset expression after '-' in a range expression");
                }
                const auto endCharacter = currentToken().getInteger();
                _charRanges.emplace_back(static_cast<char32_t>(startCharacter), static_cast<char32_t>(endCharacter));
                nextToken();
            } else {
                _charRanges.emplace_back(static_cast<char32_t>(startCharacter), static_cast<char32_t>(startCharacter));
            }
        }
    }
    if (hasCurrentToken()) {
        throwAssemblerError("Only one value is allowed after '.data' command", currentToken().column());
    }
}

void Assembler::processGroupsCommand() {
    // Sets the number of capture groups.
    // .groups 10
    if (!hasCurrentToken() || !currentToken().isInteger()) {
        throwAssemblerError("Expected the number of groups after the '.groups' command");
    }
    const auto groupCount = currentToken().getInteger();
    if (groupCount > limits::maximumCaptureGroupCount) {
        throwAssemblerError(
            std::format("The maximum number of capture groups is {}", limits::maximumCaptureGroupCount));
    }
    nextToken();
    if (hasCurrentToken()) {
        throwAssemblerError("Unexpected token after the '.groups' command", currentToken().column());
    }
    if (_captureGroupSizeSet) {
        throwAssemblerError("The '.groups' command can only be used once");
    }
    if (_data->program.size() > 0) {
        throwAssemblerError("The '.groups' command must be used before any program code");
    }
    _captureGroupNames.resize(groupCount);
    _captureGroupSizeSet = true;
}

void Assembler::processGroupCommand() {
    // Sets the name of a group.
    // Group index is one-based!
    // .group 1 "name"
    if (!_captureGroupSizeSet) {
        throwAssemblerError("The '.groups' command must be used before the '.group' command");
    }
    if (!hasCurrentToken() || !currentToken().isInteger()) {
        throwAssemblerError("Expected the group index after the '.group' command");
    }
    const auto groupIndex = currentToken().getInteger();
    if (groupIndex <= 0 || groupIndex > _captureGroupNames.size()) {
        throwAssemblerError(
            std::format(
                "Group index {} is out of range. Must be in the range 1 to {}", groupIndex, _captureGroupNames.size()));
    }
    nextToken();
    if (!hasCurrentToken() || !currentToken().isText()) {
        throwAssemblerError("Expected the group name after the '.group' command");
    }
    const auto &name = currentToken().getText();
    if (!_captureGroupNames[groupIndex - 1].empty()) {
        throwAssemblerError("Group name is already set");
    }
    _captureGroupNames[groupIndex - 1] = toLibraryString(name);
    nextToken();
    if (hasCurrentToken()) {
        throwAssemblerError("Unexpected token after the '.group' command", currentToken().column());
    }
}

void Assembler::processClassCommand() {
    if (_currentSection != DataSection::Class) {
        throwAssemblerError("The '.class' command can only be used in a class section");
    }
    if (hasCurrentToken()) {
        throwAssemblerError("Unexpected token after the '.class' command.");
    }
    closeCurrentClass(); // close the current class and create a new one.
    if (_data->charClassData.size() >= limits::maximumCharacterClassCount) {
        throwAssemblerError("Character class list gets too long");
    }
    _isClassOpen = true;
}

void Assembler::closeCurrentClass() {
    if (!_isClassOpen) {
        _charRanges.clear();
        return; // Ignore any ranges if there is no open class.
    }
    if (_charRanges.empty()) {
        throwAssemblerError("The last class definition is empty");
    }
    _data->charClassData.emplace_back(CharClass::createPrepared(_charRanges));
    // the range is validated in `processClassCommand()`.
    _labelOffsets.charClassIndex = static_cast<CharClassIndex>(_data->charClassData.size());
    _isClassOpen = false;
    _charRanges.clear();
}

void Assembler::addLabel() {
    if (_labels.contains(_currentLabel)) {
        const auto &labelTarget = _labels.at(_currentLabel);
        throwAssemblerError(
            std::format(
                "Label '{}' is already defined in line {}. Duplicate", // .. in line ...
                _currentLabel,
                labelTarget.sourceLine));
    }
    switch (_currentSection) {
    case DataSection::Program:
        _labels[_currentLabel] = LabelTargetWithSource(DataSection::Program, _labelOffsets.programCounter, _lineNumber);
        break;
    case DataSection::Sequence:
        if (!_labelOffsets.sequenceValid) {
            throwAssemblerError("The maximum number of character sequences has been reached");
        }
        _labels[_currentLabel] = LabelTargetWithSource(DataSection::Sequence, _labelOffsets.sequenceIndex, _lineNumber);
        break;
    case DataSection::Class:
        if (!_labelOffsets.charClassValid) {
            throwAssemblerError("The maximum number of character classes has been reached");
        }
        _labels[_currentLabel] = LabelTargetWithSource(DataSection::Class, _labelOffsets.charClassIndex, _lineNumber);
        break;
    }
}

}
