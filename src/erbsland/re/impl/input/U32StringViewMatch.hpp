// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../Match32View.hpp"


namespace erbsland::re::impl {


class U32StringViewMatch final : public Match32View {
public:
    U32StringViewMatch(
        ConstRegExPtr regEx,
        CaptureGroupList captureGroupList,
        const std::u32string_view text)
    :
        Match32View{std::move(regEx), std::move(captureGroupList)},
        _text{text} {
    }

protected:
    [[nodiscard]] auto getContentForGroup(const CaptureGroup &group) const noexcept -> std::u32string_view override;

private:
    std::u32string_view _text;
};


}
