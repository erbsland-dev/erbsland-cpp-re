// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "CharacterClassState.hpp"

#include <format>

namespace erbsland::re::impl::parser {

void CharClassHandlerState::handleDigit() {
    readNext(); // consume the letter.
    if (currentFlags().isSet(GroupFlag::Ascii)) {
        addCategory(Category::DigitAscii);
    } else {
        addCategory(Category::DigitUnicode);
    }
}

void CharClassHandlerState::handleWord() {
    readNext(); // consume the letter.
    if (currentFlags().isSet(GroupFlag::Ascii)) {
        addCategory(Category::WordAscii);
    } else {
        addCategory(Category::WordUnicode);
    }
}

void CharClassHandlerState::handleSpace() {
    readNext(); // consume the letter.
    if (currentFlags().isSet(GroupFlag::Ascii)) {
        addCategory(Category::SpaceAscii);
    } else {
        addCategory(Category::SpaceUnicode);
    }
}

void CharClassHandlerState::handleUnicodePropertyName() {
    const auto [ucClass, isNegated] = readUnicodeProperty(_state);
    addCategory(ucClass);
}

void CharClassHandlerState::handleHorizontalSpace() {
    if (!hasFeature(Feature::EscapeHorizontalSpace)) {
        throwParsingError("Horizontal space is not supported");
    }
    readNext();
    if (currentFlags().isSet(GroupFlag::Ascii)) {
        addCategory(Category::HorizontalSpaceAscii);
    } else {
        addCategory(Category::HorizontalSpaceUnicode);
    }
}

void CharClassHandlerState::handleVerticalSpace() {
    if (!hasFeature(Feature::EscapeVerticalSpace)) {
        throwParsingError("Vertical space is not supported");
    }
    readNext();
    if (currentFlags().isSet(GroupFlag::Ascii)) {
        addCategory(Category::VerticalSpaceAscii);
    } else {
        addCategory(Category::VerticalSpaceUnicode);
    }
}

void CharClassHandlerState::handleSingleEscapedCharacter(const Char character) {
    readNext();
    processNewLiteral(character);
}

void CharClassHandlerState::handleLegacySingleEscapedCharacter(const Char character, const Feature feature) {
    if (!hasFeature(feature)) {
        throwParsingError("This escape sequence is not supported");
    }
    handleSingleEscapedCharacter(character);
}

void CharClassHandlerState::handleQuotedLiteral() {
    if (!hasFeature(Feature::QuotedLiterals)) {
        throwParsingError("Quoted literals are not supported");
    }
    readNext(); // consume the 'Q'
    while (!isAtEnd()) {
        if (currentChar() == U'\\') {
            readNext();
            if (isAtEnd()) {
                break;
            }
            if (currentChar() == U'E') {
                readNext();
                return; // end of literal block.
            }
            addCharacter(Char{U'\\'});
        }
        addCharacter(currentChar());
        readNext();
    }
    throwParsingError("Unterminated literal '\\Q...\\E' block");
}

void CharClassHandlerState::throwNegationNotAllowed() {
    std::string str1;
    std::string str2;
    currentChar().appendTo(str1);
    currentChar().toLowerCase().appendTo(str2);
    throwParsingError(
        std::format(
            "Negated ranges like '\\{0}' are not allowed in character classes '[...]'. "
            "Negate the class '[^\\{1}]' or join them using alternatives '(?:[...]|\\{0})'",
            str1,
            str2));
}

void CharClassHandlerState::throwAnchorNotAllowed() {
    std::string str;
    currentChar().appendTo(str);
    throwParsingError(
        std::format(
            "Anchors like '\\{0}' are not allowed in character classes '[...]'. "
            "Join them using alternatives '(?:[...]|\\{0})'",
            str));
}

void CharClassHandlerState::handleEscapeSequence() {
    readNext(); // consume the backslash
    switch (currentChar().raw()) {
    // Handle escaped character that will be used as they are.
    case U'.':
    case U'\\':
    case U'^':
    case U'$':
    case U'|':
    case U'{':
    case U'}':
    case U'(':
    case U')':
    case U'[':
    case U']':
    case U'+':
    case U'*':
    case U'?':
    case U' ':
    case U'"':
    case U'\'':
    case U'#':
    case U'-':
        handleSingleEscapedCharacter(currentChar());
        break;
    // Special characters
    case U'a':
        handleLegacySingleEscapedCharacter(Char{U'\a'}, Feature::EscapeBell);
        break;
    case U'c':
        processNewLiteral(readPcreControlCharacter(_state));
        break;
    case U'e':
        handleLegacySingleEscapedCharacter(Char{U'\u001b'}, Feature::EscapeEscape);
        break;
    case U'f':
        handleLegacySingleEscapedCharacter(Char{U'\f'}, Feature::EscapeFormFeed);
        break;
    case U'n':
        handleSingleEscapedCharacter(Char{U'\n'});
        break;
    case U'r':
        handleSingleEscapedCharacter(Char{U'\r'});
        break;
    case U't':
        handleSingleEscapedCharacter(Char{U'\t'});
        break;
    case U'o':
        processNewLiteral(readOctalChar(_state));
        break;
    case U'x':
        processNewLiteral(readHexadecimalChar(_state));
        break;
    case U'u':
    case U'U':
        processNewLiteral(readUnicodeChar(_state));
        break;
    // Character ranges
    case U'd':
        handleDigit();
        break;
    case U's':
        handleSpace();
        break;
    case U'w':
        handleWord();
        break;
    case U'h':
        handleHorizontalSpace();
        break;
    case U'v':
        handleVerticalSpace();
        break;
    case U'p':
        handleUnicodePropertyName();
        break;
    case U'Q':
        handleQuotedLiteral();
        break;
    case U'E':
        throwParsingError("Unexpected end quote '\\E' without starting quote '\\Q'");
    case U'D':
    case U'S':
    case U'W':
    case U'H':
    case U'N':
    case U'V':
    case U'P':
        throwNegationNotAllowed();
    case U'A':
    case U'z':
    case U'Z':
    case U'b':
    case U'B':
        throwAnchorNotAllowed();
    default:
        throwParsingError("Unexpected escape sequence in character class");
    }
}

}
