// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExCharClassBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api CharClasses)
class RegExCharClassTest final : public UNITTEST_SUBCLASS(RegExCharClassBase) {
public:
    /// The test cases for character class matching.
    /// Do not use the character `xyz` in the patterns, as they are used as prefixes in
    /// some of the test cases where only a single character is matched.
    inline static const auto charClassTestCases = CharClassTestCases{
        // --- Literals ---
        CharClassTestCase{
            .pattern = EL_STR("[a]"),
            .matches = {U'a'},
            .notMatches = {U'b', U'A', U'ä'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[abc]"),
            .matches = {U'a', U'b', U'c'},
            .notMatches = {U'd', U'A', U' '}
        },
        CharClassTestCase{
            .pattern = EL_STR("[^abc]"),
            .matches = {U'd', U'A', U' ', U'ä'},
            .notMatches = {U'a', U'b', U'c'}
        },

        // --- Ranges ---
        CharClassTestCase{
            .pattern = EL_STR("[a-c]"),
            .matches = {U'a', U'b', U'c'},
            .notMatches = {U'd', U'A', U'`', U'{'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[0-9]"),
            .matches = {U'0', U'5', U'9'},
            .notMatches = {U'a', U'/', U':'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[a-c0-1]"),
            .matches = {U'a', U'b', U'c', U'0', U'1'},
            .notMatches = {U'd', U'2', U'A'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[a-zA-Z]"),
            .matches = {U'a', U'm', U'z', U'A', U'M', U'Z'},
            .notMatches = {U'0', U'_', U' '}
        },

        // --- Special characters in classes ---
        CharClassTestCase{
            .pattern = EL_STR("[\\^]"),
            .matches = {U'^'},
            .notMatches = {U'a', U'\\'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[\\-]"),
            .matches = {U'-'},
            .notMatches = {U'a'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[-a]"),
            .matches = {U'-', U'a'},
            .notMatches = {U'b'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[\\-\\]\\[]"),
            .matches = {U'-', U']', U'['},
            .notMatches = {U'a', U'\\'}
        },

        // --- Character types in classes ---
        CharClassTestCase{
            .pattern = EL_STR("[\\d]"),
            .matches = {U'0', U'9', U'٠'},
            .notMatches = {U'a', U' '}
        },
        CharClassTestCase{
            .pattern = EL_STR("[\\s]"),
            .matches = {U' ', U'\t'},
            .notMatches = {U'a', U'0', U'\n', U'\r'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[\\w]"),
            .matches = {U'a', U'0', U'_', U'ä'},
            .notMatches = {U' ', U'.'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[\\h]"),
            .matches = {U' ', U'\t'},
            .notMatches = {U'\n', U'a'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[\\v]"),
            .matches = {U'\n', U'\r'},
            .notMatches = {U' ', U'a'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[\\p{L}]"),
            .matches = {U'a', U'ä', U'Λ'},
            .notMatches = {U'0', U' '}
        },
        CharClassTestCase{
            .pattern = EL_STR("[a\\db]"),
            .matches = {U'a', U'5', U'b'},
            .notMatches = {U'c', U' '}
        },

        // --- Character type escapes ---
        CharClassTestCase{
            .pattern = EL_STR("."),
            .matches = {U'a', U'0', U' ', U'ä', U'💩'},
            .notMatches = {U'\n'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\d"),
            .matches = {U'0', U'9', U'٠'},
            .notMatches = {U'a', U' '}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\D"),
            .matches = {U'a', U' ', U'ä'},
            .notMatches = {U'0', U'9', U'٠'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\s"),
            .matches = {U' ', U'\t', U' '},
            .notMatches = {U'a', U'0', U'\n', U'\r'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\S"),
            .matches = {U'a', U'0', U'ä', U'\n', U'\r'},
            .notMatches = {U' ', U'\t'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\w"),
            .matches = {U'a', U'Z', U'0', U'9', U'_', U'ä'},
            .notMatches = {U' ', U'.', U'💩'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\W"),
            .matches = {U' ', U'.', U'💩'},
            .notMatches = {U'a', U'0', U'_'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\h"),
            .matches = {U' ', U'\t', U' '},
            .notMatches = {U'\n', U'a'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\H"),
            .matches = {U'\n', U'a'},
            .notMatches = {U' ', U' '}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\v"),
            .matches = {U'\n', U'\r', U'\f'},
            .notMatches = {U' ', U'a'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\V"),
            .matches = {U' ', U'a'},
            .notMatches = {U'\n', U'\r'}
        },

        // --- Unicode categories ---
        CharClassTestCase{
            .pattern = EL_STR("\\p{L}"),
            .matches = {U'a', U'A', U'ä', U'Λ'},
            .notMatches = {U'0', U' ', U'.'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\p{Lu}"),
            .matches = {U'A', U'Λ'},
            .notMatches = {U'a', U'λ', U'0'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\p{Uppercase_Letter}"),
            .matches = {U'A', U'Λ'},
            .notMatches = {U'a', U'λ', U'0'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\p{lowercase_letter}"),
            .matches = {U'a', U'λ'},
            .notMatches = {U'A', U'Λ', U'0'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\P{L}"),
            .matches = {U'0', U' ', U'.', U'💩'},
            .notMatches = {U'a', U'ä'}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\p{Nd}"),
            .matches = {U'0', U'9', U'٠'},
            .notMatches = {U'a', U' '}
        },
        CharClassTestCase{
            .pattern = EL_STR("\\p{Z}"),
            .matches = {U' ', U' ', U' '},
            .notMatches = {U'a', U'\n'}
        },

        // --- POSIX classes ---
        CharClassTestCase{
            .pattern = EL_STR("[[:digit:]]"),
            .matches = {U'0', U'9', U'٠'},
            .notMatches = {U'a', U' '}
        },
        CharClassTestCase{
            .pattern = EL_STR("[[:alpha:]]"),
            .matches = {U'a', U'A', U'ä'},
            .notMatches = {U'0', U' ', U'_'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[[:alnum:]]"),
            .matches = {U'a', U'0', U'ä', U'٠'},
            .notMatches = {U' ', U'_'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[[:space:]]"),
            .matches = {U' ', U'\t', U'\n'},
            .notMatches = {U'a'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[[:xdigit:]]"),
            .matches = {U'0', U'9', U'a', U'f', U'A', U'F'},
            .notMatches = {U'g', U' '}
        },
        CharClassTestCase{
            .pattern = EL_STR("[[:word:]]"),
            .matches = {U'a', U'0', U'_'},
            .notMatches = {U' ', U'.'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[[:^digit:]]"),
            .matches = {U'a', U' ', U'.'},
            .notMatches = {U'0', U'9'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[[:alpha:][:digit:]]"),
            .matches = {U'a', U'0'},
            .notMatches = {U' ', U'_'}
        },

        // --- Quoted literals ---
        CharClassTestCase{
            .pattern = EL_STR("[\\Qabc\\E]"),
            .matches = {U'a', U'b', U'c'},
            .notMatches = {U'd', U'\\'}
        },
        CharClassTestCase{
            .pattern = EL_STR("[\\Q.-[]\\E]"),
            .matches = {U'.', U'-', U'[', U']'},
            .notMatches = {U'a'}
        },

        // --- Flags ---
        CharClassTestCase{
            .pattern = EL_STR("(?i:[a-c])"),
            .matches = {U'a', U'A', U'b', U'B', U'c', U'C'},
            .notMatches = {U'd', U'D'}
        },
        CharClassTestCase{
            .pattern = EL_STR("(?i:[^a-c])"),
            .matches = {U'd', U'D', U'0'},
            .notMatches = {U'a', U'A', U'b', U'B'}
        },
        CharClassTestCase{
            .pattern = EL_STR("(?i:\\p{Lu})"),
            .matches = {U'A', U'Λ'},
            .notMatches = {U'a', U'λ'}
        },
        CharClassTestCase{
            .pattern = EL_STR("(?a:\\d)"),
            .matches = {U'0', U'9'},
            .notMatches = {U'٠', U'a'}
        },
        CharClassTestCase{
            .pattern = EL_STR("(?a:\\w)"),
            .matches = {U'a', U'A', U'0', U'_'},
            .notMatches = {U'ä', U'ö'}
        },
        CharClassTestCase{
            .pattern = EL_STR("(?a:[[:digit:]])"),
            .matches = {U'0', U'9'},
            .notMatches = {U'٠'}
        },
        CharClassTestCase{
            .pattern = EL_STR("(?s:.)"),
            .matches = {U'a', U'\n'},
            .notMatches = {}
        },
        CharClassTestCase{
            .pattern = EL_STR("(?s:\\s)"),
            .matches = {U' ', U'\n'},
            .notMatches = {U'a'}
        },
    };

    TESTED_TARGETS(match)
    void testMatch() {
        // ■ = inserts the test pattern
        // ● = inserts the tested character
        // ⟪ ... ⟫ = marks an expected match in the text.
        const auto testPatterns = PatternTestCases{
            {EL_STR("■"), {EL_STR("⟪●⟫"),  EL_STR("⟪●⟫xyz")}},
            {EL_STR("■xyz"), {EL_STR("⟪●xyz⟫")}},
            {EL_STR("abc■xyz"), {EL_STR("⟪abc●xyz⟫")}},
            {EL_STR("abc■"), {EL_STR("⟪abc●⟫"), EL_STR("⟪abc●⟫xyz")}},
            {EL_STR("►■◄"), {EL_STR("⟪►●◄⟫"), EL_STR("⟪►●◄⟫xyz")}},
        };
        requireCharClassMatch(charClassTestCases, testPatterns, [this](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            REQUIRE_NOTHROW(lastMatch = regex->match(preparedPattern.text));
            REQUIRE(lastMatch != nullptr); // expect a match.
            // validate the matching groups.
            REQUIRE_EQUAL(preparedPattern.expectedGroupLines.size(), 1);
            const auto &firstMatchLocation = preparedPattern.expectedMatchLocations[0];
            auto expectedGroups = std::vector<std::string>{preparedPattern.expectedGroupLines[0]};
            WITH_CONTEXT(requireGroups(expectedGroups));
        });
        requireCharClassNotMatch(charClassTestCases, testPatterns, [&](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            REQUIRE_NOTHROW(lastMatch = regex->match(preparedPattern.text));
            REQUIRE(lastMatch == nullptr); // expect no match.
        });
    }

    TESTED_TARGETS(fullMatch)
    void testFullMatch() {
        // ■ = inserts the test pattern
        // ● = inserts the tested character
        // ⟪ ... ⟫ = marks an expected match in the text.
        const auto testPatterns = PatternTestCases{
            {EL_STR("■"), {EL_STR("⟪●⟫")}},
            {EL_STR("■xyz"), {EL_STR("⟪●xyz⟫")}},
            {EL_STR("abc■xyz"), {EL_STR("⟪abc●xyz⟫")}},
            {EL_STR("►■◄"), {EL_STR("⟪►●◄⟫")}},
        };
        requireCharClassMatch(charClassTestCases, testPatterns, [this](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            REQUIRE_NOTHROW(lastMatch = regex->fullMatch(preparedPattern.text));
            REQUIRE(lastMatch != nullptr); // expect a match.
            // validate the matching groups.
            REQUIRE_EQUAL(preparedPattern.expectedGroupLines.size(), 1);
            const auto &firstMatchLocation = preparedPattern.expectedMatchLocations[0];
            auto expectedGroups = std::vector<std::string>{preparedPattern.expectedGroupLines[0]};
            WITH_CONTEXT(requireGroups(expectedGroups));
        });
        requireCharClassNotMatch(charClassTestCases, testPatterns, [&](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            REQUIRE_NOTHROW(lastMatch = regex->fullMatch(preparedPattern.text));
            REQUIRE(lastMatch == nullptr); // expect no match.
        });
    }

    TESTED_TARGETS(findFirst)
    void testFindFirst() {
        // ■ = inserts the test pattern
        // ● = inserts the tested character
        // ⟪ ... ⟫ = marks an expected match in the text.
        const auto testPatterns = PatternTestCases{
            {EL_STR("■"), {EL_STR("⟪●⟫")}},
            {EL_STR("■xyz"), {EL_STR("⟪●xyz⟫")}},
            {EL_STR("abc■xyz"), {EL_STR("⟪abc●xyz⟫")}},
            {EL_STR("►■◄"), {EL_STR("⟪►●◄⟫")}},
        };
        requireCharClassMatch(charClassTestCases, testPatterns, [this](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            REQUIRE_NOTHROW(lastMatch = regex->findFirst(preparedPattern.text));
            REQUIRE(lastMatch != nullptr); // expect a match.
            // validate the matching groups.
            REQUIRE_EQUAL(preparedPattern.expectedGroupLines.size(), 1);
            const auto &firstMatchLocation = preparedPattern.expectedMatchLocations[0];
            auto expectedGroups = std::vector<std::string>{preparedPattern.expectedGroupLines[0]};
            WITH_CONTEXT(requireGroups(expectedGroups));
        });
        requireCharClassNotMatch(charClassTestCases, testPatterns, [&](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            REQUIRE_NOTHROW(lastMatch = regex->findFirst(preparedPattern.text));
            REQUIRE(lastMatch == nullptr); // expect no match.
        });
    }

    TESTED_TARGETS(findAll)
    void testFindAll() {
        // ■ = inserts the test pattern
        // ● = inserts the tested character
        // ⟪ ... ⟫ = marks an expected match in the text.
        const auto testPatterns = PatternTestCases{
                {EL_STR("■"), {
                    EL_STR("⟪●⟫"),
                    EL_STR("⟪●⟫⟪●⟫⟪●⟫")}},
                {EL_STR("■xyz"), {
                    EL_STR("⟪●xyz⟫")}},
                {EL_STR("abc■xyz"), {
                    EL_STR("⟪abc●xyz⟫")}},
                {EL_STR("►■◄"), {
                    EL_STR("⟪►●◄⟫")}},
            };
        requireCharClassMatch(charClassTestCases, testPatterns, [this](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            std::size_t index = 0;
            for (const auto &match : regex->findAll(preparedPattern.text)) {
                lastMatch = match;
                REQUIRE(index < preparedPattern.expectedGroupLines.size());
                const auto &firstMatchLocation = preparedPattern.expectedMatchLocations[index];
                auto expectedGroups = std::vector<std::string>{preparedPattern.expectedGroupLines[index]};
                WITH_CONTEXT(requireGroups(expectedGroups));
                index += 1;
            }
        });
        requireCharClassNotMatch(charClassTestCases, testPatterns, [&](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            std::size_t index = 0;
            for (const auto &match : regex->findAll(preparedPattern.text)) {
                lastMatch = match;
                index += 1;
            }
            REQUIRE_EQUAL(index, 0);
        });
    }

    void testCollectAll() {
        // ■ = inserts the test pattern
        // ● = inserts the tested character
        // ⟪ ... ⟫ = marks an expected match in the text.
        const auto testPatterns = PatternTestCases{
                    {EL_STR("■"), {
                        EL_STR("⟪●⟫"),
                        EL_STR("⟪●⟫⟪●⟫⟪●⟫")}},
                    {EL_STR("■xyz"), {
                        EL_STR("⟪●xyz⟫")}},
                    {EL_STR("abc■xyz"), {
                        EL_STR("⟪abc●xyz⟫")}},
                    {EL_STR("►■◄"), {
                        EL_STR("⟪►●◄⟫")}},
                };
        requireCharClassMatch(charClassTestCases, testPatterns, [this](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            std::size_t index = 0;
            for (const auto &match : regex->collectAll(preparedPattern.text)) {
                lastMatch = match;
                REQUIRE(index < preparedPattern.expectedGroupLines.size());
                const auto &firstMatchLocation = preparedPattern.expectedMatchLocations[index];
                auto expectedGroups = std::vector<std::string>{preparedPattern.expectedGroupLines[index]};
                WITH_CONTEXT(requireGroups(expectedGroups));
                index += 1;
            }
        });
        requireCharClassNotMatch(charClassTestCases, testPatterns, [&](const PreparedPattern &preparedPattern) -> void {
            REQUIRE_NOTHROW(regex = RegEx::compile(preparedPattern.pattern));
            std::size_t index = 0;
            for (const auto &match : regex->collectAll(preparedPattern.text)) {
                lastMatch = match;
                index += 1;
            }
            REQUIRE_EQUAL(index, 0);
        });
    }
};
