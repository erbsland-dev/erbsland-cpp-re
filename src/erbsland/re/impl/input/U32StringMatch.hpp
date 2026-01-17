// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../Match32.hpp"

#include <string>


namespace erbsland::re::impl {


class U32StringMatch final : public Match32 {
public:
    U32StringMatch(
        ConstRegExPtr regEx,
        CaptureGroupList captureGroupList,
        const InputPosition captureBegin,
        std::u32string capturedText)
    :
        Match32{std::move(regEx), std::move(captureGroupList)},
        _captureBegin{captureBegin},
        _capturedText{std::move(capturedText)} {
    }

protected:
    [[nodiscard]] auto getContentForGroup(const CaptureGroup &group) const noexcept -> std::u32string_view override;

private:
    InputPosition _captureBegin;
    std::u32string _capturedText;
};


}
