// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Greedy)
class RegExGreedyRangeQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharMinMaxZeroToThree() {
        WITH_CONTEXT(requireCompile(EL_STR("a{0,3}")));
    }

    void compileSingleCharMinMaxOneToThree() {
        WITH_CONTEXT(requireCompile(EL_STR("a{1,3}")));
    }

    void compilePrefixSingleCharMinMaxZeroToThree() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{0,3}")));
    }

    void compilePrefixSingleCharMinMaxOneToThreePostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{1,3}a")));
    }

    void compilePrefixGroupMinMaxPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:ab){2,4}y")));
    }

    void compileNestedGroupsMinMax() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:a{1,2}b{0,2}(?:xyz(?:123){1,3}){1,2}){2,3}y")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharMinMaxZeroToThree());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR(""), 0, EL_STR("")},
                {EL_STR("a"), 0, EL_STR("a")},
                {EL_STR("aa"), 0, EL_STR("aa")},
                {EL_STR("aaa"), 0, EL_STR("aaa")},
                {EL_STR("aaaa"), 0, EL_STR("aaa")},
                {EL_STR("ba"), 0, EL_STR("")},
                {EL_STR("😀"), 0, EL_STR("")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }

        WITH_CONTEXT(compileSingleCharMinMaxOneToThree());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("a"), 0, EL_STR("a")},
                {EL_STR("aa"), 0, EL_STR("aa")},
                {EL_STR("aaa"), 0, EL_STR("aaa")},
                {EL_STR("aaaa"), 0, EL_STR("aaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("ba"),
                EL_STR("😀"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharMinMaxZeroToThree());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("x"), 0, EL_STR("x")},
                {EL_STR("xa"), 0, EL_STR("xa")},
                {EL_STR("xaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaa"), 0, EL_STR("xaaa")},
                {EL_STR("xaaaa"), 0, EL_STR("xaaa")},
                {EL_STR("xba"), 0, EL_STR("x")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("y"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharMinMaxOneToThreePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaa"), 0, EL_STR("xaaa")},
                {EL_STR("xaaaa"), 0, EL_STR("xaaaa")},
                {EL_STR("xaaaaa"), 0, EL_STR("xaaaa")},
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

        WITH_CONTEXT(compilePrefixGroupMinMaxPostfix());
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

        WITH_CONTEXT(compileNestedGroupsMinMax());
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
        WITH_CONTEXT(compileSingleCharMinMaxZeroToThree());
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

        WITH_CONTEXT(compileSingleCharMinMaxOneToThree());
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

        WITH_CONTEXT(compilePrefixSingleCharMinMaxOneToThreePostfix());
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

        WITH_CONTEXT(compilePrefixGroupMinMaxPostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xababy"),
                EL_STR("xabababy"),
                EL_STR("xababababy"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compilePrefixSingleCharMinMaxOneToThreePostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaaaaa"), 2, EL_STR("xaaaa")},
            {EL_STR("zzxaaaa"), 2, EL_STR("xaaaa")},
            {EL_STR("zzxaaa"), 2, EL_STR("xaaa")},
            {EL_STR("zzxaa"), 2, EL_STR("xaa")},
            {EL_STR("xaaaa"), 0, EL_STR("xaaaa")},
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
        WITH_CONTEXT(compilePrefixSingleCharMinMaxOneToThreePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0005 'xaaaa'",
            "Match 02:",
            "00: 0006-0009 'xaa'",
            "Match 03:",
            "00: 0010-0014 'xaaa'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xaaaa xaa xaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xaaaa xaa xaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testCollectAll() {
        WITH_CONTEXT(compilePrefixSingleCharMinMaxOneToThreePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0005 'xaaaa'",
            "Match 02:",
            "00: 0006-0009 'xaa'",
            "Match 03:",
            "00: 0010-0014 'xaaa'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xaaaa xaa xaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xaaaa xaa xaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compilePrefixSingleCharMinMaxOneToThreePostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("xaaaa"), EL_STR(""), EL_STR("")},
            {EL_STR("xaaaa"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("xaaaa xa xaa xaaa"), EL_STR("<x>"), EL_STR("<x> xa <x> <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
