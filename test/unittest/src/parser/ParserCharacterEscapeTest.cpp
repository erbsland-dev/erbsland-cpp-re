// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

TESTED_TARGETS(Parser)
TAGS(Parsing)
class ParserCharacterEscapeTest final : public UNITTEST_SUBCLASS(ParserBase) {
public:
    struct EscapeTestCase {
        StringView pattern;
        std::string_view expected;
    };
    using EscapeTestCases = std::vector<EscapeTestCase>;

    void testEmbeddedSequence() {
        parseAndTest(
            EL_STR("abc\\.xyz"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterSequence(\"abc.xyz\")",
            });
    }

    void requireUnchanged(const StringView pattern, const std::string_view expected) {
        const auto enclosedPattern = String(EL_STR("abc")) + String(pattern) + String(EL_STR("xyz"));
        parser = Parser{enclosedPattern};
        REQUIRE_NOTHROW(node = parser.parse());
        const auto actual = node->toTestTree();
        const auto expectedEntry = std::format("    CharacterSequence(\"abc{}xyz\")", expected);
        const auto expectedTree = LinesView{{
            "Group(size=1)",
            "  Sequence(size=1)",
            std::string_view{expectedEntry},
        }};
        WITH_CONTEXT(requireLines(actual, expectedTree))
    }

    void testEscapeSequences() {
        const auto testCases = EscapeTestCases{
            {EL_STR("\\."), "."},
            {EL_STR("\\\\"), "\\\\"}, // expected: will be escaped
            {EL_STR("\\^"), "^"},
            {EL_STR("\\$"), "$"},
            {EL_STR("\\|"), "|"},
            {EL_STR("\\{"), "{"},
            {EL_STR("\\}"), "}"},
            {EL_STR("\\("), "("},
            {EL_STR("\\)"), ")"},
            {EL_STR("\\["), "["},
            {EL_STR("\\]"), "]"},
            {EL_STR("\\+"), "+"},
            {EL_STR("\\*"), "*"},
            {EL_STR("\\?"), "?"},
            {EL_STR("\\ "), " "},
            {EL_STR("\\\""), "\\\""}, // expected: will be escaped
            {EL_STR("\\'"), "'"},
            {EL_STR("\\#"), "#"},
        };
        EscapeTestCase lastTestCase;
        runWithContext(
            SOURCE_LOCATION(),
            [&]() -> void {
                for (const auto &testCase : testCases) {
                    lastTestCase = testCase;
                    requireUnchanged(testCase.pattern, testCase.expected);
                }
            },
            [&]() -> std::string {
                return std::format("Failed at pattern \"{}\"", impl::toSafeString(lastTestCase.pattern));
            });
    }

    void testSpecialCharEscapes() {
        // Each special escape should translate to its control character, which is rendered as \u00XX
        requireUnchanged(EL_STR("\\a"), "\\u0007");
        requireUnchanged(EL_STR("\\f"), "\\u000C");
        requireUnchanged(EL_STR("\\n"), "\\u000A");
        requireUnchanged(EL_STR("\\r"), "\\u000D");
        requireUnchanged(EL_STR("\\t"), "\\u0009");
    }

    void testNumericHexEscapes() {
        // \xHH two-digit hex
        requireUnchanged(EL_STR("\\x41"), "A");
        requireUnchanged(EL_STR("\\xFF"), "ÿ");
        // \x{...} variable length
        requireUnchanged(EL_STR("\\x{100}"), "Ā");
        // Errors
        parser = Parser{EL_STR("\\xG1")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\x{}")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\x{123456789}")};
        REQUIRE_THROWS(node = parser.parse());
        // note: fixed-digit overflow is covered in UnicodeEscapes using \U with too many digits
    }

    void testNumericOctalEscapes() {
        // \o{...} octal
        requireUnchanged(EL_STR("\\o{141}"), "a"); // 0141 = 'a'
        // Errors
        parser = Parser{EL_STR("\\o")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\o{")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\o{00000000000}")}; // valid length but may overflow Unicode
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\o{999}")};         // invalid octal digits
        REQUIRE_THROWS(node = parser.parse());
        // Too many digits for variable-length octal (exceeds internal safety limit)
        parser = Parser{EL_STR("\\o{0000000000000}")}; // 13 digits -> triggers "Too many digits"
        REQUIRE_THROWS(node = parser.parse());
    }

    void testUnicodeEscapes() {
        // \uHHHH (4 hex)
        requireUnchanged(EL_STR("\\u0041"), "A");
        // \u{...} variable length
        requireUnchanged(EL_STR("\\u{1F600}"), "😀"); // grinning face
        // \UHHHHHHHH (8 hex)
        requireUnchanged(EL_STR("\\U0001F642"), "🙂"); // slightly smiling face
        // Note: we do not assert the exact rendering for U+10FFFF here to avoid source encoding issues.
        // Out of range and invalid sequences
        parser = Parser{EL_STR("\\U110000")}; // > 0x10FFFF
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\uD800")};   // surrogate range
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\u{D800}")};
        REQUIRE_THROWS(node = parser.parse());
        // Too many fixed digits for \U (expects exactly 8 hex digits) -> provide 10 to trigger guard before 10th
        parser = Parser{EL_STR("\\U123456789A")};
        REQUIRE_THROWS(node = parser.parse());
        // Too many digits in \u{...}
        parser = Parser{EL_STR("\\u{123456789}")};
        REQUIRE_THROWS(node = parser.parse());
        // Too few digits in fixed-length \uHHHH
        parser = Parser{EL_STR("\\u123")};
        REQUIRE_THROWS(node = parser.parse());
        // Missing closing '}'
        parser = Parser{EL_STR("\\u{00abc")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testBackreferencesAndUnknownAndDangling() {
        // Backreferences are not supported
        parser = Parser{EL_STR("\\0")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\1")};
        REQUIRE_THROWS(node = parser.parse());
        // Unknown escape
        parser = Parser{EL_STR("\\q")};
        REQUIRE_THROWS(node = parser.parse());
        // Dangling backslash
        parser = Parser{EL_STR("\\")};
        REQUIRE_THROWS(node = parser.parse());
        // PCRE control: unexpected end and non-letter
        parser = Parser{EL_STR("\\c")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\c*")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testCharacterClassesAndBoundariesAndAnchors() {
        // Default (Unicode) mode
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\d\\D\\s\\S\\w\\W\\b\\B\\A\\Z\\z"),
            {
                "Group(size=1)",
                "  Sequence(size=11)",
                "    CharacterCategory(DigitUnicode)",
                "    CharacterCategory(^DigitUnicode)",
                "    CharacterCategory(SpaceUnicode)",
                "    CharacterCategory(^SpaceUnicode)",
                "    CharacterCategory(WordUnicode)",
                "    CharacterCategory(^WordUnicode)",
                "    Anchor(UnicodeWordBoundary)",
                "    Anchor(NonUnicodeWordBoundary)",
                "    Anchor(Start)",
                "    Anchor(End)",
                "    Anchor(End)",
            }));

        // ASCII mode for \d\s\w and \b/\B
        parser = Parser{EL_STR("\\d\\D\\s\\S\\w\\W\\b\\B"), GroupFlags{GroupFlag::Ascii}};
        REQUIRE_NOTHROW(node = parser.parse());
        const auto actual = node->toTestTree();
        const LinesView expected{
            "Group(size=1,flags=a)",
            "  Sequence(size=8)",
            "    CharacterCategory(DigitAscii)",
            "    CharacterCategory(^DigitAscii)",
            "    CharacterCategory(SpaceAscii)",
            "    CharacterCategory(^SpaceAscii)",
            "    CharacterCategory(WordAscii)",
            "    CharacterCategory(^WordAscii)",
            "    Anchor(AsciiWordBoundary)",
            "    Anchor(NonAsciiWordBoundary)",
        };
        WITH_CONTEXT(requireLines(actual, expected));

        // Horizontal and vertical whitespace (Unicode mode)
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\h"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(HorizontalSpaceUnicode)",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\H"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(^HorizontalSpaceUnicode)",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\v"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(VerticalSpaceUnicode)",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\V"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(^VerticalSpaceUnicode)",
            }));

        // Horizontal and vertical whitespace (ASCII mode)
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\h"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    CharacterCategory(HorizontalSpaceAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\H"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    CharacterCategory(^HorizontalSpaceAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\v"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    CharacterCategory(VerticalSpaceAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\V"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    CharacterCategory(^VerticalSpaceAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));

        // Regression: adjacent escapes must not consume the next escape's identifier.
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\h\\v"),
            {
                "Group(size=1)",
                "  Sequence(size=2)",
                "    CharacterCategory(HorizontalSpaceUnicode)",
                "    CharacterCategory(VerticalSpaceUnicode)",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\h\\v"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=2)",
                "    CharacterCategory(HorizontalSpaceAscii)",
                "    CharacterCategory(VerticalSpaceAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));
    }

    void testEscapeSequencesWithQuantifiers() {
        // Escape-based atoms must accept quantifiers.
        // This covers all escape sequences that create nodes for character categories/classes.
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\s+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(SpaceUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\S+?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=lazy)",
                "      CharacterCategory(^SpaceUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\d{2,3}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=2,max=3,mode=greedy)",
                "      CharacterCategory(DigitUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\D?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=1,mode=greedy)",
                "      CharacterCategory(^DigitUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\w*"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=*,mode=greedy)",
                "      CharacterCategory(WordUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\W++"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=possessive,atomicGroupId=0)",
                "      CharacterCategory(^WordUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\h{2}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=2,max=2,mode=greedy)",
                "      CharacterCategory(HorizontalSpaceUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\H*?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=*,mode=lazy)",
                "      CharacterCategory(^HorizontalSpaceUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\v+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(VerticalSpaceUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\V{1,}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(^VerticalSpaceUnicode)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\p{Ll}+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(LowercaseLetter)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\P{UppercaseLetter}{2,3}?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=2,max=3,mode=lazy)",
                "      CharacterCategory(^UppercaseLetter)",
            }));
    }

    void testEscapeSequencesWithQuantifiers_FlagDependent() {
        // ASCII mode changes the resulting categories for \d, \s, \w.
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\d+"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(DigitAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\s+"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(SpaceAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\w+"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(WordAscii)",
            },
            GroupFlags{GroupFlag::Ascii}));

        // DotAll changes \s / \S mappings; still must accept quantifiers.
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\s+"),
            {
                "Group(*)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(*)",
            },
            GroupFlags{GroupFlag::DotAll}));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\S+"),
            {
                "Group(*)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(*)",
            },
            GroupFlags{GroupFlag::DotAll}));

        WITH_CONTEXT(parseAndTest(
            EL_STR("\\s+"),
            {
                "Group(*)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(*)",
            },
            GroupFlags{GroupFlag::Ascii, GroupFlag::DotAll}));
        WITH_CONTEXT(parseAndTest(
            EL_STR("\\S+"),
            {
                "Group(*)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterCategory(*)",
            },
            GroupFlags{GroupFlag::Ascii, GroupFlag::DotAll}));
    }

    void testUnicodeProperties() {
        // Simple property short and long names
        parseAndTest(
            EL_STR("\\p{Ll}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(LowercaseLetter)",
            });
        parseAndTest(
            EL_STR("\\P{UppercaseLetter}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(^UppercaseLetter)",
            });
        // Unknown or invalid property
        parser = Parser{EL_STR("\\p{UnknownProperty}")};
        REQUIRE_THROWS(node = parser.parse());
        // Missing brace
        parser = Parser{EL_STR("\\pX")};
        REQUIRE_THROWS(node = parser.parse());
        // Unterminated
        parser = Parser{EL_STR("\\p{")};
        REQUIRE_THROWS(node = parser.parse());
        // Too long name
        parser = Parser{EL_STR("\\p{ThisPropertyNameIsWayTooLong}")};
        REQUIRE_THROWS(node = parser.parse());

        // Underscore in category name is ignored
        parseAndTest(
            EL_STR("\\p{Lower_case_Letter}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(LowercaseLetter)",
            });

        // Also test negated variant for too long names
        parser = Parser{EL_STR("\\P{ThisPropertyNameIsWayTooLong}")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testOctalLimits() {
        // Too many octal digits (> 11)
        parser = Parser{EL_STR("\\o{123456789012}")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testSpaceAndDotAllModes() {
        // Unicode + DotAll: \s and \S should become explicit CharacterClass including/excluding line breaks
        parseAndTest(
            EL_STR("\\s"),
            {
                "Group(*)",
                "  Sequence(size=1)",
                "    CharacterCategory(*)",
            },
            GroupFlags{GroupFlag::DotAll});
        parseAndTest(
            EL_STR("\\S"),
            {
                "Group(*)",
                "  Sequence(size=1)",
                "    CharacterCategory(*)",
            },
            GroupFlags{GroupFlag::DotAll});

        // ASCII + DotAll: same as above but with ASCII flag present
        parseAndTest(
            EL_STR("\\s"),
            {
                "Group(*)",
                "  Sequence(size=1)",
                "    CharacterCategory(*)",
            },
            GroupFlags{GroupFlag::Ascii, GroupFlag::DotAll});
        parseAndTest(
            EL_STR("\\S"),
            {
                "Group(*)",
                "  Sequence(size=1)",
                "    CharacterCategory(*)",
            },
            GroupFlags{GroupFlag::Ascii, GroupFlag::DotAll});
    }

    void testNotNewlineEscape() {
        // \N = any character except newline
        parseAndTest(
            EL_STR("\\N"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterClass([^*)",
            });

        // \N must also be quantifiable.
        parseAndTest(
            EL_STR("\\N+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterClass([^*)",
            });
    }

    void testQuotedLiteralBlock() {
        // Simple quoted literal block: specials must be taken as literals
        parseAndTest(
            EL_STR("\\Q.^$[]\\E"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterSequence(\".^$[]\")",
            });

        // Inside \Q...\E, a backslash not followed by 'E' is literal (covers EscapeSequenceHandler.hpp:179)
        parseAndTest(
            EL_STR("\\Q\\x\\E"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterSequence(\"\\\\x\")",
            });

        // Unterminated literal block with trailing backslash before end (covers break at line 173 + error)
        parser = Parser{EL_STR("\\Qabc\\")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testStrayQuotedEndE() {
        // Error: \E without preceding \Q
        parser = Parser{EL_STR("\\E")};
        REQUIRE_THROWS(node = parser.parse());
    }
};
