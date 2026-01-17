// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "ParserState.hpp"

#include "../../Settings.hpp"


namespace erbsland::re::impl {


/// A parser for regular expressions.
/// Takes a regular expression text and parses it into a node tree.
class Parser {
public:
    /// Create a new parser for the given pattern.
    /// @param pattern The pattern to parse.
    /// @param flags The initial group flags.
    /// @param settings The initial settings.
    explicit Parser(StringView pattern, GroupFlags flags = {}, Settings settings = {});

    /// Create an empty parser, just for compatibility and tests.
    Parser() : Parser(StringView{}, GroupFlags{}) {}

    // defaults: allow move, disallow copy.
    Parser(const Parser &) = delete;
    Parser(Parser &&) = default;
    auto operator=(const Parser &) -> Parser& = delete;
    auto operator=(Parser &&) -> Parser& = default;
    ~Parser() = default;

public:
    /// Parse the pattern into a node tree.
    [[nodiscard]] auto parse() -> PatternNodePtr;

private:
    /// Pre-flight checks.
    void preFlightChecks() const;
    /// Check the pattern size.
    void checkPatternSize() const;

private:
    ParserState _state;
};


}

