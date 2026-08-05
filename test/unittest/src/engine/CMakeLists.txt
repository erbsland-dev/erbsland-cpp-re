# Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.25)

target_sources(unittest PRIVATE
        EngineAnchorLineStartEndTest.cpp
        EngineAnchorStartEndTextTest.cpp
        EngineAnchorWordBoundaryUnicodeAsciiTest.cpp
        EngineAnyTest.cpp
        EngineBase.hpp
        EngineBasicTest.cpp
        EngineCaptureTest.cpp
        EngineCategoryTest.cpp
        EngineCharTest.cpp
        EngineClassTest.cpp
        EngineCounterMaximumMinimumTest.cpp
        EngineFindFirstTest.cpp
        EngineJumpTest.cpp
        EngineMatchVsFullMatchTest.cpp
        EngineSequenceTest.cpp
        EngineSkipIfMaximumTest.cpp
        EngineSplitTest.cpp
        EngineThreadTest.cpp
        EngineWorkTest.cpp
        MockStringInput.hpp
        MockStringMatch.hpp
        MockStringMatchView.hpp
        OperationTest.cpp
        ProgramReaderWriterTest.cpp
        ProgramTest.cpp
)
