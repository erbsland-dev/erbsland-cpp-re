// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../Input32.hpp"

#include <string>


namespace erbsland::re::impl {


/// An input that reads from a UTF-32 string.
class U32StringInput final : public Input32 {
public:
    [[nodiscard]] static auto create(const std::u32string &str) noexcept -> Input32Ptr {
        return std::make_shared<U32StringInput>(str);
    }
    explicit constexpr U32StringInput(const std::u32string &str) noexcept : _str{str} {}

public: // implement InputBase
    [[nodiscard]] auto read() -> CharAndPosition override;
    [[nodiscard]] auto peek() -> CharAndPosition override;
    void skip(std::size_t characterCount) override;

public: // implement Input32
    [[nodiscard]] auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> Match32Ptr override;

private:
    const std::u32string &_str;
    InputPosition _position = 0;
};


}
