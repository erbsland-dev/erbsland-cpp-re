// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "RegExBase.hpp"


class RegExCharClassBase : public RegExBase {
public:
    String patternFormat;
    String pattern;
    String textFormat;
    String textChar;

    auto additionalErrorMessages() -> std::string override {
        auto result = RegExBase::additionalErrorMessages();
        result += std::format("patternFormat: \"{}\"\n", impl::toSafeString(patternFormat));
        result += std::format("pattern: \"{}\"\n", impl::toSafeString(pattern));
        result += std::format("textFormat: \"{}\"\n", impl::toSafeString(textFormat));
        result += std::format("textChar: \"{}\"\n", impl::toSafeString(textChar));
        return result;
    }

    /// A test case for character class matching.
    struct CharClassTestCase {
        String pattern;
        std::vector<char32_t> matches;
        std::vector<char32_t> notMatches;
    };
    /// A list of test cases for character class matching.
    using CharClassTestCases = std::vector<CharClassTestCase>;

    /// A list of expected match locations.
    using ExpectedMatchLocations = std::vector<CaptureRange>;

    /// The prepared pattern for testing.
    struct PreparedPattern {
        String pattern;
        String text;
        ExpectedMatchLocations expectedMatchLocations;
        std::vector<std::string> expectedGroupLines;
    };

    /// Build a pattern from a given format string.
    /// @param patternFormatStr The format, using Unicode `■` as placeholder, where to insert `pattern`.
    /// @param patternStr The pattern to insert into the format string.
    /// @param textFormatStr The format, using Unicode `●` as placeholder, where to insert `textChar`,
    ///     using Unicode `⟪` to mark the begin of a match and `⟫` to mark the end of a match.
    /// @param testedChar The character to match in the pattern.
    [[nodiscard]] auto buildPattern(
        const StringView patternFormatStr,
        const String &patternStr,
        const StringView textFormatStr,
        const impl::Char testedChar) -> PreparedPattern {

        try {
            std::size_t pos = 0;
            PreparedPattern result;
            while (pos < patternFormatStr.size()) {
                auto c = StringDecoder::decodeChar(patternFormatStr, pos);
                if (c == U'■') {
                    StringDecoder{patternStr}.decodeAll([&result](const impl::Char pc) -> void {
                        pc.appendTo(result.pattern);
                    });
                } else {
                    c.appendTo(result.pattern);
                }
            }
            pos = 0;
            std::size_t begin;
            std::string capturedText;
            enum class State {
                Outside,
                Inside
            } state = State::Outside;
            bool insertedChar = false;
            while (pos < textFormatStr.size()) {
                auto c = StringDecoder::decodeChar(textFormatStr, pos);
                if (c == U'⟪') {
                    REQUIRE(state == State::Outside);
                    begin = result.text.size();
                    state = State::Inside;
                } else if (c == U'⟫') {
                    REQUIRE(state == State::Inside);
                    result.expectedMatchLocations.emplace_back(begin, result.text.size());
                    result.expectedGroupLines.emplace_back(std::format(
                        "00: {:04}-{:04} '{}'", begin, result.text.size(), impl::toSafeString(capturedText)));
                    capturedText.clear();
                    state = State::Outside;
                } else if (c == U'●') {
                    REQUIRE(state == State::Inside);
                    testedChar.appendTo(result.text);
                    testedChar.appendTo(capturedText);
                    insertedChar = true;
                } else {
                    c.appendTo(result.text);
                    if (state == State::Inside) {
                        c.appendTo(capturedText);
                    }
                }
            }
            REQUIRE(state == State::Outside); // sanity
            REQUIRE(insertedChar); // sanity
            REQUIRE(!result.expectedMatchLocations.empty()); // sanity
            return result;
        } catch (const el::AssertFailed&) {
            consoleWriteLine(std::format(
                "Sanity checks failed for buildPattern(patternFormatStr=\"{}\", patternStr=\"{}\","
                "textFormatStr=\"{}\", testedChar={})",
                impl::toSafeString(patternFormat),
                impl::toSafeString(patternStr),
                impl::toSafeString(textFormat),
                testedChar.toSafeString()));
            throw;
        }
    }

    struct PatternTestCase {
        String patternFormat;
        std::vector<String> textFormats;
    };
    using PatternTestCases = std::vector<PatternTestCase>;

    void requireCharClassMatch(
        const CharClassTestCases &charClassTestCases,
        const PatternTestCases &patternTestCases,
        const std::function<void(const PreparedPattern &)> &testMatchFn) {

        for (const auto &testPattern : patternTestCases) {
            patternFormat = testPattern.patternFormat;
            for (const auto &text : testPattern.textFormats) {
                this->textFormat = text;
                for (const auto &testCase : charClassTestCases) {
                    pattern = testCase.pattern;
                    for (const auto c : testCase.matches) {
                        textChar.clear();
                        impl::Char{c}.appendTo(textChar);
                        auto prepared = buildPattern(
                            testPattern.patternFormat,
                            testCase.pattern,
                            text,
                            impl::Char{c});
                        this->text = prepared.text;
                        testMatchFn(prepared);
                    }
                }
            }
        }
    }

    void requireCharClassNotMatch(
        const CharClassTestCases &charClassTestCases,
        const PatternTestCases &patternTestCases,
        const std::function<void(const PreparedPattern &)> &testMatchFn) {

        for (const auto &testPattern : patternTestCases) {
            patternFormat = testPattern.patternFormat;
            for (const auto &text : testPattern.textFormats) {
                this->textFormat = text;
                for (const auto &testCase : charClassTestCases) {
                    pattern = testCase.pattern;
                    for (const auto c : testCase.notMatches) {
                        textChar.clear();
                        impl::Char{c}.appendTo(textChar);
                        auto prepared = buildPattern(
                            testPattern.patternFormat,
                            testCase.pattern,
                            text,
                            impl::Char{c});
                        testMatchFn(prepared);
                    }
                }
            }
        }
    }
};
