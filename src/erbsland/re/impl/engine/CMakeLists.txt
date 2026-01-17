# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(erbsland-re PRIVATE
        CaptureGroupManager.hpp
        CaptureGroupManager.cpp
        CaptureGroupManagerBase.hpp
        CaptureGroupManagerWithAtomic.hpp
        CaptureGroupNames.hpp
        CaptureGroupSet.hpp
        CaptureGroupSetWithAtomic.hpp
        CaptureGroupTypes.hpp
        CharClassData.hpp
        Counter.hpp
        Engine.cpp
        EngineChar.cpp
        EngineFlow.cpp
        Engine.hpp
        EngineData.hpp
        EngineDebug.hpp
        EngineFlags.hpp
        EngineMatch.hpp
        EngineState.hpp
        EngineCharacterState.hpp
        EngineThread.hpp
        EngineWork.hpp
        Operation.hpp
        EngineResult.hpp
        Program.hpp
        ProgramHelpers.hpp
        ProgramReader.hpp
        ProgramWriter.hpp
        SequenceData.hpp
        Watchdog.hpp
)
