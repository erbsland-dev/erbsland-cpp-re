// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include <algorithm>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>


namespace erbsland::re::impl {


/// An entry in the Unicode data map.
struct UnicodeData {
    using CodePoint = char32_t;
    using MaskIndex = uint8_t; // index into mask table.
    using FoldingDeltaIndex = uint8_t; // index into folding-delta table (0 => delta 0)

    constexpr UnicodeData() noexcept = default;

    constexpr UnicodeData(
        const CodePoint start,
        const MaskIndex maskIndex,
        const FoldingDeltaIndex foldingDeltaIndex = 0) noexcept
    :
        start{start},
        maskIndex{maskIndex},
        foldingDeltaIndex{foldingDeltaIndex} {
    }
    CodePoint start;
    MaskIndex maskIndex;
    FoldingDeltaIndex foldingDeltaIndex;
};

/// Access the static unicode data map.
///
/// This is the range-compressed table for all code points >= 128.
[[nodiscard]] auto unicodeDataMap() noexcept -> std::span<const UnicodeData>;

/// Access the static unicode data table for the first 128 code points.
///
/// This is a dense table for code points < 128 and is generated at compile time.
[[nodiscard]] auto asciiUnicodeDataTable() noexcept -> std::span<const UnicodeData>;

/// Access the static mask table.
[[nodiscard]] auto categoryMaskTable() noexcept -> std::span<const uint32_t>;

/// Access the static folding-delta table encoded as 32-bit signed deltas.
/// Index 0 is always delta 0.
[[nodiscard]] auto foldingDeltaTable() noexcept -> std::span<const int32_t>;

/// Find a character in the unicode data map.
[[nodiscard]] inline auto unicodeDataFor(const UnicodeData::CodePoint character) noexcept -> const UnicodeData& {
    if (character < 128) {
        return asciiUnicodeDataTable()[static_cast<std::size_t>(character)];
    }
    const auto unicodeData = unicodeDataMap();
    const auto it = std::upper_bound(
        unicodeData.begin(), unicodeData.end(), character,
        [](const char32_t &testedCharacter, const UnicodeData &data) noexcept -> bool {
            return testedCharacter < data.start;
        });
    return *(it - 1);
}

/// Collect all characters and character ranges for a given character category.
[[nodiscard]] inline auto unicodeRangesFor(const uint32_t categoryMask) noexcept
    -> std::vector<std::pair<char32_t, char32_t>> {

    std::vector<std::pair<char32_t, char32_t>> ranges;
    const auto table = asciiUnicodeDataTable();
    for (std::size_t i = 0; i < table.size(); ++i) {
        const auto &data = table[i];
        const auto dataMask = categoryMaskTable()[data.maskIndex];
        if ((dataMask & categoryMask) == categoryMask) { // all tested bits must be set.
            const auto cp = static_cast<char32_t>(i);
            ranges.emplace_back(cp, cp);
        }
    }
    const auto map = unicodeDataMap();
    for (std::size_t i = 0; i < map.size() - 1; ++i) {
        const auto &data = map[i];
        const auto dataMask = categoryMaskTable()[data.maskIndex];
        if ((dataMask & categoryMask) == categoryMask) { // all tested bits must be set.
            ranges.emplace_back(data.start, map[i + 1].start - 1);
        }
    }
    return ranges;
}

}
