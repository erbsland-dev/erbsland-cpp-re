// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "Match16.hpp"


#include <stdexcept>


namespace erbsland::re {


auto Match16::content() const -> std::u16string_view {
    return content(0);
}


auto Match16::content(const std::size_t groupIndex) const -> std::u16string_view {
    if (!hasGroupIndex(groupIndex)) {
        throw std::out_of_range("Group index out of bounds");
    }
    return getContentForGroup(_groups[groupIndex]);
}


auto Match16::content(const StringView groupName) const -> std::u16string_view {
    return content(getGroupIndex(groupName));
}


}
