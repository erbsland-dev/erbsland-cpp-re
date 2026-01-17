// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/impl/text/Char.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <string>


using namespace el::re;
using impl::Char;
using namespace string_helper;


TESTED_TARGETS(Char) TAGS(Text)
class CharTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testDefaultAndConstructionAndConversion() {
        // default is end-of-data (0)
        Char c{};
        REQUIRE(c.isEndOfData());
        REQUIRE_EQUAL(static_cast<char32_t>(c), 0U);
        REQUIRE_EQUAL(c.raw(), 0U);

        // explicit from char32_t
        c = Char{U'A'};
        REQUIRE_FALSE(c.isEndOfData());
        REQUIRE_EQUAL(static_cast<char32_t>(c), static_cast<char32_t>(U'A'));
        REQUIRE_EQUAL(c.raw(), static_cast<char32_t>(U'A'));
    }

    void testComparisonOperators() {
        const Char a1{U'a'};
        const Char a2{U'm'};
        const Char a3{U'z'};
        const char32_t b1 = U'a';
        const char32_t b2 = U'm';
        const char32_t b3 = U'z';

        WITH_CONTEXT(requireAllOperators(a1, a2, a3, a1, a2, a3));
        WITH_CONTEXT(requireAllOperators(a1, a2, a3, b1, b2, b3));
        WITH_CONTEXT(requireAllOperators(b1, b2, b3, a1, a2, a3));

        // Strict ordering across a wider set
        constexpr std::array<Char, 6> ordered{
            Char{0x0000U},
            Char{U' '},
            Char{U'A'},
            Char{U'a'},
            Char{U'←'},
            Char{0x1F600U}, // 😀
        };
        WITH_CONTEXT(requireStrictOrder(ordered));
    }

    void testArithmeticOperators() {
        Char c{U'a'};
        REQUIRE_EQUAL(static_cast<char32_t>(c + 1), static_cast<char32_t>(U'b'));
        REQUIRE_EQUAL(static_cast<char32_t>(c - 1), static_cast<char32_t>(U'`'));
        c += 2;
        REQUIRE_EQUAL(static_cast<char32_t>(c), static_cast<char32_t>(U'c'));
        c -= 3;
        REQUIRE_EQUAL(static_cast<char32_t>(c), static_cast<char32_t>(U'`'));
    }

    void testAppendToStdStringUtf8Encoding() {
        // 1-byte ASCII
        std::string s;
        Char{U'A'}.appendTo(s);
        REQUIRE_EQUAL(s, std::string("A"));

        // 2-byte (e.g. U+00DF ß)
        s.clear();
        Char{0x00DFU}.appendTo(s);
        REQUIRE_EQUAL(s, bytesToStdString({0xC3, 0x9F}));

        // 3-byte (e.g. U+20AC €)
        s.clear();
        Char{0x20ACU}.appendTo(s);
        REQUIRE_EQUAL(s, bytesToStdString({0xE2, 0x82, 0xAC}));

        // 4-byte (e.g. U+1F600 😀)
        s.clear();
        Char{0x1F600U}.appendTo(s);
        REQUIRE_EQUAL(s, bytesToStdString({0xF0, 0x9F, 0x98, 0x80}));

        // Invalid code point (> U+10FFFF) -> replacement character (EF BF BD)
        s.clear();
        Char{0x110000U}.appendTo(s);
        REQUIRE_EQUAL(s, bytesToStdString({0xEF, 0xBF, 0xBD}));
    }

    void testAppendToU8StringUtf8Encoding() {
        // Validate using u8string too
        std::u8string us;
        Char{U'A'}.appendTo(us);
        REQUIRE(us == u8"A");

        us.clear();
        Char{0x1F600U}.appendTo(us);
        REQUIRE(us == bytesToU8String({0xF0, 0x9F, 0x98, 0x80}));

        us.clear();
        Char{0x110000U}.appendTo(us);
        // replacement character (�) in UTF-8 as u8-literal
        REQUIRE(us == bytesToU8String({0xEF, 0xBF, 0xBD}));
    }

    void testAppendToSafeString() {
        std::string s;

        // Safe ASCII goes through unchanged
        s.clear();
        Char{U'a'}.appendToSafeString(s);
        REQUIRE_EQUAL(s, std::string("a"));

        // Quote and backslash are escaped by a backslash
        s.clear();
        Char{U'"'}.appendToSafeString(s);
        REQUIRE_EQUAL(s, std::string("\\\""));

        s.clear();
        Char{U'\\'}.appendToSafeString(s);
        REQUIRE_EQUAL(s, std::string("\\\\"));

        // Unsafe control characters -> \uXXXX
        s.clear();
        Char{0x0009U}.appendToSafeString(s); // TAB
        REQUIRE_EQUAL(s, std::string("\\u0009"));

        // DEL range -> \uXXXX
        s.clear();
        Char{0x007FU}.appendToSafeString(s);
        REQUIRE_EQUAL(s, std::string("\\u007F"));

        // Non-BMP unsafe samples -> \UXXXXXXXX
        s.clear();
        Char{0x1F600U}.appendToSafeString(s);
        // 1F600 is not in the unsafe sets, so it should render as UTF-8, not escape
        REQUIRE_EQUAL(s, bytesToStdString({0xF0, 0x9F, 0x98, 0x80}));

        // Surrogate is unsafe -> hex escape
        s.clear();
        Char{0xD800U}.appendToSafeString(s);
        REQUIRE_EQUAL(s, std::string("\\uD800"));

        // Variation selectors (FE00..FE0F) are unsafe
        s.clear();
        Char{0xFE0FU}.appendToSafeString(s);
        REQUIRE_EQUAL(s, std::string("\\uFE0F"));

        // A safe non-ASCII like 'ä' should be appended as UTF-8, not escaped
        s.clear();
        Char{0x00E4U}.appendToSafeString(s);
        REQUIRE_EQUAL(s, bytesToStdString({0xC3, 0xA4}));
    }

    void testAppendCharToRangeString() {
        std::string s;

        // Safe ASCII single character
        s.clear();
        Char{U'a'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, std::string("a"));

        // space escaped
        s.clear();
        Char{U' '}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, std::string("\\u0020"));

        // hyphen and caret escaped as hex
        s.clear();
        Char{U'-'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, std::string("\\u002D"));

        s.clear();
        Char{U'^'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, std::string("\\u005E"));

        s.clear();
        Char{U'['}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, std::string("\\u005B"));

        s.clear();
        Char{U']'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, std::string("\\u005D"));

        // backslash must be escaped
        s.clear();
        Char{U'\\'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, std::string("\\\\"));

        // DEL and non-ASCII must be escaped
        s.clear();
        Char{0x007FU}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, std::string("\\u007F"));

        s.clear();
        Char{0x1F600U}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, std::string("\\u{1F600}"));
    }

    void testUtf8Size() {
        REQUIRE_EQUAL(Char{0x0000U}.utf8Size(), std::size_t{1});
        REQUIRE_EQUAL(Char{0x007FU}.utf8Size(), std::size_t{1});
        REQUIRE_EQUAL(Char{0x0080U}.utf8Size(), std::size_t{2});
        REQUIRE_EQUAL(Char{0x07FFU}.utf8Size(), std::size_t{2});
        REQUIRE_EQUAL(Char{0x0800U}.utf8Size(), std::size_t{3});
        REQUIRE_EQUAL(Char{0xFFFFU}.utf8Size(), std::size_t{3});
        REQUIRE_EQUAL(Char{0x10000U}.utf8Size(), std::size_t{4});
        REQUIRE_EQUAL(Char{0x10FFFFU}.utf8Size(), std::size_t{4});
        // invalid (> max) -> 3 bytes (replacement sequence)
        REQUIRE_EQUAL(Char{0x110000U}.utf8Size(), std::size_t{3});
    }

    void testToLowerCase() {
        REQUIRE_EQUAL(Char{U'A'}.toLowerCase(), Char{U'a'});
        REQUIRE_EQUAL(Char{U'a'}.toLowerCase(), Char{U'a'});
        REQUIRE_EQUAL(Char{0x00C4U}.toLowerCase(), Char{0x00C4U}); // non-ASCII unchanged
        REQUIRE_EQUAL(Char{0x1F600U}.toLowerCase(), Char{0x1F600U}); // emoji unchanged
    }

    void testToCaseFolded() {
        // ASCII fast path: A..Z -> a..z
        for (char32_t cp = U'A'; cp <= U'Z'; ++cp) {
            REQUIRE_EQUAL(Char{cp}.toCaseFolded(), Char{static_cast<char32_t>(cp + (U'a' - U'A'))});
        }
        // ASCII lowercase and non-letters unchanged
        for (char32_t cp = U'a'; cp <= U'z'; ++cp) {
            REQUIRE_EQUAL(Char{cp}.toCaseFolded(), Char{cp});
        }
        REQUIRE_EQUAL(Char{U'0'}.toCaseFolded(), Char{U'0'});
        REQUIRE_EQUAL(Char{U'!'}.toCaseFolded(), Char{U'!'});

        // Greek sigma family folds to small sigma U+03C3
        REQUIRE_EQUAL(Char{0x03A3U}.toCaseFolded(), Char{0x03C3U}); // Σ -> σ
        REQUIRE_EQUAL(Char{0x03C2U}.toCaseFolded(), Char{0x03C3U}); // ς -> σ
        REQUIRE_EQUAL(Char{0x03C3U}.toCaseFolded(), Char{0x03C3U}); // σ -> σ

        // Latin extended examples
        REQUIRE_EQUAL(Char{0x0100U}.toCaseFolded(), Char{0x0101U}); // Ā -> ā
        REQUIRE_EQUAL(Char{0x00C5U}.toCaseFolded(), Char{0x00E5U}); // Å -> å

        // Special case foldings via delta table
        REQUIRE_EQUAL(Char{0x00B5U}.toCaseFolded(), Char{0x03BCU}); // µ (micro sign) -> μ (Greek small mu)
        REQUIRE_EQUAL(Char{0x212AU}.toCaseFolded(), Char{U'k'});    // K (Kelvin sign) -> k
        REQUIRE_EQUAL(Char{0x1E9EU}.toCaseFolded(), Char{0x00DFU}); // ẞ (Capital sharp S) -> ß

        // Invalid code point stays unchanged
        REQUIRE_EQUAL(Char{0x110000U}.toCaseFolded(), Char{0x110000U});
    }

    void testCompare() {
        // Case-sensitive comparisons
        REQUIRE(Char{U'A'}.compare(Char{U'a'}, false) == std::strong_ordering::less);
        REQUIRE(Char{U'a'}.compare(Char{U'a'}, false) == std::strong_ordering::equal);
        REQUIRE(Char{U'z'}.compare(Char{U'a'}, false) == std::strong_ordering::greater);

        // Non-ASCII case-sensitive
        REQUIRE(Char{0x03A3U}.compare(Char{0x03C3U}, false) == std::strong_ordering::less); // Σ < σ (by code point)
        REQUIRE(Char{0x1E9EU}.compare(Char{0x00DFU}, false) == std::strong_ordering::greater); // ẞ > ß

        // Case-insensitive equality for ASCII
        REQUIRE(Char{U'A'}.compare(Char{U'a'}, true) == std::strong_ordering::equal);
        REQUIRE(Char{U'B'}.compare(Char{U'b'}, true) == std::strong_ordering::equal);

        // Case-insensitive equality for special non-ASCII folds
        REQUIRE(Char{0x03A3U}.compare(Char{0x03C3U}, true) == std::strong_ordering::equal); // Σ == σ
        REQUIRE(Char{0x03A3U}.compare(Char{0x03C2U}, true) == std::strong_ordering::equal); // Σ == ς
        REQUIRE(Char{0x00B5U}.compare(Char{0x03BCU}, true) == std::strong_ordering::equal); // µ == μ
        REQUIRE(Char{0x212AU}.compare(Char{U'k'}, true) == std::strong_ordering::equal);    // K == k
        REQUIRE(Char{0x1E9EU}.compare(Char{0x00DFU}, true) == std::strong_ordering::equal); // ẞ == ß

        // Case-insensitive ordering when different after folding
        REQUIRE(Char{U'B'}.compare(Char{U'a'}, true) == std::strong_ordering::greater); // 'b' > 'a'
        REQUIRE(Char{0x212AU}.compare(Char{U'l'}, true) == std::strong_ordering::less);     // 'k' < 'l'

        // Invalid codepoint behaves as-is
        REQUIRE(Char{0x110000U}.compare(Char{U'a'}, true) == std::strong_ordering::greater);
    }

    void testValidityAndSafetyAndRange() {
        // isEndOfData
        REQUIRE(Char{}.isEndOfData());
        REQUIRE_FALSE(Char{U'a'}.isEndOfData());

        // isValidUnicode
        REQUIRE(Char{0U}.isValidUnicode());
        REQUIRE(Char{0x10FFFFU}.isValidUnicode());
        REQUIRE_FALSE(Char{0x110000U}.isValidUnicode());
        REQUIRE_FALSE(Char{0xD800U}.isValidUnicode()); // surrogate
        REQUIRE_FALSE(Char{0xDFFFU}.isValidUnicode());

        // isInRange (template)
        REQUIRE(Char{U'm'}.isInRange(U'a', U'z'));
        REQUIRE(Char{U'a'}.isInRange(U'a', U'z'));
        REQUIRE(Char{U'z'}.isInRange(U'a', U'z'));
        REQUIRE_FALSE(Char{U'A'}.isInRange(U'a', U'z'));

        // isSafeUnicode
        REQUIRE(Char{U'a'}.isSafeUnicode());
        REQUIRE(Char{0x00E4U}.isSafeUnicode()); // ä
        REQUIRE(Char{0x1F600U}.isSafeUnicode()); // 😀
        REQUIRE_FALSE(Char{0x0000U}.isSafeUnicode());
        REQUIRE_FALSE(Char{0x007FU}.isSafeUnicode());
        REQUIRE_FALSE(Char{0x061CU}.isSafeUnicode());
        REQUIRE_FALSE(Char{0x200EU}.isSafeUnicode());
        REQUIRE_FALSE(Char{0x202AU}.isSafeUnicode());
        REQUIRE_FALSE(Char{0x2066U}.isSafeUnicode());
        REQUIRE_FALSE(Char{0x2400U}.isSafeUnicode());
        REQUIRE_FALSE(Char{0xD800U}.isSafeUnicode());
        REQUIRE_FALSE(Char{0xFE0FU}.isSafeUnicode());
        REQUIRE_FALSE(Char{0xFFF9U}.isSafeUnicode());
        REQUIRE_FALSE(Char{0xE0000U}.isSafeUnicode());
        REQUIRE_FALSE(Char{0xE0100U}.isSafeUnicode());
    }
};
