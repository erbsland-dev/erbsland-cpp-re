// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

TESTED_TARGETS(Parser)
TAGS(Parsing)
class ParserPosixCharacterClassTest final : public UNITTEST_SUBCLASS(ParserBase) {
public:
    void testAllNamesUnicode() {
        // All supported names in Unicode mode (default). We do not validate exact set definitions.
        // We only assert that a character class/category node is created and parsing succeeds.
        const std::vector<String> patterns = {
            EL_STR("[[:alnum:]]"),
            EL_STR("[[:alpha:]]"),
            EL_STR("[[:ascii:]]"),
            EL_STR("[[:blank:]]"),
            EL_STR("[[:cntrl:]]"),
            EL_STR("[[:digit:]]"),
            EL_STR("[[:graph:]]"),
            EL_STR("[[:lower:]]"),
            EL_STR("[[:print:]]"),
            EL_STR("[[:punct:]]"),
            EL_STR("[[:space:]]"),
            EL_STR("[[:upper:]]"),
            EL_STR("[[:word:]]"),
            EL_STR("[[:xdigit:]]"),
        };

        for (const auto &pat : patterns) {
            runWithContext(
                SOURCE_LOCATION(),
                [&]() -> void {
                    parseAndTest(
                        pat,
                        {
                            "Group(size=?)",
                            "  Sequence(*",
                        },
                        {
                            "    CharacterClass(*",
                            "    CharacterCategory(*",
                        });
                },
                [&]() -> std::string {
                    return std::format("Failed at pattern \"{}\"", U8Decoder{pat}.toSafeString());
                });
        }
    }

    void testAllNamesAscii() {
        // Same patterns, but in ASCII mode. Ensure they still parse to a range/category node.
        const GroupFlags ascii{GroupFlag::Ascii};
        const std::vector<String> patterns = {
            EL_STR("[[:alnum:]]"),
            EL_STR("[[:alpha:]]"),
            EL_STR("[[:ascii:]]"),
            EL_STR("[[:blank:]]"),
            EL_STR("[[:cntrl:]]"),
            EL_STR("[[:digit:]]"),
            EL_STR("[[:graph:]]"),
            EL_STR("[[:lower:]]"),
            EL_STR("[[:print:]]"),
            EL_STR("[[:punct:]]"),
            EL_STR("[[:space:]]"),
            EL_STR("[[:upper:]]"),
            EL_STR("[[:word:]]"),
            EL_STR("[[:xdigit:]]"),
        };
        for (const auto &pat : patterns) {
            runWithContext(
                SOURCE_LOCATION(),
                [&]() -> void {
                    parseAndTest(
                        pat,
                        {
                            "Group(size=1,flags=a)",
                            "  Sequence(*",
                        },
                        {
                            "    CharacterClass(*",
                            "    CharacterCategory(*",
                        },
                        {},
                        ascii);
                },
                [&]() -> std::string {
                    return std::format("Failed at pattern \"{}\"", U8Decoder{pat}.toSafeString());
                });
        }
    }

    void testUnionOfPosixClasses() {
        // Unions like [[:alpha:][:digit:]] should parse as a single range/category node.
        parseAndTest(
            EL_STR("[[:alpha:][:digit:]]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
            },
            {
                "    CharacterClass(*",
                "    CharacterCategory(*",
            });

        // More unions
        parseAndTest(
            EL_STR("[[:alpha:][:digit:][:space:]]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
            },
            {
                "    CharacterClass(*",
                "    CharacterCategory(*",
            });
    }

    void testEmbeddedSequenceEndDetection() {
        // Ensure the end of the POSIX class is detected and following chars are outside the class.
        parseAndTest(
            EL_STR("[[:digit:]]x"),
            {
                "Group(size=1)",
                "  Sequence(size=2)",
            },
            {
                "    CharacterClass(*",
                "    CharacterCategory(*",
            },
            {
                "    CharacterSequence(\"x\")",
            });

        // And a prefix literal followed by POSIX class
        parseAndTest(
            EL_STR("x[[:alpha:]]"),
            {
                "Group(size=1)",
                "  Sequence(size=2)",
                "    CharacterSequence(\"x\")",
            },
            {
                "    CharacterClass(*",
                "    CharacterCategory(*",
            });
    }

    void testBranches_CategoryOnly_RangeOnly_Combined_Negated() {
        // Category-only (Unicode): [:alpha:] -> categories
        parseAndTest(
            EL_STR("[[:alpha:]]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
            },
            {
                "    CharacterCategory(*",
                "    CharacterClass(*",
            });
        // Range-only (ASCII): [:alpha:] under ASCII -> ranges
        parseAndTest(
            EL_STR("[[:alpha:]]"),
            {
                "Group(size=1,flags=a)",
                "  Sequence(size=1)",
            },
            {
                "    CharacterClass(*",
            },
            {},
            GroupFlags{GroupFlag::Ascii});
        // Combined (Unicode blank adds ranges + Zs category)
        parseAndTest(
            EL_STR("[[:blank:]]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
            },
            {
                "    CharacterClass(*",
                "    CharacterCategory(*",
            });
        // Explicit checks for current representation
        parseAndTest(
            EL_STR("[[:graph:]]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory((Letter|Mark|Number|Punctuation|Symbol))",
            });
        parseAndTest(
            EL_STR("[[:print:]]"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory((Letter|Mark|Number|Punctuation|Symbol|Separator))",
            });
    }

    void testErrors() {
        // 1) Unknown name
        parser = Parser{EL_STR("[[:unknown:]]")};
        REQUIRE_THROWS(node = parser.parse());

        // 2) Missing name after '[:'
        parser = Parser{EL_STR("[[:]]")};
        REQUIRE_THROWS(node = parser.parse());

        // 3) Missing ':]' terminator (e.g., stop after name)
        parser = Parser{EL_STR("[[:alpha]")};
        REQUIRE_THROWS(node = parser.parse());

        // 4) Mixing POSIX classes with normal characters inside class
        parser = Parser{EL_STR("[[:alpha:]a]")}; // after closing posix, next char not ']' or '[' before end
        REQUIRE_THROWS(node = parser.parse());

        // 5) Stray '[' inside class (e.g., nested start that is not a POSIX start)
        parser = Parser{EL_STR("[[a]")};
        REQUIRE_THROWS(node = parser.parse());

        // 6) Premature end / unterminated class
        parser = Parser{EL_STR("[[:digit:")};
        REQUIRE_THROWS(node = parser.parse());

        // 7) Negated POSIX class combined with another POSIX class
        parser = Parser{EL_STR("[[:^alpha:][:digit:]]")};
        REQUIRE_THROWS(node = parser.parse());

        // 8) Negated POSIX class appearing after an initial positive class
        parser = Parser{EL_STR("[[:alpha:][:^digit:]]")};
        REQUIRE_THROWS(node = parser.parse());
    }
};
