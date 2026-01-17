// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "Flag.hpp"

#include "impl/utilities/EnumFlags.hpp"

#include <array>
#include <cstdint>
#include <span>
#include <type_traits>


namespace erbsland::re {


/// Flags for constructing a regular expression object.
class Flags : public impl::EnumFlags<Flags, Flag> {
public:
    ERBSLAND_RE_ENUM_FLAGS_CTOR(Flags);

public: // accessors
    /// Test if no flags are set.
    [[nodiscard]] auto isNone() const noexcept -> bool { return _flags == 0U; }

public: // diagnostics
    /// Create a diagnostic string for the flags.
    [[nodiscard]] auto toString() const -> std::string {
        std::string result;
        for (const auto flag : all()) {
            if (!result.empty()) {
                result += ", ";
            }
            if (isSet(flag)) {
                result += std::format("{}", flag);
            }
        }
        return result;
    }

public: // helpers
    [[nodiscard]] constexpr static auto all() noexcept -> std::array<Flag, 6> {
        return std::array<Flag, 6>{
            Flag::IgnoreCase, Flag::Multiline, Flag::DotAll, Flag::Ascii, Flag::Verbose, Flag::CRLF
        };
    }
};


}


template <>
struct std::formatter<erbsland::re::Flags> : std::formatter<std::string> {
    auto format(const erbsland::re::Flags flags, std::format_context &ctx) const {
        return std::formatter<std::string>::format(flags.toString(), ctx);
    }
};
