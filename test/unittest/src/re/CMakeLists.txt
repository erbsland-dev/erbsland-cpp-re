# Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.25)

target_sources(unittest PRIVATE
        DiagnosticsApiTest.cpp
        ErrorTest.cpp
        FeaturesAndSettingsTest.cpp
        InternalErrorTest.cpp
        MatchTest.cpp
        RegExAlternativePrioritiesTest.cpp
        RegExAtomicGroupMinimalNestedTest.cpp
        RegExAtomicGroupMinimalTest.cpp
        RegExAtomicGroupNestedTest.cpp
        RegExAtomicGroupQuantifierTest.cpp
        RegExBase.hpp
        RegExCaptureGroupTest.cpp
        RegExCharClassBase.hpp
        RegExCharClassTest.cpp
        RegExCRLFTest.cpp
        RegExEmptyTest.cpp
        RegExFindAllCursorTest.cpp
        RegExGreedyExactQuantifierTest.cpp
        RegExGreedyMinimumQuantifierTest.cpp
        RegExGreedyPlusQuantifierTest.cpp
        RegExGreedyQuestionQuantifierTest.cpp
        RegExGreedyRangeQuantifierTest.cpp
        RegExGreedyStarQuantifierTest.cpp
        RegExLazyMinimumQuantifierTest.cpp
        RegExLazyPlusQuantifierTest.cpp
        RegExLazyQuestionQuantifierTest.cpp
        RegExLazyRangeQuantifierTest.cpp
        RegExLazyStarQuantifierTest.cpp
        RegExLongCharSequenceTest.cpp
        RegExPossessiveExactQuantifierTest.cpp
        RegExPossessiveMinimumQuantifierTest.cpp
        RegExPossessivePlusQuantifierTest.cpp
        RegExPossessiveQuestionQuantifierTest.cpp
        RegExPossessiveRangeQuantifierTest.cpp
        RegExPossessiveStarQuantifierTest.cpp
        RegExRealWorldTest.cpp
        RegExReplaceAllTest.cpp
        RegExShortCharSequenceTest.cpp
        RegExUtf16Utf32Test.cpp
        RegExWordBoundaryTest.cpp
)
