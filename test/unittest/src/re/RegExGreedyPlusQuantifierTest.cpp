// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Greedy)
class RegExGreedyPlusQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharOneOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a+")));
    }

    void compilePrefixSingleCharOneOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("xa+")));
    }

    void compilePrefixSingleCharOneOrMorePostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("xa+a")));
    }

    void compilePrefixGroupOneOrMorePostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:ab)+y")));
    }

    void compileNestedGroupsOneOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:a+b+(?:xyz(?:123)+)+)+y")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharOneOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("a"), 0, EL_STR("a")},
                {EL_STR("aa"), 0, EL_STR("aa")},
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

        WITH_CONTEXT(compilePrefixSingleCharOneOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xa"), 0, EL_STR("xa")},
                {EL_STR("xaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaa"), 0, EL_STR("xaaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("ax"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharOneOrMorePostfix());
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
                EL_STR("😀xaa"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixGroupOneOrMorePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaby"), 0, EL_STR("xaby")},
                {EL_STR("xabababy"), 0, EL_STR("xabababy")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("xy"),
                EL_STR("xay"),
                EL_STR("xab"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compileNestedGroupsOneOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xabxyz123y"), 0, EL_STR("xabxyz123y")},
                {EL_STR("xaabxyz123xyz123123y"), 0, EL_STR("xaabxyz123xyz123123y")},
                {EL_STR("xaabxyz123abbxyz123123y"), 0, EL_STR("xaabxyz123abbxyz123123y")},
                {EL_STR("xabxyz123abxyz123abxyz123y"), 0, EL_STR("xabxyz123abxyz123abxyz123y")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xy"),
                EL_STR("xaby"),
                EL_STR("xxyz123y"),
                EL_STR(""),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileSingleCharOneOrMore());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("a"),
                EL_STR("aa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("b"),
                EL_STR("ab"),
                EL_STR("😀"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharOneOrMorePostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xaa"),
                EL_STR("xaaa"),
                EL_STR("xaaaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xa"),
                EL_STR("x"),
                EL_STR("xaaaab"),
                EL_STR(""),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixGroupOneOrMorePostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xaby"),
                EL_STR("xabababy"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("xy"),
                EL_STR("xab"),
                EL_STR("xabay"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compilePrefixSingleCharOneOrMorePostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaaaa"), 2, EL_STR("xaaaa")},
            {EL_STR("zzxaaa"), 2, EL_STR("xaaa")},
            {EL_STR("zzxaa"), 2, EL_STR("xaa")},
            {EL_STR("xaa"), 0, EL_STR("xaa")},
            {EL_STR("xaaaa"), 0, EL_STR("xaaaa")},
            {EL_STR("😀xaaa"), 4, EL_STR("xaaa")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("y"),
            EL_STR("😀"),
            EL_STR("xa"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compilePrefixSingleCharOneOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0004 'xaaa'",
            "Match 02:",
            "00: 0005-0008 'xaa'",
            "Match 03:",
            "00: 0009-0014 'xaaaa'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xaaa xaa xaaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xaaa xaa xaaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("y"),
            EL_STR("xa"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testCollectAll() {
        WITH_CONTEXT(compilePrefixSingleCharOneOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0004 'xaaa'",
            "Match 02:",
            "00: 0005-0008 'xaa'",
            "Match 03:",
            "00: 0009-0014 'xaaaa'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xaaa xaa xaaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xaaa xaa xaaaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compilePrefixSingleCharOneOrMorePostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("xaaa"), EL_STR(""), EL_STR("")},
            {EL_STR("xaaa"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("xaaa xa xaa"), EL_STR("<x>"), EL_STR("<x> xa <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
