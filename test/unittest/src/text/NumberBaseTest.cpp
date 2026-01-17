// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include <erbsland/re/impl/text/NumberBase.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <format>


using namespace el::re;
using impl::NumberBase;
using impl::toString;


TESTED_TARGETS(NumberBase) TAGS(Text Numbers)
class NumberBaseTest final : public erbsland::UnitTest {
public:
    void testToString() {
        REQUIRE_EQUAL(toString(NumberBase::Decimal), std::string("decimal"));
        REQUIRE_EQUAL(toString(NumberBase::Hexadecimal), std::string("hexadecimal"));
        REQUIRE_EQUAL(toString(NumberBase::Octal), std::string("octal"));
    }

    void testFormatter() {
        REQUIRE_EQUAL(std::format("{}", NumberBase::Decimal), std::string("decimal"));
        REQUIRE_EQUAL(std::format("{}", NumberBase::Hexadecimal), std::string("hexadecimal"));
        REQUIRE_EQUAL(std::format("{}", NumberBase::Octal), std::string("octal"));
    }
};
