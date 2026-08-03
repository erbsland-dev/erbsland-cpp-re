# Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.25)

add_subdirectory(compiler)
add_subdirectory(diagnostics)
add_subdirectory(engine)
add_subdirectory(parser)
add_subdirectory(re)
add_subdirectory(text)
add_subdirectory(utilities)

target_sources(unittest PRIVATE
        main.cpp
        StringHelper.hpp
        TestHelper.hpp
)
