# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

target_sources(unittest PRIVATE
        AssemblerBasicTest.cpp
        AssemblerFlowTest.cpp
        AssemblerMatchTest.cpp
        AssemblerAnchorTest.cpp
        AssemblerCaptureTest.cpp
        AssemblerCharTest.cpp
        AssemblerCategoryTest.cpp
        AssemblerCounterTest.cpp
        ArgumentTest.cpp
        AssemblerTokenTest.cpp
        AssemblerTokenizerTest.cpp
        DataSectionTest.cpp
        DisassemblerTest.cpp
)