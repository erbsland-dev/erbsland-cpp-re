// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../../MatchView.hpp"


namespace erbsland::re::impl {


class StringViewMatch final : public MatchView {
public:
    StringViewMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList, const StringView inputStringView)
        : MatchView{std::move(regEx), std::move(captureGroupList)}, _inputStringView{inputStringView} {
    }

protected:
    [[nodiscard]] auto getContentForGroup(const CaptureGroup &group) const noexcept -> StringView override;

private:
    StringView _inputStringView;
};


}

