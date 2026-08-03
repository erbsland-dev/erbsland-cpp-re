// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../engine/MockStringMatchView.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/Error.hpp>
#include <erbsland/re/impl/Limits.hpp>
#include <erbsland/re/impl/text/ReplacementParser.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <format>

using namespace el::re;
using impl::CaptureGroupNames;
using impl::ReplacementParser;

TESTED_TARGETS(ReplacementParser)
TAGS(Text Replacement) class ReplacementParserTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testParse_EmptyText() {
        const CaptureGroupNames groupNames;
        auto parser = ReplacementParser{StringView{}, groupNames};
        REQUIRE_NOTHROW(parser.parse());
    }

    void testParse_StaticTextOnly() {
        const CaptureGroupNames groupNames;
        auto parser = ReplacementParser{StringView{EL_STR("abc")}, groupNames};
        const auto replacement = parser.parse();

        String out;
        REQUIRE_NOTHROW(replacement.appendTo(out, nullptr));
        REQUIRE_EQUAL(out, String{EL_STR("abc")});
    }

    void testParse_EscapedBraces() {
        const CaptureGroupNames groupNames;
        auto parser = ReplacementParser{StringView{EL_STR("{{}}")}, groupNames};
        const auto replacement = parser.parse();

        String out;
        REQUIRE_NOTHROW(replacement.appendTo(out, nullptr));
        REQUIRE_EQUAL(out, String{EL_STR("{}")});
    }

    void testParse_GroupReferencesByIndexByNameAndEmpty() {
        constexpr auto text = EL_STR("abcd");
        CaptureGroupList groups;
        groups.emplace_back(0, CaptureRange{0, 4}, StringView{});
        groups.emplace_back(1, CaptureRange{0, 2}, EL_STR("a"));
        groups.emplace_back(2, CaptureRange{2, 4}, EL_STR("b"));
        const auto match = std::make_shared<MockStringMatchView>(ConstRegExPtr{}, std::move(groups), text);
        REQUIRE(match != nullptr);

        const CaptureGroupNames groupNames{
            String{EL_STR("a")},
            String{EL_STR("b")},
        };

        auto parser = ReplacementParser{StringView{EL_STR("{a}-{b}-{0}-{2}-{1}-{}-{{-}}")}, groupNames};
        const auto replacement = parser.parse();

        String out;
        replacement.appendTo(out, match);
        REQUIRE_EQUAL(out, String{EL_STR("ab-cd-abcd-cd-ab-abcd-{-}")});
    }

    void testParse_MixedAndAdjacentExpressions() {
        constexpr auto text = EL_STR("xy");
        CaptureGroupList groups;
        groups.emplace_back(0, CaptureRange{0, 2}, StringView{});
        groups.emplace_back(1, CaptureRange{0, 1}, EL_STR("x"));
        groups.emplace_back(2, CaptureRange{1, 2}, EL_STR("y"));
        const auto match = std::make_shared<MockStringMatchView>(ConstRegExPtr{}, std::move(groups), text);
        REQUIRE(match != nullptr);

        const CaptureGroupNames groupNames{
            String{EL_STR("x")},
            String{EL_STR("y")},
        };

        auto parser = ReplacementParser{StringView{EL_STR("{1}{2}{x}{y}{X}{Y}")}, groupNames};
        const auto replacement = parser.parse();

        String out;
        replacement.appendTo(out, match);
        REQUIRE_EQUAL(out, String{EL_STR("xyxyxy")});
    }

    void testParse_Error_UnexpectedClosingBrace() {
        const CaptureGroupNames groupNames;
        auto parser = ReplacementParser{StringView{EL_STR("}")}, groupNames};

        try {
            (void)parser.parse();
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
            REQUIRE_EQUAL(e.message(), std::string("Unexpected '}' in replacement expression"));
            REQUIRE_EQUAL(e.index(), static_cast<std::size_t>(1));
        }
    }

    void testParse_Error_UnterminatedExpression() {
        const CaptureGroupNames groupNames;
        auto parser = ReplacementParser{StringView{EL_STR("{")}, groupNames};

        try {
            (void)parser.parse();
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
            REQUIRE_EQUAL(e.message(), std::string("Unterminated replacement expression"));
            REQUIRE_EQUAL(e.index(), static_cast<std::size_t>(1));
        }
    }

    void testParse_Error_InvalidCharacterInExpression() {
        const CaptureGroupNames groupNames;
        auto parser = ReplacementParser{StringView{EL_STR("{!}")}, groupNames};

        try {
            (void)parser.parse();
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
            REQUIRE_EQUAL(e.message(), std::string("Invalid character in replacement expression"));
            REQUIRE_EQUAL(e.index(), static_cast<std::size_t>(1));
        }
    }

    void testParse_Error_InvalidCharacterAfterGroupIndex() {
        const CaptureGroupNames groupNames;
        auto parser = ReplacementParser{StringView{EL_STR("{1a}")}, groupNames};

        try {
            (void)parser.parse();
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
            REQUIRE_EQUAL(
                e.message(), std::string("Invalid character in replacement expression. Expected a group index"));
            REQUIRE_EQUAL(e.index(), static_cast<std::size_t>(2));
        }
    }

    void testParse_Error_InvalidCharacterAfterGroupName() {
        const CaptureGroupNames groupNames;
        auto parser = ReplacementParser{StringView{EL_STR("{ab-}")}, groupNames};

        try {
            (void)parser.parse();
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
            REQUIRE_EQUAL(
                e.message(), std::string("Invalid character in replacement expression. Expected a group name"));
            REQUIRE_EQUAL(e.index(), static_cast<std::size_t>(3));
        }
    }

    void testParse_Error_UnknownGroupName() {
        const CaptureGroupNames groupNames{
            String{EL_STR("a")},
        };
        auto parser = ReplacementParser{StringView{EL_STR("{b}")}, groupNames};

        try {
            (void)parser.parse();
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
            REQUIRE_EQUAL(e.message(), std::string("Group name not found in this pattern"));
            REQUIRE_EQUAL(e.index(), static_cast<std::size_t>(3));
        }
    }

    void testParse_Error_MaxReplacementTextLengthExceeded() {
        using impl::limits::maximumReplacementTextLength;

        String text;
        text.resize(maximumReplacementTextLength + 2, static_cast<String::value_type>('a'));

        const CaptureGroupNames groupNames;
        auto parser = ReplacementParser{StringView{text}, groupNames};

        try {
            (void)parser.parse();
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
            REQUIRE_EQUAL(e.message(), std::string("The replacement text exceeds the maximum length of {} characters"));
            REQUIRE_EQUAL(e.index(), static_cast<std::size_t>(maximumReplacementTextLength + 1));
        }
    }
};
