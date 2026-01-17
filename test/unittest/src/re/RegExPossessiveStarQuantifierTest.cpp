// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Possessive)
class RegExPossessiveStarQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharZeroOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a*+")));
    }

    void compileAmbiguousGroupZeroOrMorePostfix() {
        // Possessive star quantifier: do not backtrack inside the quantified section.
        WITH_CONTEXT(requireCompile(EL_STR("x(?:ab|a)*+b")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharZeroOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR(""), 0, EL_STR("")},
                {EL_STR("a"), 0, EL_STR("a")},
                {EL_STR("aa"), 0, EL_STR("aa")},
                {EL_STR("ba"), 0, EL_STR("")},
                {EL_STR("😀"), 0, EL_STR("")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }

        WITH_CONTEXT(compileAmbiguousGroupZeroOrMorePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xb"), 0, EL_STR("xb")},
                {EL_STR("xabb"), 0, EL_STR("xabb")},
                {EL_STR("xababb"), 0, EL_STR("xababb")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            // The possessive quantifier consumes the longest possible match and does not backtrack.
            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("xab"),
                EL_STR("xabab"),
                EL_STR("xaba"),
                EL_STR("xa"),
                EL_STR("y"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileAmbiguousGroupZeroOrMorePostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xb"),
                EL_STR("xabb"),
                EL_STR("xababb"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("xab"),
                EL_STR("xabab"),
                EL_STR("xaba"),
                EL_STR("xa"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compileAmbiguousGroupZeroOrMorePostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxabb"), 2, EL_STR("xabb")},
            {EL_STR("zzxababxabb"), 7, EL_STR("xabb")},
            {EL_STR("xabb"), 0, EL_STR("xabb")},
            {EL_STR("😀xabb"), 4, EL_STR("xabb")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("xabab"),
            EL_STR("zzxabab"),
            EL_STR("xaba"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compileAmbiguousGroupZeroOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0004 'xabb'",
            "Match 02:",
            "00: 0011-0015 'xabb'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xabb xabab xabb")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xabb xabab xabb")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("xabab"),
            EL_STR("xaba"),
            EL_STR("y"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testCollectAll() {
        WITH_CONTEXT(compileAmbiguousGroupZeroOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0004 'xabb'",
            "Match 02:",
            "00: 0011-0015 'xabb'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xabb xabab xabb")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xabb xabab xabb")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compileAmbiguousGroupZeroOrMorePostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("xabb"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("xabab"), EL_STR("<x>"), EL_STR("xabab")},
            {EL_STR("xabb xabab xabb"), EL_STR("<x>"), EL_STR("<x> xabab <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
