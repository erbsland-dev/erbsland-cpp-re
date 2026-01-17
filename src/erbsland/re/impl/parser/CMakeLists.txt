# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(erbsland-re PRIVATE
        AnchorAndSpecialHandler.hpp
        CharacterClassHandler.hpp
        CharacterClassState.cpp
        CharacterClassStateEscape.cpp
        CharacterClassStatePosix.cpp
        CharacterClassState.hpp
        EscapeSequenceHandler.hpp
        EscapeSequences.hpp
        GroupHandler.hpp
        Parser.cpp
        Parser.hpp
        ParserState.hpp
        PatternNode.cpp
        PatternNode.hpp
        RegularCharHandler.hpp
        QuantifierHandler.hpp
)
