# Copyright (c) 2024-2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

project(erbsland-re CXX)
option(ERBSLAND_RE_ENABLE_TESTS "Enable a Unit Test Build" OFF)
option(ERBSLAND_RE_U8STRING "Use std::u8string for all strings" OFF)

# Load functions for setting compiler flags.
include(cmake/debug-warnings.cmake)
include(cmake/compiler-options.cmake)

# Create the library.
add_library(erbsland-re STATIC)

# Set important compile properties, required flags and debug warnings.
erbsland_re_set_required_compiler_options(erbsland-re)
erbsland_re_enable_debug_warnings(erbsland-re)

# Select the correct string type.
if(ERBSLAND_RE_U8STRING)
    target_compile_definitions(erbsland-re PUBLIC ERBSLAND_RE_USE_U8STRING=1)
endif()

# Add all sources to it.
add_subdirectory(src/erbsland/re)

# Add the include path for integrations and installations
target_include_directories(erbsland-re
    INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

include(cmake/install.cmake)
include(cmake/tests.cmake)

