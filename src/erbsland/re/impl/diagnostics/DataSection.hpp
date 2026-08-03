// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <cstdint>
#include <format>
#include <string_view>

namespace erbsland::re::impl {

/// The data section.
enum class DataSection : uint8_t {
    Program,  ///< Program code.
    Sequence, ///< Character sequences.
    Class,    ///< Character classes.
};

[[nodiscard]] inline auto toDataSection(const std::string_view section) noexcept -> DataSection {
    if (section == "program") {
        return DataSection::Program;
    }
    if (section == "sequence") {
        return DataSection::Sequence;
    }
    if (section == "class") {
        return DataSection::Class;
    }
    return DataSection::Program;
}

[[nodiscard]] inline auto toString(const DataSection section) noexcept -> std::string_view {
    switch (section) {
    case DataSection::Program:
        return "program";
    case DataSection::Sequence:
        return "sequence";
    case DataSection::Class:
        return "class";
    default:
        break;
    }
    return {};
}

}

template <>
struct std::formatter<erbsland::re::impl::DataSection> : std::formatter<std::string_view> {
    auto format(const erbsland::re::impl::DataSection op, std::format_context &ctx) const {
        return std::formatter<std::string_view>::format(erbsland::re::impl::toString(op), ctx);
    }
};
