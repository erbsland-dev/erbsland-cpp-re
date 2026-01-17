// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "MatchBase.hpp"

#include "impl/utilities/Generator.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <vector>


namespace erbsland::re {


class Match32View;
/// A shared pointer to a UTF-32 view-based match result.
using Match32ViewPtr = std::shared_ptr<Match32View>;


/// A UTF-32 view-based match result.
///
/// The returned views from `contentView()` are only valid while the underlying input data is still alive.
class Match32View : public MatchBase {
protected:
    using MatchBase::MatchBase;

public:
    ~Match32View() override = default;

public:
    /// Get the full content of the match.
    [[nodiscard]] auto contentView() const -> std::u32string_view;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group index is invalid.
    [[nodiscard]] auto contentView(std::size_t groupIndex) const -> std::u32string_view;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group name is invalid.
    [[nodiscard]] auto contentView(StringView groupName) const -> std::u32string_view;

protected:
    /// Get a view to the contents of a given group.
    /// If the contents can't be resolved, throw an exception or return an empty view.
    /// @param group The capture group to retrieve the content for.
    [[nodiscard]] virtual auto getContentForGroup(const CaptureGroup &group) const noexcept -> std::u32string_view = 0;
};


/// A generator returning UTF-32 view-based matches.
using Match32ViewGenerator = impl::Generator<Match32ViewPtr>;

/// A list of UTF-32 view-based matches.
using Match32ViewList = std::vector<Match32ViewPtr>;


}
