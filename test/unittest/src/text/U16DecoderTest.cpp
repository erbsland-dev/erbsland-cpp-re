// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../TestHelper.hpp"

#include <erbsland/re/Error.hpp>
#include <erbsland/re/impl/text/U16Decoder.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <string>

using namespace el::re;
using impl::U16Decoder;

TESTED_TARGETS(UtfDecoder)
TAGS(Text Unicode)
class U16DecoderTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testDecodeCharBmpAndSurrogatePair() {
        // 'A' + 😀 (U+1F600) + 'B'
        const std::u16string text = u"A\U0001F600B";
        auto span = std::span<const char16_t>{text};
        std::size_t pos = 0;

        const auto c1 = U16Decoder<const char16_t>::decodeChar(span, pos);
        const auto first = static_cast<char32_t>(c1);
        REQUIRE_EQUAL(first, U'A');
        REQUIRE_EQUAL(pos, 1U);

        const auto c2 = U16Decoder<const char16_t>::decodeChar(span, pos);
        const auto second = static_cast<char32_t>(c2);
        REQUIRE_EQUAL(second, 0x1F600U);
        REQUIRE_EQUAL(pos, 3U); // surrogate pair consumes 2 code units

        const auto c3 = U16Decoder<const char16_t>::decodeChar(span, pos);
        const auto third = static_cast<char32_t>(c3);
        REQUIRE_EQUAL(third, U'B');
        REQUIRE_EQUAL(pos, 4U);

        const auto cEnd = U16Decoder<const char16_t>::decodeChar(span, pos);
        REQUIRE(cEnd.isEndOfData());
        REQUIRE_EQUAL(pos, 4U);
    }

    void testSkipChar() {
        const std::u16string text = u"A\U0001F600B";
        auto span = std::span<const char16_t>{text};
        std::size_t pos = 0;

        U16Decoder<const char16_t>::skipChar(span, pos);
        REQUIRE_EQUAL(pos, 1U);

        U16Decoder<const char16_t>::skipChar(span, pos);
        REQUIRE_EQUAL(pos, 3U);

        U16Decoder<const char16_t>::skipChar(span, pos);
        REQUIRE_EQUAL(pos, 4U);

        // End: no-op
        U16Decoder<const char16_t>::skipChar(span, pos);
        REQUIRE_EQUAL(pos, 4U);
    }

    void testDecodeCharErrorConditions() {
        // Lone low surrogate
        {
            const std::u16string text{static_cast<char16_t>(0xDC00U)};
            auto span = std::span<const char16_t>{text};
            std::size_t pos = 0;
            REQUIRE_THROWS_AS(Error, U16Decoder<const char16_t>::decodeChar(span, pos));
            REQUIRE_EQUAL(pos, 0U);
        }
        // Truncated high surrogate
        {
            const std::u16string text{static_cast<char16_t>(0xD800U)};
            auto span = std::span<const char16_t>{text};
            std::size_t pos = 0;
            REQUIRE_THROWS_AS(Error, U16Decoder<const char16_t>::decodeChar(span, pos));
            REQUIRE_EQUAL(pos, 0U);
        }
        // High surrogate + non-low surrogate
        {
            const std::u16string text{static_cast<char16_t>(0xD800U), static_cast<char16_t>(U'A')};
            auto span = std::span<const char16_t>{text};
            std::size_t pos = 0;
            REQUIRE_THROWS_AS(Error, U16Decoder<const char16_t>::decodeChar(span, pos));
            REQUIRE_EQUAL(pos, 0U);
        }
    }
};
