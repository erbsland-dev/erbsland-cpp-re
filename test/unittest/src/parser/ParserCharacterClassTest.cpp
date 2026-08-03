// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

TESTED_TARGETS(Parser)
TAGS(Parsing)
class ParserCharacterClassTest final : public UNITTEST_SUBCLASS(ParserBase) {
public:
    void testBasicLiteralsAndRanges() {
        // Single literal
        WITH_CONTEXT(parseAndTest(
            EL_STR("[a]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([a])",
            }));

        // Simple range
        WITH_CONTEXT(parseAndTest(
            EL_STR("[a-z]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([a-z])",
            }));

        // Invalid range order (start > end) -> error
        parser = Parser{EL_STR("[z-a]")};
        REQUIRE_THROWS(node = parser.parse());

        // Leading '-' treated as literal
        WITH_CONTEXT(parseAndTest(
            EL_STR("[-]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([\\u002D])",
            }));

        // Negated class
        WITH_CONTEXT(parseAndTest(
            EL_STR("[^a]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([^a])",
            }));

        // Double '-' inside a range -> error
        parser = Parser{EL_STR("[a--b]")};
        REQUIRE_THROWS(node = parser.parse());

        // Trailing '-' -> error
        parser = Parser{EL_STR("[a-]")};
        REQUIRE_THROWS(node = parser.parse());

        // '-' without preceding literal when content exists (after \d) -> error
        parser = Parser{EL_STR("[\\d-]")};
        REQUIRE_THROWS(node = parser.parse());

        // '^' in the middle -> error
        parser = Parser{EL_STR("[a^]")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testFinalizePendingLiteral() {
        // Pending start literal at class end should be added
        WITH_CONTEXT(parseAndTest(
            EL_STR("[a]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([a])",
            }));
    }

    void testCategoriesAndMerging() {
        // Category-only => CharacterCategory node
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\d]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(DigitUnicode)",
            }));

        // Literal + category => merged into CharacterClass node
        WITH_CONTEXT(parseAndTest(
            EL_STR("[a\\d]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([0-9a*])", // * = Unicode digits
            }));

        // Start literal followed by category should process start literal before range/category (non-throw)
        WITH_CONTEXT(parseAndTest(
            EL_STR("[a\\w]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([0-9A-Z_a-z*])", // * = Unicode letters and digits
            }));
    }

    void testSpaceClasses() {
        // Space class (Unicode)
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\s]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(SpaceUnicode)",
            }));
        // Space class (ASCII)
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\s]"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    CharacterCategory(SpaceAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));
    }

    void testEscapedLiterals() {
        // All literal-escapes are allowed as characters inside a class
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\.\\\\\\^\\$\\|\\{\\}\\(\\)\\[\\]\\+\\*\\?\\ \\\"\\'\\#]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([*])",
            }));
    }

    void testSpecialEscapesAndNumbers() {
        // Special escapes
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\a\\cA\\e\\f\\n\\r\\t]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([*])",
            }));

        // Octal, hex, unicode forms
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\o{141}\\x41\\x{100}\\u0041\\U00000041]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([*])",
            }));
    }

    void testQuotedBlocks() {
        // Quoted literal inside class
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\Qab\\E]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([*])",
            }));

        // Unterminated quoted block
        parser = Parser{EL_STR("[\\Qabc]")};
        REQUIRE_THROWS(node = parser.parse());

        // Unterminated quoted block with unexpected end right after backslash
        parser = Parser{EL_STR("[\\Qabc\\")};
        REQUIRE_THROWS(node = parser.parse());

        // Unexpected end quote without start
        parser = Parser{EL_STR("[\\E]")};
        REQUIRE_THROWS(node = parser.parse());

        // Backslash inside quoted content should be treated as a literal (not ending the block)
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\Qx\\y\\E]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([\\\\x-y])",
            }));
    }

    void testAsciiDigitAndWord() {
        // \d in ASCII mode -> Category Digit
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\d]"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    CharacterCategory(DigitAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));
        // \w in ASCII mode -> Category Word
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\w]"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    CharacterCategory(WordAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));
    }

    void testUnicodeProperty() {
        // Valid property
        WITH_CONTEXT(parseAndTest(
            EL_STR("[\\p{Ll}]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(*)",
            }));
        // Missing '{'
        parser = Parser{EL_STR("[\\p]")};
        REQUIRE_THROWS(node = parser.parse());
        // Unknown property
        parser = Parser{EL_STR("[\\p{unknown}]")};
        REQUIRE_THROWS(node = parser.parse());
        // Invalid character in name
        parser = Parser{EL_STR("[\\p{L-}]")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testNegatedClassesAndAnchorsNotAllowed() {
        // Negated ranges inside class are not allowed
        const std::vector<String> negated = {
            EL_STR("[\\D]"),
            EL_STR("[\\S]"),
            EL_STR("[\\W]"),
            EL_STR("[\\H]"),
            EL_STR("[\\N]"),
            EL_STR("[\\V]"),
            EL_STR("[\\P{Ll}]")};
        for (const auto &pat : negated) {
            runWithContext(
                SOURCE_LOCATION(),
                [&]() {
                    parser = Parser{pat};
                    REQUIRE_THROWS(node = parser.parse());
                },
                [&]() { return std::format("pattern: {}", U8Decoder{pat}.toSafeString()); });
        }
        // Anchors are not allowed in classes
        const std::vector<String> anchors = {
            EL_STR("[\\A]"), EL_STR("[\\z]"), EL_STR("[\\Z]"), EL_STR("[\\b]"), EL_STR("[\\B]")};
        for (const auto &pat : anchors) {
            runWithContext(
                SOURCE_LOCATION(),
                [&]() {
                    parser = Parser{pat};
                    REQUIRE_THROWS(node = parser.parse());
                },
                [&]() { return std::format("pattern: {}", U8Decoder{pat}.toSafeString()); });
        }
    }

    void testUnexpectedEscapeAndEndCases() {
        // Unknown escape
        parser = Parser{EL_STR("[\\y]")};
        REQUIRE_THROWS(node = parser.parse());
        // Unexpected end of pattern in class (open range)
        parser = Parser{EL_STR("[a-")};
        REQUIRE_THROWS(node = parser.parse());
        // Empty class
        parser = Parser{EL_STR("[]")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testRangeMustNotEndWithCategoryOrList() {
        // Open range then \d -> should error: "A range must not end in character class"
        parser = Parser{EL_STR("[a-\\d]")};
        REQUIRE_THROWS(node = parser.parse());
        // Open range then \h (range list) -> should error as well
        parser = Parser{EL_STR("[a-\\h]")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testCaseInsensitiveFoldingAscii() {
        // With case-insensitive flag, ASCII ranges should fold to lower-case
        WITH_CONTEXT(parseAndTest(
            EL_STR("(?i)[A-Z]"),
            {
                "Group(size=1,flags=i)",
                "  Sequence(size=1)",
                "    CharacterClass([a-z])",
            }));

        // Also works for a list of uppercase ASCII literals
        WITH_CONTEXT(parseAndTest(
            EL_STR("(?i)[ABC]"),
            {
                "Group(size=1,flags=i)",
                "  Sequence(size=1)",
                // Adjacent literals are normalized to a range by CharClass normalization
                "    CharacterClass([a-c])",
            }));
    }

    void testCaseInsensitiveFoldingUnicode() {
        // Non-ASCII uppercase umlauts should fold to lowercase with (?i)
        WITH_CONTEXT(parseAndTest(
            EL_STR("(?i)[ÄÖÜ]"),
            {
                "Group(size=1,flags=i)",
                "  Sequence(size=1)",
                "    CharacterClass([\\u00E4\\u00F6\\u00FC])",
            }));

        // And ranges should be normalized to lower-case range
        WITH_CONTEXT(parseAndTest(
            EL_STR("(?i)[Ä-Ü]"),
            {
                "Group(size=1,flags=i)",
                "  Sequence(size=1)",
                "    CharacterClass([\\u00E4-\\u00FC])",
            }));
    }

    void testMismatchedRangeErrors() {
        // Range with mixed case endpoints is accepted in case-sensitive patterns.
        WITH_CONTEXT(parseAndTest(
            EL_STR("[A-z]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([A-z])",
            }));

        // The same range is rejected with the case-insensitive flag,
        // as case folding would change the meaning of the expression.
        parser = Parser{EL_STR("(?i)[A-z]")};
        REQUIRE_THROWS(node = parser.parse());

        // Unicode mismatched ranges should also error (mismatched case, begin < end)
        parser = Parser{EL_STR("(?i)[Ä-ö]")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("(?i)[a-Ü]")};
        REQUIRE_THROWS(node = parser.parse());
    }
};
