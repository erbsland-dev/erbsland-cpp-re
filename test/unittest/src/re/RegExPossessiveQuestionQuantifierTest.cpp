// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Possessive)
class RegExPossessiveQuestionQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharOptional() {
        WITH_CONTEXT(requireCompile(EL_STR("a?+")));
    }

    void compileSingleCharOptionalWithRequiredPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("a?+a")));
    }

    void compileOptionalAmbiguousGroupWithPrefixAndPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:aa|a)?+ay")));
    }

    void testMatchBehaviorDifferenceToGreedy() {
        WITH_CONTEXT(compileSingleCharOptionalWithRequiredPostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("aa"), 0, EL_STR("aa")},
                {EL_STR("aaa"), 0, EL_STR("aa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("a"),
                EL_STR("ba"),
                EL_STR("ab"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compileOptionalAmbiguousGroupWithPrefixAndPostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaaay"), 0, EL_STR("xaaay")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xay"),
                EL_STR("xaay"),
                EL_STR("xaby"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharOptional());
        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR(""), 0, EL_STR("")},
            {EL_STR("a"), 0, EL_STR("a")},
            {EL_STR("aa"), 0, EL_STR("a")},
            {EL_STR("b"), 0, EL_STR("")},
        };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileSingleCharOptionalWithRequiredPostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("aa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("a"),
                EL_STR("aaa"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compileOptionalAmbiguousGroupWithPrefixAndPostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xaaay"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xay"),
                EL_STR("xaay"),
                EL_STR("xaaaay"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compileOptionalAmbiguousGroupWithPrefixAndPostfix());
        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaaay"), 2, EL_STR("xaaay")},
            {EL_STR("xaaay"), 0, EL_STR("xaaay")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR("zzxay"),
            EL_STR("xaay"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    void testReplace() {
        WITH_CONTEXT(compileSingleCharOptionalWithRequiredPostfix());
        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("a"), EL_STR("<x>"), EL_STR("a")},
            {EL_STR("aa"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("aaa aa"), EL_STR("<x>"), EL_STR("<x>a <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
