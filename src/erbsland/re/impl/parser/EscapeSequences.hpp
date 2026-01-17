// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../text/CharClass.hpp"
#include "../text/UnicodeData.hpp"

#include <thread>
#include <vector>


namespace erbsland::re::impl::parser {


/// Read a fixed or dynamic character number.
/// @param state The state.
/// @param base The number base.
/// @param fixedDigits The number of digits to read. If 0, read until a '}' ends of the number.
/// @return The character.
inline auto readCharNumber(ParserState &state, const NumberBase base, const std::size_t fixedDigits = 0) -> Char {
    if (!state.currentChar().isDigit(base)) {
        state.throwParsingError(std::format("Expected a {} digit after '{{'", base));
    }
    uint32_t result = 0;
    std::size_t digitCount = 0;
    while (state.currentChar().isDigit(base)) {
        if (fixedDigits == 0) {
            if (digitCount > (base == NumberBase::Hexadecimal ? 8U : 11U)) {
                state.throwParsingError(std::format("Too {} many digits", base));
            }
        } else if (digitCount > fixedDigits) {
            state.throwParsingError(std::format("Too many {} digits. Expected {} digits", base, fixedDigits));
        }
        result <<= (base == NumberBase::Hexadecimal ? 4U : 3U);
        result |= state.currentChar().digitValue();
        digitCount += 1;
        state.readNext();
    }
    if (fixedDigits == 0) {
        if (state.currentChar() != U'}') {
            state.throwParsingError(std::format("Expected '}}' after character number", base));
        }
        state.readNext();
    } else if (digitCount < fixedDigits) {
        state.throwParsingError(std::format("Expected {} {} digits, just got {}", fixedDigits, base, digitCount));
    }
    // Validate Unicode code point range for all numeric escapes
    const auto ch = Char{static_cast<char32_t>(result)};
    if (!ch.isValidUnicode() || ch.isEndOfData()) {
        state.throwParsingError("Character code is out of the valid Unicode range");
    }
    return ch;
}


/// Read octal character
inline auto readOctalChar(ParserState &state) -> Char {
    if (!state.hasFeature(Feature::EscapeOctal)) {
        state.throwParsingError("This legacy escape sequence is not supported");
    }
    state.readNext();
    if (state.currentChar() != U'{') {
        state.throwParsingError("Expected '{' after 'o'");
    }
    state.readNext();
    return readCharNumber(state, NumberBase::Octal);
}


/// Read hexadecimal character
inline auto readHexadecimalChar(ParserState &state) -> Char {
    if (!state.hasFeature(Feature::EscapeHex)) {
        state.throwParsingError("This legacy escape sequence is not supported");
    }
    state.readNext();
    if (state.currentChar() == U'{') {
        // \x{...}
        state.readNext();
        return readCharNumber(state, NumberBase::Hexadecimal);
    }
    // \xHH
    return readCharNumber(state, NumberBase::Hexadecimal, 2U);
}


/// Handle unicode character.
inline auto readUnicodeChar(ParserState &state) -> Char {
    // consume the 'u' or 'U'
    const auto isUpper = (state.readNextAndExchange() == U'U');
    if (state.currentChar() == U'{') {
        // \u{...} or \U{...}
        state.readNext();
        return readCharNumber(state, NumberBase::Hexadecimal);
    }
    // \uHHHH or \UHHHHHHHH
    if (isUpper && !state.hasFeature(Feature::EscapeLongUnicode)) {
        state.throwParsingError("This escape sequence is not supported");
    }
    return readCharNumber(state, NumberBase::Hexadecimal, isUpper ? 8U : 4U);
}


/// Read a Unicode property syntax
inline auto readUnicodeProperty(ParserState &state) -> std::tuple<Category, bool> {
    const auto initialChar = state.readNextAndExchange();
    const auto isNegated = initialChar == U'P';
    if (state.currentChar() != U'{') {
        std::string str;
        initialChar.appendTo(str);
        state.throwParsingError(std::format("Expected '{{' after '\\{}'", str));
    }
    state.readNext();
    std::string propertyString;
    propertyString.reserve(Category::maximumNameLength);
    std::size_t totalReadCount = 0;
    std::size_t propertyStringLength = 0;
    while (state.currentChar() != U'}') {
        totalReadCount += 1; // read safety.
        if (propertyStringLength > Category::maximumNameLength || totalReadCount > (Category::maximumNameLength + 10)) {
            state.throwParsingError("Unicode property name is too long");
        }
        if (state.isAtEnd()) {
            state.throwParsingError("Unexpected end in property name");
        }
        if (!state.currentChar().isUnicodeClassNameChar()) {
            state.throwParsingError("Invalid character in Unicode property name");
        }
        if (state.currentChar() == U'_') {
            state.readNext();
            continue; // Ignore underscore characters.
        }
        state.currentChar().toLowerCase().appendTo(propertyString);
        state.readNext();
        propertyStringLength += 1;
    }
    auto characterClass = Category::fromString(propertyString);
    if (characterClass == Category::None) {
        state.throwParsingError("Unknown property name");
    }
    // consume the closing '}'
    state.readNext();
    return {characterClass, isNegated};
}


inline auto readPcreControlCharacter(ParserState &state) -> Char {
    if (!state.hasFeature(Feature::EscapeControl)) {
        state.throwParsingError("This legacy escape sequence is not supported");
    }
    state.readNext(); // consume the 'c'
    if (state.isAtEnd()) {
        state.throwParsingError("Unexpected end of the pattern after '\\c'");
    }
    const auto nextChar = state.readNextAndExchange();
    if (!nextChar.isLetter()) {
        state.throwParsingError("Expected an ASCII letter after '\\c'");
    }
    return Char{static_cast<char32_t>(nextChar.raw() & 0x001FU)};
}


}

