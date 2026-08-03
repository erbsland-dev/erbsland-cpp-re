// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/impl/Definitions.hpp>
#include <erbsland/re/impl/text/U8Decoder.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <compare>
#include <format>
#include <string>
#include <vector>

using namespace el::re;
using erbsland::re::Error;
using impl::U8Decoder;
using namespace string_helper;

TESTED_TARGETS(UtfDecoder)
TAGS(Text Unicode)
class U8DecoderTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    using Decoder = StringDecoder;
    using CharType = String::value_type;

public:
    void testConstructorsAndBuffer() {
        // String constructor
        String text = EL_STR("ABC");
        Decoder decFromString{text};
        const auto &buf1 = decFromString.buffer();
        const auto textSize = text.size();
        REQUIRE_EQUAL(buf1.size(), textSize);
        REQUIRE(buf1.data() == text.data());

        // StringView constructor
        StringView view{text};
        Decoder decFromView{view};
        const auto &buf2 = decFromView.buffer();
        const auto viewSize = view.size();
        REQUIRE_EQUAL(buf2.size(), viewSize);
        REQUIRE(buf2.data() == view.data());

        // span constructor
        const CharType rawData[] = {CharType{'A'}, CharType{'B'}, CharType{'C'}};
        std::span<const CharType> span{rawData, 3};
        U8Decoder<const CharType> decFromSpan{span};
        const auto &buf3 = decFromSpan.buffer();
        const auto spanSize = span.size();
        REQUIRE_EQUAL(buf3.size(), spanSize);
        REQUIRE(buf3.data() == span.data());
    }

    void testDecodeAllAndCountAllValid() {
        // "A" + "ß" (U+00DF) + "€" (U+20AC) + "😀" (U+1F600)
        const String text = bytesToString({0x41, 0xC3, 0x9F, 0xE2, 0x82, 0xAC, 0xF0, 0x9F, 0x98, 0x80});
        Decoder decoder{text};

        std::vector<impl::Char> decoded;
        decoder.decodeAll([&](const impl::Char c) { decoded.push_back(c); });

        REQUIRE_EQUAL(decoded.size(), 4U);
        const auto first = static_cast<char32_t>(decoded[0]);
        const auto second = static_cast<char32_t>(decoded[1]);
        const auto third = static_cast<char32_t>(decoded[2]);
        const auto fourth = static_cast<char32_t>(decoded[3]);
        REQUIRE_EQUAL(first, U'A');
        REQUIRE_EQUAL(second, 0x00DFU);
        REQUIRE_EQUAL(third, 0x20ACU);
        REQUIRE_EQUAL(fourth, 0x1F600U);

        const auto characterCount = decoder.countAll();
        REQUIRE_EQUAL(characterCount, 4U);
        REQUIRE(decoder.verify());
    }

    void testDecodeCharAndSkipChar() {
        // ASCII only
        const String ascii = EL_STR("ABC");
        Decoder asciiDecoder{ascii};
        auto asciiSpan = asciiDecoder.buffer();

        std::size_t pos = 0;
        auto c1 = Decoder::decodeChar(asciiSpan, pos);
        const auto first = static_cast<char32_t>(c1);
        REQUIRE_EQUAL(first, U'A');
        REQUIRE_EQUAL(pos, 1U);

        auto c2 = Decoder::decodeChar(asciiSpan, pos);
        const auto second = static_cast<char32_t>(c2);
        REQUIRE_EQUAL(second, U'B');
        REQUIRE_EQUAL(pos, 2U);

        auto c3 = Decoder::decodeChar(asciiSpan, pos);
        const auto third = static_cast<char32_t>(c3);
        REQUIRE_EQUAL(third, U'C');
        REQUIRE_EQUAL(pos, 3U);

        // End of data: returns Char{0}, position unchanged.
        auto cEnd = Decoder::decodeChar(asciiSpan, pos);
        REQUIRE(cEnd.isEndOfData());
        REQUIRE_EQUAL(pos, 3U);

        // skipChar with multi-byte characters (ß, €)
        const String multi = bytesToString({0xC3, 0x9F, 0xE2, 0x82, 0xAC});
        Decoder multiDecoder{multi};
        auto multiSpan = multiDecoder.buffer();
        std::size_t skipPos = 0;

        Decoder::skipChar(multiSpan, skipPos); // ß (2 bytes)
        REQUIRE_EQUAL(skipPos, 2U);

        Decoder::skipChar(multiSpan, skipPos); // € (3 bytes)
        REQUIRE_EQUAL(skipPos, multi.size());
    }

    void testToSafeString() {
        const String ascii = EL_STR("Hello World");
        Decoder decoder{ascii};
        const auto safe = decoder.toSafeString();
        REQUIRE_EQUAL(safe, "Hello World");

        const String empty = String{};
        Decoder emptyDecoder{empty};
        const auto emptySafe = emptyDecoder.toSafeString();
        REQUIRE_EQUAL(emptySafe, "");
    }

    void testThrowEncodingError() {
        bool thrown = false;
        try {
            U8Decoder<const CharType>::throwEncodingError("test message", 42);
        } catch (const Error &e) {
            thrown = true;
            REQUIRE_EQUAL(e.index(), 42U);
            const std::string msg = e.what();
            REQUIRE(msg.find("Encoding: test message") != std::string::npos);
        }
        REQUIRE(thrown);
    }

    void testCompareCaseFolded() {
        // equal (case-folded)
        {
            const String a = EL_STR("a");
            const String A = EL_STR("A");
            Decoder dec{a};
            Decoder upperDecoder{A};
            const auto ordering = dec.compareCaseFolded(upperDecoder.buffer());
            REQUIRE_EQUAL(ordering, std::strong_ordering::equal);
        }

        // less / greater from the first differing character
        {
            const String a = EL_STR("a");
            const String b = EL_STR("b");
            Decoder aDecoder{a};
            Decoder bDecoder{b};
            const auto forwardOrdering = aDecoder.compareCaseFolded(bDecoder.buffer());
            const auto reverseOrdering = bDecoder.compareCaseFolded(aDecoder.buffer());
            REQUIRE_EQUAL(forwardOrdering, std::strong_ordering::less);
            REQUIRE_EQUAL(reverseOrdering, std::strong_ordering::greater);
        }

        // less / greater from length-based comparison after equal prefix
        {
            const String prefix = EL_STR("a");
            const String longer = EL_STR("ab");
            Decoder prefixDecoder{prefix};
            Decoder longerDecoder{longer};
            const auto forwardOrdering = longerDecoder.compareCaseFolded(prefixDecoder.buffer());
            const auto reverseOrdering = prefixDecoder.compareCaseFolded(longerDecoder.buffer());
            REQUIRE_EQUAL(forwardOrdering, std::strong_ordering::less);
            REQUIRE_EQUAL(reverseOrdering, std::strong_ordering::greater);
        }
    }

    void testDecodeCharErrorConditions() {
        // Invalid start byte at first position
        {
            const String data = bytesToString({0x80, 0x41});
            Decoder decoder{data};
            auto span = decoder.buffer();
            std::size_t pos = 0;
            bool thrown = false;
            try {
                (void)Decoder::decodeChar(span, pos);
            } catch (const Error &e) {
                thrown = true;
                REQUIRE_EQUAL(e.index(), 1U);
                REQUIRE_EQUAL(pos, 0U);
            }
            REQUIRE(thrown);
        }

        // Truncated 2-byte sequence (missing continuation)
        {
            const String data = bytesToString({0xC2});
            Decoder decoder{data};
            auto span = decoder.buffer();
            std::size_t pos = 0;
            bool thrown = false;
            try {
                (void)Decoder::decodeChar(span, pos);
            } catch (const Error &e) {
                thrown = true;
                // Unexpected end of data at index == buffer.size()
                const auto expectedIndex = data.size();
                REQUIRE_EQUAL(e.index(), expectedIndex);
                REQUIRE_EQUAL(pos, 0U);
            }
            REQUIRE(thrown);
        }
    }

    void testInvalidUtf8SequencesVerifyAndDecodeAll() {
        struct Case {
            const char *description;
            String data;
        };

        std::vector<Case> cases;
        cases.push_back({"continuation with no start (0x80)", bytesToString({0x41, 0x42, 0x43, 0x80, 0x41, 0x42})});
        cases.push_back({"continuation with no start (0x87)", bytesToString({0x41, 0x42, 0x43, 0x87, 0x41, 0x42})});
        cases.push_back({"continuation with no start (0x91)", bytesToString({0x41, 0x42, 0x43, 0x91, 0x41, 0x42})});
        cases.push_back({"continuation with no start (0xAF)", bytesToString({0x41, 0x42, 0x43, 0xAF, 0x41, 0x42})});
        cases.push_back({"continuation with no start (0xBF)", bytesToString({0x41, 0x42, 0x43, 0xBF, 0x41, 0x42})});
        cases.push_back({"low surrogate", bytesToString({0x20, 0xED, 0xA0, 0x80, 0x40})});
        cases.push_back(
            {"high surrogate", bytesToString({0x40, 0x41, 0x42, 0x43, 0xED, 0xBF, 0xBF, 0x40, 0x41, 0x42})});
        cases.push_back({"too high F4", bytesToString({0x41, 0xF4, 0x90, 0x80, 0x80, 0x41})});
        cases.push_back({"too high F5", bytesToString({0x41, 0xF5, 0x90, 0x80, 0x80, 0x80, 0x41})});
        cases.push_back({"too high F6", bytesToString({0x41, 0xF6, 0x90, 0x80, 0x80, 0x80, 0x80, 0x41})});
        cases.push_back({"too high F7", bytesToString({0x41, 0xF7, 0x90, 0x80, 0x80, 0x80, 0x80, 0x80, 0x41})});
        cases.push_back({"too high F8", bytesToString({0x41, 0xF8, 0x90, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x41})});
        cases.push_back(
            {"too high F9", bytesToString({0x41, 0xF9, 0x90, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x41})});
        cases.push_back(
            {"too high FA", bytesToString({0x41, 0xFA, 0x90, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x41})});
        cases.push_back(
            {"too high FB",
                bytesToString({0x41, 0xFB, 0x90, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x41})});
        cases.push_back(
            {"too high FC",
                bytesToString({0x41, 0xFC, 0x90, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x41})});
        cases.push_back(
            {"too high FD",
                bytesToString(
                    {0x41, 0xFD, 0x90, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x41})});
        cases.push_back({"overlong C0", bytesToString({0x41, 0x42, 0x43, 0xC0, 0x80, 0x41, 0x42})});
        cases.push_back({"overlong C1", bytesToString({0x41, 0x42, 0x43, 0xC1, 0x80, 0x41, 0x42})});
        cases.push_back({"overlong E0", bytesToString({0x41, 0x42, 0x43, 0xE0, 0x9F, 0xBF, 0x41, 0x42})});
        cases.push_back({"overlong F0", bytesToString({0x41, 0x42, 0x43, 0xF0, 0x8F, 0xBF, 0xBF, 0x41, 0x42})});
        cases.push_back({"missing continuation (C2)", bytesToString({0x41, 0x42, 0xC2, 0x41, 0x42})});
        cases.push_back({"missing continuation (E0)", bytesToString({0x41, 0x42, 0xE0, 0x80, 0x41, 0x42})});
        cases.push_back({"missing continuation (F0)", bytesToString({0x41, 0x42, 0xF0, 0x80, 0x80, 0x41, 0x42})});

        for (std::size_t i = 0; i < cases.size(); ++i) {
            const auto &entry = cases[i];
            runWithContext(
                SOURCE_LOCATION(),
                [&]() {
                    Decoder decoder{entry.data};

                    // verify() must report invalid UTF-8
                    REQUIRE_FALSE(decoder.verify());

                    // decodeAll must throw an Error somewhere while processing
                    REQUIRE_THROWS_AS(Error, decoder.decodeAll([](const impl::Char &) {}));
                },
                [&]() { return std::format("Invalid UTF-8 case {}: {}", i, entry.description); });
        }
    }

    void testEmptyInputsForCountDecodeAndSkip() {
        // Empty string
        const String empty = String{};
        Decoder decEmpty{empty};

        // countAll should be 0
        const auto characterCount = decEmpty.countAll();
        REQUIRE_EQUAL(characterCount, 0U);
        // verify should be true (no invalid data)
        REQUIRE(decEmpty.verify());
        // decodeAll should invoke callback zero times
        std::size_t calls = 0;
        decEmpty.decodeAll([&](const impl::Char &) { calls += 1; });
        REQUIRE_EQUAL(calls, 0U);

        // skipChar on empty buffer should be a no-op
        auto span = decEmpty.buffer();
        std::size_t pos = 0;
        Decoder::skipChar(span, pos);
        REQUIRE_EQUAL(pos, 0U);
    }

    void testSkipCharErrorConditions() {
        struct Case {
            const char *desc;
            String data;
            std::size_t expectedIndex; // index reported by Error
            bool truncated;
        };

        std::vector<Case> cases;
        // Continuation byte as first byte -> invalid start, index = 1
        cases.push_back({"continuation at start (0x80)", bytesToString({0x80}), 1U, false});
        cases.push_back({"continuation at start (0xBF)", bytesToString({0xBF}), 1U, false});

        // Overlong leading bytes C0/C1 rejected as invalid start
        cases.push_back({"overlong lead C0", bytesToString({0xC0, 0x80}), 1U, false});
        cases.push_back({"overlong lead C1", bytesToString({0xC1, 0x80}), 1U, false});

        // 4-byte lead too high (>= F5) rejected at start
        cases.push_back({"out-of-range F5", bytesToString({0xF5, 0x90, 0x80, 0x80}), 1U, false});
        cases.push_back({"out-of-range FF", bytesToString({0xFF}), 1U, false});

        // Truncated sequences: missing continuation bytes at end -> index == buffer.size()
        cases.push_back({"truncated 2-byte", bytesToString({0xC2}), 0U, true});
        cases.push_back({"truncated 3-byte", bytesToString({0xE1, 0x80}), 0U, true});
        cases.push_back({"truncated 4-byte", bytesToString({0xF0, 0x90, 0x80}), 0U, true});

        // Unexpected non-continuation where continuation expected
        cases.push_back({"bad 2nd byte (3-byte)", bytesToString({0xE1, 0x41, 0x80}), 2U, false});
        cases.push_back({"bad 3rd byte (3-byte)", bytesToString({0xE1, 0x80, 0x41}), 3U, false});
        cases.push_back({"bad 2nd byte (4-byte)", bytesToString({0xF0, 0x41, 0x80, 0x80}), 2U, false});

        for (std::size_t i = 0; i < cases.size(); ++i) {
            auto entry = cases[i];
            if (entry.truncated) {
                entry.expectedIndex = entry.data.size();
            }
            runWithContext(
                SOURCE_LOCATION(),
                [&]() {
                    Decoder decoder{entry.data};
                    auto span = decoder.buffer();
                    std::size_t pos = 0;

                    REQUIRE_THROWS_AS(Error, Decoder::skipChar(span, pos));
                    // Position must not have advanced on error
                    REQUIRE_EQUAL(pos, 0U);

                    // countAll should throw with the same error as it internally uses skipChar
                    REQUIRE_THROWS_AS(Error, decoder.countAll());

                    // verify uses decodeAll and should also fail on these inputs
                    REQUIRE_FALSE(decoder.verify());
                },
                [&]() { return std::format("skipChar error case {}: {}", i, entry.desc); });
        }
    }
};
