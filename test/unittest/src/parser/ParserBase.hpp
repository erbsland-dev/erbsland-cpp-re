// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/impl/diagnostics/Lines.hpp>
#include <erbsland/re/impl/parser/Parser.hpp>
#include <erbsland/re/impl/text/U8Decoder.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <regex>

using namespace el::re;
using impl::GroupFlag;
using impl::GroupFlags;
using impl::Lines;
using impl::LinesView;
using impl::Parser;
using impl::PatternNode;
using impl::PatternNodePtr;
using impl::U8Decoder;

/// Shared base class for parser tests.
class ParserBase : public TestHelper {
public:
    Parser parser;       ///< The last parser used.
    PatternNodePtr node; ///< The last root node from the parser.
    Lines tree;          ///< last parsed tree for diagnostics
    String lastPattern;  ///< last parsed pattern for diagnostics

    struct TestCase {
        StringView pattern;
        LinesView expected;
    };
    using TestCases = std::vector<TestCase>;

    auto additionalErrorMessages() -> std::string override {
        std::string msg;
        try {
            if (!lastPattern.empty()) {
                msg += std::format("pattern: \"{}\"\n", U8Decoder{lastPattern}.toSafeString());
            }
            if (!tree.empty()) {
                msg += "parse tree:\n";
                for (const auto &line : tree) {
                    msg += line;
                    msg += '\n';
                }
            }
        } catch (...) {
            msg += "(unexpected exception while formatting diagnostics)";
        }
        return msg;
    }

    void setUp() override {
        parser = {};
        node = {};
        tree.clear();
        lastPattern.clear();
    }

    /// Parse and remember the resulting tree.
    /// @param pattern The tested pattern.
    /// @param flags Optional flags
    /// @param settings Optional settings
    auto parseTree(const StringView pattern, const GroupFlags flags = {}, const Settings &settings = {}) {

        lastPattern = String{pattern};
        parser = Parser{pattern, flags, settings};
        REQUIRE_NOTHROW(node = parser.parse());
        tree = node->toTestTree();
    }

    /// Parse and test a pattern against expected results
    /// @param pattern The tested pattern.
    /// @param expected The expected parsed tree.
    /// @param flags Optional flags.
    /// @param settings Optional settings.
    void parseAndTest(
        const StringView pattern,
        const LinesView expected,
        const GroupFlags flags = {},
        const Settings &settings = {}) {

        parseTree(pattern, flags, settings);
        WITH_CONTEXT(requireLines(tree, expected))
    }

    /// Verify a prefix of exact lines, then one of several acceptable alternatives, and finally an optional trail.
    /// Each entry can contain *one* '*', and multiple '?', that matches any character (classic glob).
    ///
    /// @param pattern The tested pattern.
    /// @param prefix The initial lines of the tree.
    /// @param alternatives A number of alternatives.
    /// @param trail An optional trail that must match the end of the tree.
    void parseAndTest(
        const StringView pattern,
        const LinesView &prefix,
        const LinesView &alternatives,
        const LinesView &trail = {},
        const GroupFlags flags = {}) {
        parseTree(pattern, flags);

        // Check prefix
        const auto prefixSize = prefix.size();
        REQUIRE_GREATER_EQUAL(tree.size(), prefixSize);
        for (std::size_t i = 0; i < prefix.size(); ++i) {
            REQUIRE(compareWithStar(prefix[i], tree[i]));
        }

        // Check alternative next line
        const std::size_t altIndex = prefix.size();
        REQUIRE_GREATER(tree.size(), altIndex);
        bool matchedAlt = false;
        for (const auto &alt : alternatives) {
            if (compareWithStar(alt, tree[altIndex])) {
                matchedAlt = true;
                break;
            }
        }
        REQUIRE(matchedAlt);

        // Optional trail at the end of the tree
        if (!trail.empty()) {
            const auto minimumTreeSize = prefix.size() + trail.size() + 1;
            REQUIRE_GREATER_EQUAL(tree.size(), minimumTreeSize);
            const std::size_t start = tree.size() - trail.size();
            for (std::size_t i = 0; i < trail.size(); ++i) {
                REQUIRE(compareWithStar(trail[i], tree[start + i]));
            }
        }
    }

    /// Test a list of patterns against expected results.
    /// @param testCases A list of test cases.
    void requireTestCases(const TestCases &testCases) {
        for (const auto &[pattern, expected] : testCases) {
            runWithContext(
                SOURCE_LOCATION(),
                [&] { parseAndTest(pattern, expected); },
                [&]() -> std::string {
                    std::string message;
                    message += std::format("Failed at pattern \"{}\"", U8Decoder{pattern}.toSafeString());
                    return message;
                });
        }
    }

    /// Parse and expect an error.
    /// @param pattern The tested pattern.
    /// @param expectedError The expected error message.
    /// @param expectedIndex The expected character index of the error.
    /// @param settings Optional settings.
    void parseAndExpectError(
        const StringView pattern,
        const std::string_view expectedError,
        const std::size_t expectedIndex,
        const Settings &settings = {}) {

        lastPattern = String{pattern};
        parser = Parser{pattern, {}, settings};

        try {
            (void)parser.parse();
            REQUIRE(false); // Expected an error
        } catch (const Error &e) {
            const auto expectedMessage = std::string{expectedError};
            CHECK_EQUAL(e.message(), expectedMessage);
            CHECK_EQUAL(e.index(), expectedIndex);
        }
    }
};
