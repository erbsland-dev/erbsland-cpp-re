// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include <erbsland/re/impl/diagnostics/Argument.hpp>
#include <erbsland/unittest/UnitTest.hpp>


using namespace el::re;
using impl::ArgumentKind;
using impl::ArgumentType;
using impl::ArgumentValue;
using impl::argumentTypeFromValue;
using impl::toString;


TESTED_TARGETS(Argument) TAGS(Diagnostics)
class ArgumentTest final : public el::UnitTest {
public:
    void testToStringArgumentKindKnownValues() {
        REQUIRE_EQUAL(toString(ArgumentKind::Unknown), std::string_view{"Unknown"});
        REQUIRE_EQUAL(toString(ArgumentKind::ProgramCounter), std::string_view{"Program Counter"});
        REQUIRE_EQUAL(toString(ArgumentKind::Char), std::string_view{"Char"});
        REQUIRE_EQUAL(toString(ArgumentKind::CaptureGroup), std::string_view{"Capture Group"});
        REQUIRE_EQUAL(toString(ArgumentKind::Anchor), std::string_view{"Anchor"});
        REQUIRE_EQUAL(toString(ArgumentKind::Category), std::string_view{"Category"});
        REQUIRE_EQUAL(toString(ArgumentKind::SequenceIndex), std::string_view{"Sequence Index"});
        REQUIRE_EQUAL(toString(ArgumentKind::SequenceLength), std::string_view{"Sequence Length"});
        REQUIRE_EQUAL(toString(ArgumentKind::CharClassIndex), std::string_view{"Char Class Index"});
        REQUIRE_EQUAL(toString(ArgumentKind::CounterIndex), std::string_view{"Counter Index"});
        REQUIRE_EQUAL(toString(ArgumentKind::CounterValue), std::string_view{"Counter Value"});
    }

    void testToStringArgumentKindUnknownValue() {
        REQUIRE_EQUAL(toString(static_cast<ArgumentKind>(0xffU)), std::string_view{});
    }

    void testToStringArgumentTypeKnownValues() {
        REQUIRE_EQUAL(toString(ArgumentType::Text), std::string_view{"Text"});
        REQUIRE_EQUAL(toString(ArgumentType::Integer), std::string_view{"Integer"});
        REQUIRE_EQUAL(toString(ArgumentType::Boolean), std::string_view{"Boolean"});
    }

    void testToStringArgumentTypeUnknownValue() {
        REQUIRE_EQUAL(toString(static_cast<ArgumentType>(0xffU)), std::string_view{});
    }

    void testFormat() {
        REQUIRE_EQUAL(std::format("{}", ArgumentType::Text), "Text");
        REQUIRE_EQUAL(std::format("{}", ArgumentType::Integer), "Integer");
        REQUIRE_EQUAL(std::format("{}", ArgumentType::Boolean), "Boolean");

        REQUIRE_EQUAL(std::format("{}", ArgumentKind::ProgramCounter), "Program Counter");
    }
};
