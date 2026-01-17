// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../Match16View.hpp"


namespace erbsland::re::impl {


class U16StringViewMatch final : public Match16View {
public:
    U16StringViewMatch(
        ConstRegExPtr regEx,
        CaptureGroupList captureGroupList,
        const std::u16string_view text)
    :
        Match16View{std::move(regEx), std::move(captureGroupList)},
        _text{text} {
    }

protected:
    [[nodiscard]] auto getContentForGroup(const CaptureGroup &group) const noexcept -> std::u16string_view override;

private:
    std::u16string_view _text;
};


}
