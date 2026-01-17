# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(erbsland-re PRIVATE
        Argument.cpp
        Argument.hpp
        Assembler.cpp
        Assembler_Arguments.cpp
        Assembler_Commands.cpp
        Assembler_Operations.cpp
        Assembler.hpp
        AssemblerToken.hpp
        AssemblerTokenizer.hpp
        DataSection.hpp
        Disassembler.cpp
        Disassembler.hpp
        DisassemblerFlags.hpp
        GenericProgramReader.hpp
        LabelTarget.hpp
        Lines.hpp
        OperationData.cpp
        OperationData.hpp
        OperationModifier.hpp
)
