# Copyright (c) 2024-2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

# Set up the installation.
install(TARGETS erbsland-re
        EXPORT erbsland-re-targets
        ARCHIVE DESTINATION lib
        INCLUDES DESTINATION include
)
install(DIRECTORY include/
        DESTINATION include
)
install(DIRECTORY src/erbsland/re/
        DESTINATION src/erbsland/re
        FILES_MATCHING PATTERN "*.hpp"
)
install(EXPORT erbsland-re-targets
        FILE erbsland-re-targets.cmake
        NAMESPACE ErbslandDEV::
        DESTINATION lib/cmake/erbsland-re
)
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/erbsland-reConfigVersion.cmake"
        VERSION 1.0.0
        COMPATIBILITY SameMajorVersion
)
configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/erbsland-reConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/erbsland-reConfig.cmake"
        INSTALL_DESTINATION lib/cmake/erbsland-re
)
install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/erbsland-reConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/erbsland-reConfigVersion.cmake"
        DESTINATION lib/cmake/erbsland-re
)

