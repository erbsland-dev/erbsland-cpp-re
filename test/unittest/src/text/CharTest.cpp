// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/impl/text/Char.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <array>
#include <string>

using namespace el::re;
using impl::Char;
using namespace string_helper;

TESTED_TARGETS(Char)
TAGS(Text)
class CharTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testDefaultAndConstructionAndConversion() {
        // default is end-of-data (0)
        Char c{};
        REQUIRE(c.isEndOfData());
        const auto defaultValue = static_cast<char32_t>(c);
        REQUIRE_EQUAL(defaultValue, 0U);
        REQUIRE_EQUAL(c.raw(), 0U);

        // explicit from char32_t
        c = Char{U'A'};
        REQUIRE_FALSE(c.isEndOfData());
        const auto value = static_cast<char32_t>(c);
        REQUIRE_EQUAL(value, U'A');
        REQUIRE_EQUAL(c.raw(), U'A');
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
        const auto incremented = static_cast<char32_t>(c + 1);
        const auto decremented = static_cast<char32_t>(c - 1);
        REQUIRE_EQUAL(incremented, U'b');
        REQUIRE_EQUAL(decremented, U'`');
        c += 2;
        const auto afterAddition = static_cast<char32_t>(c);
        REQUIRE_EQUAL(afterAddition, U'c');
        c -= 3;
        const auto afterSubtraction = static_cast<char32_t>(c);
        REQUIRE_EQUAL(afterSubtraction, U'`');
    }

    void testAppendToStdStringUtf8Encoding() {
        // 1-byte ASCII
        std::string s;
        Char{U'A'}.appendTo(s);
        REQUIRE_EQUAL(s, "A");

        // 2-byte (e.g. U+00DF ß)
        s.clear();
        Char{0x00DFU}.appendTo(s);
        const auto twoByteText = bytesToStdString({0xC3, 0x9F});
        REQUIRE_EQUAL(s, twoByteText);

        // 3-byte (e.g. U+20AC €)
        s.clear();
        Char{0x20ACU}.appendTo(s);
        const auto threeByteText = bytesToStdString({0xE2, 0x82, 0xAC});
        REQUIRE_EQUAL(s, threeByteText);

        // 4-byte (e.g. U+1F600 😀)
        s.clear();
        Char{0x1F600U}.appendTo(s);
        const auto fourByteText = bytesToStdString({0xF0, 0x9F, 0x98, 0x80});
        REQUIRE_EQUAL(s, fourByteText);

        // Invalid code point (> U+10FFFF) -> replacement character (EF BF BD)
        s.clear();
        Char{0x110000U}.appendTo(s);
        const auto replacementText = bytesToStdString({0xEF, 0xBF, 0xBD});
        REQUIRE_EQUAL(s, replacementText);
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
        REQUIRE_EQUAL(s, "a");

        // Quote and backslash are escaped by a backslash
        s.clear();
        Char{U'"'}.appendToSafeString(s);
        REQUIRE_EQUAL(s, "\\\"");

        s.clear();
        Char{U'\\'}.appendToSafeString(s);
        REQUIRE_EQUAL(s, "\\\\");

        // Unsafe control characters -> \uXXXX
        s.clear();
        Char{0x0009U}.appendToSafeString(s); // TAB
        REQUIRE_EQUAL(s, "\\u0009");

        // DEL range -> \uXXXX
        s.clear();
        Char{0x007FU}.appendToSafeString(s);
        REQUIRE_EQUAL(s, "\\u007F");

        // Non-BMP unsafe samples -> \UXXXXXXXX
        s.clear();
        Char{0x1F600U}.appendToSafeString(s);
        // 1F600 is not in the unsafe sets, so it should render as UTF-8, not escape
        const auto emojiText = bytesToStdString({0xF0, 0x9F, 0x98, 0x80});
        REQUIRE_EQUAL(s, emojiText);

        // Surrogate is unsafe -> hex escape
        s.clear();
        Char{0xD800U}.appendToSafeString(s);
        REQUIRE_EQUAL(s, "\\uD800");

        // Variation selectors (FE00..FE0F) are unsafe
        s.clear();
        Char{0xFE0FU}.appendToSafeString(s);
        REQUIRE_EQUAL(s, "\\uFE0F");

        // A safe non-ASCII like 'ä' should be appended as UTF-8, not escaped
        s.clear();
        Char{0x00E4U}.appendToSafeString(s);
        const auto aUmlautText = bytesToStdString({0xC3, 0xA4});
        REQUIRE_EQUAL(s, aUmlautText);
    }

    void testAppendCharToRangeString() {
        std::string s;

        // Safe ASCII single character
        s.clear();
        Char{U'a'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, "a");

        // space escaped
        s.clear();
        Char{U' '}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, "\\u0020");

        // hyphen and caret escaped as hex
        s.clear();
        Char{U'-'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, "\\u002D");

        s.clear();
        Char{U'^'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, "\\u005E");

        s.clear();
        Char{U'['}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, "\\u005B");

        s.clear();
        Char{U']'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, "\\u005D");

        // backslash must be escaped
        s.clear();
        Char{U'\\'}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, "\\\\");

        // DEL and non-ASCII must be escaped
        s.clear();
        Char{0x007FU}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, "\\u007F");

        s.clear();
        Char{0x1F600U}.appendCharToRangeString(s);
        REQUIRE_EQUAL(s, "\\u{1F600}");
    }

    void testUtf8Size() {
        WITH_CONTEXT(requireUtf8Size(Char{0x0000U}, 1));
        WITH_CONTEXT(requireUtf8Size(Char{0x007FU}, 1));
        WITH_CONTEXT(requireUtf8Size(Char{0x0080U}, 2));
        WITH_CONTEXT(requireUtf8Size(Char{0x07FFU}, 2));
        WITH_CONTEXT(requireUtf8Size(Char{0x0800U}, 3));
        WITH_CONTEXT(requireUtf8Size(Char{0xFFFFU}, 3));
        WITH_CONTEXT(requireUtf8Size(Char{0x10000U}, 4));
        WITH_CONTEXT(requireUtf8Size(Char{0x10FFFFU}, 4));
        // invalid (> max) -> 3 bytes (replacement sequence)
        WITH_CONTEXT(requireUtf8Size(Char{0x110000U}, 3));
    }

    void testToLowerCase() {
        WITH_CONTEXT(requireLowerCase(Char{U'A'}, Char{U'a'}));
        WITH_CONTEXT(requireLowerCase(Char{U'a'}, Char{U'a'}));
        WITH_CONTEXT(requireLowerCase(Char{0x00C4U}, Char{0x00C4U}));   // non-ASCII unchanged
        WITH_CONTEXT(requireLowerCase(Char{0x1F600U}, Char{0x1F600U})); // emoji unchanged
    }

    void testToCaseFolded() {
        // ASCII fast path: A..Z -> a..z
        for (char32_t cp = U'A'; cp <= U'Z'; ++cp) {
            const Char expected{static_cast<char32_t>(cp + (U'a' - U'A'))};
            WITH_CONTEXT(requireCaseFolded(Char{cp}, expected));
        }
        // ASCII lowercase and non-letters unchanged
        for (char32_t cp = U'a'; cp <= U'z'; ++cp) {
            WITH_CONTEXT(requireCaseFolded(Char{cp}, Char{cp}));
        }
        WITH_CONTEXT(requireCaseFolded(Char{U'0'}, Char{U'0'}));
        WITH_CONTEXT(requireCaseFolded(Char{U'!'}, Char{U'!'}));

        // Greek sigma family folds to small sigma U+03C3
        WITH_CONTEXT(requireCaseFolded(Char{0x03A3U}, Char{0x03C3U})); // Σ -> σ
        WITH_CONTEXT(requireCaseFolded(Char{0x03C2U}, Char{0x03C3U})); // ς -> σ
        WITH_CONTEXT(requireCaseFolded(Char{0x03C3U}, Char{0x03C3U})); // σ -> σ

        // Latin extended examples
        WITH_CONTEXT(requireCaseFolded(Char{0x0100U}, Char{0x0101U})); // Ā -> ā
        WITH_CONTEXT(requireCaseFolded(Char{0x00C5U}, Char{0x00E5U})); // Å -> å

        // Special case foldings via delta table
        WITH_CONTEXT(requireCaseFolded(Char{0x00B5U}, Char{0x03BCU})); // µ (micro sign) -> μ (Greek small mu)
        WITH_CONTEXT(requireCaseFolded(Char{0x212AU}, Char{U'k'}));    // K (Kelvin sign) -> k
        WITH_CONTEXT(requireCaseFolded(Char{0x1E9EU}, Char{0x00DFU})); // ẞ (Capital sharp S) -> ß

        // Invalid code point stays unchanged
        WITH_CONTEXT(requireCaseFolded(Char{0x110000U}, Char{0x110000U}));
    }

    void testCompare() {
        // Case-sensitive comparisons
        REQUIRE(Char{U'A'}.compare(Char{U'a'}, false) == std::strong_ordering::less);
        REQUIRE(Char{U'a'}.compare(Char{U'a'}, false) == std::strong_ordering::equal);
        REQUIRE(Char{U'z'}.compare(Char{U'a'}, false) == std::strong_ordering::greater);

        // Non-ASCII case-sensitive
        REQUIRE(Char{0x03A3U}.compare(Char{0x03C3U}, false) == std::strong_ordering::less);    // Σ < σ (by code point)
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
        REQUIRE(Char{0x212AU}.compare(Char{U'l'}, true) == std::strong_ordering::less); // 'k' < 'l'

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
        REQUIRE(Char{0x00E4U}.isSafeUnicode());  // ä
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

private:
    void requireUtf8Size(const Char value, const std::size_t expected) {
        const auto actual = value.utf8Size();
        REQUIRE_EQUAL(actual, expected);
    }

    void requireLowerCase(const Char value, const Char expected) {
        const auto actual = value.toLowerCase();
        REQUIRE_EQUAL(actual, expected);
    }

    void requireCaseFolded(const Char value, const Char expected) {
        const auto actual = value.toCaseFolded();
        REQUIRE_EQUAL(actual, expected);
    }
};
