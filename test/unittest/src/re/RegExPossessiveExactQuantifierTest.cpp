// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Possessive)
class RegExPossessiveExactQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharExact() {
        WITH_CONTEXT(requireCompile(EL_STR("a{3}+")));
    }

    void compileAmbiguousGroupExact() {
        // Possessive exact quantifier: repetitions are fixed (2), but the repeated expression is ambiguous.
        // The possessive quantifier must not backtrack inside the quantified section.
        WITH_CONTEXT(requireCompile(EL_STR("(?:aa|a){2}+a")));
    }

    void compileAmbiguousGroupExactWithPrefixAndPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:aa|a){2}+ay")));
    }

    void testMatchBehaviorDifferenceToGreedy() {
        // Greedy variant can backtrack inside the quantified section and therefore matches "aaa".
        {
            WITH_CONTEXT(requireCompile(EL_STR("(?:aa|a){2}a")));
            const auto greedyMatchCases = NoneCapGroupTestCases{
                {EL_STR("aaa"), 0, EL_STR("aaa")},
                {EL_STR("aaaa"), 0, EL_STR("aaaa")},
                {EL_STR("aaaaa"), 0, EL_STR("aaaaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(greedyMatchCases));
        }

        // Possessive variant must not backtrack inside the exact quantifier and therefore fails on "aaa".
        WITH_CONTEXT(compileAmbiguousGroupExact());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("aaaaa"), 0, EL_STR("aaaaa")},
                {EL_STR("aaaaaa"), 0, EL_STR("aaaaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("a"),
                EL_STR("aa"),
                EL_STR("aaa"),
                EL_STR("aaaa"),
                EL_STR("aaab"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharExact());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("aaa"), 0, EL_STR("aaa")},
                {EL_STR("aaaa"), 0, EL_STR("aaa")},
                {EL_STR("aaab"), 0, EL_STR("aaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("aa"),
                EL_STR("baa"),
                EL_STR("😀"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileAmbiguousGroupExact());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("aaaaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("aaa"),
                EL_STR("aaaa"),
                EL_STR("aaaaaa"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compileAmbiguousGroupExact());
        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzzaaaaa"), 3, EL_STR("aaaaa")},
            {EL_STR("aaaaa"), 0, EL_STR("aaaaa")},
            {EL_STR("aaaaaa"), 0, EL_STR("aaaaa")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("aaa"),
            EL_STR("zzzaaa"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    void testReplace() {
        WITH_CONTEXT(compileAmbiguousGroupExactWithPrefixAndPostfix());
        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("xaaay"), EL_STR("<x>"), EL_STR("xaaay")},
            {EL_STR("xaaaaay"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("xaaaaay xaaaaay"), EL_STR("<x>"), EL_STR("<x> <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
