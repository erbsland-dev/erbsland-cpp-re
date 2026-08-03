// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "Replacement.hpp"

#include "../Definitions.hpp"
#include "../engine/CaptureGroupNames.hpp"

#include "../../CaptureGroup.hpp"

namespace erbsland::re::impl {

/// A parser for replacement text.
///
/// Use `{n}` to refer to captured group contents in the replacement string, where `n` stands for a decimal
/// number referring to the captured group. Use `{0}` to refer to the entire match.
/// Use `{name}` to refer to captured group contents by name in the replacement string.
/// To use `{` or `}` in the replacement text, escape them by doubling them `{{` and `}}`.
///
class ReplacementParser {
public:
    /// Create a new instance to parse replacement text.
    /// @param text The replacement text to parse.
    /// @param groupNames The names of the capture groups.
    ReplacementParser(StringView text, const CaptureGroupNames &groupNames);

public:
    /// Parse the replacement text and return the result.
    auto parse() -> Replacement;

private:
    /// Read the next character.
    void readNext();

    void parseExpression();
    void parseGroupIndex();
    void parseGroupName();

    /// Require more content
    void requireMoreContent();

    /// Throw a format error with the given message.
    [[noreturn]] void throwError(std::string_view message) const;

private:
    Replacement _replacement;                              ///< The replacement that is being built.
    StringView _text;                                      ///< The text that is parsed.

    std::size_t _index = 0;                                ///< The current code-point index in the text.
    std::size_t _position = 0;                             ///< The byte position in the text.
    Char _currentChar;                                     ///< The current character.

    CaseFoldedMap<StringView, CaptureGroupIndex> _nameMap; ///< A map of group names to indices.

    String _staticText;                                    ///< Collected static text.
};

}
