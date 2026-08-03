// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "Replacement.hpp"

#include "ReplacementParser.hpp"

namespace erbsland::re::impl {

void Replacement::appendTo(String &text, const MatchViewPtr &match) const {
    const auto replacementSize = size(match);
    if (replacementSize == 0) {
        return;
    }
    text.reserve(text.size() + replacementSize);
    for (const auto &part : _parts) {
        std::visit(
            [&]<typename T>(const T &value) -> void {
                if constexpr (std::is_same_v<std::decay_t<T>, StaticText>) {
                    text += value.text;
                } else if constexpr (std::is_same_v<std::decay_t<T>, CaptureGroup>) {
                    text += match->contentView(value.index);
                }
            },
            part);
    }
}

auto Replacement::size(const MatchViewPtr &match) const -> std::size_t {
    std::size_t result = 0;
    for (const auto &part : _parts) {
        std::visit(
            [&]<typename T>(const T &value) -> void {
                if constexpr (std::is_same_v<std::decay_t<T>, StaticText>) {
                    result += value.text.size();
                } else if constexpr (std::is_same_v<std::decay_t<T>, CaptureGroup>) {
                    result += match->range(value.index).size();
                }
            },
            part);
    }
    return result;
}

auto Replacement::create(const StringView text, const CaptureGroupNames &groupNames) -> Replacement {
    ReplacementParser parser{text, groupNames};
    return parser.parse();
}

}
