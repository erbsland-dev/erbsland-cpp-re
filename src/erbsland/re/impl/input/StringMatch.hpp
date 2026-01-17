// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../Match.hpp"


namespace erbsland::re::impl {


class StringMatch final : public Match {
public:
    StringMatch(
        ConstRegExPtr regEx,
        CaptureGroupList captureGroupList,
        InputPosition captureBegin,
        String capturedText)
    :
        Match{std::move(regEx), std::move(captureGroupList)},
        _captureBegin{captureBegin},
        _capturedText{std::move(capturedText)} {
    }

protected:
    [[nodiscard]] auto getContentForGroup(const CaptureGroup &group) const noexcept -> StringView override;

private:
    InputPosition _captureBegin;
    String _capturedText;
};



}

