// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include <erbsland/re/impl/text/NumberBase.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <format>

using namespace el::re;
using impl::NumberBase;
using impl::toString;

TESTED_TARGETS(NumberBase)
TAGS(Text Numbers)
class NumberBaseTest final : public erbsland::UnitTest {
public:
    void testToString() {
        const auto decimal = toString(NumberBase::Decimal);
        const auto hexadecimal = toString(NumberBase::Hexadecimal);
        const auto octal = toString(NumberBase::Octal);
        REQUIRE_EQUAL(decimal, "decimal");
        REQUIRE_EQUAL(hexadecimal, "hexadecimal");
        REQUIRE_EQUAL(octal, "octal");
    }

    void testFormatter() {
        const auto decimal = std::format("{}", NumberBase::Decimal);
        const auto hexadecimal = std::format("{}", NumberBase::Hexadecimal);
        const auto octal = std::format("{}", NumberBase::Octal);
        REQUIRE_EQUAL(decimal, "decimal");
        REQUIRE_EQUAL(hexadecimal, "hexadecimal");
        REQUIRE_EQUAL(octal, "octal");
    }
};
