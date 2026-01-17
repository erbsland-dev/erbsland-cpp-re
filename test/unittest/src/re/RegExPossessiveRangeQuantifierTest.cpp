// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Possessive)
class RegExPossessiveRangeQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileAmbiguousGroupRangePostfix() {
        // Possessive range quantifier: the quantified expression is ambiguous and must not backtrack.
        WITH_CONTEXT(requireCompile(EL_STR("(?:aa|a){2,3}+aa")));
    }

    void compileAmbiguousGroupRangeWithPrefixAndPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:aa|a){2,3}+aay")));
    }

    void testMatchBehaviorDifferenceToGreedy() {
        // The possessive quantifier must not backtrack inside the quantified section.
        WITH_CONTEXT(compileAmbiguousGroupRangePostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("aaaaaaaa"), 0, EL_STR("aaaaaaaa")},
                {EL_STR("aaaaaaaaa"), 0, EL_STR("aaaaaaaa")},
                {EL_STR("aaaaaaaaaa"), 0, EL_STR("aaaaaaaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("a"),
                EL_STR("aa"),
                EL_STR("aaa"),
                EL_STR("aaaa"),
                EL_STR("aaaaa"),
                EL_STR("aaaaaa"),
                EL_STR("aaaaaaa"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileAmbiguousGroupRangePostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("aaaaaaaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("aaaaaaa"),
                EL_STR("aaaaaaaaa"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compileAmbiguousGroupRangeWithPrefixAndPostfix());
        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaaaaaaaay"), 2, EL_STR("xaaaaaaaay")},
            {EL_STR("xaaaaaaaay"), 0, EL_STR("xaaaaaaaay")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("xaaaaaaay"),
            EL_STR("xaaaaaaaaay"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    void testReplace() {
        WITH_CONTEXT(compileAmbiguousGroupRangeWithPrefixAndPostfix());
        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("xaaaaaaaay"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("xaaaaaaaay xaaaaaaaay"), EL_STR("<x>"), EL_STR("<x> <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
