// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "U32StringViewMatch.hpp"


namespace erbsland::re::impl {


auto U32StringViewMatch::getContentForGroup(const CaptureGroup &group) const noexcept -> std::u32string_view {
    const auto beginIndex = group.begin();
    const auto endIndex = group.end();
    ERBSLAND_RE_REQUIRE_SAFETY(beginIndex <= endIndex, "Capture group begin index must be <= end index");
    ERBSLAND_RE_REQUIRE_SAFETY(endIndex <= _text.size(), "Capture group end index out of bounds");
    if (endIndex == beginIndex) {
        return {};
    }
    return _text.substr(beginIndex, endIndex - beginIndex);
}


}

