// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "../engine/MockStringMatch.hpp"

#include "../StringHelper.hpp"

#include <erbsland/unittest/UnitTest.hpp>

#include <stdexcept>


using namespace el::re;


TESTED_TARGETS(Match) TAGS(Api Captures)
class MatchTest final : public el::UnitTest {
public:
    void testGroupCountAndHasGroupIndex() {
        constexpr auto text = EL_STR("abc123xyz");
        CaptureGroupList groups;
        groups.emplace_back(0, CaptureRange{0, 6}, StringView{});
        groups.emplace_back(1, CaptureRange{0, 3}, EL_STR("letters"));
        groups.emplace_back(2, CaptureRange{3, 6}, EL_STR("digits"));
        groups.emplace_back(3, CaptureRange{6, 6}, EL_STR("empty"));
        const auto match = std::make_shared<MockStringMatch>(ConstRegExPtr{}, std::move(groups), text);

        REQUIRE_EQUAL(match->groupCount(), 4U);

        REQUIRE(match->hasGroupIndex(0));
        REQUIRE(match->hasGroupIndex(1));
        REQUIRE(match->hasGroupIndex(2));
        REQUIRE(match->hasGroupIndex(3));
        REQUIRE_FALSE(match->hasGroupIndex(4));
        REQUIRE_FALSE(match->hasGroupIndex(100));
    }

    void testHasGroupNameIsCaseInsensitiveAndIgnoresEmptyNames() {
        constexpr auto text = EL_STR("abc123xyz");
        CaptureGroupList groups;
        groups.emplace_back(0, CaptureRange{0, 6}, StringView{});
        groups.emplace_back(1, CaptureRange{0, 3}, EL_STR("Letters"));
        groups.emplace_back(2, CaptureRange{3, 6}, EL_STR("digits"));
        groups.emplace_back(3, CaptureRange{6, 6}, StringView{});
        const auto match = std::make_shared<MockStringMatch>(ConstRegExPtr{}, std::move(groups), text);

        REQUIRE(match->hasGroupName(EL_STR("letters")));
        REQUIRE(match->hasGroupName(EL_STR("LETTERS")));
        REQUIRE(match->hasGroupName(EL_STR("Digits")));
        REQUIRE_EQUAL(match->content(EL_STR("LETTERS")), EL_STR("abc"));
        REQUIRE_EQUAL(match->group(EL_STR("DIGITS")).index(), 2U);
        REQUIRE_FALSE(match->hasGroupName(EL_STR("missing")));
        REQUIRE_FALSE(match->hasGroupName(StringView{}));
    }

    void testContentBeginEndRangeAndGroupAccessByIndexAndName() {
        constexpr auto text = EL_STR("abc123xyz");
        CaptureGroupList groups;
        groups.emplace_back(0, CaptureRange{0, 6}, StringView{});
        groups.emplace_back(1, CaptureRange{0, 3}, EL_STR("letters"));
        groups.emplace_back(2, CaptureRange{3, 6}, EL_STR("digits"));
        groups.emplace_back(3, CaptureRange{6, 6}, EL_STR("empty"));
        const auto match = std::make_shared<MockStringMatch>(ConstRegExPtr{}, std::move(groups), text);

        // content()
        REQUIRE_EQUAL(match->content(), EL_STR("abc123"));
        REQUIRE_EQUAL(match->content(1), EL_STR("abc"));
        REQUIRE_EQUAL(match->content(EL_STR("letters")), EL_STR("abc"));
        REQUIRE_EQUAL(match->content(2), EL_STR("123"));
        REQUIRE_EQUAL(match->content(EL_STR("digits")), EL_STR("123"));
        REQUIRE(match->content(3).empty());
        REQUIRE(match->content(EL_STR("empty")).empty());

        // begin()/end() (group 0)
        REQUIRE_EQUAL(match->begin(), 0U);
        REQUIRE_EQUAL(match->end(), 6U);

        // begin()/end() (by index)
        REQUIRE_EQUAL(match->begin(2), 3U);
        REQUIRE_EQUAL(match->end(2), 6U);

        // begin()/end() (by name)
        REQUIRE_EQUAL(match->begin(EL_STR("digits")), 3U);
        REQUIRE_EQUAL(match->end(EL_STR("digits")), 6U);

        // range() matches begin/end
        REQUIRE_EQUAL(match->range().begin(), match->begin());
        REQUIRE_EQUAL(match->range().end(), match->end());
        REQUIRE_EQUAL(match->range(2).begin(), match->begin(2));
        REQUIRE_EQUAL(match->range(2).end(), match->end(2));
        REQUIRE_EQUAL(match->range(EL_STR("digits")).begin(), match->begin(EL_STR("digits")));
        REQUIRE_EQUAL(match->range(EL_STR("digits")).end(), match->end(EL_STR("digits")));

        // group()
        REQUIRE_EQUAL(match->group().index(), 0U);
        REQUIRE_EQUAL(match->group().range(), match->range());
        REQUIRE(match->group().name().empty());

        REQUIRE_EQUAL(match->group(2).index(), 2U);
        REQUIRE_EQUAL(match->group(2).name(), EL_STR("digits"));
        REQUIRE_EQUAL(match->group(2).range(), match->range(2));

        REQUIRE_EQUAL(match->group(EL_STR("digits")).index(), 2U);
        REQUIRE_EQUAL(match->group(EL_STR("digits")).range(), match->range(EL_STR("digits")));
    }

    void testRangeAndGroupAccessByIndexAndName() {
        constexpr auto text = EL_STR("abc123xyz");
        CaptureGroupList groups;
        groups.emplace_back(0, CaptureRange{0, 6}, StringView{});
        groups.emplace_back(1, CaptureRange{3, 6}, EL_STR("digits"));
        const auto match = std::make_shared<MockStringMatch>(ConstRegExPtr{}, std::move(groups), text);

        REQUIRE_EQUAL(match->range().begin(), 0U);
        REQUIRE_EQUAL(match->range().end(), 6U);
        REQUIRE_EQUAL(match->range(1).begin(), 3U);
        REQUIRE_EQUAL(match->range(1).end(), 6U);
        REQUIRE_EQUAL(match->range(EL_STR("digits")).begin(), 3U);
        REQUIRE_EQUAL(match->range(EL_STR("digits")).end(), 6U);

        REQUIRE_EQUAL(match->group().index(), 0U);
        REQUIRE_EQUAL(match->group().range().begin(), 0U);
        REQUIRE_EQUAL(match->group().range().end(), 6U);

        REQUIRE_EQUAL(match->group(1).index(), 1U);
        REQUIRE_EQUAL(match->group(1).name(), EL_STR("digits"));
        REQUIRE_EQUAL(match->group(EL_STR("digits")).index(), 1U);
        REQUIRE_EQUAL(match->group(EL_STR("digits")).range().begin(), 3U);
        REQUIRE_EQUAL(match->group(EL_STR("digits")).range().end(), 6U);
    }

    void testRangeAndGroupThrowOnInvalidIndexOrName() {
        constexpr auto text = EL_STR("abc");
        CaptureGroupList groups;
        groups.emplace_back(0, CaptureRange{0, 3}, StringView{});
        const auto match = std::make_shared<MockStringMatch>(ConstRegExPtr{}, std::move(groups), text);

        REQUIRE_THROWS_AS(std::out_of_range, match->content(1));
        REQUIRE_THROWS_AS(std::out_of_range, match->content(EL_STR("missing")));
        REQUIRE_THROWS_AS(std::out_of_range, match->begin(1));
        REQUIRE_THROWS_AS(std::out_of_range, match->begin(EL_STR("missing")));
        REQUIRE_THROWS_AS(std::out_of_range, match->end(1));
        REQUIRE_THROWS_AS(std::out_of_range, match->end(EL_STR("missing")));
        REQUIRE_THROWS_AS(std::out_of_range, match->range(1));
        REQUIRE_THROWS_AS(std::out_of_range, match->group(1));
        REQUIRE_THROWS_AS(std::out_of_range, match->range(EL_STR("missing")));
        REQUIRE_THROWS_AS(std::out_of_range, match->group(EL_STR("missing")));
    }
};
