// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "InputBase.hpp"
#include "Match32View.hpp"

#include <memory>

namespace erbsland::re {

class Input32ForView;
/// A shared pointer to a UTF-32 input instance used for view-based methods.
using Input32ForViewPtr = std::shared_ptr<Input32ForView>;

/// An abstract UTF-32 input for regular expression matching for view-based methods.
class Input32ForView : public InputBase {
protected:
    using InputBase::InputBase;

public:
    ~Input32ForView() override = default;

public:
    /// Create a match object for this input.
    /// @param regEx The regular expression object that created the match.
    /// @param captureGroupList The list of capture groups.
    /// @return A view-based match result.
    [[nodiscard]] virtual auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList)
        -> Match32ViewPtr = 0;
};

}
