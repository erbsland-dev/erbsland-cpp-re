// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include <erbsland/re/impl/diagnostics/AssemblerToken.hpp>
#include <erbsland/unittest/UnitTest.hpp>

using namespace el::re;
using impl::AssemblerToken;
using impl::Operation;
using impl::OperationModifier;

TESTED_TARGETS(AssemblerToken)
TAGS(Diagnostics)
class AssemblerTokenTest final : public el::UnitTest {
public:
    void testAccessorsAndPredicates() {
        const AssemblerToken integerToken{AssemblerToken::Integer, 123U, 7U};
        REQUIRE_EQUAL(integerToken.type(), AssemblerToken::Integer);
        REQUIRE_EQUAL(integerToken.getInteger(), 123U);
        REQUIRE_EQUAL(integerToken.column(), 7U);
        REQUIRE(integerToken.isInteger());
        REQUIRE(integerToken.isArgument());
        REQUIRE_FALSE(integerToken.isText());
        REQUIRE_FALSE(integerToken.isOperation());

        const AssemblerToken textToken{AssemblerToken::Text, std::string{"hello"}, 1U};
        REQUIRE(textToken.isText());
        REQUIRE(textToken.isArgument());
        const std::string expectedText{"hello"};
        REQUIRE_EQUAL(textToken.getText(), expectedText);

        const AssemblerToken charToken{AssemblerToken::Char, uint32_t{U'Z'}, 2U};
        REQUIRE(charToken.isChar());
        REQUIRE(charToken.isArgument());
        constexpr auto expectedChar = static_cast<uint32_t>(U'Z');
        REQUIRE_EQUAL(charToken.getInteger(), expectedChar);

        const AssemblerToken booleanToken{AssemblerToken::Boolean, true, 3U};
        REQUIRE(booleanToken.isBoolean());
        REQUIRE(booleanToken.isArgument());
        REQUIRE_EQUAL(booleanToken.getBoolean(), true);

        const AssemblerToken modifierToken{AssemblerToken::Modifier, OperationModifier::CaseInsensitive, 4U};
        REQUIRE(modifierToken.isModifier());
        REQUIRE_FALSE(modifierToken.isArgument());
        REQUIRE_EQUAL(modifierToken.getModifier(), OperationModifier::CaseInsensitive);

        const AssemblerToken operationToken{AssemblerToken::Operation, Operation{Operation::Match}, 5U};
        REQUIRE(operationToken.isOperation());
        REQUIRE_FALSE(operationToken.isArgument());
        REQUIRE_EQUAL(operationToken.getOperation(), Operation::Match);

        const AssemblerToken labelToken{AssemblerToken::Label, std::string{"label"}, 6U};
        REQUIRE(labelToken.isLabel());
        REQUIRE(labelToken.isArgument());
        const std::string expectedLabel{"label"};
        REQUIRE_EQUAL(labelToken.getText(), expectedLabel);

        const AssemblerToken identifierToken{AssemblerToken::Identifier, std::string{"Id_1"}, 7U};
        REQUIRE(identifierToken.isIdentifier());
        REQUIRE(identifierToken.isArgument());
        const std::string expectedIdentifier{"Id_1"};
        REQUIRE_EQUAL(identifierToken.getText(), expectedIdentifier);

        const AssemblerToken offsetToken{AssemblerToken::Offset, 0x12abU, 8U};
        REQUIRE(offsetToken.isOffset());
        REQUIRE(offsetToken.isArgument());
        REQUIRE_EQUAL(offsetToken.getInteger(), 0x12abU);

        const AssemblerToken commaToken{AssemblerToken::Comma, 0U, 9U};
        REQUIRE(commaToken.isComma());
        REQUIRE_FALSE(commaToken.isArgument());

        const AssemblerToken minusToken{AssemblerToken::Minus, 0U, 10U};
        REQUIRE(minusToken.isMinus());
        REQUIRE_FALSE(minusToken.isArgument());

        const AssemblerToken commandToken{AssemblerToken::Command, std::string{"data"}, 11U};
        REQUIRE(commandToken.isCommand());
        REQUIRE_FALSE(commandToken.isArgument());

        const AssemblerToken commentToken{AssemblerToken::Comment, std::string{""}, 12U};
        REQUIRE_EQUAL(commentToken.type(), AssemblerToken::Comment);
        REQUIRE_FALSE(commentToken.isArgument());
    }

    void testToString() {
        const AssemblerToken token{AssemblerToken::Integer, 123U, 7U};
        const auto text = token.toString();
        REQUIRE_EQUAL(text, "col=7 type=Integer value=123");
    }

    void testFormat() {
        const AssemblerToken token{AssemblerToken::Integer, 123U, 7U};
        const auto text = std::format("{}", token);
        REQUIRE_EQUAL(text, "col=7 type=Integer value=123");
    }
};
