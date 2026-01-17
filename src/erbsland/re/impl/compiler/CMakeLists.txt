# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(erbsland-re PRIVATE
        ../../diagnostics/Assembler.cpp
        ../../diagnostics/Assembler.hpp
        CodeGenerator.cpp
        CodeGenerator_jumps.cpp
        CodeGenerator_nodes.cpp
        CodeGenerator_quantifiers.cpp
        CodeGenerator.hpp
        Compiler.cpp
        Compiler.hpp
        DataCollector.hpp
        ../../diagnostics/Disassembler.cpp
        ../../diagnostics/Disassembler.hpp
)
