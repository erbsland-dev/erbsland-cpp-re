// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "Category.hpp"
#include "Char.hpp"

#include "../utilities/HashHelper.hpp"

#include <vector>


namespace erbsland::re::impl {


/// A character range
class CharRange {
public:
    /// Create a new character range.
    /// Automatically reorders `first` and `last` if required.
    /// @param first The first character of the range.
    /// @param last The last character of the range.
    constexpr CharRange(const Char first, const Char last) noexcept :
        _first{last < first ? last : first},
        _last{last < first ? first : last} {
    }
    constexpr CharRange(const char32_t first, const char32_t last) noexcept : CharRange{Char{first}, Char{last}} {}
    constexpr explicit CharRange(const char32_t character) noexcept : CharRange{Char{character}, Char{character}} {}

    // defaults
    CharRange() = default;
    ~CharRange() = default;
    CharRange(const CharRange &) = default;
    auto operator=(const CharRange &) noexcept -> CharRange& = default;

public: // comparison operators
    constexpr auto operator==(const CharRange &other) const noexcept -> bool {
        return _first == other._first && _last == other._last;
    }
    constexpr auto operator!=(const CharRange &other) const noexcept -> bool {
        return _first != other._first || _last != other._last;
    }
    constexpr auto operator<(const CharRange &other) const noexcept -> bool {
        return _first == other._first ? _last < other._last : _first < other._first;
    }
    constexpr auto operator<=(const CharRange &other) const noexcept -> bool {
        return *this == other || *this < other;
    }
    constexpr auto operator>(const CharRange &other) const noexcept -> bool {
        return _first == other._first ? _last > other._last : _first > other._first;
    }
    constexpr auto operator>=(const CharRange &other) const noexcept -> bool {
        return *this == other || *this > other;
    }
    constexpr auto operator<=>(const CharRange &other) const noexcept -> std::strong_ordering {
        return _first <=> other._first != 0 ? _first <=> other._first : _last <=> other._last;
    }

public:
    /// If this is a single character.
    [[nodiscard]] constexpr auto isSingleChar() const noexcept -> bool { return _first == _last; }
    /// The first character in this range.
    [[nodiscard]] auto first() const noexcept -> Char { return _first; }
    /// The last character in this range.
    [[nodiscard]] auto last() const noexcept -> Char { return _last; }
    /// Test if the given character matches this range.
    [[nodiscard]] auto matches(Char character) const noexcept -> bool;
    /// Create a string representation of this range.
    /// If `first==last`, it outputs a single character, otherwise `<first>-<last>`
    /// For characters <= U+0020 and >= U+007F, it outputs a hex escape sequence `\uxxxx` or `\Uxxxxxxxx`
    /// A backslash is escaped as `\\`.
    /// The characters `^` and `-` are escaped as hex escape sequences.
    [[nodiscard]] auto toString() const noexcept -> std::string;

private:
    Char _first{0U}; ///< The first character of the range. Always the lower character.
    Char _last{0U}; ///< The last character of the range. Always the upper character.
};


}


namespace std {
template <>
struct hash<erbsland::re::impl::CharRange> {
    auto operator()(const erbsland::re::impl::CharRange &range) const noexcept -> std::size_t {
        return createHash(range.first(), range.last());
    }
};
}

