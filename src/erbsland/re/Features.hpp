// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "Feature.hpp"

#include "impl/utilities/EnumFlags.hpp"

#include <array>
#include <cstdint>
#include <format>
#include <string>


namespace erbsland::re {


/// Features for compiling regular expressions.
class Features : public impl::EnumFlags<Features, Feature> {
public:
    ERBSLAND_RE_ENUM_FLAGS_CTOR(Features);

public: // diagnostics
    /// Create a diagnostic string for the enabled features.
    [[nodiscard]] auto toString() const -> std::string {
        std::string result;
        for (const auto feature : all()) {
            if (!isSet(feature)) {
                continue;
            }
            if (!result.empty()) {
                result += ", ";
            }
            result += std::format("{}", feature);
        }
        return result;
    }

public: // helpers
    [[nodiscard]] constexpr static auto all() noexcept -> std::array<Feature, 12> {
        return std::array<Feature, 12>{
            Feature::QuotedLiterals,
            Feature::EscapeBell,
            Feature::EscapeControl,
            Feature::EscapeEscape,
            Feature::EscapeFormFeed,
            Feature::EscapeOctal,
            Feature::EscapeHex,
            Feature::EscapeLongUnicode,
            Feature::EscapeHorizontalSpace,
            Feature::EscapeVerticalSpace,
            Feature::PosixClasses,
            Feature::AnchorLowercaseZ,
        };
    }
};


}


template <>
struct std::formatter<erbsland::re::Features> : std::formatter<std::string> {
    auto format(const erbsland::re::Features features, std::format_context &ctx) const {
        return std::formatter<std::string>::format(features.toString(), ctx);
    }
};
