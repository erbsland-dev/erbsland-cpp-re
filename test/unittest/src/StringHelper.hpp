// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include <erbsland/re/impl/Definitions.hpp>

#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <string>


#undef EL_STR
#define EL_STR ERBSLAND_RE_STRING_LITERAL
#define EL_CHAR ERBSLAND_RE_CHAR_LITERAL


namespace string_helper {


using erbsland::re::String;
using erbsland::re::StringView;


/// Convert a UTF-8 byte sequence into a `String` (std::string or std::u8string).
inline auto bytesToString(const std::initializer_list<std::uint8_t> bytes) -> String {
    String result;
    result.reserve(bytes.size());
    for (const auto b : bytes) {
        result.push_back(static_cast<String::value_type>(b));
    }
    return result;
}

/// Convert a UTF-8 byte sequence into a `std::string`.
inline auto bytesToStdString(const std::initializer_list<std::uint8_t> bytes) -> std::string {
    std::string result;
    result.reserve(bytes.size());
    for (const auto b : bytes) {
        result.push_back(static_cast<std::string::value_type>(b));
    }
    return result;
}


/// Convert a UTF-8 byte sequence into a `std::u8string`.
inline auto bytesToU8String(const std::initializer_list<std::uint8_t> bytes) -> std::u8string {
    std::u8string result;
    result.reserve(bytes.size());
    for (const auto b : bytes) {
        result.push_back(static_cast<std::u8string::value_type>(b));
    }
    return result;
}


[[nodiscard]] inline auto toStdString(const StringView value) -> std::string {
#ifndef ERBSLAND_RE_USE_U8STRING
    return std::string{value};
#else
    // Preserve the raw UTF-8 bytes.
    auto result = std::string{};
    result.resize(value.size());
    std::transform(value.begin(), value.end(), result.begin(), [](const char8_t c) {
        return static_cast<char>(c);
    });
    return result;
#endif
}


}

