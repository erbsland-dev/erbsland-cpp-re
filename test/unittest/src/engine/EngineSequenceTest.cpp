// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "EngineBase.hpp"


TESTED_TARGETS(Engine) TAGS(Matching)
class EngineSequenceTest final : public UNITTEST_SUBCLASS(EngineBase) {
public:
    void testOneSequence() {
        WITH_CONTEXT(assembleProgram({
            ".section &sequence",
            "str1:     .data \"Ｅrbsland RegEx\"",
            ".section &program",
            "          SEQUENCE %str1, 14", // 14 characters (not bytes!)
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("Ｅrbsland RegEx"), 16));
        WITH_CONTEXT(requireMatch(EL_STR("Ｅrbsland RegEx Engine"), 16));
        WITH_CONTEXT(requireNoMatch(EL_STR("Erbsland RegEx")));
        WITH_CONTEXT(requireNoMatch(EL_STR("Ｅrbsland RegE")));
        WITH_CONTEXT(requireNoMatch(EL_STR("Ｅrbsland RegE")));
    }

    void testOneISequence() {
        WITH_CONTEXT(assembleProgram({
            ".section &sequence",
            "str1:     .data \"ｅrbsland regex\"",
            ".section &program",
            "          CI SEQUENCE %str1, 14", // 14 characters (not bytes!)
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("Ｅrbsland RegEx"), 16));
        WITH_CONTEXT(requireMatch(EL_STR("Ｅrbsland RegEx Engine"), 16));
        WITH_CONTEXT(requireMatch(EL_STR("ｅrbsland regex"), 16));
        WITH_CONTEXT(requireMatch(EL_STR("ｅrbsland regex engine"), 16));
        WITH_CONTEXT(requireMatch(EL_STR("ＥRBSLAND REGEX"), 16));
        WITH_CONTEXT(requireMatch(EL_STR("ＥRBSLAND REGEX ENGINE"), 16));
        WITH_CONTEXT(requireNoMatch(EL_STR("Erbsland RegEx")));
        WITH_CONTEXT(requireNoMatch(EL_STR("erbsland regex")));
        WITH_CONTEXT(requireNoMatch(EL_STR("ｅrbsland rege")));
        WITH_CONTEXT(requireNoMatch(EL_STR("ｅrbsland rege")));
    }

    void testMultipleSequence() {
        WITH_CONTEXT(assembleProgram({
            ".section &sequence",
            "str1:     .data \"Ｅrbsland\"",
            "str2:     .data \"ＲegEx\"",
            ".section &program",
            "          SEQUENCE %str1, 8",
            "          SEQUENCE %str2, 5",
            "          SEQUENCE %str1, 6",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("ＥrbslandＲegExＥrbsla"), 25));
        WITH_CONTEXT(requireMatch(EL_STR("ＥrbslandＲegExＥrbsland"), 25));
    }
};


