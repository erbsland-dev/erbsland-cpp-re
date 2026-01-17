// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../Input32ForView.hpp"

#include <string_view>


namespace erbsland::re::impl {


/// An input that reads from a UTF-32 string view.
class U32StringViewInput final : public Input32ForView {
public:
    [[nodiscard]] static auto create(const std::u32string_view str) noexcept -> Input32ForViewPtr {
        return std::make_shared<U32StringViewInput>(str);
    }
    explicit constexpr U32StringViewInput(const std::u32string_view str) noexcept : _str{str} {}

public: // implement InputBase
    [[nodiscard]] auto read() -> CharAndPosition override;
    [[nodiscard]] auto peek() -> CharAndPosition override;
    void skip(std::size_t characterCount) override;

public: // implement Input32ForView
    [[nodiscard]] auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> Match32ViewPtr override;

private:
    std::u32string_view _str;
    InputPosition _position = 0;
};


}
