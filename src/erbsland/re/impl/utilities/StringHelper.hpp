// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../Definitions.hpp"

#include <algorithm>
#include <string>
#include <string_view>


namespace erbsland::re::impl {


[[nodiscard]] inline auto toLibraryString(const std::string_view value) -> String {
#ifndef ERBSLAND_RE_USE_U8STRING
    return std::string{value};
#else
    // Preserve the raw UTF-8 bytes, but convert the element type to `char8_t`.
    auto result = std::u8string{};
    result.resize(value.size());
    std::transform(value.begin(), value.end(), result.begin(), [](const unsigned char c) {
        return static_cast<char8_t>(c);
    });
    return result;
#endif
}


[[nodiscard]] inline auto toStdString(const String &value) -> std::string {
    return std::string{value.begin(), value.end()};
}


}
