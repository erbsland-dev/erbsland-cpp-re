// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "RegExBase.hpp"

#include <erbsland/re/Error.hpp>

#include <stdexcept>

using namespace el::re;

TESTED_TARGETS(RegEx replaceAll)
TAGS(Api)
class RegExReplaceAllTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:
    void testReplaceAllExpression_BasicAndEdgeCases() {
        WITH_CONTEXT(requireCompile(EL_STR("a")));

        const auto testCases = ReplaceTestCases{
            // Basic replacement and preservation of non-matching parts.
            {EL_STR("aXa"), EL_STR("b"), EL_STR("bXb")},
            // No matches.
            {EL_STR("xyz"), EL_STR("b"), EL_STR("xyz")},
            // Replacement expression can be empty.
            {EL_STR("aXa"), EL_STR(""), EL_STR("X")},
            // Empty input with non-empty replacement must still return empty (no match).
            {EL_STR(""), EL_STR("b"), EL_STR("")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));

        // Special-case: both empty must return empty without requiring engine work.
        const auto result = regex->replaceAll(StringView{}, StringView{});
        const String expected;
        REQUIRE_EQUAL(result, expected);
    }

    void testReplaceAllExpression_CaptureGroupsByIndexAndEmptyExpression() {
        WITH_CONTEXT(requireCompile(EL_STR("(a)(b(c))")));

        const auto testCases = ReplaceTestCases{
            // By-index.
            {EL_STR("abc"), EL_STR("{1}-{2}-{3}"), EL_STR("a-bc-c")},
            // Full match.
            {EL_STR("...abc..."), EL_STR("[{0}]"), EL_STR("...[abc]...")},
            // Empty replacement expression `{}` is an alias for `{0}`.
            {EL_STR("...abc..."), EL_STR("[{}]"), EL_STR("...[abc]...")},
            // Adjacent expressions.
            {EL_STR("abc"), EL_STR("{3}{2}{1}"), EL_STR("cbca")},
        };

        WITH_CONTEXT(requireReplaceAll(testCases));
    }

    void testReplaceAllExpression_NamedGroupsAndEscapedBraces() {
        WITH_CONTEXT(requireCompile(EL_STR("(?<first>a)(?<second>b)")));

        const auto testCases = ReplaceTestCases{
            // Named groups (case-folded).
            {EL_STR("ab"), EL_STR("{first}-{second}-{FIRST}-{SECOND}"), EL_STR("a-b-a-b")},
            // Escaped braces in static text.
            {EL_STR("ab"), EL_STR("{{{first}}}-{{{second}}}"), EL_STR("{a}-{b}")},
            {EL_STR("ab"), EL_STR("{{}}"), EL_STR("{}")},
        };
        WITH_CONTEXT(requireReplaceAll(testCases));
    }

    void testReplaceAllExpression_Errors() {
        WITH_CONTEXT(requireCompile(EL_STR("(?<first>a)(b)")));

        // Parser errors (Format).
        {
            try {
                (void)regex->replaceAll(EL_STR("ab"), EL_STR("}"));
                REQUIRE(false);
            } catch (const Error &e) {
                REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
                REQUIRE_EQUAL(e.message(), "Unexpected '}' in replacement expression");
            }
        }
        {
            try {
                (void)regex->replaceAll(EL_STR("ab"), EL_STR("{"));
                REQUIRE(false);
            } catch (const Error &e) {
                REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
                REQUIRE_EQUAL(e.message(), "Unterminated replacement expression");
            }
        }
        {
            try {
                (void)regex->replaceAll(EL_STR("ab"), EL_STR("{1a}"));
                REQUIRE(false);
            } catch (const Error &e) {
                REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
                REQUIRE_EQUAL(e.message(), "Invalid character in replacement expression. Expected a group index");
            }
        }
        {
            try {
                (void)regex->replaceAll(EL_STR("ab"), EL_STR("{unknown}"));
                REQUIRE(false);
            } catch (const Error &e) {
                REQUIRE_EQUAL(e.category(), ErrorCategory::Format);
                REQUIRE_EQUAL(e.message(), "Group name not found in this pattern");
            }
        }

        // Runtime error: group index out of range is reported by the match.
        REQUIRE_THROWS_AS(std::out_of_range, (void)regex->replaceAll(EL_STR("ab"), EL_STR("{3}")));
    }

    void testReplaceAllFn_BasicAndEdgeCases() {
        WITH_CONTEXT(requireCompile(EL_STR("[a-z]+")));

        std::size_t calls = 0;
        const auto replaceFn = [&calls](const MatchViewPtr &match) -> String {
            calls += 1;
            return String{EL_STR("[")} + String{match->contentView()} + String{EL_STR("]")};
        };
        const auto replacedWords = regex->replaceAll(EL_STR("ab cd"), replaceFn);
        const String expectedWords{EL_STR("[ab] [cd]")};
        REQUIRE_EQUAL(replacedWords, expectedWords);
        REQUIRE_EQUAL(calls, std::size_t{2});

        // No matches -> callback must not be called, input remains unchanged.
        calls = 0;
        const auto unchanged = regex->replaceAll(EL_STR("123"), replaceFn);
        const String expectedUnchanged{EL_STR("123")};
        REQUIRE_EQUAL(unchanged, expectedUnchanged);
        REQUIRE_EQUAL(calls, std::size_t{0});

        // Callback can return empty string.
        calls = 0;
        const auto removedWords = regex->replaceAll(EL_STR("ab cd"), [&calls](const MatchViewPtr &) -> String {
            calls += 1;
            return String{};
        });
        const String expectedRemovedWords{EL_STR(" ")};
        REQUIRE_EQUAL(removedWords, expectedRemovedWords);
        REQUIRE_EQUAL(calls, std::size_t{2});
    }

    void testReplaceAllFn_CallbackThrows() {
        WITH_CONTEXT(requireCompile(EL_STR("[a-z]+")));

        {
            std::size_t calls = 0;
            try {
                (void)regex->replaceAll(EL_STR("ab cd"), [&calls](const MatchViewPtr &) -> String {
                    calls += 1;
                    throw std::runtime_error{"replaceFn failed"};
                });
                REQUIRE(false);
            } catch (const std::runtime_error &e) {
                const std::string message{e.what()};
                REQUIRE_EQUAL(message, "replaceFn failed");
                REQUIRE_EQUAL(calls, std::size_t{1});
            }
        }

        {
            std::size_t calls = 0;
            try {
                (void)regex->replaceAll(EL_STR("ab cd"), [&calls](const MatchViewPtr &) -> String {
                    calls += 1;
                    if (calls == 2) {
                        throw std::runtime_error{"replaceFn failed (second match)"};
                    }
                    return String{EL_STR("X")};
                });
                REQUIRE(false);
            } catch (const std::runtime_error &e) {
                const std::string message{e.what()};
                REQUIRE_EQUAL(message, "replaceFn failed (second match)");
                REQUIRE_EQUAL(calls, std::size_t{2});
            }
        }
    }
};
