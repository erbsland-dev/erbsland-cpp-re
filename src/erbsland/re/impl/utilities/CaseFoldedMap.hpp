// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../text/U8Decoder.hpp"

#include <unordered_map>


namespace erbsland::re::impl {


/// Hash function for any type of case folded string.
template<typename Str>
struct CaseFoldedHash {
    auto operator()(const Str &str) const noexcept -> std::size_t {
        return U8Decoder(str).caseFoldedHash();
    }
};


/// Case folded equality comparison.
template<typename Str>
struct CaseFoldedEqual {
    auto operator()(const Str &a, const Str &b) const noexcept -> bool {
        return U8Decoder{a}.compareCaseFolded(b) == std::strong_ordering::equal;
    }
};


template<typename Key, typename Value>
using CaseFoldedMap = std::unordered_map<Key, Value, CaseFoldedHash<Key>, CaseFoldedEqual<Key>>;


}