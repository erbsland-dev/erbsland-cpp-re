# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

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