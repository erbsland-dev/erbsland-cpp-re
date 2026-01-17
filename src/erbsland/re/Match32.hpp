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


class Match32;
/// A shared pointer to a UTF-32 match result.
using Match32Ptr = std::shared_ptr<Match32>;


/// An owning UTF-32 match result.
///
/// The returned views from `content()` are valid for the lifetime of this object.
class Match32 : public MatchBase {
protected:
    using MatchBase::MatchBase;

public:
    ~Match32() override = default;

public:
    /// Get the full content of the match.
    [[nodiscard]] auto content() const -> std::u32string_view;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group index is invalid.
    [[nodiscard]] auto content(std::size_t groupIndex) const -> std::u32string_view;
    /// Get the content of the specified group.
    /// @throws std::out_of_range if the group name is invalid.
    [[nodiscard]] auto content(StringView groupName) const -> std::u32string_view;

protected:
    /// Get a view to the contents of a given group.
    /// If the contents can't be resolved, throw an exception or return an empty view.
    /// @param group The capture group to retrieve the content for.
    [[nodiscard]] virtual auto getContentForGroup(const CaptureGroup &group) const noexcept -> std::u32string_view = 0;
};


/// A generator returning UTF-32 matches.
using Match32Generator = impl::Generator<Match32Ptr>;

/// A list of UTF-32 matches.
using Match32List = std::vector<Match32Ptr>;


}
