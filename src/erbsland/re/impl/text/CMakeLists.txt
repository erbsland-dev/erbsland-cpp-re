# Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.25)

target_sources(erbsland-re PRIVATE
        Category.cpp
        Category.hpp
        Char.cpp
        Char.hpp
        CharClass.cpp
        CharClass.hpp
        CharRange.cpp
        CharRange.hpp
        CharSequence.cpp
        CharSequence.hpp
        NumberBase.hpp
        Replacement.cpp
        Replacement.hpp
        ReplacementParser.cpp
        ReplacementParser.hpp
        TextAnchor.cpp
        TextAnchor.hpp
        U16Decoder.hpp
        U8Decoder.hpp
        UnicodeData.cpp
        UnicodeData.hpp
)
