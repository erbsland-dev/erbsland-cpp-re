// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Lazy)
class RegExLazyStarQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharLazyZeroOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("a*?")));
    }

    void compilePrefixSingleCharLazyZeroOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("xa*?")));
    }

    void compilePrefixSingleCharLazyZeroOrMorePostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("xa*?a")));
    }

    void compilePrefixGroupLazyZeroOrMorePostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:ab)*?y")));
    }

    void compileNestedGroupsLazyZeroOrMore() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:a*?b*?c(?:xyz(?:123)*?)*?)*?y")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharLazyZeroOrMore());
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

        WITH_CONTEXT(compilePrefixSingleCharLazyZeroOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("x"), 0, EL_STR("x")},
                {EL_STR("xa"), 0, EL_STR("x")},
                {EL_STR("xaa"), 0, EL_STR("x")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("y"),
                EL_STR("ax"),
                EL_STR("a"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharLazyZeroOrMorePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xa"), 0, EL_STR("xa")},
                {EL_STR("xaa"), 0, EL_STR("xa")},
                {EL_STR("xaaa"), 0, EL_STR("xa")},
                {EL_STR("xaaaa"), 0, EL_STR("xa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("😀xaa"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixGroupLazyZeroOrMorePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xy"), 0, EL_STR("xy")},
                {EL_STR("xaby"), 0, EL_STR("xaby")},
                {EL_STR("xabababy"), 0, EL_STR("xabababy")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("a"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compileNestedGroupsLazyZeroOrMore());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xy"), 0, EL_STR("xy")},
                {EL_STR("xcy"), 0, EL_STR("xcy")},
                {EL_STR("xccy"), 0, EL_STR("xccy")},
                {EL_STR("xcccy"), 0, EL_STR("xcccy")},
                {EL_STR("xaaabbbcxyz123123xyzy"), 0, EL_STR("xaaabbbcxyz123123xyzy")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("y"),
                EL_STR("a"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileSingleCharLazyZeroOrMore());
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
                EL_STR("aab"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharLazyZeroOrMorePostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xa"),
                EL_STR("xaa"),
                EL_STR("xaaaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("x"),
                EL_STR("xaaaab"),
                EL_STR(""),
                EL_STR("a"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compilePrefixSingleCharLazyZeroOrMorePostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaaa"), 2, EL_STR("xa")},
            {EL_STR("zzxa"), 2, EL_STR("xa")},
            {EL_STR("xa"), 0, EL_STR("xa")},
            {EL_STR("xaaaa"), 0, EL_STR("xa")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("y"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compilePrefixSingleCharLazyZeroOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0002 'xa'",
            "Match 02:",
            "00: 0005-0007 'xa'",
            "Match 03:",
            "00: 0008-0010 'xa'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xaaa xa xaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xaaa xa xaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("x"),
            EL_STR("y"),
            EL_STR("a"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testCollectAll() {
        WITH_CONTEXT(compilePrefixSingleCharLazyZeroOrMorePostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0002 'xa'",
            "Match 02:",
            "00: 0005-0007 'xa'",
            "Match 03:",
            "00: 0008-0010 'xa'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xaaa xa xaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xaaa xa xaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compilePrefixSingleCharLazyZeroOrMorePostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("xaaa"), EL_STR(""), EL_STR("aa")},
            {EL_STR("xaaa"), EL_STR("<x>"), EL_STR("<x>aa")},
            {EL_STR("xaaa xa xaa"), EL_STR("<x>"), EL_STR("<x>aa <x> <x>a")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
