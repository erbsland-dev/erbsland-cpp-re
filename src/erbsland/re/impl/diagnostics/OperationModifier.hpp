// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <cstdint>
#include <format>
#include <string>
#include <string_view>

namespace erbsland::re::impl {

enum class OperationModifier : uint8_t { Negated, Assert, CaseInsensitive, Skip, Add, Start, Stop };

[[nodiscard]] inline auto toString(const OperationModifier modifier) -> std::string_view {
    // clang-format off
    switch (modifier) {
        case OperationModifier::Negated: return "NOT";
        case OperationModifier::Assert: return "ASSERT";
        case OperationModifier::CaseInsensitive: return "IS";
        case OperationModifier::Skip: return "SKIP";
        case OperationModifier::Add: return "ADD";
        case OperationModifier::Start: return "START";
        case OperationModifier::Stop: return "STOP";
    }
    return "unknown";
    // clang-format on
}

}

template <>
struct std::formatter<erbsland::re::impl::OperationModifier> : std::formatter<std::string_view> {
    auto format(const erbsland::re::impl::OperationModifier modifier, std::format_context &ctx) const {
        return std::formatter<std::string_view>::format(erbsland::re::impl::toString(modifier), ctx);
    }
};
