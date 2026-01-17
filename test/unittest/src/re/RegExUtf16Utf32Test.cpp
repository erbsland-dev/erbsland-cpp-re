// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "../TestHelper.hpp"

#include <erbsland/re/RegEx.hpp>
#include <erbsland/unittest/UnitTest.hpp>


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Unicode)
class RegExUtf16Utf32Test final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testFullMatchUtf16AndGroups() {
        const auto re = RegEx::compile(EL_STR("(A)(😀)(B)"));
        const std::u16string text = u"A\U0001F600B";

        const auto m = re->fullMatch(text);
        REQUIRE(m != nullptr);
        REQUIRE_EQUAL(m->begin(), 0U);
        REQUIRE_EQUAL(m->end(), 4U); // A + surrogate pair + B

        REQUIRE(m->content() == std::u16string_view{text});
        REQUIRE(m->content(1) == std::u16string_view{text}.substr(0, 1));
        REQUIRE(m->content(2) == std::u16string_view{text}.substr(1, 2));
        REQUIRE(m->content(3) == std::u16string_view{text}.substr(3, 1));
    }

    void testFullMatchUtf32AndGroups() {
        const auto re = RegEx::compile(EL_STR("(A)(😀)(B)"));
        const std::u32string text = U"A\U0001F600B";

        const auto m = re->fullMatch(text);
        REQUIRE(m != nullptr);
        REQUIRE_EQUAL(m->begin(), 0U);
        REQUIRE_EQUAL(m->end(), 3U);

        REQUIRE(m->content() == std::u32string_view{text});
        REQUIRE(m->content(1) == std::u32string_view{text}.substr(0, 1));
        REQUIRE(m->content(2) == std::u32string_view{text}.substr(1, 1));
        REQUIRE(m->content(3) == std::u32string_view{text}.substr(2, 1));
    }

    void testFindAllUtf16ViewEmojiTwice() {
        const auto re = RegEx::compile(EL_STR("😀"));
        const std::u16string text = u"\U0001F600\U0001F600";

        const auto matches = re->collectAllView(std::u16string_view{text});
        REQUIRE_EQUAL(matches.size(), 2U);

        REQUIRE_EQUAL(matches[0]->begin(), 0U);
        REQUIRE_EQUAL(matches[0]->end(), 2U);
        REQUIRE_EQUAL(matches[1]->begin(), 2U);
        REQUIRE_EQUAL(matches[1]->end(), 4U);
    }

    void testFindAllUtf32ViewEmojiTwice() {
        const auto re = RegEx::compile(EL_STR("😀"));
        const std::u32string text = U"\U0001F600\U0001F600";

        const auto matches = re->collectAllView(std::u32string_view{text});
        REQUIRE_EQUAL(matches.size(), 2U);

        REQUIRE_EQUAL(matches[0]->begin(), 0U);
        REQUIRE_EQUAL(matches[0]->end(), 1U);
        REQUIRE_EQUAL(matches[1]->begin(), 1U);
        REQUIRE_EQUAL(matches[1]->end(), 2U);
    }
};
