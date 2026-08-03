// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

using impl::limits::maximumQuantifierCount;

TESTED_TARGETS(Parser)
TAGS(Parsing)
class ParserQuantifierTest final : public UNITTEST_SUBCLASS(ParserBase) {
public:
    void testSimpleQuantifiers_OnLiteral() {
        // ? 0 or 1
        WITH_CONTEXT(parseAndTest(
            EL_STR("a?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=1,mode=greedy)",
                "      CharacterSequence(\"a\")",
            }));

        // ?+ possessive, ?? lazy
        WITH_CONTEXT(parseAndTest(
            EL_STR("a?+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=1,mode=possessive,atomicGroupId=0)",
                "      CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a??"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=1,mode=lazy)",
                "      CharacterSequence(\"a\")",
            }));

        // * 0 or more
        WITH_CONTEXT(parseAndTest(
            EL_STR("a*"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=*,mode=greedy)",
                "      CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a*+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=*,mode=possessive,atomicGroupId=0)",
                "      CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a*?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=*,mode=lazy)",
                "      CharacterSequence(\"a\")",
            }));

        // + 1 or more
        WITH_CONTEXT(parseAndTest(
            EL_STR("a+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=greedy)",
                "      CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a++"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=possessive,atomicGroupId=0)",
                "      CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a+?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=lazy)",
                "      CharacterSequence(\"a\")",
            }));
    }

    void testCountedQuantifiers_OnLiteral() {
        // {n}
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{3}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                // exact count => min=max=3, greedy
                "    Quantifier(min=3,max=3,mode=greedy)",
                "      CharacterSequence(\"a\")",
            }));

        // {n,m}
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{2,5}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=2,max=5,mode=greedy)",
                "      CharacterSequence(\"a\")",
            }));
        // possessive and lazy suffix
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{2,5}+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=2,max=5,mode=possessive,atomicGroupId=0)",
                "      CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{2,5}?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=2,max=5,mode=lazy)",
                "      CharacterSequence(\"a\")",
            }));

        // {n,}
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{4,}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=4,max=*,mode=greedy)",
                "      CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{4,}+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=4,max=*,mode=possessive,atomicGroupId=0)",
                "      CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{4,}?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=4,max=*,mode=lazy)",
                "      CharacterSequence(\"a\")",
            }));
    }

    void testCountedQuantifier_ZeroToM() {
        // {,m} => 0..m
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{,3}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=3,mode=greedy)",
                "      CharacterSequence(\"a\")",
            }));
    }

    void testExactOneOptimization() {
        // {1} and {1,1} must not create a quantifier node (optimization)
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{1}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{1,1}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterSequence(\"a\")",
            }));
    }

    void testSimpleQuantifiers_OnDot() {
        // Default dot is any char except LineBreak => CharacterCategory(^LineBreak)
        WITH_CONTEXT(parseAndTest(
            EL_STR(".?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=1,mode=greedy)",
                "      CharacterCategory(Any)",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR(".*?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=0,max=*,mode=lazy)",
                "      CharacterCategory(Any)",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR(".++"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=possessive,atomicGroupId=0)",
                "      CharacterCategory(Any)",
            }));
        // Counted forms on dot
        WITH_CONTEXT(parseAndTest(
            EL_STR(".{2,4}+"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=2,max=4,mode=possessive,atomicGroupId=0)",
                "      CharacterCategory(Any)",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR(".{3,}?"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=3,max=*,mode=lazy)",
                "      CharacterCategory(Any)",
            }));
    }

    void testDotAllFlag_Variant() {
        // With DotAll flag, '.' becomes Category(DotAll)
        WITH_CONTEXT(parseAndTest(
            EL_STR("."),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                "    CharacterCategory(Any)",
            }));

        WITH_CONTEXT(parseAndTest(
            EL_STR("."),
            {
                "Group(size=1,flags=s)",
                "  Sequence(size=1)",
                "    CharacterCategory(AnyDotAll)",
            },
            GroupFlags{GroupFlag::DotAll}));

        WITH_CONTEXT(parseAndTest(
            EL_STR(".+?"),
            {
                "Group(size=1,flags=s)",
                "  Sequence(size=1)",
                "    Quantifier(min=1,max=*,mode=lazy)",
                "      CharacterCategory(AnyDotAll)",
            },
            GroupFlags{GroupFlag::DotAll}));
    }

    void testLimits_DefaultBoundary() {
        // boundary success at maximumQuantifierCount
        const auto max = static_cast<unsigned>(maximumQuantifierCount);
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{10000}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                std::format("    Quantifier(min={},max={},mode=greedy)", max, max),
                "      CharacterSequence(\"a\")",
            }));
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{1,10000}"),
            {
                "Group(size=1)",
                "  Sequence(size=1)",
                std::format("    Quantifier(min=1,max={},mode=greedy)", max),
                "      CharacterSequence(\"a\")",
            }));

        // exceeding should fail
        parser = Parser{EL_STR("a{10001}")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("a{1,10001}")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testLimits_CustomLowerMaximum() {
        Settings settings;
        settings.setMaximumQuantifierCount(3);

        // Allowed: at boundary
        WITH_CONTEXT(parseAndTest(
            EL_STR("a{3}"),
            {"Group(size=1)",
                "  Sequence(size=1)",
                "    Quantifier(min=3,max=3,mode=greedy)",
                "      CharacterSequence(\"a\")"},
            {},
            settings));

        // Exceed minimum
        parser = Parser{EL_STR("a{4}"), {}, settings};
        REQUIRE_THROWS(node = parser.parse());
        // Exceed maximum (finite)
        parser = Parser{EL_STR("a{1,4}"), {}, settings};
        REQUIRE_THROWS(node = parser.parse());
        // Exceed minimum with open upper bound
        parser = Parser{EL_STR("a{4,}"), {}, settings};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testErrors_InQuantifierParsing() {
        // Too many digits in {n}
        parser = Parser{EL_STR("a{123456}")};
        REQUIRE_THROWS(node = parser.parse());
        // Too many digits in {n,m} upper part
        parser = Parser{EL_STR("a{1,123456}")};
        REQUIRE_THROWS(node = parser.parse());

        // max < min
        parser = Parser{EL_STR("a{5,4}")};
        REQUIRE_THROWS(node = parser.parse());

        // Missing '}' after parsing max
        parser = Parser{EL_STR("a{1,2x")};
        REQUIRE_THROWS(node = parser.parse());

        // Non-digit and not '}' after comma in {n,?}
        parser = Parser{EL_STR("a{1,x}")};
        REQUIRE_THROWS(node = parser.parse());

        // Unexpected token after {n ...}
        parser = Parser{EL_STR("a{123x}")};
        REQUIRE_THROWS(node = parser.parse());

        // {,} => missing digit after comma
        parser = Parser{EL_STR("a{,}")};
        REQUIRE_THROWS(node = parser.parse());

        // {,mX} => missing closing brace after parsing max
        parser = Parser{EL_STR("a{,2x")};
        REQUIRE_THROWS(node = parser.parse());

        // Start with '{' then end: missing content after '{'
        parser = Parser{EL_STR("a{")};
        REQUIRE_THROWS(node = parser.parse());

        // Invalid char after '{'
        parser = Parser{EL_STR("a{a}")};
        REQUIRE_THROWS(node = parser.parse());
    }

    void testErrors_UnexpectedQuantifierTokens() {
        // Unexpected at pattern start or without a preceding token
        parser = Parser{EL_STR("*")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("+")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("?")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("{")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("}")};
        REQUIRE_THROWS(node = parser.parse());
        parser = Parser{EL_STR("a}")};
        REQUIRE_THROWS(node = parser.parse());
    }
};
