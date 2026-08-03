// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "InputBase.hpp"
#include "Match16View.hpp"

#include <memory>

namespace erbsland::re {

class Input16ForView;
/// A shared pointer to a UTF-16 input instance used for view-based methods.
using Input16ForViewPtr = std::shared_ptr<Input16ForView>;

/// An abstract UTF-16 input for regular expression matching for view-based methods.
class Input16ForView : public InputBase {
protected:
    using InputBase::InputBase;

public:
    ~Input16ForView() override = default;

public:
    /// Create a match object for this input.
    /// @param regEx The regular expression object that created the match.
    /// @param captureGroupList The list of capture groups.
    /// @return A view-based match result.
    [[nodiscard]] virtual auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList)
        -> Match16ViewPtr = 0;
};

}
