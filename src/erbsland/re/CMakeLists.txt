# Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.25)

add_subdirectory(diagnostics)
add_subdirectory(impl)

target_sources(erbsland-re PRIVATE
        CaptureGroup.hpp
        CaptureGroupIndex.hpp
        CaptureRange.hpp
        Error.hpp
        ErrorCategory.hpp
        Feature.hpp
        Features.hpp
        Flag.hpp
        Flags.hpp
        Input.hpp
        Input16.hpp
        Input16ForView.hpp
        Input32.hpp
        Input32ForView.hpp
        InputBase.hpp
        InputForView.hpp
        InputPosition.hpp
        Match.cpp
        Match.hpp
        Match16.cpp
        Match16.hpp
        Match16View.cpp
        Match16View.hpp
        Match32.cpp
        Match32.hpp
        Match32View.cpp
        Match32View.hpp
        MatchBase.cpp
        MatchBase.hpp
        MatchView.cpp
        MatchView.hpp
        RegEx.cpp
        RegEx.hpp
        RegEx_collectAll.cpp
        RegEx_escapeText.cpp
        RegEx_findAll.cpp
        RegEx_findFirst.cpp
        RegEx_fullMatch.cpp
        RegEx_match.cpp
        RegEx_replaceAll.cpp
        Settings.hpp
)
