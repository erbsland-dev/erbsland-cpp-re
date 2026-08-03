// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "StringMatch.hpp"

namespace erbsland::re::impl {

auto StringMatch::getContentForGroup(const CaptureGroup &group) const noexcept -> StringView {
    auto beginIndex = group.begin();
    auto endIndex = group.end();
    ERBSLAND_RE_REQUIRE_SAFETY(
        beginIndex >= _captureBegin, "Capture group begin index must be greater than or equal to capture begin");
    beginIndex -= _captureBegin;
    ERBSLAND_RE_REQUIRE_SAFETY(
        endIndex >= _captureBegin, "Capture group end index must be greater than or equal to capture begin");
    endIndex -= _captureBegin;
    ERBSLAND_RE_REQUIRE_SAFETY(beginIndex <= _capturedText.size(), "Capture group begin index out of bounds");
    ERBSLAND_RE_REQUIRE_SAFETY(endIndex <= _capturedText.size(), "Capture group end index out of bounds");
    ERBSLAND_RE_REQUIRE_SAFETY(
        beginIndex <= endIndex, "Capture group begin index must be less than or equal to end index");
    if (endIndex == beginIndex) {
        return StringView{};
    }
    return StringView{_capturedText}.substr(beginIndex, endIndex - beginIndex);
}

}
