// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Quantifiers Greedy)
class RegExGreedyExactQuantifierTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compileSingleCharExact() {
        WITH_CONTEXT(requireCompile(EL_STR("a{3}")));
    }

    void compilePrefixSingleCharExact() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{2}")));
    }

    void compilePrefixSingleCharExactPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("xa{2}y")));
    }

    void compilePrefixGroupExactPostfix() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:xxx){2}y")));
    }

    void compileNestedGroupsExact() {
        WITH_CONTEXT(requireCompile(EL_STR("x(?:a{2}b{2}(?:xyz){2}){2}y")));
    }

    TESTED_TARGETS(match)
    void testMatch() {
        WITH_CONTEXT(compileSingleCharExact());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("aaa"), 0, EL_STR("aaa")},
                {EL_STR("aaaa"), 0, EL_STR("aaa")},
                {EL_STR("aaab"), 0, EL_STR("aaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("aa"),
                EL_STR("baa"),
                EL_STR("😀"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharExact());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaa"), 0, EL_STR("xaa")},
                {EL_STR("xaaaa"), 0, EL_STR("xaa")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("x"),
                EL_STR("xa"),
                EL_STR("ya"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharExactPostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaay"), 0, EL_STR("xaay")},
                {EL_STR("xaayx"), 0, EL_STR("xaay")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("xay"),
                EL_STR("xaa"),
                EL_STR("yaay"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixGroupExactPostfix());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xxxxxxxy"), 0, EL_STR("xxxxxxxy")},
                {EL_STR("xxxxxxxyzzz"), 0, EL_STR("xxxxxxxy")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("xxxxy"),
                EL_STR("x"),
                EL_STR("xxxy"),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        WITH_CONTEXT(compileNestedGroupsExact());
        {
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaabbxyzxyzaabbxyzxyzy"), 0, EL_STR("xaabbxyzxyzaabbxyzxyzy")},
                {EL_STR("xaabbxyzxyzaabbxyzxyzyx"), 0, EL_STR("xaabbxyzxyzaabbxyzxyzy")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xaabbxyzxyzy"),
                EL_STR("xxyzxyz"),
                EL_STR("x"),
                EL_STR(""),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        WITH_CONTEXT(compileSingleCharExact());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("aaa"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR(""),
                EL_STR("aa"),
                EL_STR("aaaa"),
                EL_STR("baaa"),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compilePrefixSingleCharExactPostfix());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xaay"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xay"),
                EL_STR("xaayx"),
                EL_STR("xaayy"),
                EL_STR(""),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }

        WITH_CONTEXT(compileNestedGroupsExact());
        {
            const auto matchCases = std::vector<StringView>{
                EL_STR("xaabbxyzxyzaabbxyzxyzy"),
            };
            WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xaabbxyzxyzaabbxyzxyzyx"),
                EL_STR("xaabbxyzxyzy"),
                EL_STR("x"),
                EL_STR(""),
            };
            WITH_CONTEXT(requireNoFullMatch(noMatchCases));
        }
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        WITH_CONTEXT(compilePrefixSingleCharExactPostfix());

        const auto testCases = std::vector<NoCaptureTestCase>{
            {EL_STR("zzxaay"), 2, EL_STR("xaay")},
            {EL_STR("xaay"), 0, EL_STR("xaay")},
            {EL_STR("xaayxaay"), 0, EL_STR("xaay")},
            {EL_STR("😀xaay"), 4, EL_STR("xaay")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(testCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("xay"),
            EL_STR("xaaa"),
            EL_STR("😀"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        WITH_CONTEXT(compilePrefixSingleCharExactPostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0004 'xaay'",
            "Match 02:",
            "00: 0005-0009 'xaay'",
            "Match 03:",
            "00: 0010-0014 'xaay'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("xaay xaay xaay")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireFindAllView(EL_STR("xaay xaay xaay")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("xay"),
            EL_STR("xa"),
            EL_STR("y"),
        };
        WITH_CONTEXT(requireNoFindAll(noMatchCases));
    }

    void testCollectAll() {
        WITH_CONTEXT(compilePrefixSingleCharExactPostfix());

        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0000-0004 'xaay'",
            "Match 02:",
            "00: 0005-0009 'xaay'",
            "Match 03:",
            "00: 0010-0014 'xaay'",
        };
        WITH_CONTEXT(requireCollectAll(EL_STR("xaay xaay xaay")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireCollectAllView(EL_STR("xaay xaay xaay")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
    }

    void testReplace() {
        WITH_CONTEXT(compilePrefixSingleCharExactPostfix());

        const auto testCases = ReplaceTestCases{
            {EL_STR(""), EL_STR(""), EL_STR("")},
            {EL_STR(""), EL_STR("<x>"), EL_STR("")},
            {EL_STR("xaay"), EL_STR(""), EL_STR("")},
            {EL_STR("xaay"), EL_STR("<x>"), EL_STR("<x>")},
            {EL_STR("xaay xaay"), EL_STR("<x>"), EL_STR("<x> <x>")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }

    void testExactQuantifierModifiers() {
        {
            WITH_CONTEXT(requireCompile(EL_STR("xa{2}?y")));
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaay"), 0, EL_STR("xaay")},
                {EL_STR("xaayx"), 0, EL_STR("xaay")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xay"),
                EL_STR("xa"),
                EL_STR("y"),
                EL_STR(""),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }

        {
            WITH_CONTEXT(requireCompile(EL_STR("xa{2}+y")));
            const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("xaay"), 0, EL_STR("xaay")},
                {EL_STR("xaayx"), 0, EL_STR("xaay")},
            };
            WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

            const auto noMatchCases = std::vector<StringView>{
                EL_STR("xay"),
                EL_STR("xa"),
                EL_STR("y"),
                EL_STR(""),
            };
            WITH_CONTEXT(requireNoMatch(noMatchCases));
        }
    }

    void testSingleRepetitionFolding() {
        WITH_CONTEXT(requireCompile(EL_STR("x{1}")));
        const auto foldedLines = diagnostics::Disassembler{regex}.disassemble();

        WITH_CONTEXT(requireCompile(EL_STR("x")));
        const auto directLines = diagnostics::Disassembler{regex}.disassemble();

        REQUIRE_EQUAL(foldedLines, directLines);
    }
};
