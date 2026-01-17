// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../Definitions.hpp"
#include "../../Input.hpp"

#include "../text/U8Decoder.hpp"


namespace erbsland::re::impl {


/// An input that reads from a string view.
class StringInput final : public Input {
public:
    [[nodiscard]] static auto create(const String &str) noexcept -> InputPtr {
        return std::make_shared<StringInput>(str);
    }
    explicit constexpr StringInput(const String &str) noexcept : _str{str} {}

public: // implement Input
    [[nodiscard]] auto read() -> CharAndPosition override;
    [[nodiscard]] auto peek() -> CharAndPosition override;
    void skip(std::size_t characterCount) override;
    [[nodiscard]] auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> MatchPtr override;

private:
    const String &_str; ///< A reference to the original string.
    InputPosition _position = 0;
};


}

