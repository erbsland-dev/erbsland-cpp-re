# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

add_subdirectory(compiler)
add_subdirectory(diagnostics)
add_subdirectory(engine)
add_subdirectory(parser)
add_subdirectory(re)
add_subdirectory(text)
add_subdirectory(utilities)

target_sources(unittest PRIVATE
        main.cpp
        TestHelper.hpp
        StringHelper.hpp
)