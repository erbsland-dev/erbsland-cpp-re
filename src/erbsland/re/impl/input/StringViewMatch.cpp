// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "StringViewMatch.hpp"

#include "StringViewInput.hpp"

namespace erbsland::re::impl {

auto StringViewMatch::getContentForGroup(const CaptureGroup &group) const noexcept -> StringView {
    const auto beginIndex = group.begin();
    const auto endIndex = group.end();
    ERBSLAND_RE_REQUIRE_SAFETY(beginIndex <= _inputStringView.size(), "Capture group begin index out of bounds");
    ERBSLAND_RE_REQUIRE_SAFETY(endIndex <= _inputStringView.size(), "Capture group end index out of bounds");
    ERBSLAND_RE_REQUIRE_SAFETY(
        beginIndex <= endIndex, "Capture group begin index must be less than or equal to end index");
    if (endIndex == beginIndex) {
        return StringView{};
    }
    return _inputStringView.substr(beginIndex, endIndex - beginIndex);
}

}
