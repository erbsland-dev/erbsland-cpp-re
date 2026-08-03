// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "CompilerBase.hpp"

TESTED_TARGETS(Compiler)
TAGS(Compilation) class CodeGeneratorSequenceTest final : public UNITTEST_SUBCLASS(CompilerBase) {
public:
    void testLongCharSequence() {
        WITH_CONTEXT(compileAndDisassemble(EL_STR("ElRE")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                ".section &sequence",
                "$0000: .data \"ElRE\"",
                ".section &program",
                "$0000: SEQUENCE $0000, $04",
                "$0001: MATCH",
            }));
        WITH_CONTEXT(compileAndDisassemble(EL_STR("E⒭bsland")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                ".section &sequence",
                "$0000: .data \"E⒭bsland\"",
                ".section &program",
                "$0000: SEQUENCE $0000, $08",
                "$0001: MATCH",
            }));
    }

    void testVeryLongSequence() {
        String veryLongPattern;
        for (int i = 0; i < 300; ++i) {
            veryLongPattern.push_back(static_cast<char8_t>('a'));
        }

        // This should not throw and should generate two SEQUENCE operations.
        WITH_CONTEXT(compileAndDisassemble(veryLongPattern));

        // 255 + 45 = 300
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                ".section &sequence",
                "$0000: .data \"*\"",
                "$00FF: .data \"*\"",
                ".section &program",
                "$0000: SEQUENCE $0000, $ff",
                "$0001: SEQUENCE $00ff, $2d",
                "$0002: MATCH",
            }));
    }

    void testVeryLongCiSequence() {
        String veryLongPattern;
        for (int i = 0; i < 300; ++i) {
            veryLongPattern.push_back(static_cast<char8_t>('a'));
        }

        // This should not throw and should generate two CI SEQUENCE operations.
        WITH_CONTEXT(compileAndDisassemble(veryLongPattern, GroupFlag::IgnoreCase));

        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                ".section &sequence",
                "$0000: .data \"*\"",
                ".section &program",
                "$0000: CI SEQUENCE $0000, $ff",
                "$0001: CI SEQUENCE $00ff, $2d",
                "$0002: MATCH",
            }));
    }
};
