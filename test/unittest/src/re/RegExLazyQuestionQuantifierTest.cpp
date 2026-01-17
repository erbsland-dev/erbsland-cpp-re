// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Lazy)
class RegExLazyQuestionQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharLazyOptional() {
        WITH_CONTEXT(requireCompile(EL_STR("a??")));
    }

    void compilePrefixSingleCharLazyOptional() {
        WITH_CONTEXT(requireCompile(EL_STR("xa??")));
    }

    void compilePrefixSingleCharLazyOptionalPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("xa??a")));
    }

    void compilePrefixGroupLazyOptionalPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:ab)??y")));
    }

    void compileNestedGroupsLazyOptional() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:a??b??(?:xyz(?:123)??)??)??y")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharLazyOptional());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR(""), 0, EL_STR("")},
                {EL_STR("a"), 0, EL_STR("")},
                {EL_STR("aa"), 0, EL_STR("")},
                {EL_STR("ba"), 0, EL_STR("")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharLazyOptional());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("x"), 0, EL_STR("x")},
                {EL_STR("xa"), 0, EL_STR("x")},
                {EL_STR("xaa"), 0, EL_STR("x")},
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

        WITH_CONTEXT(compilePrefixSingleCharLazyOptionalPostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xa"), 0, EL_STR("xa")},
                {EL_STR("xaa"), 0, EL_STR("xa")},
                {EL_STR("xaaa"), 0, EL_STR("xa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("zaa"),
                EL_STR("😀xaa"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixGroupLazyOptionalPostfix());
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
                EL_STR("xa"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compileNestedGroupsLazyOptional());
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
        WITH_CONTEXT(compileSingleCharLazyOptional());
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

        WITH_CONTEXT(compilePrefixSingleCharLazyOptionalPostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xa"),
                EL_STR("xaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("x"),
                EL_STR("xaaa"),
                EL_STR(""),
                EL_STR("a"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compilePrefixSingleCharLazyOptionalPostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaa"), 2, EL_STR("xa")},
            {EL_STR("zzxa"), 2, EL_STR("xa")},
            {EL_STR("xa"), 0, EL_STR("xa")},
            {EL_STR("xaa"), 0, EL_STR("xa")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("y"),
            EL_STR("zaa"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compilePrefixSingleCharLazyOptionalPostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0002 'xa'",
            "Match 02:",
            "00: 0004-0006 'xa'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xaa xaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xaa xaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("y"),
            EL_STR("zaa"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testCollectAll() {
        WITH_CONTEXT(compilePrefixSingleCharLazyOptionalPostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0002 'xa'",
            "Match 02:",
            "00: 0004-0006 'xa'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xaa xaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xaa xaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compilePrefixSingleCharLazyOptionalPostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR("xaa"), EL_STR(""), EL_STR("a")},
            {EL_STR("xaa"), EL_STR("<x>"), EL_STR("<x>a")},
            {EL_STR("xaa xaa"), EL_STR("<x>"), EL_STR("<x>a <x>a")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
