// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "MatchBase.hpp"

#include "impl/utilities/Generator.hpp"

#include <memory>
#include <vector>


namespace erbsland::re {


class MatchView;
/// A shared pointer to a view-based match result.
using MatchViewPtr = std::shared_ptr<MatchView>;


/// A view-based match result.
///
/// The returned views from `contentView()` are only valid while the underlying input data is still alive.
class MatchView : public MatchBase {
protected:
    using MatchBase::MatchBase;

public:
    ~MatchView() override = default;

public:
    /// Get the full content of the match.
    [[nodiscard]] auto contentView() const -> StringView;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group index is invalid.
    [[nodiscard]] auto contentView(std::size_t groupIndex) const -> StringView;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group name is invalid.
    [[nodiscard]] auto contentView(StringView groupName) const -> StringView;

protected:
    /// Get a view to the contents of a given group.
    /// If the contents can't be resolved, throw an exception or return an empty view.
    [[nodiscard]] virtual auto getContentForGroup(const CaptureGroup &group) const noexcept -> StringView = 0;
};


/// A generator returning view-based matches.
using MatchViewGenerator = impl::Generator<MatchViewPtr>;

/// A list of view-based matches.
using MatchViewList = std::vector<MatchViewPtr>;


}
