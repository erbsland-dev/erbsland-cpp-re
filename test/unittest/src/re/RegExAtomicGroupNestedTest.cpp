// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


/// Test if a nested atomic group works as expected.
TESTED_TARGETS(RegEx) TAGS(Api AtomicGroup)
class RegExAtomicGroupNestedTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void testPattern1() {
        // Inner atomic must block backtracking inside the outer group
        WITH_CONTEXT(requireCompile(EL_STR("^(?>(?>a|ab)c)$")));
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("ac")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("abc"), // critical case.
                EL_STR("xyz"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        // compare with non-atomic variant.
        WITH_CONTEXT(requireCompile(EL_STR("^(?>(?:a|ab)c)$")));
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("ac")},
                {EL_STR("abc")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));
        }
    }

    void testPattern2() {
        // Inner atomic must not wipe outer backtracking states ("don't cut too far")
        WITH_CONTEXT(requireCompile(EL_STR("^(?>(?:a|ab)(?>b|bc)d)$")));
        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR("abd")},
            {EL_STR("abbd")},
        };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("abcd"), // critical case.
            EL_STR("xyz"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }

    void testPattern3() {
        // Inner atomic commits, then the outer alternation must still be tryable if the first branch fails
        WITH_CONTEXT(requireCompile(EL_STR("^(?>(?:a(?>bb|b)c)|ab)$")));
        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR("ab")},
            {EL_STR("abc")},
            {EL_STR("abbc")},
        };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR("ac"),
            EL_STR("abb"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }
};
