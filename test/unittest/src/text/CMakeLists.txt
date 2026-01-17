# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(unittest PRIVATE
        CharTest.cpp
        CharRangeTest.cpp
        CharClassTest.cpp
        CharSequenceTest.cpp
        CategoryTest.cpp
        CategoryContainsTest.cpp
        RegexpSpecialCategoriesTest.cpp
        NumberBaseTest.cpp
        ReplacementParserTest.cpp
        ReplacementTest.cpp
        TextAnchorTest.cpp
        U16DecoderTest.cpp
        U8DecoderTest.cpp
)
