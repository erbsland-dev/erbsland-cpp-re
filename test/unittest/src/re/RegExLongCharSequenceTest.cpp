// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api CharSequences)
class RegExLongCharSequenceTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileLongSequence() {
        // long ASCII sequence -> SEQUENCE operation
        WITH_CONTEXT(requireCompile(EL_STR("abcdefgh")));
    }

    void compileLongSequenceCaseInsensitive() {
        WITH_CONTEXT(requireCompile(EL_STR("(?i)abcdefgh")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileLongSequence());

        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR("abcdefgh"), 0, EL_STR("abcdefgh")},
            {EL_STR("abcdefghijk"), 0, EL_STR("abcdefgh")},
            {EL_STR("abcdefgh😀"), 0, EL_STR("abcdefgh")},
        };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("abcdefg"),
            EL_STR("ABCDEFGH"),
            EL_STR("abcDefgh"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }

    void testMatchCaseInsensitive() {
        WITH_CONTEXT(compileLongSequenceCaseInsensitive());

        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR("abcdefgh"), 0, EL_STR("abcdefgh")},
            {EL_STR("abcdefghijk"), 0, EL_STR("abcdefgh")},
            {EL_STR("abcdefgh😀"), 0, EL_STR("abcdefgh")},
            {EL_STR("ABCDEFGH"), 0, EL_STR("ABCDEFGH")},
            {EL_STR("ABCDEFGHIJK"), 0, EL_STR("ABCDEFGH")},
            {EL_STR("ABCDEFGH😀"), 0, EL_STR("ABCDEFGH")},
            {EL_STR("aBcDeFgHi"), 0, EL_STR("aBcDeFgH")},
        };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("A"),
            EL_STR("aB"),
            EL_STR("xbcdefgh"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileLongSequence());

        const auto matchCases = std::vector<StringView>{
            EL_STR("abcdefgh"),
        };
        WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("abcdefg"),
            EL_STR("ABCDEFGH"),
            EL_STR("abcDefgh"),
            EL_STR("xyz"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFullMatch(noMatchCases));
    }

    void testFullMatchCaseInsensitive() {
        WITH_CONTEXT(compileLongSequenceCaseInsensitive());

        const auto matchCases = std::vector<StringView>{
            EL_STR("abcdefgh"),
            EL_STR("ABCDEFGH"),
            EL_STR("abcDefgh"),
            EL_STR("aBcDeFgH"),
            EL_STR("AbCdEfGh"),
        };
        WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("abcdefg"),
            EL_STR("xyz"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFullMatch(noMatchCases));
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compileLongSequence());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("abcdefgh"), 0, EL_STR("abcdefgh")},
            {EL_STR("abcdefghijk"), 0, EL_STR("abcdefgh")},
            {EL_STR("aabcdefgh"), 1, EL_STR("abcdefgh")},
            {EL_STR("ababcdefgh"), 2, EL_STR("abcdefgh")},
            {EL_STR("abababcdefgh"), 4, EL_STR("abcdefgh")},
            {EL_STR("😀abcdefgh"), 4, EL_STR("abcdefgh")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("abcdefg"),
            EL_STR("abababbc"),
            EL_STR("ABCDEFGH"),
            EL_STR("abABCDEFGH"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    void testFindFirstCaseInsensitive() {
        WITH_CONTEXT(compileLongSequenceCaseInsensitive());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("abcdefgh"), 0, EL_STR("abcdefgh")},
            {EL_STR("ABCDEFGH"), 0, EL_STR("ABCDEFGH")},
            {EL_STR("aBcDeFgH"), 0, EL_STR("aBcDeFgH")},
            {EL_STR("abcdefghijk"), 0, EL_STR("abcdefgh")},
            {EL_STR("Abcdefghijk"), 0, EL_STR("Abcdefgh")},
            {EL_STR("aabcdefgh"), 1, EL_STR("abcdefgh")},
            {EL_STR("AABCDEFGH"), 1, EL_STR("ABCDEFGH")},
            {EL_STR("ababcdefgh"), 2, EL_STR("abcdefgh")},
            {EL_STR("abababcdefgh"), 4, EL_STR("abcdefgh")},
            {EL_STR("😀abcdefgh"), 4, EL_STR("abcdefgh")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("abcdefg"),
            EL_STR("abababbc"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compileLongSequence());

        const auto expectedLines1 = Lines{
            "Match 01:",
            "00: 0000-0008 'abcdefgh'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("abcdefgh")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines1));
        WITH_CONTEXT(requireFindAllView(EL_STR("abcdefgh")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines1));

        const auto expectedLines2 = Lines{
            "Match 01:",
            "00: 0004-0012 'abcdefgh'",
            "Match 02:",
            "00: 0014-0022 'abcdefgh'",
            "Match 03:",
            "00: 0030-0038 'abcdefgh'",
            "Match 04:",
            "00: 0042-0050 'abcdefgh'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("😀abcdefghXYabcdefghabababababcdefgh😀abcdefgh xyz")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines2));
        WITH_CONTEXT(requireFindAllView(EL_STR("😀abcdefghXYabcdefghabababababcdefgh😀abcdefgh xyz")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines2));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("abcdefg"),
            EL_STR("abababbc"),
            EL_STR("abcDefgHABCdEfGh"),
            EL_STR("😀abbacbaabac"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testCollectAll() {
        WITH_CONTEXT(compileLongSequence());

        const auto expectedLines1 = Lines{
            "Match 01:",
            "00: 0000-0008 'abcdefgh'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("abcdefgh")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines1));
        WITH_CONTEXT(requireCollectAllView(EL_STR("abcdefgh")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines1));

        const auto expectedLines2 = Lines{
            "Match 01:",
            "00: 0004-0012 'abcdefgh'",
            "Match 02:",
            "00: 0014-0022 'abcdefgh'",
            "Match 03:",
            "00: 0030-0038 'abcdefgh'",
            "Match 04:",
            "00: 0042-0050 'abcdefgh'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("😀abcdefghXYabcdefghabababababcdefgh😀abcdefgh xyz")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines2));
        WITH_CONTEXT(requireCollectAllView(EL_STR("😀abcdefghXYabcdefghabababababcdefgh😀abcdefgh xyz")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines2));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("abcdefg"),
            EL_STR("abababbc"),
            EL_STR("abcDefgHABCdEfGh"),
            EL_STR("😀abbacbaabac"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testReplace() {
        WITH_CONTEXT(compileLongSequence());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("abcdefgh"), EL_STR(""), EL_STR("")},
            {EL_STR("abcdefgh"), EL_STR("<x>"), EL_STR("<x>")},
            {
                EL_STR("😀abcdefghXYabcdefghabababababcdefgh😀abcdefgh xyz"),
                EL_STR(""),
                EL_STR("😀XYabababab😀 xyz")
            },
            {
                EL_STR("😀abcdefghXYabcdefghabababababcdefgh😀abcdefgh xyz"),
                EL_STR("<x>"),
                EL_STR("😀<x>XY<x>abababab<x>😀<x> xyz")
            },
            {
                EL_STR("😀abcdefghXYabcdefghabababababcdefgh😀abcdefgh xyz"),
                EL_STR("<😆→>"),
                EL_STR("😀<😆→>XY<😆→>abababab<😆→>😀<😆→> xyz")
            },
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
