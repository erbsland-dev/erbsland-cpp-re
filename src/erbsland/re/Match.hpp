// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "MatchBase.hpp"

#include "impl/utilities/Generator.hpp"

#include <memory>
#include <vector>


namespace erbsland::re {


class Match;
/// A shared pointer to a match result.
using MatchPtr = std::shared_ptr<Match>;


/// An owning match result.
///
/// The returned views from `content()` are valid for the lifetime of this object.
class Match : public MatchBase {
protected:
    using MatchBase::MatchBase;

public:
    ~Match() override = default;

public:
    /// Get the full content of the match.
    [[nodiscard]] auto content() const -> StringView;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group index is invalid.
    [[nodiscard]] auto content(std::size_t groupIndex) const -> StringView;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group name is invalid.
    [[nodiscard]] auto content(StringView groupName) const -> StringView;

protected:
    /// Get a view to the contents of a given group.
    /// If the contents can't be resolved, throw an exception or return an empty view.
    /// @param group The capture group to retrieve the content for.
    [[nodiscard]] virtual auto getContentForGroup(const CaptureGroup &group) const noexcept -> StringView = 0;
};


/// A generator returning matches.
using MatchGenerator = impl::Generator<MatchPtr>;

/// A list of matches.
using MatchList = std::vector<MatchPtr>;


}
