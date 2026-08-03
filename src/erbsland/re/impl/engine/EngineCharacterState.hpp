// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "EngineThread.hpp"

#include "../text/Category.hpp"
#include "../text/Char.hpp"

#include "../../InputPosition.hpp"

#include <algorithm>
#include <utility>

namespace erbsland::re::impl {

/// The state related to one character in the stream.
class EngineCharacterState final {
public:
    EngineCharacterState() = default;
    ~EngineCharacterState() = default;

    // prevent copy and assignments.
    EngineCharacterState(const EngineCharacterState &) = delete;
    EngineCharacterState &operator=(const EngineCharacterState &) = delete;
    EngineCharacterState(EngineCharacterState &&) noexcept = delete;
    EngineCharacterState &operator=(EngineCharacterState &&) noexcept = delete;

public:
    void swap(EngineCharacterState &other) noexcept {
        std::swap(position, other.position);
        std::swap(character, other.character);
        std::swap(caseFoldedCharacter, other.caseFoldedCharacter);
        std::swap(categoryMask, other.categoryMask);
        std::swap(hasCaseInsensitiveOperations, other.hasCaseInsensitiveOperations);
        threads.swap(other.threads);
    }

    void clear() noexcept {
        position = 0;
        character = {};
        caseFoldedCharacter = {};
        categoryMask = Category::cNotComputed;
        hasCaseInsensitiveOperations = false;
        threads.clear();
    }

    void resetForNextFind() noexcept { threads.clear(); }

#ifdef ERBSLAND_RE_ENGINE_DEBUG_ENABLED
    [[nodiscard]] auto toDebugString() -> std::string {
        std::string result;
        result += std::format("SubState(position={}", position);
        result += std::format(",character={}", character.toSafeString());
        result += std::format(",caseFoldedCharacter={}", caseFoldedCharacter.toSafeString());
        result += std::format(",categoryMask=0x{:08X}", static_cast<std::uint32_t>(categoryMask));
        result += std::format(",hasCaseInsensitiveOperations={}", hasCaseInsensitiveOperations);
        result += std::format(",threadCount={})", threads.size());
        return result;
    }
#endif

public:                        // public fields
    InputPosition position{0}; ///< The start position of the character.
    Char character;            ///< The character.
    Char caseFoldedCharacter;  ///< A case-folded version of the character.
    /// The category mask of the character.
    /// Zero means that no category mask was computed yet. This works because every character is at least
    /// in one Unicode category, and therefore, at least one bit must be set if the mask was calculated.
    Category::Mask categoryMask{Category::cNotComputed};
    EngineThreadList threads;                 ///< A list of threads.
    bool hasCaseInsensitiveOperations{false}; ///< If the threads contain at least one case-insensitive operation.
};

}
