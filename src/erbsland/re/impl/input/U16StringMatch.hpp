// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../Match16.hpp"

#include <string>


namespace erbsland::re::impl {


class U16StringMatch final : public Match16 {
public:
    U16StringMatch(
        ConstRegExPtr regEx,
        CaptureGroupList captureGroupList,
        const InputPosition captureBegin,
        std::u16string capturedText)
    :
        Match16{std::move(regEx), std::move(captureGroupList)},
        _captureBegin{captureBegin},
        _capturedText{std::move(capturedText)} {
    }

protected:
    [[nodiscard]] auto getContentForGroup(const CaptureGroup &group) const noexcept -> std::u16string_view override;

private:
    InputPosition _captureBegin;
    std::u16string _capturedText;
};


}
