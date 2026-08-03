// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

TESTED_TARGETS(Parser)
TAGS(Parsing)
class ParserEmptyAlternativesTest : public UNITTEST_SUBCLASS(ParserBase) {
public:
    void testEmptyAlternativesDisabled() {
        Settings settings;
        REQUIRE_FALSE(settings.hasFeature(Feature::EmptyAlternatives));

        const auto expectedError =
            "Empty alternatives are not allowed. Use '?' for optionality instead (e.g., '(?:a|b)?')";

        WITH_CONTEXT(parseAndExpectError(EL_STR("|a"), expectedError, 1U, settings));
        WITH_CONTEXT(parseAndExpectError(EL_STR("a|"), expectedError, 3U, settings));
        WITH_CONTEXT(parseAndExpectError(EL_STR("a||b"), expectedError, 3U, settings));
        WITH_CONTEXT(parseAndExpectError(EL_STR("(a|)"), expectedError, 4U, settings));
        WITH_CONTEXT(parseAndExpectError(EL_STR("(|a)"), expectedError, 2U, settings));
        WITH_CONTEXT(parseAndExpectError(EL_STR("(?:a||b)"), expectedError, 6U, settings));
    }

    void testEmptyAlternativesEnabled() {
        Settings settings;
        settings.enableFeature(Feature::EmptyAlternatives);

        parseAndTest(
            EL_STR("|a"),
            {
                "Group(size=2)",
                "  Sequence(size=0)",
                "  Sequence(size=1)",
                "    CharacterSequence(\"a\")",
            },
            {},
            settings);

        parseAndTest(
            EL_STR("a|"),
            {
                "Group(size=2)",
                "  Sequence(size=1)",
                "    CharacterSequence(\"a\")",
                "  Sequence(size=0)",
            },
            {},
            settings);

        parseAndTest(
            EL_STR("a||b"),
            {
                "Group(size=3)",
                "  Sequence(size=1)",
                "    CharacterSequence(\"a\")",
                "  Sequence(size=0)",
                "  Sequence(size=1)",
                "    CharacterSequence(\"b\")",
            },
            {},
            settings);

        parseAndTest(
            EL_STR("(a|)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=2,index=1)",
                "      Sequence(size=1)",
                "        CharacterSequence(\"a\")",
                "      Sequence(size=0)",
            },
            {},
            settings);

        parseAndTest(
            EL_STR("(|a)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=2,index=1)",
                "      Sequence(size=0)",
                "      Sequence(size=1)",
                "        CharacterSequence(\"a\")",
            },
            {},
            settings);
    }

    void testEmptyGroupsDisabled() {
        Settings settings;
        REQUIRE_FALSE(settings.hasFeature(Feature::EmptyGroups));

        parseAndExpectError(EL_STR("()"), "Empty groups are not allowed", 2U, settings);
        parseAndExpectError(EL_STR("(?:)"), "Empty groups are not allowed", 4U, settings);
        parseAndExpectError(EL_STR(""), "Empty groups are not allowed", 1U, settings);
        parseAndExpectError(EL_STR("a()b"), "Empty groups are not allowed", 3U, settings);
        parseAndExpectError(EL_STR("(a())"), "Empty groups are not allowed", 4U, settings);
    }

    void testEmptyGroupsEnabled() {
        Settings settings;
        settings.enableFeature(Feature::EmptyGroups);

        parseAndTest(
            EL_STR("()"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1,index=1)",
                "      Sequence(size=0)",
            },
            {},
            settings);

        parseAndTest(
            EL_STR("(?:)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=1)",
                "      Sequence(size=0)",
            },
            {},
            settings);

        parseAndTest(
            EL_STR(""),
            {
                "Group(size=1)",
                "  Sequence(size=0)",
            },
            {},
            settings);

        parseAndTest(
            EL_STR("a()b"),
            {
                "Group(size=1)",
                "  Sequence(size=3)",
                "    CharacterSequence(\"a\")",
                "    Group(size=1,index=1)",
                "      Sequence(size=0)",
                "    CharacterSequence(\"b\")",
            },
            {},
            settings);
    }

    void testCombination() {
        Settings settings;
        settings.enableFeature(Feature::EmptyAlternatives);
        settings.enableFeature(Feature::EmptyGroups);

        parseAndTest(
            EL_STR("(|)"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Group(size=2,index=1)",
                "      Sequence(size=0)",
                "      Sequence(size=0)",
            },
            {},
            settings);
    }
};
