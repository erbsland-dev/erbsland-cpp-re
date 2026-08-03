// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

TESTED_TARGETS(Parser)
TAGS(Parsing)
class ParserFeaturesTest final : public UNITTEST_SUBCLASS(ParserBase) {
public:
    void testQuotedLiterals_Disabled() {
        // When QuotedLiterals is disabled, \Q...\E must be rejected
        Settings s;
        s.disableFeature(Feature::QuotedLiterals);
        parser = Parser{EL_STR("\\Qx\\E"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\Qx\\E]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());

        // Sanity: enabled by default should parse
        parseAndTest(
            EL_STR("\\Qx\\E"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterSequence(\"x\")",
            });
    }

    void testEscapeBell_Disabled() {
        Settings s;
        s.disableFeature(Feature::EscapeBell);
        parser = Parser{EL_STR("\\a"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\a]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("\\a")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("[\\a]")}.parse());
    }

    void testEscapeControl_Disabled() {
        Settings s;
        s.disableFeature(Feature::EscapeControl);
        parser = Parser{EL_STR("\\cA"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\cA]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("\\cZ")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("[\\cZ]")}.parse());
    }

    void testEscapeEscape_Disabled() {
        Settings s;
        s.disableFeature(Feature::EscapeEscape);
        parser = Parser{EL_STR("\\e"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\e]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("\\e")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("[\\e]")}.parse());
    }

    void testEscapeFormFeed_Disabled() {
        Settings s;
        s.disableFeature(Feature::EscapeFormFeed);
        parser = Parser{EL_STR("\\f"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\f]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("\\f")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("[\\f]")}.parse());
    }

    void testEscapeOctal_Disabled() {
        Settings s;
        s.disableFeature(Feature::EscapeOctal);
        parser = Parser{EL_STR("\\o{141}"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\o{141}]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("\\o{141}")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("[\\o{141}]")}.parse());
    }

    void testEscapeHex_Disabled() {
        Settings s;
        s.disableFeature(Feature::EscapeHex);
        // short form
        parser = Parser{EL_STR("\\x41"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\x41]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // long form
        parser = Parser{EL_STR("\\x{41}"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\x{41}]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("\\x41")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("[\\x41]")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("\\x{41}")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("[\\x{41}]")}.parse());
    }

    void testEscapeHorizontalSpace_Disabled() {
        Settings s;
        s.disableFeature(Feature::EscapeHorizontalSpace);
        parser = Parser{EL_STR("\\h"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\h]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\H"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("\\h")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("\\H")}.parse());
    }

    void testEscapeVerticalSpace_Disabled() {
        Settings s;
        s.disableFeature(Feature::EscapeVerticalSpace);
        parser = Parser{EL_STR("\\v"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("[\\v]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("\\V"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("\\v")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("\\V")}.parse());
    }

    void testPosixClasses_Disabled() {
        // POSIX character class only valid inside [...] per implementation
        Settings s;
        s.disableFeature(Feature::PosixClasses);
        parser = Parser{EL_STR("[[:digit:]]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("[[:digit:]]")}.parse());
    }

    void testAnchorLowercaseZ_Disabled() {
        Settings s;
        s.disableFeature(Feature::AnchorLowercaseZ);
        parser = Parser{EL_STR("\\z"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity
        REQUIRE_NOTHROW(Parser{EL_STR("\\z")}.parse());
    }

    void testEscapeLongUnicode_Disabled() {
        Settings s;
        s.disableFeature(Feature::EscapeLongUnicode);
        // plain long unicode escape \UHHHHHHHH
        parser = Parser{EL_STR("\\U00000041"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // inside character class
        parser = Parser{EL_STR("[\\U00000041]"), {}, s};
        REQUIRE_THROWS(node = parser.parse());
        // Sanity: enabled by default should parse
        REQUIRE_NOTHROW(Parser{EL_STR("\\U00000041")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("[\\U00000041]")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("\\U{41}")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("[\\U{41}]")}.parse());
    }
};
