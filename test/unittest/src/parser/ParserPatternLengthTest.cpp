// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "ParserBase.hpp"


TESTED_TARGETS(Parser) TAGS(Parsing)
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

    void testExceedByFastSizeHeuristic() {
        // Use an ASCII pattern with length where size/4 > limit triggers early error.
        Settings settings;
        settings.setMaximumPatternLength(2);

        // 12 ASCII bytes, 12/4 = 3 > 2 -> must throw
        parser = Parser{EL_STR("aaaaaaaaaaaa"), {}, settings};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testExceedByCharacterCountOnly() {
        // Ensure size/4 <= limit but UTF-8 character count exceeds the limit.
        Settings settings;
        settings.setMaximumPatternLength(5);

        // 6 ASCII chars => bytes=6, 6/4=1 <= 5; char count=6 > 5 -> must throw
        parser = Parser{EL_STR("aaaaaa"), {}, settings};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testExceedByCharacterCountOnlyWithMultibyte() {
        // Same idea with multibyte (2-byte) characters to exercise the counting path.
        Settings settings;
        settings.setMaximumPatternLength(2);

        // Five 2-byte characters (e.g., "é") -> bytes=10, 10/4=2 <= 2; char count=5 > 2 -> must throw
        parser = Parser{EL_STR("ééééé"), {}, settings};
        REQUIRE_THROWS(node = parser.parse());
    }
};
