# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.23)

target_sources(unittest PRIVATE
        ParserBase.hpp
        PatternNodeTest.cpp
        ParserAlternativeLimitsTest.cpp
        ParserPatternLengthTest.cpp
        ParserAlternativesTest.cpp
        ParserCharacterClassTest.cpp
        ParserCharacterEscapeTest.cpp
        ParserCharacterSequenceTest.cpp
        ParserConstructorTest.cpp
        ParserNodeIdTest.cpp
        ParserGroupTest.cpp
        ParserAnchorsTest.cpp
        ParserGroupQuantifierTest.cpp
        ParserFlagsAndVerboseTest.cpp
        ParserVerboseBehaviorTest.cpp
        ParserGroupHandlerEdgeTest.cpp
        ParserPosixCharacterClassTest.cpp
        ParserQuantifierTest.cpp
        ParserQuantifierCounterIndexTest.cpp
        ParserFeaturesTest.cpp
        ParserEmptyAlternativesTest.cpp
)