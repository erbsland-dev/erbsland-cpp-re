// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "U32StringMatch.hpp"


namespace erbsland::re::impl {


auto U32StringMatch::getContentForGroup(const CaptureGroup &group) const noexcept -> std::u32string_view {
    auto beginIndex = group.begin();
    auto endIndex = group.end();
    ERBSLAND_RE_REQUIRE_SAFETY(beginIndex >= _captureBegin, "Capture group begin index must be >= capture begin");
    beginIndex -= _captureBegin;
    ERBSLAND_RE_REQUIRE_SAFETY(endIndex >= _captureBegin, "Capture group end index must be >= capture begin");
    endIndex -= _captureBegin;
    ERBSLAND_RE_REQUIRE_SAFETY(beginIndex <= _capturedText.size(), "Capture group begin index out of bounds");
    ERBSLAND_RE_REQUIRE_SAFETY(endIndex <= _capturedText.size(), "Capture group end index out of bounds");
    ERBSLAND_RE_REQUIRE_SAFETY(beginIndex <= endIndex, "Capture group begin index must be <= end index");
    if (endIndex == beginIndex) {
        return {};
    }
    return std::u32string_view{_capturedText}.substr(beginIndex, endIndex - beginIndex);
}


}
