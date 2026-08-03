// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include <erbsland/re/Error.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <string>
#include <string_view>

using namespace el::re;

TESTED_TARGETS(Error)
TAGS(Api Errors)
class ErrorTest final : public el::UnitTest {
public:
    void testTemplateConstructorCommonMessageTypes() {
        {
            const char *msg = "literal message";
            Error e{ErrorCategory::Parser, msg};
            REQUIRE_EQUAL(e.category(), ErrorCategory::Parser);
            REQUIRE_EQUAL(e.message(), "literal message");
        }
        {
            const std::string msg = "std::string message";
            Error e{ErrorCategory::Assembler, msg};
            REQUIRE_EQUAL(e.category(), ErrorCategory::Assembler);
            REQUIRE_EQUAL(e.message(), msg);
        }
        {
            std::string msg = "moved std::string";
            Error e{ErrorCategory::Timeout, std::move(msg)};
            REQUIRE_EQUAL(e.category(), ErrorCategory::Timeout);
            REQUIRE_EQUAL(e.message(), "moved std::string");
        }
        {
            std::string source = "std::string_view message";
            std::string_view msg = source;
            Error e{ErrorCategory::Limit, msg};
            source.clear();
            REQUIRE_EQUAL(e.category(), ErrorCategory::Limit);
            REQUIRE_EQUAL(e.message(), "std::string_view message");
        }
    }

    void testWhatMessageFormatWithoutSupplements() {
        Error e{ErrorCategory::Encoding, "test"};
        const std::string message{e.what()};
        REQUIRE_EQUAL(message, "Encoding: test");
        REQUIRE_EQUAL(e.index(), ErrorSupplements::cNoValue);
        REQUIRE_EQUAL(e.line(), ErrorSupplements::cNoValue);
        REQUIRE_EQUAL(e.column(), ErrorSupplements::cNoValue);
    }

    void testWhatMessageFormatWithIndexLineColumn() {
        {
            Error e{ErrorCategory::Parser, "msg", {.index = 7}};
            const std::string message{e.what()};
            REQUIRE_EQUAL(message, "Parser: msg at index 7");
            REQUIRE_EQUAL(e.index(), 7U);
            REQUIRE_EQUAL(e.line(), ErrorSupplements::cNoValue);
            REQUIRE_EQUAL(e.column(), ErrorSupplements::cNoValue);
        }
        {
            Error e{ErrorCategory::Assembler, "msg", {.line = 3}};
            const std::string message{e.what()};
            REQUIRE_EQUAL(message, "Assembler: msg at line 3");
            REQUIRE_EQUAL(e.index(), ErrorSupplements::cNoValue);
            REQUIRE_EQUAL(e.line(), 3U);
            REQUIRE_EQUAL(e.column(), ErrorSupplements::cNoValue);
        }
        {
            Error e{ErrorCategory::Internal, "msg", {.column = 11}};
            const std::string message{e.what()};
            REQUIRE_EQUAL(message, "Internal: msg at column 11");
            REQUIRE_EQUAL(e.index(), ErrorSupplements::cNoValue);
            REQUIRE_EQUAL(e.line(), ErrorSupplements::cNoValue);
            REQUIRE_EQUAL(e.column(), 11U);
        }
        {
            Error e{ErrorCategory::Limit, "msg", {.index = 4, .line = 2, .column = 9}};
            const std::string message{e.what()};
            REQUIRE_EQUAL(message, "Limit: msg at index 4 at line 2 at column 9");
            REQUIRE_EQUAL(e.index(), 4U);
            REQUIRE_EQUAL(e.line(), 2U);
            REQUIRE_EQUAL(e.column(), 9U);
        }
        {
            Error e{ErrorCategory::Timeout, "msg", {.line = 5, .column = 6}};
            const std::string message{e.what()};
            REQUIRE_EQUAL(message, "Timeout: msg at line 5 at column 6");
            REQUIRE_EQUAL(e.index(), ErrorSupplements::cNoValue);
            REQUIRE_EQUAL(e.line(), 5U);
            REQUIRE_EQUAL(e.column(), 6U);
        }
    }
};
