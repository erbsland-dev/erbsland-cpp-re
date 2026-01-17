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


class Match16View;
/// A shared pointer to a UTF-16 view-based match result.
using Match16ViewPtr = std::shared_ptr<Match16View>;


/// A UTF-16 view-based match result.
///
/// The returned views from `contentView()` are only valid while the underlying input data is still alive.
class Match16View : public MatchBase {
protected:
    using MatchBase::MatchBase;

public:
    ~Match16View() override = default;

public:
    /// Get the full content of the match.
    [[nodiscard]] auto contentView() const -> std::u16string_view;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group index is invalid.
    [[nodiscard]] auto contentView(std::size_t groupIndex) const -> std::u16string_view;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group name is invalid.
    [[nodiscard]] auto contentView(StringView groupName) const -> std::u16string_view;

protected:
    /// Get a view to the contents of a given group.
    /// If the contents can't be resolved, throw an exception or return an empty view.
    /// @param group The capture group to retrieve the content for.
    [[nodiscard]] virtual auto getContentForGroup(const CaptureGroup &group) const noexcept -> std::u16string_view = 0;
};


/// A generator returning UTF-16 view-based matches.
using Match16ViewGenerator = impl::Generator<Match16ViewPtr>;

/// A list of UTF-16 view-based matches.
using Match16ViewList = std::vector<Match16ViewPtr>;


}
