// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Possessive)
class RegExPossessivePlusQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileAmbiguousGroupPlus() {
        // Possessive plus quantifier must not backtrack inside the repeated group.
        WITH_CONTEXT(requireCompile(EL_STR("(?:ab|a)++b")));
    }

    void compileAmbiguousGroupPlusWithPrefixAndPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:ab|a)++by")));
    }

    void testMatchBehaviorDifferenceToGreedy() {
        // Greedy quantifiers could backtrack to match "ab" or "xaby".
        // The possessive variant must reject these inputs instead.
        WITH_CONTEXT(compileAmbiguousGroupPlus());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("abb"), 0, EL_STR("abb")},
                {EL_STR("aabb"), 0, EL_STR("aabb")},
                {EL_STR("abbc"), 0, EL_STR("abb")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("a"),
                EL_STR("ab"),
                EL_STR("aab"),
                EL_STR("aba"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileAmbiguousGroupPlusWithPrefixAndPostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xabby"),
                EL_STR("xaabby"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("xaby"),
                EL_STR("xaaby"),
                EL_STR("xabbby"),
                EL_STR("xabb"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compileAmbiguousGroupPlusWithPrefixAndPostfix());
        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxabby"), 2, EL_STR("xabby")},
            {EL_STR("zzxaabby"), 2, EL_STR("xaabby")},
            {EL_STR("xabby"), 0, EL_STR("xabby")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("xaby"),
            EL_STR("zzxaby"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compileAmbiguousGroupPlusWithPrefixAndPostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0005 'xabby'",
            "Match 02:",
            "00: 0011-0017 'xaabby'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xabby xaby xaabby")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xabby xaby xaabby")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("xaby"),
            EL_STR("xabb"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testCollectAll() {
        WITH_CONTEXT(compileAmbiguousGroupPlusWithPrefixAndPostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0005 'xabby'",
            "Match 02:",
            "00: 0011-0017 'xaabby'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xabby xaby xaabby")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xabby xaby xaabby")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compileAmbiguousGroupPlusWithPrefixAndPostfix());
        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("xaby"), EL_STR("<x>"), EL_STR("xaby")},
            {EL_STR("xabby"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("xabby xaabby"), EL_STR("<x>"), EL_STR("<x> <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
