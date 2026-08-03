// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "impl/Definitions.hpp"

#include <cstdint>
#include <format>
#include <string_view>

namespace erbsland::re {

/// A feature of the regular expression syntax or engine.
enum class Feature : uint16_t {
    // compatibility options
    QuotedLiterals = 1U << 0U,        ///< Using quotes `\\Q...\\E`.
    EscapeBell = 1U << 1U,            ///< The escape sequence `\\a` for bell character.
    EscapeControl = 1U << 2U,         ///< The escape sequence `\\cX` for control character.
    EscapeEscape = 1U << 3U,          ///< The escape sequence `\\e` for the escape character.
    EscapeFormFeed = 1U << 4U,        ///< The escape sequence `\\f` for form feed character.
    EscapeOctal = 1U << 5U,           ///< The escape sequence `\\o{nnn}` for octal character.
    EscapeHex = 1U << 6U,             ///< The escape sequence `\\xnn` and `\\x{nnnn}` for hexadecimal character.
    EscapeLongUnicode = 1U << 7U,     ///< The escape sequence `\\Unnnnnnnn` for 32-bit Unicode character.
    EscapeHorizontalSpace = 1U << 8U, ///< The escape sequence `\\h` for horizontal space character.
    EscapeVerticalSpace = 1U << 9U,   ///< The escape sequence `\\v` for vertical space character.
    PosixClasses = 1U << 10U,         ///< Using POSIX character classes like `[:digit:]`
    AnchorLowercaseZ = 1U << 11U,     ///< Using the anchor `\\z` for the end of the string.
    // pattern safety and pedagogy
    EmptyAlternatives = 1U << 12U, ///< Allow empty alternatives, like `(?:a|b|)`
    EmptyGroups = 1U << 13U,       ///< Allow empty groups, like `()`
    /// All compatibility options.
    AllCompatibility = QuotedLiterals | EscapeBell | EscapeControl | EscapeEscape | EscapeFormFeed | EscapeOctal |
        EscapeHex | EscapeLongUnicode | EscapeHorizontalSpace | EscapeVerticalSpace | PosixClasses | AnchorLowercaseZ,
    /// The default value (enable all compatibility features by default)
    Default = AllCompatibility
};

/// Convert a feature to a string representation.
[[nodiscard]] inline auto toString(const Feature feature) -> std::string_view {
    // clang-format off
    switch (feature) {
    case Feature::QuotedLiterals: return "QuotedLiterals";
    case Feature::EscapeBell: return "EscapeBell";
    case Feature::EscapeControl: return "EscapeControl";
    case Feature::EscapeEscape: return "EscapeEscape";
    case Feature::EscapeFormFeed: return "EscapeFormFeed";
    case Feature::EscapeOctal: return "EscapeOctal";
    case Feature::EscapeHex: return "EscapeHex";
    case Feature::EscapeLongUnicode: return "EscapeLongUnicode";
    case Feature::EscapeHorizontalSpace: return "EscapeHorizontalSpace";
    case Feature::EscapeVerticalSpace: return "EscapeVerticalSpace";
    case Feature::PosixClasses: return "PosixClasses";
    case Feature::AnchorLowercaseZ: return "AnchorLowercaseZ";
    case Feature::EmptyAlternatives: return "EmptyAlternatives";
    case Feature::EmptyGroups: return "EmptyGroups";
    default: return {};
    }
    // clang-format on
}

}

template <>
struct std::formatter<erbsland::re::Feature> : std::formatter<std::string_view> {
    auto format(const erbsland::re::Feature feature, std::format_context &ctx) const {
        return std::formatter<std::string_view>::format(erbsland::re::toString(feature), ctx);
    }
};
