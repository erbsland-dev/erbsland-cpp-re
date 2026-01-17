// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


/// Test if basic nesting of atomic groups is working.
/// No pruning should be performed.
TESTED_TARGETS(RegEx) TAGS(Api AtomicGroup)
class RegExAtomicGroupMinimalNestedTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compilePattern() {
        WITH_CONTEXT(requireCompile(EL_STR("_(?>a(?>b(?>c(?>d(?>e(?>f(?>g(?>h(?>i(?>j)1)2)3)4)5)6)7)8)9)_")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        compilePattern();
        const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("_abcdefghij123456789_")},
                {EL_STR("_abcdefghij123456789_xyz"), 0, EL_STR("_abcdefghij123456789_")},
            };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("_"),
            EL_STR("_a"),
            EL_STR("_ab"),
            EL_STR("_abc"),
            EL_STR("_abcd"),
            EL_STR("_abcde"),
            EL_STR("_abcdef"),
            EL_STR("_abcdefg"),
            EL_STR("_abcdefgh"),
            EL_STR("_abcdefghi"),
            EL_STR("_abcdefghij"),
            EL_STR("_abcdefghij1"),
            EL_STR("_abcdefghij12"),
            EL_STR("_abcdefghij123"),
            EL_STR("_abcdefghij1234"),
            EL_STR("_abcdefghij12345"),
            EL_STR("_abcdefghij123456"),
            EL_STR("_abcdefghij1234567"),
            EL_STR("_abcdefghij12345689"),
            EL_STR("_!bcdefghij12345689_"),
            EL_STR("_a!cdefghij12345689_"),
            EL_STR("_ab!defghij12345689_"),
            EL_STR("_abc!efghij12345689_"),
            EL_STR("_abcd!fghij12345689_"),
            EL_STR("_abcde!ghij12345689_"),
            EL_STR("_abcdef!hij12345689_"),
            EL_STR("_abcdefg!ij12345689_"),
            EL_STR("_abcdefgh!j12345689_"),
            EL_STR("_abcdefghi!12345689_"),
            EL_STR("_abcdefghij!2345689_"),
            EL_STR("_abcdefghij1!345689_"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }
    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        compilePattern();
        const auto matchCases = std::vector<StringView>{
            {EL_STR("_abcdefghij123456789_")},
        };
        WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));
    }
    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        compilePattern();
        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR("_abcdefghij123456789_"), 0, EL_STR("_abcdefghij123456789_")},
            {
                EL_STR("______________________abcdefghij123456789______abcdefghij123456789_"),
                21,
                EL_STR("_abcdefghij123456789_")
            },
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("__ab_abc_abcd_abcdef_abcdefghij123456789"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }
    TESTED_TARGETS(findAll)
    void testFindAll() {
        compilePattern();
        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0021-0042 '_abcdefghij123456789_'",
            "Match 02:",
            "00: 0046-0067 '_abcdefghij123456789_'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("______________________abcdefghij123456789______abcdefghij123456789_")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireNoFindAll(EL_STR("______________________abcdefghi!123456789______abcdefghi!123456789_")));
    }
};
