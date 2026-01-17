// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../utilities/InternalError.hpp"

#include <cstdint>
#include <format>
#include <string>


namespace erbsland::re::impl {


enum class NumberBase : std::uint8_t {
    Decimal,
    Hexadecimal,
    Octal
};


[[nodiscard]] inline auto toString(NumberBase base) noexcept -> std::string {
    switch (base) {
        case NumberBase::Decimal: return "decimal";
        case NumberBase::Hexadecimal: return "hexadecimal";
        case NumberBase::Octal: return "octal";
    }
    throwInternalError("Invalid number base");
}


}


template <>
struct std::formatter<erbsland::re::impl::NumberBase> : std::formatter<std::string> {
    auto format(const erbsland::re::impl::NumberBase base, std::format_context &ctx) const {
        return std::formatter<std::string>::format(erbsland::re::impl::toString(base), ctx);
    }
};

