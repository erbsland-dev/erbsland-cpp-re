// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "CharRange.hpp"


#include <algorithm>
#include <ranges>


namespace erbsland::re::impl {


auto CharRange::matches(const Char character) const noexcept -> bool {
    return character >= _first && character <= _last;
}


auto CharRange::toString() const noexcept -> std::string {
    std::string result;
    if (_first == _last) {
        _first.appendCharToRangeString(result);
    } else {
        _first.appendCharToRangeString(result);
        result.push_back('-');
        _last.appendCharToRangeString(result);
    }
    return result;
}


}

