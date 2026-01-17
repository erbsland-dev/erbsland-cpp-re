// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Greedy)
class RegExGreedyQuestionQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharOptional() {
        WITH_CONTEXT(requireCompile(EL_STR("a?")));
    }

    void compilePrefixSingleCharOptional() {
        WITH_CONTEXT(requireCompile(EL_STR("xa?")));
    }

    void compilePrefixSingleCharOptionalPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("xa?y")));
    }

    void compilePrefixGroupOptionalPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:ab)?y")));
    }

    void compileNestedGroupsOptional() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:a?b?(?:xyz(?:123)?)?)?y")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharOptional());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR(""), 0, EL_STR("")},
                {EL_STR("a"), 0, EL_STR("a")},
                {EL_STR("aa"), 0, EL_STR("a")},
                {EL_STR("ba"), 0, EL_STR("")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharOptional());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("x"), 0, EL_STR("x")},
                {EL_STR("xa"), 0, EL_STR("xa")},
                {EL_STR("xaa"), 0, EL_STR("xa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("yx"),
                EL_STR("a"),
                EL_STR("😀"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharOptionalPostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xy"), 0, EL_STR("xy")},
                {EL_STR("xay"), 0, EL_STR("xay")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("xaby"),
                EL_STR("ay"),
                EL_STR("y"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixGroupOptionalPostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xy"), 0, EL_STR("xy")},
                {EL_STR("xaby"), 0, EL_STR("xaby")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("xab"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compileNestedGroupsOptional());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xy"), 0, EL_STR("xy")},
                {EL_STR("xay"), 0, EL_STR("xay")},
                {EL_STR("xby"), 0, EL_STR("xby")},
                {EL_STR("xaby"), 0, EL_STR("xaby")},
                {EL_STR("xxyz123y"), 0, EL_STR("xxyz123y")},
                {EL_STR("xabxyz123y"), 0, EL_STR("xabxyz123y")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("xa"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileSingleCharOptional());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("a"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("aa"),
                EL_STR("b"),
                EL_STR("ab"),
                EL_STR("ba"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixGroupOptionalPostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xy"),
                EL_STR("xaby"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("xa"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compileNestedGroupsOptional());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xy"),
                EL_STR("xay"),
                EL_STR("xby"),
                EL_STR("xaby"),
                EL_STR("xxyz123y"),
                EL_STR("xabxyz123y"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("xa"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compilePrefixSingleCharOptionalPostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxay"), 2, EL_STR("xay")},
            {EL_STR("zzxy"), 2, EL_STR("xy")},
            {EL_STR("xay"), 0, EL_STR("xay")},
            {EL_STR("xy"), 0, EL_STR("xy")},
            {EL_STR("😀xy"), 4, EL_STR("xy")},
            {EL_STR("😀xay"), 4, EL_STR("xay")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("y"),
            EL_STR("xaby"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compilePrefixSingleCharOptionalPostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0003 'xay'",
            "Match 02:",
            "00: 0004-0006 'xy'",
            "Match 03:",
            "00: 0007-0010 'xay'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xay xy xay")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xay xy xay")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testCollectAll() {
        WITH_CONTEXT(compilePrefixSingleCharOptionalPostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0003 'xay'",
            "Match 02:",
            "00: 0004-0006 'xy'",
            "Match 03:",
            "00: 0007-0010 'xay'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xay xy xay")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xay xy xay")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compilePrefixSingleCharOptionalPostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR("xay"), EL_STR(""), EL_STR("")},
            {EL_STR("xay"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("xay xy xay"), EL_STR("<x>"), EL_STR("<x> <x> <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
