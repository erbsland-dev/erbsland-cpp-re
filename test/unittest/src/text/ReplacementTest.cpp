// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../engine/MockStringMatchView.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/impl/text/Replacement.hpp>
#include <erbsland/unittest/UnitTest.hpp>

using namespace el::re;
using impl::Replacement;

TESTED_TARGETS(Replacement)
TAGS(Text Replacement)
class ReplacementTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testAppendTo_EmptyReplacementDoesNothing() {
        const auto replacement = Replacement{};
        String out{EL_STR("prefix")};
        REQUIRE_NOTHROW(replacement.appendTo(out, nullptr));
        const String expected{EL_STR("prefix")};
        REQUIRE_EQUAL(out, expected);
    }

    void testAppendToAndSize_StaticTextOnly() {
        Replacement replacement;
        replacement.addStaticText(String{EL_STR("abc")});
        replacement.addStaticText(String{EL_STR("def")});

        const auto size = replacement.size(nullptr);
        REQUIRE_EQUAL(size, std::size_t{6});

        String out;
        replacement.appendTo(out, nullptr);
        const String expected{EL_STR("abcdef")};
        REQUIRE_EQUAL(out, expected);
    }

    void testAppendToAndSize_CaptureGroups() {
        constexpr auto text = EL_STR("abcd");
        CaptureGroupList groups;
        groups.emplace_back(0, CaptureRange{0, 4}, StringView{});
        groups.emplace_back(1, CaptureRange{0, 2}, StringView{});
        groups.emplace_back(2, CaptureRange{2, 4}, StringView{});
        const auto match = std::make_shared<MockStringMatchView>(ConstRegExPtr{}, std::move(groups), text);
        REQUIRE(match != nullptr);

        Replacement replacement;
        replacement.addStaticText(String{EL_STR("<")});
        replacement.addCaptureGroup(2);
        replacement.addStaticText(String{EL_STR(">-")});
        replacement.addCaptureGroup(1);
        replacement.addStaticText(String{EL_STR("-")});
        replacement.addCaptureGroup(0);

        const auto size = replacement.size(match);
        constexpr std::size_t expectedSize = 1 + 2 + 2 + 2 + 1 + 4;
        REQUIRE_EQUAL(size, expectedSize);

        String out;
        replacement.appendTo(out, match);
        const String expected{EL_STR("<cd>-ab-abcd")};
        REQUIRE_EQUAL(out, expected);
    }
};
