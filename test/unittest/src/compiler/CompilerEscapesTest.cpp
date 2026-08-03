// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "CompilerBase.hpp"

TESTED_TARGETS(Compiler)
TAGS(Compilation)
class CompilerEscapesTest final : public UNITTEST_SUBCLASS(CompilerBase) {
public:
    void testEscapeSequencesForChars() {
        // regular escapes
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\n\r\t\u2192\u{1f600}\a\e\f)")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                ".section &sequence",
                "$0000: .data $00000A",
                "$0001: .data $00000D",
                "$0002: .data $000009",
                "$0003: .data \"→😀\"",
                "$0005: .data $000007",
                "$0006: .data $00001B",
                "$0007: .data $00000C",
                ".section &program",
                "$0000: SEQUENCE $0000, $08",
                "$0001: MATCH",
            }));
        // legacy negated newline
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\N)")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: NOT CHAR $00000A",
                "$0001: MATCH",
            }));
    }

    void testEscapeSequencesUnicodeCategories() {
        // Unicode category, outside character class
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\p{C}\p{Nl})")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: CATEGORY &Other",
                "$0001: CATEGORY &LetterNumber",
                "$0002: MATCH",
            }));
        // Negated Unicode categories.
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\P{C}\P{Nl})")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: NOT CATEGORY &Other",
                "$0001: NOT CATEGORY &LetterNumber",
                "$0002: MATCH",
            }));
    }

    void testEscapeSequencesWordSpaceDigit() {
        // default is Unicode
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\w\s\d)")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: CATEGORY &WordUnicode",
                "$0001: CATEGORY &SpaceUnicode",
                "$0002: CATEGORY &DigitUnicode",
                "$0003: MATCH",
            }));
        // ascii
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\w\s\d)"), GroupFlag::Ascii));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: CATEGORY &WordAscii",
                "$0001: CATEGORY &SpaceAscii",
                "$0002: CATEGORY &DigitAscii",
                "$0003: MATCH",
            }));
        // Unicode DotAll
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\w\s\d)"), GroupFlag::DotAll));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: CATEGORY &WordUnicode",
                "$0001: CATEGORY &SpaceUnicodeDotAll",
                "$0002: CATEGORY &DigitUnicode",
                "$0003: MATCH",
            }));
        // Ascii DotAll
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\w\s\d)"), GroupFlags(GroupFlag::DotAll, GroupFlag::Ascii)));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: CATEGORY &WordAscii",
                "$0001: CATEGORY &SpaceAsciiDotAll",
                "$0002: CATEGORY &DigitAscii",
                "$0003: MATCH",
            }));
    }

    void testEscapeSequencesWordSpaceDigitNegated() {
        // default is Unicode
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\W\S\D)")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: NOT CATEGORY &WordUnicode",
                "$0001: NOT CATEGORY &SpaceUnicode",
                "$0002: NOT CATEGORY &DigitUnicode",
                "$0003: MATCH",
            }));
        // ascii
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\W\S\D)"), GroupFlag::Ascii));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: NOT CATEGORY &WordAscii",
                "$0001: NOT CATEGORY &SpaceAscii",
                "$0002: NOT CATEGORY &DigitAscii",
                "$0003: MATCH",
            }));
        // Unicode DotAll
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\W\S\D)"), GroupFlag::DotAll));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: NOT CATEGORY &WordUnicode",
                "$0001: NOT CATEGORY &SpaceUnicodeDotAll",
                "$0002: NOT CATEGORY &DigitUnicode",
                "$0003: MATCH",
            }));
        // Ascii DotAll
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\W\S\D)"), GroupFlags(GroupFlag::DotAll, GroupFlag::Ascii)));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: NOT CATEGORY &WordAscii",
                "$0001: NOT CATEGORY &SpaceAsciiDotAll",
                "$0002: NOT CATEGORY &DigitAscii",
                "$0003: MATCH",
            }));
    }

    void testEscapeHorizontalVerticalSpace() {
        // Unicode
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\h\v)")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: CATEGORY &HorizontalSpaceUnicode",
                "$0001: CATEGORY &VerticalSpaceUnicode",
                "$0002: MATCH",
            }));
        // Ascii
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\h\v)"), GroupFlag::Ascii));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: CATEGORY &HorizontalSpaceAscii",
                "$0001: CATEGORY &VerticalSpaceAscii",
                "$0002: MATCH",
            }));
        // Unicode Negated
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\H\V)")));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: NOT CATEGORY &HorizontalSpaceUnicode",
                "$0001: NOT CATEGORY &VerticalSpaceUnicode",
                "$0002: MATCH",
            }));
        // Ascii Negated
        WITH_CONTEXT(compileAndDisassemble(EL_STR(R"(\H\V)"), GroupFlag::Ascii));
        WITH_CONTEXT(requireLines(
            lines,
            Lines{
                "$0000: NOT CATEGORY &HorizontalSpaceAscii",
                "$0001: NOT CATEGORY &VerticalSpaceAscii",
                "$0002: MATCH",
            }));
    }
};
