// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "MatchBase.hpp"


#include <utility>


namespace erbsland::re {


auto MatchBase::begin() const -> InputPosition {
    return begin(0);
}


auto MatchBase::begin(const std::size_t groupIndex) const -> InputPosition {
    if (!hasGroupIndex(groupIndex)) {
        throw std::out_of_range("Group index out of bounds");
    }
    return _groups[groupIndex].begin();
}


auto MatchBase::begin(const StringView groupName) const -> InputPosition {
    return begin(getGroupIndex(groupName));
}


auto MatchBase::end() const -> InputPosition {
    return end(0);
}


auto MatchBase::end(const std::size_t groupIndex) const -> InputPosition {
    if (!hasGroupIndex(groupIndex)) {
        throw std::out_of_range("Group index out of bounds");
    }
    return _groups[groupIndex].end();
}


auto MatchBase::end(const StringView groupName) const -> InputPosition {
    return end(getGroupIndex(groupName));
}


auto MatchBase::range() const -> CaptureRange {
    return range(0);
}


auto MatchBase::range(const std::size_t groupIndex) const -> CaptureRange {
    if (!hasGroupIndex(groupIndex)) {
        throw std::out_of_range("Group index out of bounds");
    }
    return _groups[groupIndex].range();
}


auto MatchBase::range(const StringView groupName) const -> CaptureRange {
    return range(getGroupIndex(groupName));
}


auto MatchBase::group() const -> const CaptureGroup & {
    return group(0);
}


auto MatchBase::group(const std::size_t groupIndex) const -> const CaptureGroup & {
    if (!hasGroupIndex(groupIndex)) {
        throw std::out_of_range("Group index out of bounds");
    }
    return _groups[groupIndex];
}


auto MatchBase::group(const StringView groupName) const -> const CaptureGroup & {
    return group(getGroupIndex(groupName));
}


auto MatchBase::groupCount() const noexcept -> std::size_t {
    return _groups.size();
}


auto MatchBase::hasGroupIndex(const std::size_t groupIndex) const noexcept -> bool {
    return groupIndex < _groups.size();
}


auto MatchBase::hasGroupName(const StringView groupName) const noexcept -> bool {
    buildGroupNameToGroupIndexMap();
    const auto &foundIt = _nameToGroupIndexMap->find(groupName);
    return foundIt != _nameToGroupIndexMap->end();
}


auto MatchBase::getGroupIndex(const StringView groupName) const -> std::size_t {
    buildGroupNameToGroupIndexMap();
    const auto foundIt = _nameToGroupIndexMap->find(groupName);
    if (foundIt == _nameToGroupIndexMap->end()) {
        throw std::out_of_range("Invalid group name");
    }
    return foundIt->second;
}


void MatchBase::buildGroupNameToGroupIndexMap() const noexcept {
    std::call_once(_groupNameToGroupIndexMapInitFlag, [this]() -> void {
        // The views in this map are bound to the lifetime of the group names in the `_regEx` instance.
        impl::CaseFoldedMap<StringView, std::size_t> map;
        for (std::size_t i = 0; i < _groups.size(); ++i) {
            const auto &name = _groups[i].name();
            if (!name.empty()) {
                map[name] = i;
            }
        }
        _nameToGroupIndexMap = std::move(map);
    });
}


MatchBase::MatchBase(ConstRegExPtr regEx, std::vector<CaptureGroup> groups) noexcept
    : _regEx{std::move(regEx)}, _groups{std::move(groups)} {
}


}


