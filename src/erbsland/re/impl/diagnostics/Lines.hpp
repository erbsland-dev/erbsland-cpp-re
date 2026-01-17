// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include <string_view>
#include <vector>


namespace erbsland::re::impl {


/// Lines of a text document.
using Lines = std::vector<std::string>;

/// A view to lines of a text document.
using LinesView = std::vector<std::string_view>;


}

