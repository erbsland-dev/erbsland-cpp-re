# Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.25)

target_sources(unittest PRIVATE
        CategoryContainsTest.cpp
        CategoryTest.cpp
        CharClassTest.cpp
        CharRangeTest.cpp
        CharSequenceTest.cpp
        CharTest.cpp
        NumberBaseTest.cpp
        RegexpSpecialCategoriesTest.cpp
        ReplacementParserTest.cpp
        ReplacementTest.cpp
        TextAnchorTest.cpp
        U16DecoderTest.cpp
        U8DecoderTest.cpp
)
