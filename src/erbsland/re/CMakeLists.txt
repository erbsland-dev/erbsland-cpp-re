# Copyright (c) 2024 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

add_subdirectory(diagnostics)
add_subdirectory(impl)

target_sources(erbsland-re PRIVATE
        CaptureGroup.hpp
        CaptureRange.hpp
        Error.hpp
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
        MatchBase.cpp
        Match.cpp
        Match16.cpp
        Match16.hpp
        Match.hpp
        MatchBase.hpp
        Match16View.cpp
        Match16View.hpp
        Match32.cpp
        Match32.hpp
        Match32View.cpp
        Match32View.hpp
        MatchView.cpp
        MatchView.hpp
        RegEx.cpp
        RegEx_collectAll.cpp
        RegEx_escapeText.cpp
        RegEx_findAll.cpp
        RegEx_findFirst.cpp
        RegEx_fullMatch.cpp
        RegEx_match.cpp
        RegEx_replaceAll.cpp
        RegEx.hpp
        Settings.hpp
)
