// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "EngineBase.hpp"


TESTED_TARGETS(Engine) TAGS(Matching)
class EngineCharTest final : public UNITTEST_SUBCLASS(EngineBase) {
public:
    void testCharSequence() {
        WITH_CONTEXT(assembleProgram({
            "          CHAR 'a'",
            "          CHAR '😄'",
            "          CHAR 'z'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("a😄z"), 6));
        WITH_CONTEXT(requireNoMatch(EL_STR("a😄")));
        WITH_CONTEXT(requireNoMatch(EL_STR("xyz")));
    }

    void testCiCharSequence() {
        WITH_CONTEXT(assembleProgram({
            "          CI CHAR 'a'",
            "          CI CHAR '😄'",
            "          CI CHAR 'z'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("A😄Z"), 6));
        WITH_CONTEXT(requireMatch(EL_STR("a😄Z"), 6));
        WITH_CONTEXT(requireMatch(EL_STR("A😄z"), 6));
        WITH_CONTEXT(requireMatch(EL_STR("a😄z"), 6));
        WITH_CONTEXT(requireNoMatch(EL_STR("ä😄z")));
        WITH_CONTEXT(requireNoMatch(EL_STR("xyz")));
    }

    void testNotCharSequence() {
        WITH_CONTEXT(assembleProgram({
            "          NOT CHAR 'a'",
            "          NOT CHAR '😄'",
            "          NOT CHAR 'z'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("123"), 3));
        WITH_CONTEXT(requireMatch(EL_STR("😌😌😌"), 12));
        WITH_CONTEXT(requireNoMatch(EL_STR("a23")));
        WITH_CONTEXT(requireNoMatch(EL_STR("1😄3")));
        WITH_CONTEXT(requireNoMatch(EL_STR("12z")));
    }

    void testNotCiCharSequence() {
        WITH_CONTEXT(assembleProgram({
            "          NOT CI CHAR 'a'",
            "          NOT CI CHAR '😄'",
            "          NOT CI CHAR 'z'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("123"), 3));
        WITH_CONTEXT(requireMatch(EL_STR("😌😌😌"), 12));
        WITH_CONTEXT(requireNoMatch(EL_STR("a23")));
        WITH_CONTEXT(requireNoMatch(EL_STR("A23")));
        WITH_CONTEXT(requireNoMatch(EL_STR("1😄3")));
        WITH_CONTEXT(requireNoMatch(EL_STR("12z")));
        WITH_CONTEXT(requireNoMatch(EL_STR("12Z")));
    }
};


