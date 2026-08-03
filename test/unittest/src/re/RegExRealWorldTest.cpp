// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "RegExBase.hpp"

#include <erbsland/re/impl/utilities/StringHelper.hpp>
#include <erbsland/unittest/FileHelper.hpp>

#include <vector>

using namespace el::re;
using namespace el::unittest::fh;

TESTED_TARGETS(RegEx)
TAGS(RealWorld Performance)
class RegExRealWorldTest final : public UNITTEST_SUBCLASS(RegExBase) {
    std::unique_ptr<String> _shakespeareText = nullptr;
    std::unique_ptr<String> _shakespeareHtml = nullptr;
    std::unique_ptr<String> _shakespeareHtmlOnce = nullptr;

    [[nodiscard]] static auto loadText(const std::string_view filename) -> std::unique_ptr<String> {
        std::size_t offset = 0;
        auto text = impl::toLibraryString(readDataText(filename));
        if (text.starts_with(string_helper::bytesToString({0xEF, 0xBB, 0xBF}))) {
            offset = 3;
        }
        return std::make_unique<String>(text.substr(offset));
    }

    // create test text by repeating the loaded text twice.
    static auto loadAndRepeatText(const std::string_view filename) -> std::unique_ptr<String> {
        std::size_t offset = 0;
        auto text = impl::toLibraryString(readDataText(filename));
        if (text.starts_with(string_helper::bytesToString({0xEF, 0xBB, 0xBF}))) {
            offset = 3;
        }
        const auto textSize = text.size() - offset;
        constexpr auto repetitionCount = 2;
        const auto finalSize = repetitionCount * textSize;
        auto result = std::make_unique<String>();
        result->reserve(finalSize + 1);
        for (std::size_t i = 0; i < repetitionCount; ++i) {
            result->append(text.substr(offset));
        }
        return result;
    }

    auto shakespeare() -> const String & {
        if (!_shakespeareText) {
            _shakespeareText = loadAndRepeatText("data/shakespeare.txt");
        }
        return *_shakespeareText;
    }

    auto shakespeareHtml() -> const String & {
        if (!_shakespeareHtml) {
            _shakespeareHtml = loadAndRepeatText("data/shakespeare.html");
        }
        return *_shakespeareHtml;
    }

    auto shakespeareHtmlOnce() -> const String & {
        if (!_shakespeareHtmlOnce) {
            _shakespeareHtmlOnce = loadText("data/shakespeare.html");
        }
        return *_shakespeareHtmlOnce;
    }

    auto countMatchesIn(const String &text) -> std::size_t {
        this->text = text;
        REQUIRE(regex != nullptr);
        std::size_t matchCount = 0;
        for (const auto &match : regex->findAllView(text)) {
            REQUIRE(match != nullptr);
            matchCount += 1;
        }
        return matchCount;
    }

    void requireMatchCount(const String &text, const std::size_t expected) {
        const auto actual = countMatchesIn(text);
        REQUIRE_EQUAL(actual, expected);
    }

    auto extractGroupsToLines(
        const String &text, const String &pattern, const Flags flags, const std::vector<std::size_t> &groupIndices)
        -> Lines {

        requireCompile(pattern, flags);
        this->text = text;
        REQUIRE(regex != nullptr);

        auto lines = Lines{};
        for (const auto &match : regex->findAllView(text)) {
            REQUIRE(match != nullptr);
            lastMatch = match;

            auto line = std::string{};
            for (std::size_t i = 0; i < groupIndices.size(); ++i) {
                const auto groupIndex = groupIndices[i];
                REQUIRE(groupIndex < match->groupCount());
                if (i != 0) {
                    line += "|";
                }
                line += string_helper::toStdString(match->contentView(groupIndex));
            }
            lines.emplace_back(std::move(line));
        }

        return lines;
    }

public:
    void testAllWords() {
        requireCompile(EL_STR(R"(\b\w+\b)"));
        WITH_CONTEXT(requireMatchCount(shakespeare(), 229192));
    }

    void testCapitalizedWords() {
        requireCompile(EL_STR(R"(\b[A-Z][a-z]*\b)"));
        WITH_CONTEXT(requireMatchCount(shakespeare(), 38760));
    }

    void testEmailAddresses() {
        requireCompile(EL_STR(R"(([a-zA-Z0-9\._%\+\-]+)@([a-zA-Z0-9\.\-]+\.[a-zA-Z]{2,}))"));
        // Sanity test: Make sure the pattern works.
        WITH_CONTEXT(requireMatchCount(EL_STR("012 unit-test@example.com 345 unit-test@example.com 678"), 2));
        // There are no email addresses in the test text, so no matches must be found.
        WITH_CONTEXT(requireMatchCount(shakespeare(), 0));
    }

    void testURLs() {
        requireCompile(EL_STR(R"(https?://([a-zA-Z0-9\.]+))"));
        WITH_CONTEXT(requireMatchCount(shakespeare(), 2));
    }

    void testHtmlTags() {
        requireCompile(EL_STR(R"(<[a-z1-6]+[^>]*>)"));
        WITH_CONTEXT(requireMatchCount(shakespeareHtml(), 27588));
    }

    void testExtractTocLinksCaptureGroups() {
        const auto pattern = EL_STR(R"re(<a href="#(chap([0-9]{2}))" class="pginternal">([^<]+)</a>)re");
        const auto groupIndices = std::vector<std::size_t>{1, 2, 3};

        const auto actualLines = extractGroupsToLines(shakespeareHtmlOnce(), pattern, {}, groupIndices);
        const auto expectedLines = readDataLines("data/regex_real_world/toc_links.txt");
        requireLines(actualLines, expectedLines);
    }

    void testExtractLicenseDivCaptureGroups() {
        const auto pattern = EL_STR(R"re(<div id="(([^-\"]+)-([^-\"]+)-([^"]+))">([^<]+)</div>)re");
        const auto groupIndices = std::vector<std::size_t>{1, 2, 3, 4, 5};

        const auto actualLines = extractGroupsToLines(shakespeareHtmlOnce(), pattern, {}, groupIndices);
        const auto expectedLines = readDataLines("data/regex_real_world/license_div.txt");
        requireLines(actualLines, expectedLines);
    }

    void testExtractTocLinksPossessiveQuantifiersCaptureGroups() {
        const auto pattern = EL_STR(R"re(<a href=\"#(chap([0-9]{2}))\" class=\"pginternal\">([^<]++)</a>)re");
        const auto groupIndices = std::vector<std::size_t>{1, 2, 3};

        const auto actualLines = extractGroupsToLines(shakespeareHtmlOnce(), pattern, {}, groupIndices);
        const auto expectedLines = readDataLines("data/regex_real_world/toc_links_possessive.txt");
        requireLines(actualLines, expectedLines);
    }

    void testDotPlus() {
        requireCompile(EL_STR(R"(.+)"), Flag::CRLF);
        WITH_CONTEXT(requireMatchCount(shakespeare(), 34916));

        requireCompile(EL_STR(R"((?s).+)"));
        WITH_CONTEXT(requireMatchCount(shakespeare(), 1));
    }

    void testSimpleWord() {
        requireCompile(EL_STR(R"(simple)"));
        WITH_CONTEXT(requireMatchCount(shakespeare(), 32));
    }

    void testSimpleWordAtStart() {
        requireCompile(EL_STR(R"((?m)^This)"));
        WITH_CONTEXT(requireMatchCount(shakespeare(), 150));
    }

    void testSimpleWordInMiddle() {
        requireCompile(EL_STR(R"(contains)"));
        WITH_CONTEXT(requireMatchCount(shakespeare(), 2));
    }

    void testSimpleWordWithBoundary() {
        requireCompile(EL_STR(R"(\bsimple\b)"));
        WITH_CONTEXT(requireMatchCount(shakespeare(), 28));
    }

    void testComplexMarkdownLinks() {
        requireCompile(EL_STR(R"(\[([^\]]+)\]\(([^\)]+)\))"));
        WITH_CONTEXT(requireMatchCount(shakespeare(), 0));
    }
};
