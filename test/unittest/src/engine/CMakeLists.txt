# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(unittest PRIVATE
        EngineAnchorLineStartEndTest.cpp
        EngineAnchorStartEndTextTest.cpp
        EngineAnchorWordBoundaryUnicodeAsciiTest.cpp
        EngineAnyTest.cpp
        EngineBase.hpp
        EngineBasicTest.cpp
        EngineCaptureTest.cpp
        EngineCategoryTest.cpp
        EngineCounterMaximumMinimumTest.cpp
        EngineFindFirstTest.cpp
        EngineSkipIfMaximumTest.cpp
        EngineCharTest.cpp
        EngineClassTest.cpp
        EngineMatchVsFullMatchTest.cpp
        EngineJumpTest.cpp
        EngineSequenceTest.cpp
        EngineSplitTest.cpp
        MockStringInput.hpp
        MockStringMatch.hpp
        MockStringMatchView.hpp
        ProgramTest.cpp
        ProgramReaderWriterTest.cpp
        OperationTest.cpp
)