# Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.25)

target_sources(erbsland-re PRIVATE
        CaptureGroupManager.cpp
        CaptureGroupManager.hpp
        CaptureGroupManagerBase.hpp
        CaptureGroupManagerWithAtomic.hpp
        CaptureGroupNames.hpp
        CaptureGroupSet.hpp
        CaptureGroupSetWithAtomic.hpp
        CaptureGroupTypes.hpp
        CharClassData.hpp
        Counter.hpp
        Engine.cpp
        Engine.hpp
        EngineChar.cpp
        EngineCharacterState.hpp
        EngineData.hpp
        EngineDebug.hpp
        EngineFlags.hpp
        EngineFlow.cpp
        EngineMatch.hpp
        EngineResult.hpp
        EngineState.hpp
        EngineThread.hpp
        EngineWork.hpp
        Operation.hpp
        Program.hpp
        ProgramHelpers.hpp
        ProgramReader.hpp
        ProgramWriter.hpp
        SequenceData.hpp
        Watchdog.hpp
)
