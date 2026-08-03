// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/impl/text/CharRange.hpp>
#include <erbsland/unittest/UnitTest.hpp>

using namespace el::re;
using impl::Char;
using impl::CharRange;

TESTED_TARGETS(CharRange)
TAGS(Text)
class CharRangeTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    CharRange charRange;

    void testDefault() {
        charRange = {};
        REQUIRE_EQUAL(charRange.first(), Char{0U});
        REQUIRE_EQUAL(charRange.last(), Char{0U});
        REQUIRE(charRange.matches(Char{0U}));
        REQUIRE_FALSE(charRange.matches(Char{1U}));
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u0000"));
    }

    void testConstructorOrderingAndAccessors() {
        // ordered
        charRange = CharRange{U'a', U'z'};
        REQUIRE_EQUAL(charRange.first(), Char{U'a'});
        REQUIRE_EQUAL(charRange.last(), Char{U'z'});
        // reversed gets reordered automatically
        charRange = CharRange{U'z', U'a'};
        REQUIRE_EQUAL(charRange.first(), Char{U'a'});
        REQUIRE_EQUAL(charRange.last(), Char{U'z'});
    }

    void testCopyAndAssignment() {
        CharRange a{U'a', U'z'};
        CharRange b{a}; // copy ctor
        REQUIRE(a == b);
        CharRange c;    // assignment
        c = a;
        REQUIRE(a == c);
    }

    void testOperators() {
        const auto a1 = CharRange{U'a'};
        const auto b1 = CharRange{U'a'};
        const auto a2 = CharRange{U'a', U'z'};
        const auto b2 = CharRange{U'a', U'z'};
        const auto a3 = CharRange{U'x', U'z'};
        const auto b3 = CharRange{U'x', U'z'};
        WITH_CONTEXT(requireAllOperators(a1, a2, a3, b1, b2, b3))
        constexpr auto orderedSequence = std::array{
            CharRange{Char{0x0000U}, Char{0x0000U}},
            CharRange{Char{U'a'}, Char{U'g'}},
            CharRange{Char{U'c'}, Char{U'g'}},
            CharRange{Char{U'c'}, Char{U'z'}},
            CharRange{Char{U'←'}, Char{U'→'}},
            CharRange{Char{U'😀'}, Char{U'😄'}},
        };
        WITH_CONTEXT(requireStrictOrder(orderedSequence));
    }

    void testMatchesBoundariesAndOutside() {
        charRange = CharRange{Char{U'a'}, Char{U'z'}};
        REQUIRE_FALSE(charRange.matches(Char{U'A'})); // below
        REQUIRE(charRange.matches(Char{U'a'}));       // first
        REQUIRE(charRange.matches(Char{U'm'}));       // inside
        REQUIRE(charRange.matches(Char{U'z'}));       // last
        REQUIRE_FALSE(charRange.matches(Char{U'{'})); // above ('z'+1)

        // reversed construction still matches correctly
        charRange = CharRange{Char{U'z'}, Char{U'a'}};
        REQUIRE(charRange.matches(Char{U'a'}));
        REQUIRE(charRange.matches(Char{U'z'}));
        REQUIRE_FALSE(charRange.matches(Char{U'{'}));
    }

    void testToStringSingleCharactersAndEscapes() {
        // safe ASCII single character
        charRange = CharRange{Char{U'a'}, Char{U'a'}};
        REQUIRE_EQUAL(charRange.toString(), std::string("a"));

        // space must be escaped as \u0020
        charRange = CharRange{Char{U' '}, Char{U' '}};
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u0020"));

        // backslash escaping is verified below as range endpoint (same code path)

        // hyphen and caret must be escaped as hex
        charRange = CharRange{Char{U'-'}, Char{U'-'}};
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u002D"));
        charRange = CharRange{Char{U'^'}, Char{U'^'}};
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u005E"));

        // DEL and non-ASCII must be escaped
        charRange = CharRange{Char{0x7FU}, Char{0x7FU}};
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u007F"));
        charRange = CharRange{Char{0x00E4U}, Char{0x00E4U}}; // ä
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u00E4"));

        // non-BMP must be escaped with \U and 8 hex digits
        charRange = CharRange{Char{0x1F600U}, Char{0x1F600U}}; // 😀
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u{1F600}"));

        // invalid Unicode code point should still be escaped using \Uxxxxxxxx
        charRange = CharRange{Char{0xFFFFFFFFU}, Char{0xFFFFFFFFU}};
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u{FFFFFFFF}"));
    }

    void testToStringRangesFormatting() {
        // simple ASCII range
        charRange = CharRange{Char{U'a'}, Char{U'z'}};
        REQUIRE_EQUAL(charRange.toString(), std::string("a-z"));

        // endpoints that need escaping keep hyphen separator
        charRange = CharRange{Char{U'\t'}, Char{U'\n'}}; // 0x09 - 0x0A
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u0009-\\u000A"));

        // mix of escaped and unescaped endpoints
        charRange = CharRange{Char{U'^'}, Char{U'a'}}; // reversed; '^' gets escaped
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u005E-a"));

        // include backslash as an endpoint
        charRange = CharRange{Char{U'0'}, Char{0x5CU}};
        REQUIRE_EQUAL(charRange.toString(), std::string("0-\\\\"));

        // high Unicode range
        charRange = CharRange{Char{0x1F600U}, Char{0x1F601U}}; // 😀-😁
        REQUIRE_EQUAL(charRange.toString(), std::string("\\u{1F600}-\\u{1F601}"));
    }
};
