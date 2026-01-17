// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "ReplacementParser.hpp"


#include "../Limits.hpp"


namespace erbsland::re::impl {


ReplacementParser::ReplacementParser(const StringView text, const CaptureGroupNames &groupNames) :
    _text{text}, _nameMap{createCaptureGroupNameToIndexMap(groupNames)} {
}


auto ReplacementParser::parse() -> Replacement {
    if (_text.empty()) {
        return Replacement{};
    }
    _currentChar = StringDecoder::decodeChar(_text, _position);
    while (!_currentChar.isEndOfData()) {
        switch (_currentChar.raw()) {
        case U'{':
            readNext();
            requireMoreContent();
            if (_currentChar == U'{') {
                _currentChar.appendTo(_staticText);
                readNext();
            } else {
                if (!_staticText.empty()) {
                    _replacement.addStaticText(_staticText);
                    _staticText.clear();
                }
                parseExpression();
            }
            break;
        case U'}':
            readNext();
            if (_currentChar == U'}') {
                _currentChar.appendTo(_staticText);
                readNext();
            } else {
                throwError("Unexpected '}' in replacement expression");
            }
            break;
        default:
            _currentChar.appendTo(_staticText);
            readNext();
            break;
        }
    }
    if (!_staticText.empty()) {
        _replacement.addStaticText(_staticText);
    }
    return _replacement;
}


void ReplacementParser::readNext() {
    if (_index > limits::maximumReplacementTextLength) {
        throwError("The replacement text exceeds the maximum length of {} characters");
    }
    _currentChar = StringDecoder::decodeChar(_text, _position);
    _index += 1;
}


void ReplacementParser::parseExpression() {
    if (_currentChar.isDigit(NumberBase::Decimal)) {
        parseGroupIndex();
    } else if (_currentChar.isGroupNameChar()) {
        parseGroupName();
    } else if (_currentChar == U'}') {
        _replacement.addCaptureGroup(0U);
        readNext(); // consume the `}`
    } else {
        throwError("Invalid character in replacement expression");
    }
}


void ReplacementParser::parseGroupIndex() {
    std::string groupIndexText;
    while (_currentChar.isDigit(NumberBase::Decimal)) {
        _currentChar.appendTo(groupIndexText);
        readNext();
    }
    requireMoreContent();
    if (_currentChar != U'}') {
        throwError("Invalid character in replacement expression. Expected a group index");
    }
    readNext(); // consume the `}`
    _replacement.addCaptureGroup(
        static_cast<CaptureGroupIndex>(std::stoul(groupIndexText)));
}


void ReplacementParser::parseGroupName() {
    String groupName;
    while (_currentChar.isGroupNameChar()) {
        _currentChar.appendTo(groupName);
        readNext();
    }
    requireMoreContent();
    if (_currentChar != U'}') {
        throwError("Invalid character in replacement expression. Expected a group name");
    }
    readNext();
    if (!_nameMap.contains(groupName)) {
        throwError("Group name not found in this pattern");
    }
    const auto groupIndex = _nameMap.at(groupName);
    _replacement.addCaptureGroup(groupIndex);
}


void ReplacementParser::requireMoreContent() {
    if (_currentChar.isEndOfData()) {
        throwError("Unterminated replacement expression");
    }
}


void ReplacementParser::throwError(const std::string_view message) const {
    throw Error{
        ErrorCategory::Format,
        message,
        ErrorSupplements{.index = _index}
    };
}


}


