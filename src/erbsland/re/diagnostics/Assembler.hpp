// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../RegEx.hpp"

#include <string_view>
#include <vector>


namespace erbsland::re::diagnostics {


/// An assembler for diagnostics, unit test, and experiments.
/// Please read the documentation for the full syntax of the assembler language.
class Assembler {
public:
    Assembler() = default;
    ~Assembler() = default;

public:
    /// Compile the given assembler program into a regular expression object.
    /// @param lines The lines of the assembler code to compile.
    /// @return The compiled regular expression object.
    /// @throws Error on any compilation error.
    [[nodiscard]] auto compile(const std::vector<std::string_view> &lines) const -> RegExPtr;
};


}
