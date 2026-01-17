// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Captures)
class RegExCaptureGroupTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(requireCompile(EL_STR("(a)(b(c))")));

        WITH_CONTEXT(requireMatch(EL_STR("abc")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0003 'abc'",
            "01: 0000-0001 'a'",
            "02: 0001-0003 'bc'",
            "03: 0002-0003 'c'",
        }));

        WITH_CONTEXT(requireMatch(EL_STR("abcd")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0003 'abc'",
            "01: 0000-0001 'a'",
            "02: 0001-0003 'bc'",
            "03: 0002-0003 'c'",
        }));
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(requireCompile(EL_STR("(a)(b(c))")));

        WITH_CONTEXT(requireFullMatch(EL_STR("abc")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0003 'abc'",
            "01: 0000-0001 'a'",
            "02: 0001-0003 'bc'",
            "03: 0002-0003 'c'",
        }));

        WITH_CONTEXT(requireNoFullMatch(EL_STR("abcd")));
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(requireCompile(EL_STR("(a)(b(c))")));

        WITH_CONTEXT(requireFindFirst(EL_STR("...abc...")));
        WITH_CONTEXT(requireGroups({
            "00: 0003-0006 'abc'",
            "01: 0003-0004 'a'",
            "02: 0004-0006 'bc'",
            "03: 0005-0006 'c'",
        }));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(requireCompile(EL_STR("(a)b")));

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0002 'ab'",
            "01: 0000-0001 'a'",
            "Match 02:",
            "00: 0003-0005 'ab'",
            "01: 0003-0004 'a'",
        };

        WITH_CONTEXT(requireFindAll(EL_STR("ab ab")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testCollectAll() {
        WITH_CONTEXT(requireCompile(EL_STR("(a)b")));

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0002 'ab'",
            "01: 0000-0001 'a'",
            "Match 02:",
            "00: 0003-0005 'ab'",
            "01: 0003-0004 'a'",
        };

        WITH_CONTEXT(requireCollectAll(EL_STR("ab ab")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(requireCompile(EL_STR("(a)(b(c))")));

        const auto testCases = ReplaceTestCases{
            {EL_STR("abc"), EL_STR("{1}-{2}-{3}"), EL_STR("a-bc-c")},
            {EL_STR("...abc..."), EL_STR("[{0}]"), EL_STR("...[abc]...")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }

    void testOptionalGroup() {
        WITH_CONTEXT(requireCompile(EL_STR("a(b)?c")));

        WITH_CONTEXT(requireMatch(EL_STR("abc")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0003 'abc'",
            "01: 0001-0002 'b'",
        }));

        WITH_CONTEXT(requireMatch(EL_STR("ac")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0002 'ac'",
            "01: 0000-0000 ''", // non-participating group
        }));
    }

    void testRepeatedGroup() {
        WITH_CONTEXT(requireCompile(EL_STR("(a)*b")));

        WITH_CONTEXT(requireMatch(EL_STR("aaab")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0004 'aaab'",
            "01: 0002-0003 'a'", // last capture
        }));

        WITH_CONTEXT(requireMatch(EL_STR("b")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0001 'b'",
            "01: 0000-0000 ''",
        }));
    }

    void testNestedRepeatedGroup() {
        WITH_CONTEXT(requireCompile(EL_STR("(a(b))*")));

        WITH_CONTEXT(requireMatch(EL_STR("abab")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0004 'abab'",
            "01: 0002-0004 'ab'",
            "02: 0003-0004 'b'",
        }));
    }

    void testNamedGroup() {
        WITH_CONTEXT(requireCompile(EL_STR("(?<first>a)(?<second>b)")));

        WITH_CONTEXT(requireMatch(EL_STR("ab")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0002 'ab'",
            "01: 0000-0001 'a'",
            "02: 0001-0002 'b'",
        }));

        const auto testCases = ReplaceTestCases{
            {EL_STR("ab"), EL_STR("{first}-{second}"), EL_STR("a-b")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }

    void testNamedGroupAltSyntax() {
        // Test alternative syntax for named groups
        WITH_CONTEXT(requireCompile(EL_STR("(?'first'a)(?P<second>b)")));

        WITH_CONTEXT(requireMatch(EL_STR("ab")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0002 'ab'",
            "01: 0000-0001 'a'",
            "02: 0001-0002 'b'",
        }));

        const auto testCases = ReplaceTestCases{
            {EL_STR("ab"), EL_STR("{first}-{second}"), EL_STR("a-b")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }

    void testComplexNesting() {
        WITH_CONTEXT(requireCompile(EL_STR("((a)(b))((c)(d))")));

        WITH_CONTEXT(requireMatch(EL_STR("abcd")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0004 'abcd'",
            "01: 0000-0002 'ab'",
            "02: 0000-0001 'a'",
            "03: 0001-0002 'b'",
            "04: 0002-0004 'cd'",
            "05: 0002-0003 'c'",
            "06: 0003-0004 'd'",
        }));
    }

    void testDeepNesting() {
        WITH_CONTEXT(requireCompile(EL_STR("(a(b(c(d))))")));

        WITH_CONTEXT(requireMatch(EL_STR("abcd")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0004 'abcd'",
            "01: 0000-0004 'abcd'",
            "02: 0001-0004 'bcd'",
            "03: 0002-0004 'cd'",
            "04: 0003-0004 'd'",
        }));
    }
};
