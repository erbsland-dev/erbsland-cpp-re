// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../engine/MockStringMatch.hpp"
#include "../StringHelper.hpp"

#include <erbsland/unittest/UnitTest.hpp>

#include <stdexcept>

using namespace el::re;

TESTED_TARGETS(Match)
TAGS(Api Captures)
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
        const auto lettersContent = match->content(EL_STR("LETTERS"));
        REQUIRE_EQUAL(lettersContent, EL_STR("abc"));
        const auto digitsGroup = match->group(EL_STR("DIGITS"));
        REQUIRE_EQUAL(digitsGroup.index(), 2U);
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
        const auto wholeContent = match->content();
        REQUIRE_EQUAL(wholeContent, EL_STR("abc123"));
        const auto indexedLettersContent = match->content(1);
        REQUIRE_EQUAL(indexedLettersContent, EL_STR("abc"));
        const auto namedLettersContent = match->content(EL_STR("letters"));
        REQUIRE_EQUAL(namedLettersContent, EL_STR("abc"));
        const auto indexedDigitsContent = match->content(2);
        REQUIRE_EQUAL(indexedDigitsContent, EL_STR("123"));
        const auto namedDigitsContent = match->content(EL_STR("digits"));
        REQUIRE_EQUAL(namedDigitsContent, EL_STR("123"));
        REQUIRE(match->content(3).empty());
        REQUIRE(match->content(EL_STR("empty")).empty());

        // begin()/end() (group 0)
        const auto wholeMatchBegin = match->begin();
        REQUIRE_EQUAL(wholeMatchBegin, 0U);
        const auto wholeMatchEnd = match->end();
        REQUIRE_EQUAL(wholeMatchEnd, 6U);

        // begin()/end() (by index)
        const auto indexedMatchBegin = match->begin(2);
        REQUIRE_EQUAL(indexedMatchBegin, 3U);
        const auto indexedMatchEnd = match->end(2);
        REQUIRE_EQUAL(indexedMatchEnd, 6U);

        // begin()/end() (by name)
        const auto namedMatchBegin = match->begin(EL_STR("digits"));
        REQUIRE_EQUAL(namedMatchBegin, 3U);
        const auto namedMatchEnd = match->end(EL_STR("digits"));
        REQUIRE_EQUAL(namedMatchEnd, 6U);

        // range() matches begin/end
        const auto wholeRange = match->range();
        const auto wholeBegin = match->begin();
        REQUIRE_EQUAL(wholeRange.begin(), wholeBegin);
        const auto wholeEnd = match->end();
        REQUIRE_EQUAL(wholeRange.end(), wholeEnd);
        const auto indexedRange = match->range(2);
        const auto indexedBegin = match->begin(2);
        REQUIRE_EQUAL(indexedRange.begin(), indexedBegin);
        const auto indexedEnd = match->end(2);
        REQUIRE_EQUAL(indexedRange.end(), indexedEnd);
        const auto namedRange = match->range(EL_STR("digits"));
        const auto namedBegin = match->begin(EL_STR("digits"));
        REQUIRE_EQUAL(namedRange.begin(), namedBegin);
        const auto namedEnd = match->end(EL_STR("digits"));
        REQUIRE_EQUAL(namedRange.end(), namedEnd);

        // group()
        const auto wholeGroup = match->group();
        REQUIRE_EQUAL(wholeGroup.index(), 0U);
        REQUIRE_EQUAL(wholeGroup.range(), wholeRange);
        REQUIRE(wholeGroup.name().empty());

        const auto indexedGroup = match->group(2);
        REQUIRE_EQUAL(indexedGroup.index(), 2U);
        REQUIRE_EQUAL(indexedGroup.name(), EL_STR("digits"));
        REQUIRE_EQUAL(indexedGroup.range(), indexedRange);

        const auto namedGroup = match->group(EL_STR("digits"));
        REQUIRE_EQUAL(namedGroup.index(), 2U);
        REQUIRE_EQUAL(namedGroup.range(), namedRange);
    }

    void testRangeAndGroupAccessByIndexAndName() {
        constexpr auto text = EL_STR("abc123xyz");
        CaptureGroupList groups;
        groups.emplace_back(0, CaptureRange{0, 6}, StringView{});
        groups.emplace_back(1, CaptureRange{3, 6}, EL_STR("digits"));
        const auto match = std::make_shared<MockStringMatch>(ConstRegExPtr{}, std::move(groups), text);

        const auto wholeRange = match->range();
        REQUIRE_EQUAL(wholeRange.begin(), 0U);
        REQUIRE_EQUAL(wholeRange.end(), 6U);
        const auto indexedRange = match->range(1);
        REQUIRE_EQUAL(indexedRange.begin(), 3U);
        REQUIRE_EQUAL(indexedRange.end(), 6U);
        const auto namedRange = match->range(EL_STR("digits"));
        REQUIRE_EQUAL(namedRange.begin(), 3U);
        REQUIRE_EQUAL(namedRange.end(), 6U);

        const auto wholeGroup = match->group();
        const auto wholeGroupRange = wholeGroup.range();
        REQUIRE_EQUAL(wholeGroup.index(), 0U);
        REQUIRE_EQUAL(wholeGroupRange.begin(), 0U);
        REQUIRE_EQUAL(wholeGroupRange.end(), 6U);

        const auto indexedGroup = match->group(1);
        REQUIRE_EQUAL(indexedGroup.index(), 1U);
        REQUIRE_EQUAL(indexedGroup.name(), EL_STR("digits"));
        const auto namedGroup = match->group(EL_STR("digits"));
        const auto namedGroupRange = namedGroup.range();
        REQUIRE_EQUAL(namedGroup.index(), 1U);
        REQUIRE_EQUAL(namedGroupRange.begin(), 3U);
        REQUIRE_EQUAL(namedGroupRange.end(), 6U);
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
