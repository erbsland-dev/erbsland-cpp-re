// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


/// Test if atomic groups actually "lock-in" the greedy match and do not "back-track".
/// Pruning should be performed to only keep the longest greedy match.
TESTED_TARGETS(RegEx) TAGS(Api AtomicGroup)
class RegExAtomicGroupQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compilePattern() {
        WITH_CONTEXT(requireCompile(EL_STR("(?>a+)[ab]")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        compilePattern();
        const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("ab")},
                {EL_STR("aab")},
                {EL_STR("aaab")},
                {EL_STR("aaabxyz"), 0, EL_STR("aaab")},
            };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("aa"),
            EL_STR("aaa"),
            EL_STR("aaaa"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }
    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        compilePattern();
        const auto veryLongMatch = String(10'000U, EL_CHAR('a')) + EL_STR("b");
        const auto matchCases = std::vector<StringView>{
            EL_STR("ab"),
            EL_STR("aab"),
            EL_STR("aaab"),
            veryLongMatch,
        };
        WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

        const auto veryLongNoMatch = String(10'000U, EL_CHAR('a'));
        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("aa"),
            EL_STR("aaa"),
            EL_STR("aaaa"),
            EL_STR("aaaabxyz"),
            veryLongNoMatch,
        };
        WITH_CONTEXT(requireNoFullMatch(noMatchCases));
    }
    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        compilePattern();
        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR("ab"), 0, EL_STR("ab")},
            {EL_STR("aaaab"), 0, EL_STR("aaaab")},
            {EL_STR("xyzaab"), 3, EL_STR("aab")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("aa"),
            EL_STR("aaaaaaaa"),
            EL_STR("xyzaaaaaaaa"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }
    TESTED_TARGETS(findAll)
    void testFindAll() {
        compilePattern();
        {
            const auto expectedLines = Lines{
                "Match 01:",
                "00: 0000-0005 'aaaab'",
                "Match 02:",
                "00: 0005-0010 'aaaab'",
                "Match 03:",
                "00: 0010-0015 'aaaab'",
            };
            WITH_CONTEXT(requireFindAll(EL_STR("aaaabaaaabaaaab")));
            WITH_CONTEXT(requireLines(matchLines, expectedLines));
        }
        {
            const auto expectedLines = Lines{
                "Match 01:",
                "00: 0003-0006 'aab'",
                "Match 02:",
                "00: 0009-0011 'ab'",
                "Match 03:",
                "00: 0014-0018 'aaab'",
            };
            WITH_CONTEXT(requireFindAll(EL_STR("xyzaabayxab012aaab")));
            WITH_CONTEXT(requireLines(matchLines, expectedLines));
        }
        WITH_CONTEXT(requireNoFindAll(EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa")));
    }
};
