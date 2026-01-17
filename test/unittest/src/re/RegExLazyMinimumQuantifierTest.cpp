// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Lazy)
class RegExLazyMinimumQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharLazyMinZeroOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a{0,}?")));
    }

    void compileSingleCharLazyMinOneOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a{1,}?")));
    }

    void compileSingleCharLazyMinTwoOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a{2,}?")));
    }

    void compileSingleCharLazyMinTwentyFiveOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a{25,}?")));
    }

    void compilePrefixSingleCharLazyMinTwoOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{2,}?")));
    }

    void compilePrefixSingleCharLazyMinTwoOrMorePostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{2,}?a")));
    }

    void compilePrefixGroupLazyMinTwoOrMorePostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:ab){2,}?y")));
    }

    void compileNestedGroupsLazyMinTwoOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:a{2,}?b{2,}?(?:xy){2,}?){2,}?y")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharLazyMinZeroOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR(""), 0, EL_STR("")},
                {EL_STR("a"), 0, EL_STR("")},
                {EL_STR("aa"), 0, EL_STR("")},
                {EL_STR("ba"), 0, EL_STR("")},
                {EL_STR("😀"), 0, EL_STR("")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }

        WITH_CONTEXT(compileSingleCharLazyMinOneOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("a"), 0, EL_STR("a")},
                {EL_STR("aa"), 0, EL_STR("a")},
                {EL_STR("aaa"), 0, EL_STR("a")},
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

        WITH_CONTEXT(compileSingleCharLazyMinTwoOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("aa"), 0, EL_STR("aa")},
                {EL_STR("aaa"), 0, EL_STR("aa")},
                {EL_STR("aaaa"), 0, EL_STR("aa")},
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

        WITH_CONTEXT(compileSingleCharLazyMinTwentyFiveOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaa"), 0, EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaa")},
                {EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaaa"), 0, EL_STR("aaaaaaaaaaaaaaaaaaaaaaaaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("aaaaaaaaaaaaaaaaaaaaaaaa"),
                EL_STR("b"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharLazyMinTwoOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaaa"), 0, EL_STR("xaa")},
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

        WITH_CONTEXT(compilePrefixSingleCharLazyMinTwoOrMorePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaaa"), 0, EL_STR("xaaa")},
                {EL_STR("xaaaa"), 0, EL_STR("xaaa")},
                {EL_STR("xaaaaa"), 0, EL_STR("xaaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("xa"),
                EL_STR("xaa"),
                EL_STR("y"),
                EL_STR("😀xaaa"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixGroupLazyMinTwoOrMorePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xababy"), 0, EL_STR("xababy")},
                {EL_STR("xabababy"), 0, EL_STR("xabababy")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }

        WITH_CONTEXT(compileNestedGroupsLazyMinTwoOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaabbxyxyaabbxyxyy"), 0, EL_STR("xaabbxyxyaabbxyxyy")},
                {EL_STR("xaaabbbxyxyxyaabbxyxyy"), 0, EL_STR("xaaabbbxyxyxyaabbxyxyy")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileSingleCharLazyMinZeroOrMore());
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

        WITH_CONTEXT(compileSingleCharLazyMinOneOrMore());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("a"),
                EL_STR("aa"),
                EL_STR("aaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("b"),
                EL_STR("ab"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compileSingleCharLazyMinTwentyFiveOrMore());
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

        WITH_CONTEXT(compilePrefixSingleCharLazyMinTwoOrMorePostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xaaa"),
                EL_STR("xaaaa"),
                EL_STR("xaaaaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xaa"),
                EL_STR("x"),
                EL_STR("xaaaaab"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compilePrefixSingleCharLazyMinTwoOrMorePostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaaaa"), 2, EL_STR("xaaa")},
            {EL_STR("zzxaaa"), 2, EL_STR("xaaa")},
            {EL_STR("zzxaaaaa"), 2, EL_STR("xaaa")},
            {EL_STR("xaaa"), 0, EL_STR("xaaa")},
            {EL_STR("xaaaa"), 0, EL_STR("xaaa")},
            {EL_STR("😀xaaaa"), 4, EL_STR("xaaa")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("xa"),
            EL_STR("y"),
            EL_STR("😀"),
            EL_STR("xaa"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compilePrefixSingleCharLazyMinTwoOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0004 'xaaa'",
            "Match 02:",
            "00: 0006-0010 'xaaa'",
            "Match 03:",
            "00: 0011-0015 'xaaa'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xaaaa xaaa xaaaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xaaaa xaaa xaaaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testCollectAll() {
        WITH_CONTEXT(compilePrefixSingleCharLazyMinTwoOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0004 'xaaa'",
            "Match 02:",
            "00: 0006-0010 'xaaa'",
            "Match 03:",
            "00: 0011-0015 'xaaa'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xaaaa xaaa xaaaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xaaaa xaaa xaaaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compilePrefixSingleCharLazyMinTwoOrMorePostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR("xaaaa"), EL_STR(""), EL_STR("a")},
            {EL_STR("xaaaa"), EL_STR("<x>"), EL_STR("<x>a")},
            {EL_STR("xaaaa xa xaaa"), EL_STR("<x>"), EL_STR("<x>a xa <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
