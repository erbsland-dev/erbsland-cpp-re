// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "impl/Definitions.hpp"

#include <cstdint>
#include <format>
#include <string>
#include <string_view>

namespace erbsland::re {

/// The category of an `Error`.
enum class ErrorCategory : uint8_t {
    Encoding,  ///< An encoding error.
    Parser,    ///< A parser error.
    Format,    ///< A format error in a replacement string.
    Assembler, ///< An assembler error.
    Engine,    ///< An engine error.
    Timeout,   ///< A timeout error.
    Limit,     ///< A limit error.
    Internal,  ///< An internal error.
};

/// Convert an error category into a stable, human-readable name.
[[nodiscard]] inline auto toString(const ErrorCategory category) noexcept -> std::string_view {
    switch (category) {
    case ErrorCategory::Encoding:
        return "Encoding";
    case ErrorCategory::Parser:
        return "Parser";
    case ErrorCategory::Format:
        return "Format";
    case ErrorCategory::Assembler:
        return "Assembler";
    case ErrorCategory::Timeout:
        return "Timeout";
    case ErrorCategory::Limit:
        return "Limit";
    case ErrorCategory::Engine:
        return "Engine";
    case ErrorCategory::Internal:
        return "Internal";
    default:
        break;
    }
    return {};
}

}

/// A `std::format` formatter for `ErrorCategory`.
template <>
struct std::formatter<erbsland::re::ErrorCategory> : std::formatter<std::string_view> {
    auto format(const erbsland::re::ErrorCategory category, std::format_context &ctx) const {
        return std::formatter<std::string_view>::format(erbsland::re::toString(category), ctx);
    }
};
