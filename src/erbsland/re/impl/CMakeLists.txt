# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(erbsland-re PRIVATE
        Definitions.hpp
        Limits.hpp
)

add_subdirectory(compiler)
add_subdirectory(diagnostics)
add_subdirectory(engine)
add_subdirectory(input)
add_subdirectory(node_data)
add_subdirectory(parser)
add_subdirectory(text)
add_subdirectory(utilities)

