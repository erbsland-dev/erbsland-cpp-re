# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(erbsland-re PRIVATE
        StringInput.cpp
        StringInput.hpp
        StringMatch.cpp
        StringMatch.hpp
        StringViewInput.cpp
        StringViewInput.hpp
        StringViewMatch.cpp
        StringViewMatch.hpp
        U16StringInput.cpp
        U16StringInput.hpp
        U16StringMatch.cpp
        U16StringMatch.hpp
        U16StringViewInput.cpp
        U16StringViewInput.hpp
        U16StringViewMatch.cpp
        U16StringViewMatch.hpp
        U32StringInput.cpp
        U32StringInput.hpp
        U32StringMatch.cpp
        U32StringMatch.hpp
        U32StringViewInput.cpp
        U32StringViewInput.hpp
        U32StringViewMatch.cpp
        U32StringViewMatch.hpp
)
