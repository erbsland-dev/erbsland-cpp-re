// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Possessive)
class RegExPossessiveMinimumQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharMinZeroOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a{0,}+")));
    }

    void compileSingleCharMinOneOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a{1,}+")));
    }

    void compileSingleCharMinTwoOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a{2,}+")));
    }

    void compileSingleCharMinTwentyFiveOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a{25,}+")));
    }

    void compilePrefixSingleCharMinTwoOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{2,}+")));
    }

    void compilePrefixSingleCharMinTwoOrMorePostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{2,}+b")));
    }

    void compileBacktrackingSensitiveMinTwoOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a{2,}+a")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharMinZeroOrMore());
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

        WITH_CONTEXT(compileSingleCharMinOneOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("a"), 0, EL_STR("a")},
                {EL_STR("aa"), 0, EL_STR("aa")},
                {EL_STR("aaa"), 0, EL_STR("aaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("b"),
                EL_STR("ba"),
                EL_STR("😀"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compileSingleCharMinTwoOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("aa"), 0, EL_STR("aa")},
                {EL_STR("aaa"), 0, EL_STR("aaa")},
                {EL_STR("aaaa"), 0, EL_STR("aaaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("a"),
                EL_STR("b"),
                EL_STR("ba"),
                EL_STR("😀"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compileSingleCharMinTwentyFiveOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaa"), 0, EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaa")},
                {EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaaa"), 0, EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("aaaaaaaaaaaaaaaaaaaaaaaa"),
                EL_STR("b"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharMinTwoOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaa"), 0, EL_STR("xaaa")},
                {EL_STR("xaaaa"), 0, EL_STR("xaaaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("xa"),
                EL_STR("y"),
                EL_STR("ax"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharMinTwoOrMorePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaab"), 0, EL_STR("xaab")},
                {EL_STR("xaaab"), 0, EL_STR("xaaab")},
                {EL_STR("xaaaab"), 0, EL_STR("xaaaab")},
                {EL_STR("xaabx"), 0, EL_STR("xaab")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("xa"),
                EL_STR("y"),
                EL_STR("😀xaab"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    void testNoBacktrackingBehavior() {
        // Greedy minimum quantifier could backtrack to satisfy the trailing "a".
        WITH_CONTEXT(compileBacktrackingSensitiveMinTwoOrMore());
        const auto noMatchCases = std::vector<StringView>{
            EL_STR("aaa"),
            EL_STR("aaaa"),
            EL_STR("aaaaa"),
            EL_STR("aaab"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileSingleCharMinZeroOrMore());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("a"),
                EL_STR("aa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("b"),
                EL_STR("ab"),
                EL_STR("😀"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compileSingleCharMinTwentyFiveOrMore());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaa"),
                EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("aaaaaaaaaaaaaaaaaaaaaaaa"),
                EL_STR("b"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compilePrefixSingleCharMinTwoOrMorePostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaaab"), 2, EL_STR("xaaab")},
            {EL_STR("zzxaab"), 2, EL_STR("xaab")},
            {EL_STR("zzxaaaab"), 2, EL_STR("xaaaab")},
            {EL_STR("xaab"), 0, EL_STR("xaab")},
            {EL_STR("xaaaab"), 0, EL_STR("xaaaab")},
            {EL_STR("😀xaab"), 4, EL_STR("xaab")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("xab"),
            EL_STR("y"),
            EL_STR("😀"),
            EL_STR("xa"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compilePrefixSingleCharMinTwoOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0005 'xaaab'",
            "Match 02:",
            "00: 0006-0010 'xaab'",
            "Match 03:",
            "00: 0011-0017 'xaaaab'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xaaab xaab xaaaab")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xaaab xaab xaaaab")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testCollectAll() {
        WITH_CONTEXT(compilePrefixSingleCharMinTwoOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0005 'xaaab'",
            "Match 02:",
            "00: 0006-0010 'xaab'",
            "Match 03:",
            "00: 0011-0017 'xaaaab'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xaaab xaab xaaaab")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xaaab xaab xaaaab")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compilePrefixSingleCharMinTwoOrMorePostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR("xaab"), EL_STR(""), EL_STR("")},
            {EL_STR("xaab"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("xaaab xa xaaaab"), EL_STR("<x>"), EL_STR("<x> xa <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
