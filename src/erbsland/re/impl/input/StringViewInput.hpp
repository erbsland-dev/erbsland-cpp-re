// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../Definitions.hpp"
#include "../../InputForView.hpp"

#include "../text/U8Decoder.hpp"


namespace erbsland::re::impl {


/// An input that reads from a string view.
class StringViewInput final : public InputForView {
public:
    [[nodiscard]] static auto create(const StringView stringView) noexcept -> InputForViewPtr {
        return std::make_shared<StringViewInput>(stringView);
    }
    explicit constexpr StringViewInput(const StringView stringView) noexcept : _stringView{stringView} {}

public: // implement Input
    [[nodiscard]] auto read() -> CharAndPosition override;
    [[nodiscard]] auto peek() -> CharAndPosition override;
    void skip(std::size_t characterCount) override;
    [[nodiscard]] auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> MatchViewPtr override;

public: // internal API
    /// Access the string view
    [[nodiscard]] auto stringView() const noexcept -> StringView { return _stringView; }

private:
    StringView _stringView;
    InputPosition _position = 0;
};


}

