// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/impl/parser/PatternNode.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <format>


using namespace el::re;
using impl::Char;
using impl::CharRange;
using impl::CharClass;
using impl::PatternNodePtr;
using impl::PatternNode;
using namespace impl::node_data;


TESTED_TARGETS(PatternNode) TAGS(Parsing)
class patternNodeTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    PatternNodePtr node;

    void testSequence() {
        node = std::make_shared<PatternNode>(0, Sequence{});
        REQUIRE(node->isSequence());
        REQUIRE_FALSE(node->isGroup());
        REQUIRE_FALSE(node->isCharacterSequence());
        REQUIRE_FALSE(node->isCharacterClass());
        REQUIRE_EQUAL(node->toTestString(), "Sequence(size=0)");

        REQUIRE(node->isEmpty());
        node->addChild(std::make_shared<PatternNode>(1, Sequence{}));
        node->addChild(std::make_shared<PatternNode>(2, Sequence{}));
        node->addChild(std::make_shared<PatternNode>(3, Group{}));
        REQUIRE_THROWS_AS(Error, node->addCharacter(Char{U'a'}));
        REQUIRE_EQUAL(node->size(), 3U);
        REQUIRE(node->children()[0]->isSequence());
        REQUIRE(node->children()[1]->isSequence());
        REQUIRE(node->children()[2]->isGroup());

        const auto actual = node->toTestTree();
        const auto expected = impl::LinesView{
            "Sequence(size=3)",
            "  Sequence(size=0)",
            "  Sequence(size=0)",
            "  Group(size=0)",
        };
        WITH_CONTEXT(requireLines(actual, expected))
    }

    void testCharacterSequence() {
        node = std::make_shared<PatternNode>(0, CharacterSequence{});
        REQUIRE(node->isCharacterSequence());
        REQUIRE_FALSE(node->isGroup());
        REQUIRE_FALSE(node->isSequence());
        REQUIRE_FALSE(node->isCharacterClass());
        REQUIRE_EQUAL(node->toTestString(), "CharacterSequence(\"\")");
        REQUIRE(node->isEmpty());
        REQUIRE_THROWS_AS(Error, node->addChild(std::make_shared<PatternNode>(1, Sequence{})));

        node->addCharacter(Char{U'a'});
        REQUIRE_EQUAL(node->toTestString(), "CharacterSequence(\"a\")");
        node->addCharacter(Char{U'😄'});
        REQUIRE_EQUAL(node->toTestString(), "CharacterSequence(\"a😄\")");
        node->addCharacter(Char{U'\n'});
        REQUIRE_EQUAL(node->toTestString(), "CharacterSequence(\"a😄\\u000A\")");
    }

    void testCharacterClass() {
        auto charClass = CharClass{std::vector{
            CharRange{U'g', U'g'},
            CharRange{U'A', U'Z'}
        }};
        charClass.prepareForUse();
        node = std::make_shared<PatternNode>(0, CharacterClass{std::move(charClass), false});
        REQUIRE(node->isCharacterClass());
        REQUIRE_FALSE(node->isGroup());
        REQUIRE_FALSE(node->isSequence());
        REQUIRE_FALSE(node->isCharacterSequence());
        REQUIRE_EQUAL(node->toTestString(), "CharacterClass([A-Zg])");
        auto charClass2 = CharClass{std::vector{
            CharRange{U'😀', U'😄'},
        }};
        charClass2.prepareForUse();
        node = std::make_shared<PatternNode>(0, CharacterClass{std::move(charClass2), true});
        REQUIRE_EQUAL(node->toTestString(), "CharacterClass([^\\u{1F600}-\\u{1F604}])");
    }

    void testTraverseEnterExit() {
        node = std::make_shared<PatternNode>(0, Sequence{});

        auto group = std::make_shared<PatternNode>(1, Group{});
        auto seq = std::make_shared<PatternNode>(2, Sequence{});
        seq->addChild(std::make_shared<PatternNode>(3, CharacterSequence{}));
        group->addChild(seq);
        group->addChild(std::make_shared<PatternNode>(4, CharacterSequence{}));

        node->addChild(group);
        node->addChild(std::make_shared<PatternNode>(5, CharacterSequence{}));

        impl::Lines enter;
        impl::Lines exit;

        node->traverse(
            [&enter](const PatternNode &n, const int depth) -> void {
                enter.push_back(std::format("{}:{}", n.id(), depth));
            },
            [&exit](const PatternNode &n, const int depth) -> void {
                exit.push_back(std::format("{}:{}", n.id(), depth));
            });

        const auto expectedEnter = impl::LinesView{
            "0:0",
            "1:1",
            "2:2",
            "3:3",
            "4:2",
            "5:1",
        };
        const auto expectedExit = impl::LinesView{
            "3:3",
            "2:2",
            "4:2",
            "1:1",
            "5:1",
            "0:0",
        };

        WITH_CONTEXT(requireLines(enter, expectedEnter))
        WITH_CONTEXT(requireLines(exit, expectedExit))
    }
};

