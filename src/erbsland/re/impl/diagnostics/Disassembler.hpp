// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "DisassemblerFlags.hpp"
#include "LabelTarget.hpp"
#include "Lines.hpp"
#include "OperationData.hpp"

#include "../engine/EngineData.hpp"


namespace erbsland::re::impl {


/// A disassembler for the regular expression engine data.
class Disassembler {
public:
    /// Create a new instance for the given data.
    explicit Disassembler(
        ConstEngineDataPtr data,
        const DisassemblerFlags flags = DisassemblerFlag::None)
    :
        _data{std::move(data)},
        _flags{flags} {
    }

public:
    /// Set a label
    void setLabel(LabelTarget target, std::string label);

    /// Disassemble the engine data into a human-readable listing.
    ///
    [[nodiscard]] auto disassemble() -> Lines;

    /// Disassemble the sequence into human-readable instructions.
    [[nodiscard]] auto disassembleSequence() -> Lines;

    /// Disassemble the character classes into human-readable instructions.
    [[nodiscard]] auto disassembleClasses() -> Lines;

    /// Disassemble the program into human-readable instructions.
    [[nodiscard]] auto disassembleProgram() -> Lines;

private:
    /// Write the lines for the sequence data.
    void writeSequence();

    /// Write the lines for the classes.
    void writeClasses();

    /// Write the lines for the program.
    void writeProgram();

    /// Write a title comment.
    void writeTitle(std::string_view title);

    /// Write a line with a given layout.
    void writeLineLayout(
        std::string_view location,
        std::string_view code,
        std::string_view operation,
        std::string_view comment);

    /// Get a string for a given target.
    /// @param target The target.
    /// @return The formatted location string.
    [[nodiscard]] auto createTarget(LabelTarget target) const -> std::string;

    /// Get a string for a label.
    /// @param target The target for the label.
    /// @return The formatted label string.
    [[nodiscard]] auto createLabel(LabelTarget target) const -> std::string;

    /// Get a string for the given argument.
    [[nodiscard]] auto formatArgument(
        Operation operation,
        ArgumentKind argumentKind,
        ArgumentValue value) const -> std::string;

private:
    // configuration
    ConstEngineDataPtr _data; ///< The engine data.
    DisassemblerFlags _flags; ///< The disassembler flags.
    std::unordered_map<LabelTarget, std::string> _labels; ///< Labels to use in disassembly.

    // runtime
    Lines _lines; ///< The disassembly lines.
};


}