// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

#include <erbsland/re/impl/Limits.hpp>

TESTED_TARGETS(Parser)
TAGS(Parsing)
class ParserGroupHandlerEdgeTest final : public UNITTEST_SUBCLASS(ParserBase) {
public:
    void testGroupFlags_MinusClearsImsx() {
        // Ensure we pass through the minus-branch for i/m/s/x and clear them.
        // Pattern creates a non-capturing group with flags section and simple content.
        // We don't assert flags directly (not exposed), but successful parse covers the code paths.
        REQUIRE_NOTHROW(Parser{EL_STR("(?imsx-imsx:a)")}.parse());
        // Also allow a pattern-start only flags set without minus (sanity) – should succeed
        REQUIRE_NOTHROW(Parser{EL_STR("(?imsx)a")}.parse());
    }

    void testGroupComment_EscapedClosingParen() {
        // Inside an inline comment, an escaped ')' must be consumed and not terminate the comment.
        // Place the comment inside a non-capturing group so the following ')' has a group to close.
        REQUIRE_NOTHROW(Parser{EL_STR("(?:(?#abc\\)def)x)")}.parse());
        REQUIRE_NOTHROW(Parser{EL_STR("(?:(?#\\))x)")}.parse());
    }

    void testNamedGroup_NameTooLong() {
        // Construct a name longer than limits::maximumGroupNameLength
        constexpr std::size_t maxLen = impl::limits::maximumGroupNameLength;
        std::string longName(maxLen + 2, 'a');
        // Build String at runtime (may be std::string or std::u8string)
        String patternU8;
        // append prefix
        for (const char ch : std::string("(?<")) {
            patternU8.push_back(static_cast<String::value_type>(ch));
        }
        // append name
        for (const char ch : longName) {
            patternU8.push_back(static_cast<String::value_type>(ch));
        }
        // append suffix
        for (const char ch : std::string(">x)")) {
            patternU8.push_back(static_cast<String::value_type>(ch));
        }
        Parser p{StringView{patternU8}};
        REQUIRE_THROWS(node = p.parse());
    }

    void testAdvancedGroups_UnsupportedVariants() {
        // (?R) Recursive groups are not supported
        parser = Parser{EL_STR("(?R)")};
        REQUIRE_THROWS(node = parser.parse());

        // Subpattern calls are not supported: digits, '+', '&'
        parser = Parser{EL_STR("(?1)")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("(?+)")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("(?&a)")};
        REQUIRE_THROWS(node = parser.parse());

        // Conditional patterns are not supported: "?(" right after the advanced opener
        parser = Parser{EL_STR("(?()")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testUnexpectedGroupFlag_DefaultBranch() {
        // Unknown flag letter triggers the default branch (throws internal error) while scanning flags
        parser = Parser{EL_STR("(?q:a)")};
        REQUIRE_THROWS(node = parser.parse());
        // Also at pattern start variant
        parser = Parser{EL_STR("(?q)")};
        REQUIRE_THROWS(node = parser.parse());
    }
};
