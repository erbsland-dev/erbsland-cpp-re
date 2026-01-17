// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include <erbsland/re/Match.hpp>


using namespace erbsland::re;


class MockStringMatch : public Match {
public:
    MockStringMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList, const StringView inputStringView)
        : Match{std::move(regEx), std::move(captureGroupList)}, _inputStringView{inputStringView} {
    }

protected:
    [[nodiscard]] auto getContentForGroup(const CaptureGroup &group) const noexcept -> StringView override {
        const auto beginIndex = group.begin();
        const auto endIndex = group.end();
        if (endIndex == beginIndex) {
            return StringView{};
        }
        return _inputStringView.substr(beginIndex, endIndex - beginIndex);
    }

public:
    StringView _inputStringView;
};

