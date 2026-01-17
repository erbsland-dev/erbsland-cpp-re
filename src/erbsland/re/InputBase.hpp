// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "InputPosition.hpp"

#include "impl/text/Char.hpp"

#include <memory>


namespace erbsland::re {


class InputBase;
/// A shared pointer to an input instance.
using InputBasePtr = std::shared_ptr<InputBase>;


/// A read character and its start position.
struct CharAndPosition {
    char32_t character; ///< The read character.
    InputPosition position; ///< The start position of the read character.
};


/// The abstract base class for inputs for regular expression matching.
class InputBase : public std::enable_shared_from_this<InputBase> {
public:
    InputBase() = default;
    virtual ~InputBase() = default;
    InputBase(const InputBase &) = delete;
    auto operator=(const InputBase &) -> InputBase& = delete;
    InputBase(InputBase &&) = delete;
    auto operator=(InputBase &&) -> InputBase& = delete;

public:
    /// Read the next character from the input and advance the position.
    /// @return 1. The next character from the input, or an end-of-input character at the end of the stream.
    ///     2. The start position of the read character (the position of the first byte of the read character).
    [[nodiscard]] virtual auto read() -> CharAndPosition = 0;
    /// Peek at the next character from the input, do *not* advance the position.
    /// @return 1. The next character from the input, or an end-of-input character at the end of the stream.
    ///     2. The start position of the read character (the position of the first byte of the read character).
    [[nodiscard]] virtual auto peek() -> CharAndPosition = 0;
    /// Skip a number of characters.
    virtual void skip(std::size_t characterCount) = 0;

public: // helper methods.
    /// Read the next character from the input and advance the position.
    /// Helper to return a `Char` instance instead of `char32_t`.
    [[nodiscard]] auto readChar() -> std::pair<impl::Char, InputPosition> {
        const auto [character, position] = read();
        return {impl::Char{character}, position};
    }
    /// Peek at the next character from the input, do *not* advance the position.
    /// Helper to return a `Char` instance instead of `char32_t`.
    [[nodiscard]] auto peekChar() -> std::pair<impl::Char, InputPosition> {
        const auto [character, position] = peek();
        return {impl::Char{character}, position};
    }
};


}
