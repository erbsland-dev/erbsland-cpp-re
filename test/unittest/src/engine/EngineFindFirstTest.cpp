// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "EngineBase.hpp"


TESTED_TARGETS(Engine) TAGS(Matching)
class EngineFindFirstTest final : public UNITTEST_SUBCLASS(EngineBase) {
public:
    void testFindChars() {
        WITH_CONTEXT(assembleProgram({
            "          CHAR 'a'",
            "          CHAR 'b'",
            "          CHAR 'c'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR("abc123456"), CaptureRange{0, 3}));
        WITH_CONTEXT(requireFindFirst(EL_STR("1abc23456"), CaptureRange{1, 4}));
        WITH_CONTEXT(requireFindFirst(EL_STR("12abc3456"), CaptureRange{2, 5}));
        WITH_CONTEXT(requireFindFirst(EL_STR("123abc456"), CaptureRange{3, 6}));
        WITH_CONTEXT(requireFindFirst(EL_STR("a23abc456"), CaptureRange{3, 6}));
        WITH_CONTEXT(requireFindFirst(EL_STR("ab3abc456"), CaptureRange{3, 6}));
        WITH_CONTEXT(requireFindFirst(EL_STR("1ababc456"), CaptureRange{3, 6}));
        WITH_CONTEXT(requireFindFirst(EL_STR("aaaabc456"), CaptureRange{3, 6}));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("123456789")));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("a23456789")));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("abaabbacb")));
    }

    void testFindFirst_PrefersLeftmostStart_WhenMultipleOccurrencesExist() {
        WITH_CONTEXT(assembleProgram({
            "          CHAR 'a'",
            "          CHAR 'b'",
            "          CHAR 'a'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR("ababa"), CaptureRange{0, 3}));
        WITH_CONTEXT(requireFindFirst(EL_STR("xxababa"), CaptureRange{2, 5}));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("abbb")));
    }

    void testFindFirst_FindsOverlappingCandidates() {
        // Equivalent to pattern `aa`.
        WITH_CONTEXT(assembleProgram({
            "          CHAR 'a'",
            "          CHAR 'a'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR("aaa"), CaptureRange{0, 2}));
        WITH_CONTEXT(requireFindFirst(EL_STR("baaa"), CaptureRange{1, 3}));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("aba")));
    }

    void testFindFirst_EmptyProgram_MatchesAtStart() {
        // A program that immediately matches must return an empty match at position 0.
        WITH_CONTEXT(assembleProgram({
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR(""), CaptureRange{0, 0}));
        WITH_CONTEXT(requireFindFirst(EL_STR("abc"), CaptureRange{0, 0}));
        WITH_CONTEXT(requireFindFirst(EL_STR("😄x"), CaptureRange{0, 0}));
    }

    void testFindFirst_StartAnchor_OnlyMatchesAtZero() {
        WITH_CONTEXT(assembleProgram({
            "          ANCHOR &Start",
            "          CHAR 'a'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR("a"), CaptureRange{0, 1}));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("ba")));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("xxa")));
    }

    void testFindFirst_EndAnchor_FindsOnlyWhenMatchEndsAtEnd() {
        WITH_CONTEXT(assembleProgram({
            "          CHAR 'a'",
            "          ANCHOR &End",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR("a"), CaptureRange{0, 1}));
        WITH_CONTEXT(requireFindFirst(EL_STR("ba"), CaptureRange{1, 2}));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("ab")));
        WITH_CONTEXT(requireFindFirst(EL_STR("baa"), CaptureRange{2, 3}));
    }

    void testFindFirst_Captures_AreRelativeToFoundMatch() {
        WITH_CONTEXT(assembleProgram({
            "          .groups 1",
            "          START CAPTURE 0",
            "          CHAR 'a'",
            "          STOP CAPTURE 0",
            "end:      MATCH",
        }));

        WITH_CONTEXT(requireFindFirst(EL_STR("xxa"), CaptureRange{2, 3}));
        WITH_CONTEXT(requireGroups({
            "00: 0002-0003 'a'",
            "01: 0002-0003 'a'",
        }));

        WITH_CONTEXT(requireFindFirst(EL_STR("a..a"), CaptureRange{0, 1}));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0001 'a'",
            "01: 0000-0001 'a'",
        }));
    }

    void testFindFirst_AlternationPriority_ChoosesHigherPriorityBranch_AtSameStart() {
        // Path 2 has priority.
        WITH_CONTEXT(assembleProgram({
            "          SPLIT %path2, %path1",
            "path1:    CHAR 'a'",
            "          JUMP %end",
            "path2:    CHAR 'a'",
            "          CHAR 'a'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR("aax"), CaptureRange{0, 2}));

        // Same start position, but a different priority order.
        WITH_CONTEXT(assembleProgram({
            "          SPLIT %path1, %path2",
            "path1:    CHAR 'a'",
            "          JUMP %end",
            "path2:    CHAR 'a'",
            "          CHAR 'a'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR("aax"), CaptureRange{0, 1}));
    }

    void testFindFirst_AlternationWithEmptyBranch() {
        // If an empty branch has priority, it must win and produce a zero-length match.
        WITH_CONTEXT(assembleProgram({
            "          SPLIT %empty, %non_empty",
            "empty:    MATCH",
            "non_empty: CHAR 'a'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR("a"), CaptureRange{0, 0}));
        WITH_CONTEXT(requireFindFirst(EL_STR("xxx"), CaptureRange{0, 0}));

        // If the non-empty branch has priority, it must win (where possible).
        WITH_CONTEXT(assembleProgram({
            "          CHAR 'b'",
            "          SPLIT %non_empty, %empty",
            "empty:    MATCH",
            "non_empty: CHAR 'a'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("a")));
        WITH_CONTEXT(requireFindFirst(EL_STR("b"), CaptureRange{0, 1}));
        WITH_CONTEXT(requireFindFirst(EL_STR("ba"), CaptureRange{0, 2}));
        WITH_CONTEXT(requireFindFirst(EL_STR("xxba"), CaptureRange{2, 4}));
    }

    void testFindFirst_UnicodeCharacter_UsesByteOffsets() {
        WITH_CONTEXT(assembleProgram({
            "          CHAR '😄'",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireFindFirst(EL_STR("x😄y"), CaptureRange{1, 5}));
        WITH_CONTEXT(requireFindFirst(EL_STR("😄😄"), CaptureRange{0, 4}));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("xyz")));
    }

    void testFindFirst_BacktrackingStress_AmbiguousAlternationWithRepetition() {
        // Roughly equivalent to `(a|aa)+b`.
        // This can create a lot of backtracking; it must still find the first match or conclude no match.
        WITH_CONTEXT(assembleProgram({
            "loop:     SPLIT %one, %two",
            "one:      CHAR 'a'",
            "          JUMP %cont",
            "two:      CHAR 'a'",
            "          CHAR 'a'",
            "cont:     SPLIT %loop, %after",
            "after:    CHAR 'b'",
            "end:      MATCH",
        }));

        WITH_CONTEXT(requireFindFirst(EL_STR("aaaaab"), CaptureRange{0, 6}));
        WITH_CONTEXT(requireFindFirst(EL_STR("xxaaaaabyy"), CaptureRange{2, 8}));
        WITH_CONTEXT(requireNoFindFirst(EL_STR("aaaaaaaaaaaaaac")));

        auto longTextMatch = String(99'999, 'a'); // ~100kb
        longTextMatch += EL_STR("b");
        WITH_CONTEXT(requireFindFirst(longTextMatch, CaptureRange{0, longTextMatch.size()}));
        auto longTextNotMatch = String(99'999, 'a'); // ~100kb
        longTextNotMatch += EL_STR("c");
        WITH_CONTEXT(requireNoFindFirst(longTextNotMatch));
    }

};


