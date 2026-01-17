// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "Char.hpp"


#include "UnicodeData.hpp"

#include <cstdint>
#include <format>


namespace erbsland::re::impl {


template<typename Buffer, typename CharType>
void appendCharToBuffer(Buffer &buffer, const std::uint32_t unicode) noexcept {
    auto append = [&buffer](const std::uint32_t value) noexcept -> void {
        buffer.push_back(static_cast<CharType>(static_cast<std::uint8_t>(value)));
    };
    if (unicode <= 0x0000007FU) {
        append(unicode);
        return;
    }
    if (unicode <= 0x000007FFU) {
        append(((unicode >> 6) & 0b00011111U) | 0b11000000U);
        append((unicode        & 0b00111111U) | 0b10000000U);
        return;
    }
    if (unicode <= 0x0000FFFFU) {
        append(((unicode >> 12) & 0b00001111U) | 0b11100000U);
        append(((unicode >> 6)  & 0b00111111U) | 0b10000000U);
        append((unicode         & 0b00111111U) | 0b10000000U);
        return;
    }
    if (unicode <= 0x0010FFFFU) {
        append(((unicode >> 18) & 0b00000111U) | 0b11110000U);
        append(((unicode >> 12) & 0b00111111U) | 0b10000000U);
        append(((unicode >> 6)  & 0b00111111U) | 0b10000000U);
        append((unicode         & 0b00111111U) | 0b10000000U);
        return;
    }
    // Placeholder for Unicode characters that are out of the valid range.
    append(0xefU);
    append(0xbfU);
    append(0xbdU);
}


void Char::appendTo(std::u8string &str) const noexcept {
    appendCharToBuffer<std::u8string, char8_t>(str, _unicode);
}


void Char::appendTo(std::string &str) const noexcept {
    appendCharToBuffer<std::string, char>(str, _unicode);
}


void Char::appendAsHexEscape(std::string &str) const noexcept {
    if (_unicode <= 0xFFFFU) {
        str += std::format("\\u{:04X}", static_cast<std::uint32_t>(_unicode));
    } else {
        str += std::format("\\u{{{:X}}}", static_cast<std::uint32_t>(_unicode));
    }
}


void Char::appendToSafeString(std::string &str) const noexcept {
    if (_unicode == U'"' || _unicode == U'\\') {
        str += '\\';
        appendTo(str);
    } else if (!isSafeUnicode()) {
        appendAsHexEscape(str);
    } else {
        appendTo(str);
    }
}


void Char::appendCharToRangeString(std::string &str) const noexcept {
    if (_unicode == U'\\') {
        // Always escape a backslash
        str += '\\';
        str += '\\';
        return;
    }
    // Characters that can confuse the class syntax are always hex-escaped
    if (_unicode == U'-' || _unicode == U'^' || _unicode == U'[' || _unicode == U']') {
        appendAsHexEscape(str);
        return;
    }
    // ASCII control and space should be escaped in class output
    if (_unicode <= 0x20U) {
        appendAsHexEscape(str);
        return;
    }
    // For class string representation, keep non-ASCII hex-escaped to remain stable and unambiguous
    if (_unicode >= 0x7FU) {
        appendAsHexEscape(str);
        return;
    }
    // Safe ASCII character
    appendTo(str);
}


auto Char::utf8Size() const noexcept -> std::size_t {
    if (_unicode <= 0x0000007FU) {
        return 1;
    }
    if (_unicode <= 0x000007FFU) {
        return 2;
    }
    if (_unicode <= 0x0000FFFFU) {
        return 3;
    }
    if (_unicode <= 0x0010FFFFU) {
        return 4;
    }
    return 3; // If the Unicode character isn't value, a 3-byte sequence is returned.
}


auto Char::toLowerCase() const noexcept -> Char {
    if (_unicode >= U'A' && _unicode <= U'Z') {
        return Char{static_cast<char32_t>(_unicode + (U'a' - U'A'))};
    }
    return Char{_unicode};
}


auto Char::toCaseFolded() const noexcept -> Char {
    if (!isValidUnicode()) {
        return *this; // do not touch Unicode characters out of the valid range.
    }
    if (_unicode >= U'A' && _unicode <= U'Z') { // Fast-track for commonly used [A-Z] range.
        return Char{static_cast<char32_t>(_unicode + (U'a' - U'A'))};
    } if (_unicode <= 0x7fU) { // Fast track for the rest of the ASCII range.
        return *this;
    }
    // Still very fast: A ~12-branches binary search.
    const auto data = unicodeDataFor(_unicode);
    const auto table = foldingDeltaTable();
    if (const auto index = static_cast<std::size_t>(data.foldingDeltaIndex); index < table.size()) {
        return *this + table[index];
    }
    return *this; // Coverage: This return should never happen.
}


auto Char::toSafeString() const noexcept -> std::string {
    std::string result;
    result += '\'';
    appendToSafeString(result);
    result += '\'';
    return result;
}


auto Char::compare(const Char &other, bool caseInsensitive) const noexcept -> std::strong_ordering {
    if (!caseInsensitive) {
        return _unicode <=> other._unicode;
    }
    return toCaseFolded() <=> other.toCaseFolded();
}


}

