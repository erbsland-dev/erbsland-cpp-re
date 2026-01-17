// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/RegEx.hpp>
#include <erbsland/re/diagnostics/Disassembler.hpp>
#include <erbsland/re/impl/diagnostics/Lines.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <string>
#include <string_view>


using namespace el::re;
using impl::Lines;


class RegExBase : public TestHelper {
public:
    String pattern;
    Flags flags;
    Settings settings;
    RegExPtr regex;
    String text;
    MatchBasePtr lastMatch;
    Lines matchLines;
    String textWithReplacements;

    void setUp() override {
        pattern = {};
        flags = {};
        settings = {};
        regex = nullptr;
        lastMatch = nullptr;
        text = {};
        matchLines = {};
        textWithReplacements = {};
    }

    auto createGroupLines() noexcept -> std::vector<std::string> {
        if (lastMatch == nullptr) {
            return {};
        }
        std::vector<std::string> result;
        for (std::size_t i = 0; i < lastMatch->groupCount(); ++i) {
            StringView content;
            if (const auto match = std::dynamic_pointer_cast<Match>(lastMatch)) {
                content = match->content(i);
            } else if (const auto matchView = std::dynamic_pointer_cast<MatchView>(lastMatch)) {
                content = matchView->contentView(i);
            }
            auto line = std::format(
                "{:02}: {:04}-{:04} '{}'",
                i,
                lastMatch->begin(i),
                lastMatch->end(i),
                impl::toSafeString(content));
            result.emplace_back(std::move(line));
        }
        return result;
    }

    auto additionalErrorMessages() -> std::string override {
        try {
            std::string msg;
            msg += std::format("pattern: \"{}\"\n", impl::toSafeString(pattern));
            msg += std::format("flags: {}\n", flags);
            msg += std::format("settings: {}\n", settings);
            if (regex == nullptr) {
                msg += "regex: <null>";
            } else {
                const auto disassembler = diagnostics::Disassembler{regex};
                for (const auto &line : disassembler.disassemble()) {
                    msg += line;
                    msg += "\n";
                }
            }
            msg += std::format("text: \"{}\"\n", impl::toSafeString(text));
            if (lastMatch == nullptr) {
                msg += "lastMatch: <null>\n";
            } else {
                msg += "captureGroups = \n";
                for (const auto &line : createGroupLines()) {
                    msg += line;
                    msg += "\n";
                }
            }
            if (!matchLines.empty()) {
                msg += "matchLines = \n";
                if (matchLines.size() > 50) {
                    for (std::size_t i = 0; i < 20; ++i) {
                        msg += matchLines[i];
                        msg += "\n";
                    }
                    msg += std::format("(... omitted {} lines ...)\n", matchLines.size() - 40);
                    for (std::size_t i = matchLines.size() - 20; i < matchLines.size(); ++i) {
                        msg += matchLines[i];
                        msg += "\n";
                    }
                } else {
                    for (const auto &line : matchLines) {
                        msg += line;
                        msg += "\n";
                    }
                }
            }
            msg += std::format("textWithReplacements: \"{}\"\n", impl::toSafeString(textWithReplacements));
            return msg;
        } catch (...) {
            return "Unexpected exception while formatting diagnostics.";
        }
    }

    void requireCompile(const StringView pattern, const Flags flags = {}, const Settings settings = {}) {
        this->pattern = String{pattern};
        this->flags = flags;
        this->settings = settings;
        REQUIRE_NOTHROW(regex = RegEx::compile(pattern, flags, settings));
        REQUIRE(regex != nullptr);
    }

    void requireCompileFail(const StringView pattern, const Flags flags = {}, const Settings settings = {}) {
        this->pattern = String{pattern};
        this->flags = flags;
        this->settings = settings;
        REQUIRE_THROWS(regex = RegEx::compile(pattern, flags, settings));
    }

    // --- MATCH tests ---

    void requireMatchView(const StringView text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        REQUIRE_NOTHROW(lastMatch = regex->matchView(text));
        REQUIRE(lastMatch != nullptr);
    }

    void requireMatch(const String &text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        REQUIRE_NOTHROW(lastMatch = regex->match(text));
        REQUIRE(lastMatch != nullptr);
    }

    void requireNoMatch(const StringView &text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        REQUIRE_NOTHROW(lastMatch = regex->matchView(text));
        REQUIRE(lastMatch == nullptr);
    }

    void requireNoMatch(const std::vector<StringView> &testCases) {
        for (const auto &testCase : testCases) {
            WITH_CONTEXT(requireNoMatch(testCase));
        }
    }

    /// @param text The text to match.
    /// @param begin The position in the text where the match starts.
    /// @param expectedMatch The expected match result. If empty, the entire text is expected to match.
    void requireMatchWithNoneCapGroups(
        const StringView text,
        InputPosition begin = 0,
        const std::optional<StringView> &expectedMatch = std::nullopt) {

        auto expectedStr = text;
        if (expectedMatch.has_value()) {
            expectedStr = expectedMatch.value();
        }
        auto expectedGroupLine = std::format(
            "00: {:04}-{:04} '{}'",
            begin,
            begin + expectedStr.size(),
            impl::toSafeString(expectedStr));
        WITH_CONTEXT(requireMatchView(text));
        WITH_CONTEXT(requireGroups({expectedGroupLine}));
        WITH_CONTEXT(requireMatch(String{text}));
        WITH_CONTEXT(requireGroups({expectedGroupLine}));
    }

    struct NoCaptureTestCase {
        StringView text;
        InputPosition begin = 0;
        std::optional<StringView> expectedMatch = std::nullopt;
    };
    using NoneCapGroupTestCases = std::vector<NoCaptureTestCase>;

    void requireMatchWithNoneCapGroups(const std::vector<NoCaptureTestCase> &testCases) {
        for (const auto &testCase : testCases) {
            WITH_CONTEXT(requireMatchWithNoneCapGroups(testCase.text, testCase.begin, testCase.expectedMatch));
        }
    }

    // --- FULL MATCH tests ---

    void requireFullMatchView(const StringView text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        REQUIRE_NOTHROW(lastMatch = regex->fullMatchView(text));
        REQUIRE(lastMatch != nullptr);
    }

    void requireFullMatch(const String &text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        REQUIRE_NOTHROW(lastMatch = regex->fullMatch(text));
        REQUIRE(lastMatch != nullptr);
    }

    void requireNoFullMatch(const StringView &text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        REQUIRE_NOTHROW(lastMatch = regex->fullMatchView(text));
        REQUIRE(lastMatch == nullptr);
    }

    void requireNoFullMatch(const std::vector<StringView> &testCases) {
        for (const auto &testCase : testCases) {
            WITH_CONTEXT(requireNoFullMatch(testCase));
        }
    }

    void requireFullMatchWithNoCaptures(const StringView text) {
        auto expectedGroupLine = std::format(
            "00: {:04}-{:04} '{}'",
            0,
            text.size(),
            impl::toSafeString(text));
        WITH_CONTEXT(requireFullMatchView(text));
        WITH_CONTEXT(requireGroups({expectedGroupLine}));
        WITH_CONTEXT(requireFullMatch(String{text}));
        WITH_CONTEXT(requireGroups({expectedGroupLine}));
    }

    void requireFullMatchWithNoCaptures(const std::vector<StringView> &testCases) {
        for (const auto &testCase : testCases) {
            WITH_CONTEXT(requireFullMatchWithNoCaptures(testCase));
        }
    }

    // --- FIND FIRST tests ---

    void requireFindFirstView(const StringView text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        REQUIRE_NOTHROW(lastMatch = regex->findFirstView(text));
    }

    void requireFindFirst(const String &text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        REQUIRE_NOTHROW(lastMatch = regex->findFirst(text));
    }

    void requireNoFindFirst(const StringView &text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        REQUIRE_NOTHROW(lastMatch = regex->findFirstView(text));
        REQUIRE(lastMatch == nullptr);
    }

    void requireNoFindFirst(const std::vector<StringView> &testCases) {
        for (const auto &testCase : testCases) {
            WITH_CONTEXT(requireNoFindFirst(testCase));
        }
    }

    void requireFindFirstNoCaptures(
        const StringView text,
        InputPosition begin = 0,
        const std::optional<StringView> &expectedMatch = std::nullopt) {

        auto expectedStr = text;
        if (expectedMatch.has_value()) {
            expectedStr = expectedMatch.value();
        }
        auto expectedGroupLine = std::format(
            "00: {:04}-{:04} '{}'",
            begin,
            begin + expectedStr.size(),
            impl::toSafeString(expectedStr));
        WITH_CONTEXT(requireFindFirstView(text));
        WITH_CONTEXT(requireGroups({expectedGroupLine}));
        WITH_CONTEXT(requireFindFirst(String{text}));
        WITH_CONTEXT(requireGroups({expectedGroupLine}));
    }

    void requireFindFirstNoCaptures(const std::vector<NoCaptureTestCase> &testCases) {
        for (const auto &testCase : testCases) {
            WITH_CONTEXT(requireFindFirstNoCaptures(testCase.text, testCase.begin, testCase.expectedMatch));
        }
    }

    // --- FIND ALL tests ---

    void requireFindAllView(const StringView text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        int matchCount = 0;
        matchLines.clear();
        for (const auto &match : regex->findAllView(text)) {
            matchCount += 1;
            REQUIRE(match != nullptr);
            this->lastMatch = match; // store the last result.
            matchLines.emplace_back(std::format("Match {:02}:", matchCount));
            for (const auto &line : createGroupLines()) {
                matchLines.emplace_back(line);
            }
        }
        REQUIRE_GREATER(matchCount, 0);
    }

    void requireFindAll(const String &text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        int matchCount = 0;
        matchLines.clear();
        for (const auto &match : regex->findAll(text)) {
            matchCount += 1;
            REQUIRE(match != nullptr);
            this->lastMatch = match; // store the last result.
            matchLines.emplace_back(std::format("Match {:02}:", matchCount));
            for (const auto &line : createGroupLines()) {
                matchLines.emplace_back(line);
            }
        }
        REQUIRE_GREATER(matchCount, 0);
    }

    void requireNoFindAll(const StringView text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        int matchCount = 0;
        matchLines.clear();
        for (const auto &match : regex->findAllView(text)) {
            REQUIRE(match != nullptr);
            matchCount += 1;
            this->lastMatch = match; // store the last result.
            matchLines.emplace_back(std::format("Match {:02}:", matchCount));
            for (const auto &line : createGroupLines()) {
                matchLines.emplace_back(line);
            }
        }
        REQUIRE_EQUAL(matchCount, 0);
    }

    void requireNoFindAll(const std::vector<StringView> &testCases) {
        for (const auto &testCase : testCases) {
            WITH_CONTEXT(requireNoFindAll(testCase));
        }
    }

    // --- COLLECT ALL tests ---

    void requireCollectAllView(const StringView text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        int matchCount = 1;
        matchLines.clear();
        auto matches = regex->collectAllView(text);
        REQUIRE_GREATER(matches.size(), 0);
        for (const auto &match : matches) {
            REQUIRE(match != nullptr);
            this->lastMatch = match; // store the last result.
            matchLines.emplace_back(std::format("Match {:02}:", matchCount));
            for (const auto &line : createGroupLines()) {
                matchLines.emplace_back(line);
            }
            matchCount += 1;
        }
    }

    void requireCollectAll(const String &text) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        int matchCount = 1;
        matchLines.clear();
        auto matches = regex->collectAll(text);
        REQUIRE_GREATER(matches.size(), 0);
        for (const auto &match : matches) {
            REQUIRE(match != nullptr);
            this->lastMatch = match; // store the last result.
            matchLines.emplace_back(std::format("Match {:02}:", matchCount));
            for (const auto &line : createGroupLines()) {
                matchLines.emplace_back(line);
            }
            matchCount += 1;
        }
        REQUIRE_GREATER(matchCount, 0);
    }

    // --- REPLACE tests ---

    struct ReplaceTestCase {
        StringView text;
        StringView replacementExpression;
        StringView expectedResult;
    };
    using ReplaceTestCases = std::vector<ReplaceTestCase>;

    void requireReplaceAllView(const StringView text, const StringView replacementExpression) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        matchLines.clear();
        REQUIRE_NOTHROW(textWithReplacements = regex->replaceAll(text, replacementExpression));
    }

    void requireReplaceAll(const String &text, const StringView replacementExpression) {
        this->text = String{text};
        REQUIRE(regex != nullptr);
        matchLines.clear();
        REQUIRE_NOTHROW(textWithReplacements = regex->replaceAll(text, replacementExpression));
    }

    void requireReplaceAll(const ReplaceTestCases &testCases) {
        for (const auto &testCase : testCases) {
            WITH_CONTEXT(requireReplaceAllView(testCase.text, testCase.replacementExpression));
            REQUIRE_EQUAL(textWithReplacements, testCase.expectedResult);
            WITH_CONTEXT(requireReplaceAll(String{testCase.text}, testCase.replacementExpression));
            REQUIRE_EQUAL(textWithReplacements, testCase.expectedResult);
        }
    }

    // --- Validate Capture Groups ---

    void requireGroups(const std::vector<std::string> &expectedGroups) {
        const auto actualGroups = createGroupLines();
        WITH_CONTEXT(requireLines(actualGroups, expectedGroups));
    }

};
