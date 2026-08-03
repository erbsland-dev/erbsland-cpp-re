# Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

if(ERBSLAND_RE_ENABLE_TESTS)
    # Reuse the files from the regular library to build the test library with some extensions.
    get_target_property(_sources erbsland-re SOURCES)
    add_library(erbsland-re-for-test STATIC)
    target_sources(erbsland-re-for-test PRIVATE ${_sources})
    target_compile_definitions(erbsland-re-for-test PUBLIC
            ERBSLAND_UNITTEST_BUILD=1
    )

    # Set the main properties.
    erbsland_re_set_required_compiler_options(erbsland-re-for-test)
    erbsland_re_enable_debug_warnings(erbsland-re-for-test)

    # Select the correct string type.
    if(ERBSLAND_RE_U8STRING)
        target_compile_definitions(erbsland-re-for-test PUBLIC ERBSLAND_RE_USE_U8STRING=1)
    endif()

    # Add the test subdirectory.
    add_subdirectory(test)

    # Enable unit tests.
    enable_testing()
    add_test(
            NAME unittest
            COMMAND $<TARGET_FILE:unittest> --no-color
    )
endif()
