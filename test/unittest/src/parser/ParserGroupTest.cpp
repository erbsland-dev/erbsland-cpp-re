// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

TESTED_TARGETS(Parser)
TAGS(Parsing)
class ParserGroupTest final : public UNITTEST_SUBCLASS(ParserBase) {
public:
    void testAtomicAndNonCapturingGroups() {
        // Atomic group (?>...)
        parseAndTest(
            EL_STR("(?>abc)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1,atomicGroupId=0,atomic)",
                "      Sequence(size=1)",
                "        CharacterSequence(\"abc\")",
            });

        // Non‑capturing group (?:...)
        parseAndTest(
            EL_STR("(?:abc)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1)",
                "      Sequence(size=1)",
                "        CharacterSequence(\"abc\")",
            });
    }

    void testCapturingGroupsSingleMultipleNested() {
        // Single capturing group
        parseAndTest(
            EL_STR("(abc)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1,index=1)",
                "      Sequence(size=1)",
                "        CharacterSequence(\"abc\")",
            });

        // Multiple sequential capturing groups
        parseAndTest(
            EL_STR("(a)(b)"),
            {
                "Group(size=1)",
                "  Sequence(size=2)",
                "    Group(size=1,index=1)",
                "      Sequence(size=1)",
                "        CharacterSequence(\"a\")",
                "    Group(size=1,index=2)",
                "      Sequence(size=1)",
                "        CharacterSequence(\"b\")",
            });

        // Nested capturing groups
        parseAndTest(
            EL_STR("((xy)z)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1,index=1)",
                "      Sequence(size=2)",
                "        Group(size=1,index=2)",
                "          Sequence(size=1)",
                "            CharacterSequence(\"xy\")",
                "        CharacterSequence(\"z\")",
            });
    }

    void testNamedGroupsAllForms() {
        // Perl/Python compatible variants
        parseAndTest(
            EL_STR("(?<name>abc)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1,index=1,name=\"name\")",
                "      Sequence(size=1)",
                "        CharacterSequence(\"abc\")",
            });

        parseAndTest(
            EL_STR("(?'name'abc)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1,index=1,name=\"name\")",
                "      Sequence(size=1)",
                "        CharacterSequence(\"abc\")",
            });

        parseAndTest(
            EL_STR("(?P<name>abc)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1,index=1,name=\"name\")",
                "      Sequence(size=1)",
                "        CharacterSequence(\"abc\")",
            });
    }

    void testErrors_NamedGroups() {
        // Missing closing '>' for (?<name>
        parser = Parser{EL_STR("(?<name)")};
        REQUIRE_THROWS(node = parser.parse());

        // Missing closing quote for (?'name
        parser = Parser{EL_STR("(?'name)")};
        REQUIRE_THROWS(node = parser.parse());

        // Unexpected end in group name
        parser = Parser{EL_STR("(?<name")};
        REQUIRE_THROWS(node = parser.parse());

        // (?P=...) backreference not supported
        parser = Parser{EL_STR("(?P=name)")};
        REQUIRE_THROWS(node = parser.parse());

        // (?P...) without '<' for a named group
        parser = Parser{EL_STR("(?P'name')")};
        REQUIRE_THROWS(node = parser.parse());

        // Group name starting with a digit
        parser = Parser{EL_STR("(?<1name>abc)")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testErrors_TooManyCaptureGroups() {
        String pattern;
        for (std::size_t i = 0; i < impl::limits::maximumCaptureGroupCount; ++i) {
            pattern += EL_STR("(abc)");
        }
        parser = Parser{pattern};
        REQUIRE_NOTHROW(node = parser.parse());
        pattern += EL_STR("(def)"); // this one exceeds the maximum.
        parser = Parser{pattern};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testNamedGroups_NestedAndMultiple() {
        // Nested named groups
        parseAndTest(
            EL_STR("(?<outer>a(?<inner>y)c)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1,index=1,name=\"outer\")",
                "      Sequence(size=3)",
                "        CharacterSequence(\"a\")",
                "        Group(size=1,index=2,name=\"inner\")",
                "          Sequence(size=1)",
                "            CharacterSequence(\"y\")",
                "        CharacterSequence(\"c\")",
            });

        // Multiple named groups sequentially
        parseAndTest(
            EL_STR("(?<a>x)(?<b>y)"),
            {
                "Group(size=1)",
                "  Sequence(size=2)",
                "    Group(size=1,index=1,name=\"a\")",
                "      Sequence(size=1)",
                "        CharacterSequence(\"x\")",
                "    Group(size=1,index=2,name=\"b\")",
                "      Sequence(size=1)",
                "        CharacterSequence(\"y\")",
            });
    }

    void testNamedGroup_DuplicateNameErrors() {
        // Duplicate names should error
        parser = Parser{EL_STR("(?<a>x)(?<a>y)")};
        REQUIRE_THROWS(node = parser.parse());

        // Case-insensitive duplicate names should error
        parser = Parser{EL_STR("(?<a>x)(?<A>y)")};
        REQUIRE_THROWS(node = parser.parse());

        // Duplicate across nested and following
        parser = Parser{EL_STR("((?<a>x))(?P<a>y)")};
        REQUIRE_THROWS(node = parser.parse());

        // Triplet with duplicate at the end
        parser = Parser{EL_STR("(?<a>x)(?<b>y)(?'a'z)")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testComment_Unterminated() {
        // Unterminated inline comment should error with unexpected end
        parser = Parser{EL_STR("(?#this is a comment")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testGroupCloseAndUnclosedErrors() {
        // Unexpected close
        parser = Parser{EL_STR("abc)")};
        REQUIRE_THROWS(node = parser.parse());

        // Unclosed single group
        parser = Parser{EL_STR("(")};
        REQUIRE_THROWS(node = parser.parse());

        // Too many closing parentheses
        parser = Parser{EL_STR("(a))")};
        REQUIRE_THROWS(node = parser.parse());

        // Nested unclosed group at end
        parser = Parser{EL_STR("((a)")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void prepareParserWithNestedGroups(const std::size_t opens, Settings settings = {}) {
        String s;
        s.reserve(opens + 1 + opens);
        for (std::size_t i = 0; i < opens; ++i) {
            s += EL_STR("(?:");
        }
        s += EL_STR("x");
        for (std::size_t i = 0; i < opens; ++i) {
            s += EL_STR(")");
        }
        lastPattern = s;
        parser = Parser{lastPattern, {}, settings};
    }

    void testGroupNestingLimit_DefaultAndCustom() {
        // With default settings: nesting exactly at the limit should parse,
        // nesting exceeding the limit should throw.
        {
            constexpr auto limit = impl::limits::maximumGroupNestingDepth;

            // Exactly at the limit: should NOT throw
            prepareParserWithNestedGroups(limit);
            REQUIRE_NOTHROW(node = parser.parse());

            // One more than the limit: should throw
            prepareParserWithNestedGroups(limit + 1);
            REQUIRE_THROWS(node = parser.parse());
        }

        // With a custom (lower) limit via Settings: ensure enforcement
        {
            Settings settings;
            settings.setMaximumGroupNestingDepth(5);

            // Up to 5 opens is fine
            prepareParserWithNestedGroups(5, settings);
            REQUIRE_NOTHROW(node = parser.parse());

            // 6 opens exceeds the custom limit and must throw
            prepareParserWithNestedGroups(6, settings);
            REQUIRE_THROWS(node = parser.parse());
        }
    }
};
