// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "InputBase.hpp"
#include "MatchView.hpp"

#include <memory>


namespace erbsland::re {


class InputForView;
/// A shared pointer to an input instance.
using InputForViewPtr = std::shared_ptr<InputForView>;


/// An abstract input for regular expression matching for view-based methods.
class InputForView : public InputBase {
protected:
    using InputBase::InputBase;

public:
    ~InputForView() override = default;

public:
    /// Create a match object for this input.
    /// @param regEx The regular expression object that created the match.
    /// @param captureGroupList The list of capture groups.
    /// @return An owning match result that holds a copy of the matched text.
    [[nodiscard]] virtual auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> MatchViewPtr = 0;
};


}
