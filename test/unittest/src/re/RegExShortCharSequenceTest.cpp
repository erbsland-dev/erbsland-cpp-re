// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api CharSequences)
class RegExShortCharSequenceTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileShortSequence() {
        // short ASCII sequence -> CHAR operations
        WITH_CONTEXT(requireCompile(EL_STR("abc")));
    }

    void compileShortSequenceCaseInsensitive() {
        WITH_CONTEXT(requireCompile(EL_STR("(?i)abc")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileShortSequence());

        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR("abc"), 0, EL_STR("abc")},
            {EL_STR("abcdef"), 0, EL_STR("abc")},
            {EL_STR("abc😀"), 0, EL_STR("abc")},
        };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("ab"),
            EL_STR("ABC"),
            EL_STR("abC"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }

    void testMatchCaseInsensitive() {
        WITH_CONTEXT(compileShortSequenceCaseInsensitive());

        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR("abc"), 0, EL_STR("abc")},
            {EL_STR("abcdef"), 0, EL_STR("abc")},
            {EL_STR("abc😀"), 0, EL_STR("abc")},
            {EL_STR("ABC"), 0, EL_STR("ABC")},
            {EL_STR("ABCDEF"), 0, EL_STR("ABC")},
            {EL_STR("ABC😀"), 0, EL_STR("ABC")},
            {EL_STR("aBcD"), 0, EL_STR("aBc")},
        };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("A"),
            EL_STR("aB"),
            EL_STR("xbc"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileShortSequence());

        const auto matchCases = std::vector<StringView>{
            EL_STR("abc"),
        };
        WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("ab"),
            EL_STR("ABC"),
            EL_STR("abC"),
            EL_STR("xyz"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFullMatch(noMatchCases));
    }

    void testFullMatchCaseInsensitive() {
        WITH_CONTEXT(compileShortSequenceCaseInsensitive());

        const auto matchCases = std::vector<StringView>{
            EL_STR("abc"),
            EL_STR("ABC"),
            EL_STR("abC"),
            EL_STR("aBc"),
            EL_STR("AbC"),
        };
        WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("ab"),
            EL_STR("xyz"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFullMatch(noMatchCases));
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compileShortSequence());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("abc"), 0, EL_STR("abc")},
            {EL_STR("abcdef"), 0, EL_STR("abc")},
            {EL_STR("aabc"), 1, EL_STR("abc")},
            {EL_STR("ababc"), 2, EL_STR("abc")},
            {EL_STR("abababcbcabc"), 4, EL_STR("abc")},
            {EL_STR("😀abc"), 4, EL_STR("abc")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("ab"),
            EL_STR("abababbc"),
            EL_STR("ABC"),
            EL_STR("abABC"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    void testFindFirstCaseInsensitive() {
        WITH_CONTEXT(compileShortSequenceCaseInsensitive());

        const auto testCases = std::vector<NoCaptureTestCase>{
                {EL_STR("abc"), 0, EL_STR("abc")},
                {EL_STR("ABC"), 0, EL_STR("ABC")},
                {EL_STR("aBc"), 0, EL_STR("aBc")},
                {EL_STR("abcdef"), 0, EL_STR("abc")},
                {EL_STR("Abcdef"), 0, EL_STR("Abc")},
                {EL_STR("aabc"), 1, EL_STR("abc")},
                {EL_STR("AABC"), 1, EL_STR("ABC")},
                {EL_STR("ababc"), 2, EL_STR("abc")},
                {EL_STR("abababcbcabc"), 4, EL_STR("abc")},
                {EL_STR("😀abc"), 4, EL_STR("abc")},
            };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("ab"),
            EL_STR("abababbc"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compileShortSequence());

        const auto expectedLines1 = Lines{
            "Match 01:",
            "00: 0000-0003 'abc'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("abc")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines1));
        WITH_CONTEXT(requireFindAllView(EL_STR("abc")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines1));

        const auto expectedLines2 = Lines{
            "Match 01:",
            "00: 0004-0007 'abc'",
            "Match 02:",
            "00: 0010-0013 'abc'",
            "Match 03:",
            "00: 0019-0022 'abc'",
            "Match 04:",
            "00: 0026-0029 'abc'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("😀abcdefabcababababc😀abc xyz")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines2));
        WITH_CONTEXT(requireFindAllView(EL_STR("😀abcdefabcababababc😀abc xyz")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines2));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("ab"),
            EL_STR("abababbc"),
            EL_STR("abCaBCABC"),
            EL_STR("😀abbacbaabac"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testCollectAll() {
        WITH_CONTEXT(compileShortSequence());

        const auto expectedLines1 = Lines{
            "Match 01:",
            "00: 0000-0003 'abc'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("abc")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines1));
        WITH_CONTEXT(requireCollectAllView(EL_STR("abc")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines1));

        const auto expectedLines2 = Lines{
            "Match 01:",
            "00: 0004-0007 'abc'",
            "Match 02:",
            "00: 0010-0013 'abc'",
            "Match 03:",
            "00: 0019-0022 'abc'",
            "Match 04:",
            "00: 0026-0029 'abc'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("😀abcdefabcababababc😀abc xyz")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines2));
        WITH_CONTEXT(requireCollectAllView(EL_STR("😀abcdefabcababababc😀abc xyz")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines2));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("a"),
            EL_STR("ab"),
            EL_STR("abababbc"),
            EL_STR("abCaBCABC"),
            EL_STR("😀abbacbaabac"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testReplace() {
        WITH_CONTEXT(compileShortSequence());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("abc"), EL_STR(""), EL_STR("")},
            {EL_STR("abc"), EL_STR("<x>"), EL_STR("<x>")},
            {
                EL_STR("😀abcdefabcababababc😀abc xyz"),
                EL_STR(""),
                EL_STR("😀defababab😀 xyz")
            },
            {
                EL_STR("😀abcdefabcababababc😀abc xyz"),
                EL_STR("<x>"),
                EL_STR("😀<x>def<x>ababab<x>😀<x> xyz")
            },
            {
                EL_STR("😀abcdefabcababababc😀abc xyz"),
                EL_STR("<😆→>"),
                EL_STR("😀<😆→>def<😆→>ababab<😆→>😀<😆→> xyz")
            },
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }
};
