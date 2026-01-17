# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(unittest PRIVATE
        CaseFoldedMapTest.cpp
        ComparisonHelperTest.cpp
        HashHelperTest.cpp
)
