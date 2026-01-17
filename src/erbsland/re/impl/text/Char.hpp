// Copyright (c) 2024-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "NumberBase.hpp"

#include "../utilities/ComparisonHelper.hpp"

#include <cstdint>
#include <format>
#include <string>


namespace erbsland::re::impl {


/// A character that behaves like `char32_t`, but add some common methods.
class Char {
public: // construction
    /// Create the end of data character.
    constexpr Char() noexcept : _unicode(static_cast<char32_t>(0)) {}

    /// Prevent unambiguous conversions from `char32_t`.
    /// @param unicode The value to convert.
    explicit constexpr Char(const char32_t unicode) noexcept : _unicode{unicode} {}

public: // operators
    /// Implicit conversion to `char32_t`.
    /// @return The value of this character.
    constexpr operator char32_t() const noexcept { return _unicode; } // NOLINT(*-explicit-constructor)

    // Comparison with Char, Char::Name and char32_t
    ERBSLAND_RE_CONSTEXPR_COMPARE_MEMBER(const Char &other, _unicode, other._unicode);
    ERBSLAND_RE_CONSTEXPR_COMPARE_MEMBER(const char32_t other, _unicode, other);
    ERBSLAND_RE_COMPARE_FRIEND(const char32_t unicode, const Char &character, unicode, character._unicode);

    /// Add a delta to the current character.
    [[nodiscard]] auto operator+(const int delta) const noexcept -> Char {
        return Char{static_cast<char32_t>(static_cast<int>(_unicode) + delta)};
    }
    /// Add a delta to the current character.
    auto operator+=(const int delta) noexcept -> Char & { return (*this) = (*this) + delta; }
    /// Subtract a delta from the current delta.
    [[nodiscard]] auto operator-(const int delta) const noexcept -> Char { return (*this) + (-delta); }
    /// Subtract a delta from the current delta.
    auto operator-=(const int delta) noexcept -> Char & { return (*this) = (*this) - delta; }

public: // Accessors
    /// Get the value of this character.
    [[nodiscard]] constexpr auto raw() const noexcept -> char32_t { return _unicode; }

public: // Conversion
    /// Append this character as a UTF-8 sequence to a string.
    /// Invalid code points: Invalid code points are replaced with the code sequence "replacement character".
    /// @param str The string to append the UTF-8 sequence.
    void appendTo(std::u8string &str) const noexcept;

    /// @copydoc appendTo(std::u8string)
    void appendTo(std::string &str) const noexcept;

    /// Append this character as hex-escape.
    /// - If the code-point is less than 0x10000, it is formatted as `/uxxxx`, otherwise as `/u{xxxxxx}`.
    /// - Uppercase hex letters are used by default.
    void appendAsHexEscape(std::string &str) const noexcept;

    /// Append this character to a safe string.
    /// - Escapes unsafe Unicode characters using `/uxxxx` or `/u{xxxxxx}` and `/` `"`.
    void appendToSafeString(std::string &str) const noexcept;

    /// Append a character to a character range string.
    /// - characters <= U+0020 or >= U+007F are rendered as hex escapes \uxxxx/\u{xxxxxxxx}
    /// - If the code-point is less than 0x10000, it is formatted as `/uxxxx`, otherwise as `/u{xxxxxx}`.
    /// - a backslash is escaped as `\\`
    /// - a '-', `^`, `[`, `]` character is always escaped using a hex escape (to avoid ambiguity)
    /// - Uppercase hex letters are used by default.
    void appendCharToRangeString(std::string &str) const noexcept;

    /// Get the size of the UTF-8 sequence for this character.
    /// Invalid code points: Invalid code points are replaced with the code sequence "replacement character".
    /// @return The size in bytes.
    [[nodiscard]] auto utf8Size() const noexcept -> std::size_t;

    /// Convert ASCII uppercase to lowercase letters.
    /// This method is a fast-track implementation for ASCII letters.
    [[nodiscard]] auto toLowerCase() const noexcept -> Char;

    /// Convert this character to its case-folded variants for case-insensitive comparison.
    [[nodiscard]] auto toCaseFolded() const noexcept -> Char;

    /// Converts this character into a safe-string surrounded by single quotes.
    [[nodiscard]] auto toSafeString() const noexcept -> std::string;

public: // Tests
    /// Compare with another character.
    [[nodiscard]] auto compare(const Char &other, bool caseInsensitive) const noexcept -> std::strong_ordering;

    /// Test if this marks the end of data.
    [[nodiscard]] constexpr auto isEndOfData() const noexcept -> bool { return _unicode == 0; }

    /// Test if this is a repetition start character.
    [[nodiscard]] constexpr auto isRepetitionStart() const noexcept -> bool {
        return _unicode == U'?' || _unicode == U'*' || _unicode == U'+' || _unicode == U'{';
    }

    /// Test if the Unicode value is in the valid range.
    [[nodiscard]] constexpr auto isValidUnicode() const noexcept -> bool {
        return _unicode <= 0x10FFFFU && (_unicode < 0xD800U || _unicode > 0xDFFFU);
    }

    /// Test if this character is in the given range.
    template <typename T> requires std::convertible_to<T, char32_t>
    [[nodiscard]] constexpr auto isInRange(T first, T last) const noexcept {
        return _unicode >= first && _unicode <= last;
    }

    /// Test if this is an ASCII letter.
    /// Not to be confused with the Unicode letter category.
    [[nodiscard]] constexpr auto isLetter() const noexcept -> bool {
        return isInRange(U'a', U'z') || isInRange(U'A', U'Z');
    }

    /// Test if this is ASCII spacing.
    /// Not to be confused with the Unicode spacing category.
    [[nodiscard]] auto isSpacing() const noexcept -> bool {
        return _unicode == U' ' || _unicode == U'\t';
    }

    /// Test if this character is an ASCII digit.
    /// Not to be confused with the Unicode digit category.
    [[nodiscard]] constexpr auto isDigit(const NumberBase base = NumberBase::Decimal) const noexcept -> bool {
        if (base == NumberBase::Octal) {
            return isInRange(U'0', U'7');
        }
        if (base == NumberBase::Decimal) {
            return isInRange(U'0', U'9');
        }
        return isInRange(U'0', U'9') || isInRange(U'A', U'F') || isInRange(U'a', U'f');
    }

    /// Get this character as digit-value.
    /// Works with octal, decimal, and hexadecimal.
    [[nodiscard]] constexpr auto digitValue() const noexcept -> std::uint32_t {
        if (isInRange(U'0', U'9')) {
            return _unicode - U'0';
        }
        if (isInRange(U'A', U'F')) {
            return _unicode - U'A' + 10U;
        }
        if (isInRange(U'a', U'f')) {
            return _unicode - U'a' + 10U;
        }
        return 0U;
    }

    /// Test if this char is valid in group names.
    [[nodiscard]] constexpr auto isGroupNameChar() const noexcept -> bool {
        return isInRange(U'a', U'z') || isInRange(U'A', U'Z') || isDigit() || _unicode == U'_';
    }

    /// Test if this char is valid in Unicode class names.
    [[nodiscard]] constexpr auto isUnicodeClassNameChar() const noexcept -> bool {
        return isInRange(U'a', U'z') || isInRange(U'A', U'Z') || isDigit() || _unicode == U'_';
    }

    /// Test if this character has a special meaning in regular expressions.
    [[nodiscard]] constexpr auto isSpecialRegexCharacter() const noexcept -> bool {
        return _unicode == U'.' || _unicode == U'\\' || _unicode == U'^' || _unicode == U'$' || _unicode == U'|'
        || _unicode == U'{' || _unicode == U'}' || _unicode == U'(' || _unicode == U')'
        || _unicode == U'[' || _unicode == U']'
        || _unicode == U'+' || _unicode == U'*' || _unicode == U'?';
    }

    /// Test if this is a safe unicode character for test and error output.
    [[nodiscard]] constexpr auto isSafeUnicode() const noexcept -> bool {
        return isValidUnicode()
            && !isInRange(0x0000U, 0x001FU)
            && !isInRange(0x007FU, 0x009FU)
            && _unicode != 0x061CU
            && !isInRange(0x200EU, 0x200FU)
            && !isInRange(0x202AU, 0x202EU)
            && !isInRange(0x2066U, 0x2069U)
            && !isInRange(0x2400U, 0x243FU)
            && !isInRange(0xD800U, 0xDFFFU)
            && !isInRange(0xFE00U, 0xFE0FU)
            && !isInRange(0xFFF9U, 0xFFFBU)
            && !isInRange(0xE0000U, 0xE007FU)
            && !isInRange(0xE0100U, 0xE01EFU);
    }

    /// This if this is a group flag.
    [[nodiscard]] constexpr auto isGroupFlag() const noexcept -> bool {
        return _unicode == U'i'
            || _unicode == U'm'
            || _unicode == U's'
            || _unicode == U'x'
            || _unicode == U'a'
            || _unicode == U'u'
            || _unicode == U'-';
    }

protected:
    char32_t _unicode{0};
};


}


namespace std {
template <>
struct hash<erbsland::re::impl::Char> {
    auto operator()(const erbsland::re::impl::Char &c) const noexcept -> std::size_t {
        return std::hash<char32_t>{}(c.raw());
    }
};
}

