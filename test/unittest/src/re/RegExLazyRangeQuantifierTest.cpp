// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Lazy)
class RegExLazyRangeQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharLazyMinMaxZeroToThree() {
        WITH_CONTEXT(requireCompile(EL_STR("a{0,3}?")));
    }

    void compileSingleCharLazyMinMaxOneToThree() {
        WITH_CONTEXT(requireCompile(EL_STR("a{1,3}?")));
    }

    void compilePrefixSingleCharLazyMinMaxZeroToThree() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{0,3}?")));
    }

    void compilePrefixSingleCharLazyMinMaxOneToThreePostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{1,3}?a")));
    }

    void compilePrefixGroupLazyMinMaxPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:ab){2,4}?y")));
    }

    void compileNestedGroupsLazyMinMax() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:a{1,2}?b{0,2}?(?:xyz(?:123){1,3}?){1,2}?){2,3}?y")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharLazyMinMaxZeroToThree());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR(""), 0, EL_STR("")},
                {EL_STR("a"), 0, EL_STR("")},
                {EL_STR("aa"), 0, EL_STR("")},
                {EL_STR("aaa"), 0, EL_STR("")},
                {EL_STR("aaaa"), 0, EL_STR("")},
                {EL_STR("ba"), 0, EL_STR("")},
                {EL_STR("😀"), 0, EL_STR("")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }

        WITH_CONTEXT(compileSingleCharLazyMinMaxOneToThree());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("a"), 0, EL_STR("a")},
                {EL_STR("aa"), 0, EL_STR("a")},
                {EL_STR("aaa"), 0, EL_STR("a")},
                {EL_STR("aaaa"), 0, EL_STR("a")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("ba"),
                EL_STR("😀"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharLazyMinMaxZeroToThree());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("x"), 0, EL_STR("x")},
                {EL_STR("xa"), 0, EL_STR("x")},
                {EL_STR("xaa"), 0, EL_STR("x")},
                {EL_STR("xaaa"), 0, EL_STR("x")},
                {EL_STR("xaaaa"), 0, EL_STR("x")},
                {EL_STR("xba"), 0, EL_STR("x")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("y"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharLazyMinMaxOneToThreePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaaaa"), 0, EL_STR("xaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("xa"),
                EL_STR("y"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixGroupLazyMinMaxPostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xababy"), 0, EL_STR("xababy")},
                {EL_STR("xabababy"), 0, EL_STR("xabababy")},
                {EL_STR("xababababy"), 0, EL_STR("xababababy")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("xy"),
                EL_STR("xaby"),
                EL_STR("xababab"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compileNestedGroupsLazyMinMax());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaxyz123axyz123y"), 0, EL_STR("xaxyz123axyz123y")},
                {EL_STR("xaxyz123abxyz123xyz123123aabbxyz123123y"), 0,
                    EL_STR("xaxyz123abxyz123xyz123123aabbxyz123123y")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileSingleCharLazyMinMaxZeroToThree());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("a"),
                EL_STR("aa"),
                EL_STR("aaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("aaaa"),
                EL_STR("b"),
                EL_STR("ab"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compileSingleCharLazyMinMaxOneToThree());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("a"),
                EL_STR("aa"),
                EL_STR("aaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("aaaa"),
                EL_STR("b"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharLazyMinMaxOneToThreePostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xaa"),
                EL_STR("xaaa"),
                EL_STR("xaaaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("x"),
                EL_STR("xa"),
                EL_STR("xaaaaa"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compilePrefixSingleCharLazyMinMaxOneToThreePostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaaaaa"), 2, EL_STR("xaa")},
            {EL_STR("zzxaaaa"), 2, EL_STR("xaa")},
            {EL_STR("zzxaaa"), 2, EL_STR("xaa")},
            {EL_STR("zzxaa"), 2, EL_STR("xaa")},
            {EL_STR("xaa"), 0, EL_STR("xaa")},
            {EL_STR("xaaaa"), 0, EL_STR("xaa")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("xa"),
            EL_STR("y"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compilePrefixSingleCharLazyMinMaxOneToThreePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0003 'xaa'",
            "Match 02:",
            "00: 0006-0009 'xaa'",
            "Match 03:",
            "00: 0010-0013 'xaa'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xaaaa xaa xaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xaaaa xaa xaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testCollectAll() {
        WITH_CONTEXT(compilePrefixSingleCharLazyMinMaxOneToThreePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0003 'xaa'",
            "Match 02:",
            "00: 0006-0009 'xaa'",
            "Match 03:",
            "00: 0010-0013 'xaa'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xaaaa xaa xaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xaaaa xaa xaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compilePrefixSingleCharLazyMinMaxOneToThreePostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR("xaaaa"), EL_STR(""), EL_STR("aa")},
            {EL_STR("xaaaa"), EL_STR("<x>"), EL_STR("<x>aa")},
            {EL_STR("xaaaa xa xaa"), EL_STR("<x>"), EL_STR("<x>aa xa <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
