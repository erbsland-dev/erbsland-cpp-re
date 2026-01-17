// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../Definitions.hpp"
#include "../../CaptureGroup.hpp"

#include "../utilities/CaseFoldedMap.hpp"

#include <vector>


namespace erbsland::re::impl {


/// The list with capture group names.
using CaptureGroupNames = std::vector<String>;

/// Create a map from capture group names to their index.
///
/// @note This map only stores *views* to the capture group names! Therefore, you must make sure
///       to keep the capture group names alive as long as the map is used.
///
/// @param names The capture group names (first is group 1, zero-group is omitted).
/// @return The map from capture group names to their index.
[[nodiscard]] inline auto createCaptureGroupNameToIndexMap(const CaptureGroupNames &names) noexcept
    -> CaseFoldedMap<StringView, CaptureGroupIndex> {

    CaseFoldedMap<StringView, CaptureGroupIndex> map;
    for (CaptureGroupIndex i = 0; i < names.size(); ++i) {
        const auto &name = names[static_cast<std::size_t>(i)];
        if (!name.empty()) {
            map[name] = i + 1;
        }
    }
    return map;
}


}

