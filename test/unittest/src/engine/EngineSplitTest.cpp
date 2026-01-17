// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "EngineBase.hpp"


TESTED_TARGETS(Engine) TAGS(Matching)
class EngineSplitTest final : public UNITTEST_SUBCLASS(EngineBase) {
public:
    void testTwoEqualPaths() {
        WITH_CONTEXT(assembleProgram({
            "          SPLIT %path1, %path2",
            "path1:    CHAR 'a'",
            "          JUMP %end",
            "path2:    CHAR 'b'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("ayz"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("byz"), 1));
        WITH_CONTEXT(requireNoMatch(EL_STR("xyz")));
    }

    void testMatchTwoUnequalPaths() {
        WITH_CONTEXT(assembleProgram({
            "          SPLIT %path2, %path1",
            "path1:    CHAR 'a'",
            "          JUMP %end",
            "path2:    CHAR 'a'",
            "          CHAR 'a'",
            "          CHAR 'a'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("aaa"), 3)); // Path 2 has priority.
        WITH_CONTEXT(requireNoMatch(EL_STR("xyz")));
    }

    void testSuccessTwoUnequalPaths() {
        WITH_CONTEXT(assembleProgram({
            "          SPLIT %path2, %path1",
            "path1:    CHAR 'a'",
            "          JUMP %end",
            "path2:    CHAR 'a'",
            "          CHAR 'a'",
            "          CHAR 'a'",
            "end:      SUCCESS",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("a"), 1)); // path 2 has priority, but success stops early.
        WITH_CONTEXT(requireNoMatch(EL_STR("xyz")));
    }

    void testSplitGreedyRepetition() {
        WITH_CONTEXT(assembleProgram({
            "          SPLIT %loop1, %end",
            "loop1:    CHAR 'a'",
            "          SPLIT %loop1, %end",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaxxx"), 60));
        WITH_CONTEXT(requireMatch(EL_STR("xyz"), 0));
    }

    void testSplitLazyRepetition() {
        WITH_CONTEXT(assembleProgram({
            "          SPLIT %end, %loop1",
            "loop1:    CHAR 'a'",
            "          SPLIT %end, %loop1",
            "end:      SUCCESS",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaxxx"), 0));
        WITH_CONTEXT(requireMatch(EL_STR("xyz"), 0));
    }

    void testSplitMultiple() {
        WITH_CONTEXT(assembleProgram({
            "          SPLIT %path1, %path2",
            "path1:    CHAR 'a'",
            "          MATCH",
            "path2:    SPLIT %path3, %path4",
            "path3:    CHAR 'b'",
            "          MATCH",
            "path4:    CHAR 'c'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("a"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("b"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("c"), 1));
        WITH_CONTEXT(requireNoMatch(EL_STR("x")));
    }
};


