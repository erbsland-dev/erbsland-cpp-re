// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../Input16ForView.hpp"

#include "../text/U16Decoder.hpp"

#include <string_view>


namespace erbsland::re::impl {


/// An input that reads from a UTF-16 string view.
class U16StringViewInput final : public Input16ForView {
public:
    [[nodiscard]] static auto create(const std::u16string_view str) noexcept -> Input16ForViewPtr {
        return std::make_shared<U16StringViewInput>(str);
    }
    explicit constexpr U16StringViewInput(const std::u16string_view str) noexcept : _str{str} {}

public: // implement InputBase
    [[nodiscard]] auto read() -> CharAndPosition override;
    [[nodiscard]] auto peek() -> CharAndPosition override;
    void skip(std::size_t characterCount) override;

public: // implement Input16ForView
    [[nodiscard]] auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> Match16ViewPtr override;

private:
    std::u16string_view _str;
    InputPosition _position = 0;
};


}
