// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "Match.hpp"


#include <stdexcept>


namespace erbsland::re {


auto Match::content() const -> StringView {
    return content(0);
}


auto Match::content(const std::size_t groupIndex) const -> StringView {
    if (!hasGroupIndex(groupIndex)) {
        throw std::out_of_range("Group index out of bounds");
    }
    return getContentForGroup(_groups[groupIndex]);
}


auto Match::content(const StringView groupName) const -> StringView {
    return content(getGroupIndex(groupName));
}


}
