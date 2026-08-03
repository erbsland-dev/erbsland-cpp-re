# Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.25)

target_sources(unittest PRIVATE
        CompilerBase.hpp
        CompilerBasicTest.cpp
        CompilerCharClassTest.cpp
        CompilerEscapesTest.cpp
        CompilerGroupTest.cpp
        CompilerLimitTest.cpp
        CompilerQuantifierTest.cpp
        CompilerSequenceTest.cpp
        DataCollectorTest.cpp
)
