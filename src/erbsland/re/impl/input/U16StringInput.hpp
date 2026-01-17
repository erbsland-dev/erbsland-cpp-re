// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../Input16.hpp"

#include "../text/U16Decoder.hpp"

#include <string>


namespace erbsland::re::impl {


/// An input that reads from a UTF-16 string.
class U16StringInput final : public Input16 {
public:
    [[nodiscard]] static auto create(const std::u16string &str) noexcept -> Input16Ptr {
        return std::make_shared<U16StringInput>(str);
    }
    explicit constexpr U16StringInput(const std::u16string &str) noexcept : _str{str} {}

public: // implement InputBase
    [[nodiscard]] auto read() -> CharAndPosition override;
    [[nodiscard]] auto peek() -> CharAndPosition override;
    void skip(std::size_t characterCount) override;

public: // implement Input16
    [[nodiscard]] auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> Match16Ptr override;

private:
    const std::u16string &_str;
    InputPosition _position = 0;
};


}
