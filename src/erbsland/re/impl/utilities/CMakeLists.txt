# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(erbsland-re PRIVATE
        CaseFoldedMap.hpp
        ComparisonHelper.hpp
        EnumFlags.hpp
        Generator.hpp
        HashHelper.hpp
        InternalError.hpp
        StringHelper.hpp
)
