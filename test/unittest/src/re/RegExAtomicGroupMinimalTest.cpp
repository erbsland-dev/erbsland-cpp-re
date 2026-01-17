// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


/// Test if atomic groups operations work at a minimal level.
/// No pruning should be performed.
TESTED_TARGETS(RegEx) TAGS(Api AtomicGroup)
class RegExAtomicGroupMinimalTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void compilePattern() {
        WITH_CONTEXT(requireCompile(EL_STR("(?>a)")));
    }

    void testIfAtomicOperationIsInCode() {
        compilePattern();
        const auto lines = diagnostics::Disassembler{regex}.disassemble();
        bool hasStartAtomic = false;
        bool hasStopAtomic = false;
        for (const auto& line : lines) {
            if (line.find("START ATOMIC") != std::string::npos) {
                hasStartAtomic = true;
            }
            if (line.find("STOP ATOMIC") != std::string::npos) {
                hasStopAtomic = true;
            }
        }
        REQUIRE(hasStartAtomic);
        REQUIRE(hasStopAtomic);
    }

    TESTED_TARGETS(match)
    void testMatch() {
        compilePattern();
        const auto matchCases = NoneCapGroupTestCases{
                {EL_STR("a")},
                {EL_STR("abc"), 0, EL_STR("a")},
            };
        WITH_CONTEXT(requireMatchWithNoneCapGroups(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("b"),
            EL_STR("xyz"),
        };
        WITH_CONTEXT(requireNoMatch(noMatchCases));
    }
    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        compilePattern();
        const auto matchCases = std::vector<StringView>{
            EL_STR("a")
        };
        WITH_CONTEXT(requireFullMatchWithNoCaptures(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("abc"),
            EL_STR("b"),
            EL_STR("xyz"),
        };
        WITH_CONTEXT(requireNoFullMatch(noMatchCases));
    }
    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        compilePattern();
        const auto matchCases = NoneCapGroupTestCases{
            {EL_STR("abc"), 0, EL_STR("a")},
            {EL_STR("xyza"), 3, EL_STR("a")},
        };
        WITH_CONTEXT(requireFindFirstNoCaptures(matchCases));

        const auto noMatchCases = std::vector<StringView>{
            EL_STR(""),
            EL_STR("xyz"),
        };
        WITH_CONTEXT(requireNoFindFirst(noMatchCases));
    }
    TESTED_TARGETS(findAll)
    void testFindAll() {
        compilePattern();
        const auto expectedLines = Lines{
            "Match 01:",
            "00: 0003-0004 'a'",
            "Match 02:",
            "00: 0007-0008 'a'",
            "Match 03:",
            "00: 0008-0009 'a'",
        };
        WITH_CONTEXT(requireFindAll(EL_STR("012axyzaa")));
        WITH_CONTEXT(requireLines(matchLines, expectedLines));
        WITH_CONTEXT(requireNoFindAll(EL_STR("0123456789")));
    }
};
