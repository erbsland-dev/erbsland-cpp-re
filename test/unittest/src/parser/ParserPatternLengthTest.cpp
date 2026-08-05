// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

TESTED_TARGETS(Parser)
TAGS(Parsing)
class ParserPatternLengthTest final : public UNITTEST_SUBCLASS(ParserBase) {
public:
    void testWithinBuiltInLimit() {
        // Default settings with a very small pattern — must succeed.
        parser = Parser{EL_STR("abc")};
        REQUIRE_NOTHROW(node = parser.parse());
    }

    void testCustomLimitExactBoundary() {
        // At exactly the custom limit the parser rejects (position >= limit triggers error).
        Settings settings;
        settings.setMaximumPatternLength(3);

        parser = Parser{EL_STR("abc"), {}, settings}; // size == limit
        REQUIRE_THROWS(node = parser.parse());
    }

    void testExceedLimitWithLongAsciiPattern() {
        Settings settings;
        settings.setMaximumPatternLength(2);

        parser = Parser{EL_STR("aaaaaaaaaaaa"), {}, settings};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testExceedLimitWithShortAsciiPattern() {
        Settings settings;
        settings.setMaximumPatternLength(5);

        parser = Parser{EL_STR("aaaaaa"), {}, settings};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testExceedLimitWithMultibytePattern() {
        Settings settings;
        settings.setMaximumPatternLength(2);

        parser = Parser{EL_STR("ééééé"), {}, settings};
        REQUIRE_THROWS(node = parser.parse());
    }
};
