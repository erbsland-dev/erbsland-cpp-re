# Copyright (c) 2024-2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

project(erbsland-re CXX)
option(ERBSLAND_RE_ENABLE_TESTS "Enable a Unit Test Build" OFF)
option(ERBSLAND_RE_U8STRING "Use std::u8string for all strings" OFF)

# Create the library.
add_library(erbsland-re STATIC)

# Performance-focused Release settings (safe defaults for benchmarks)
if(NOT MSVC)
    target_compile_options(erbsland-re PRIVATE $<$<CONFIG:Release>:-march=native>)
endif()

include(CheckIPOSupported)
check_ipo_supported(RESULT ERBSLAND_RE_IPO_SUPPORTED OUTPUT ERBSLAND_RE_IPO_ERROR)
if(ERBSLAND_RE_IPO_SUPPORTED)
    set_property(TARGET erbsland-re PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
endif()

# Set important compile properties.
set_target_properties(erbsland-re PROPERTIES LINKER_LANGUAGE CXX)
target_compile_features(erbsland-re PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(erbsland-re PUBLIC /utf-8)
endif()

if(MSVC AND ERBSLAND_RE_ENABLE_TESTS)
    # Enable parallel compilation of translation units with MSVC, but only for this project when tests are enabled.
    target_compile_options(erbsland-re PRIVATE /MP)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    if(MSVC)
        target_compile_options(erbsland-re PRIVATE "/W4" "/WX")
    else()
        target_compile_options(erbsland-re PRIVATE "-Wall" "-Wextra" "-Werror" "-Wconversion" "-Wno-trigraphs")
        if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
            target_compile_options(erbsland-re PRIVATE "-fno-omit-frame-pointer" "-mno-omit-leaf-frame-pointer")
        endif ()
    endif()
endif()


# Select the correct string type.
if (ERBSLAND_RE_U8STRING)
    target_compile_definitions(erbsland-re PUBLIC ERBSLAND_RE_USE_U8STRING=1)
endif ()

# Add all sources to it.
add_subdirectory(src/erbsland/re)

# Add the include path for integrations and installations
target_include_directories(erbsland-re
    INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

include(install.cmake)
include(tests.cmake)


