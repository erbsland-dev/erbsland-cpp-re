// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "MatchView.hpp"


#include <stdexcept>


namespace erbsland::re {


auto MatchView::contentView() const -> StringView {
    return contentView(0);
}


auto MatchView::contentView(const std::size_t groupIndex) const -> StringView {
    if (!hasGroupIndex(groupIndex)) {
        throw std::out_of_range("Group index out of bounds");
    }
    return getContentForGroup(_groups[groupIndex]);
}


auto MatchView::contentView(const StringView groupName) const -> StringView {
    return contentView(getGroupIndex(groupName));
}


}
