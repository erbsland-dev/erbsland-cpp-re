// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include <erbsland/re/impl/diagnostics/Argument.hpp>
#include <erbsland/unittest/UnitTest.hpp>

using namespace el::re;
using impl::ArgumentKind;
using impl::ArgumentType;
using impl::argumentTypeFromValue;
using impl::ArgumentValue;
using impl::toString;

TESTED_TARGETS(Argument)
TAGS(Diagnostics)
class ArgumentTest final : public el::UnitTest {
public:
    void testToStringArgumentKindKnownValues() {
        const auto unknownText = toString(ArgumentKind::Unknown);
        const auto programCounterText = toString(ArgumentKind::ProgramCounter);
        const auto charText = toString(ArgumentKind::Char);
        const auto captureGroupText = toString(ArgumentKind::CaptureGroup);
        const auto anchorText = toString(ArgumentKind::Anchor);
        const auto categoryText = toString(ArgumentKind::Category);
        const auto sequenceIndexText = toString(ArgumentKind::SequenceIndex);
        const auto sequenceLengthText = toString(ArgumentKind::SequenceLength);
        const auto charClassIndexText = toString(ArgumentKind::CharClassIndex);
        const auto counterIndexText = toString(ArgumentKind::CounterIndex);
        const auto counterValueText = toString(ArgumentKind::CounterValue);

        REQUIRE_EQUAL(unknownText, "Unknown");
        REQUIRE_EQUAL(programCounterText, "Program Counter");
        REQUIRE_EQUAL(charText, "Char");
        REQUIRE_EQUAL(captureGroupText, "Capture Group");
        REQUIRE_EQUAL(anchorText, "Anchor");
        REQUIRE_EQUAL(categoryText, "Category");
        REQUIRE_EQUAL(sequenceIndexText, "Sequence Index");
        REQUIRE_EQUAL(sequenceLengthText, "Sequence Length");
        REQUIRE_EQUAL(charClassIndexText, "Char Class Index");
        REQUIRE_EQUAL(counterIndexText, "Counter Index");
        REQUIRE_EQUAL(counterValueText, "Counter Value");
    }

    void testToStringArgumentKindUnknownValue() {
        constexpr auto unknown = static_cast<ArgumentKind>(0xffU);
        const auto text = toString(unknown);
        REQUIRE_EQUAL(text, "");
    }

    void testToStringArgumentTypeKnownValues() {
        const auto textType = toString(ArgumentType::Text);
        const auto integerType = toString(ArgumentType::Integer);
        const auto booleanType = toString(ArgumentType::Boolean);
        REQUIRE_EQUAL(textType, "Text");
        REQUIRE_EQUAL(integerType, "Integer");
        REQUIRE_EQUAL(booleanType, "Boolean");
    }

    void testToStringArgumentTypeUnknownValue() {
        constexpr auto unknown = static_cast<ArgumentType>(0xffU);
        const auto text = toString(unknown);
        REQUIRE_EQUAL(text, "");
    }

    void testFormat() {
        const auto textType = std::format("{}", ArgumentType::Text);
        const auto integerType = std::format("{}", ArgumentType::Integer);
        const auto booleanType = std::format("{}", ArgumentType::Boolean);
        REQUIRE_EQUAL(textType, "Text");
        REQUIRE_EQUAL(integerType, "Integer");
        REQUIRE_EQUAL(booleanType, "Boolean");

        const auto programCounterKind = std::format("{}", ArgumentKind::ProgramCounter);
        REQUIRE_EQUAL(programCounterKind, "Program Counter");
    }
};
