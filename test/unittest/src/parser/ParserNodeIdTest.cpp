// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "ParserBase.hpp"

#include <unordered_map>
#include <unordered_set>

TESTED_TARGETS(Parser)
TAGS(Parsing)

using PatternNodeId = impl::PatternNodeId;
using namespace impl::node_data;

class ParserNodeIdTest final : public UNITTEST_SUBCLASS(ParserBase) {
private:
    void requireValidIdTree(const PatternNodePtr &root) {
        REQUIRE(root != nullptr);
        REQUIRE_EQUAL(root->id(), PatternNodeId{0});
        REQUIRE(root->parent() == nullptr);

        std::unordered_map<PatternNodeId, const PatternNode *> nodes;
        std::unordered_set<PatternNodeId> ids;
        PatternNodeId maxId{0};

        root->traverse([&](const PatternNode &node, int /*depth*/) {
            const auto id = node.id();
            REQUIRE_FALSE(ids.contains(id));
            ids.insert(id);
            maxId = std::max(maxId, id);

            if (id != root->id()) {
                const auto parent = node.parent();
                REQUIRE(parent != nullptr);

                // Ensure parent is visited before children (pre-order traversal)
                // and that the parent pointer references the correct structural parent.
                const auto parentId = parent->id();
                REQUIRE(nodes.contains(parentId));
                const auto expectedParent = nodes.at(parentId);
                REQUIRE_EQUAL(parent.get(), expectedParent);

                // Ensure parent really references this node.
                bool foundInParent = false;
                for (const auto &child : parent->children()) {
                    if (child.get() == &node) {
                        foundInParent = true;
                        break;
                    }
                }
                REQUIRE(foundInParent);
            } else {
                REQUIRE(node.parent() == nullptr);
            }

            nodes.insert({id, &node});
        });

        // IDs are intended to be unique and allocated consecutively (root=0, then 1..N).
        const auto nodeCount = nodes.size();
        REQUIRE_EQUAL(ids.size(), nodeCount);
        const auto expectedIdCount = static_cast<std::size_t>(maxId + PatternNodeId{1});
        REQUIRE_EQUAL(ids.size(), expectedIdCount);
    }

    void requireParent(const PatternNodePtr &child, const PatternNodePtr &expectedParent) {
        const auto actualParent = child->parent();
        REQUIRE(actualParent != nullptr);
        const auto expectedParentId = expectedParent->id();
        REQUIRE_EQUAL(actualParent->id(), expectedParentId);
        const auto *expectedParentPointer = expectedParent.get();
        REQUIRE_EQUAL(actualParent.get(), expectedParentPointer);
    }

public:
    void testNodeBehaviourDirect() {
        const auto root = std::make_shared<PatternNode>(0, Group{});
        REQUIRE_EQUAL(root->id(), PatternNodeId{0});
        REQUIRE(root->parent() == nullptr);

        const auto seq1 = std::make_shared<PatternNode>(1, Sequence{});
        root->addChild(seq1);
        WITH_CONTEXT(requireParent(seq1, root));

        const auto a = std::make_shared<PatternNode>(2, CharacterSequence{impl::Char{U'a'}});
        seq1->addChild(a);
        WITH_CONTEXT(requireParent(a, seq1));

        // Replace last child should update parentId as well.
        const auto b = std::make_shared<PatternNode>(3, CharacterSequence{impl::Char{U'b'}});
        seq1->replaceLastChild(b);
        WITH_CONTEXT(requireParent(b, seq1));

        // Old node keeps its previous parent pointer (we don't clear it on detach).
        WITH_CONTEXT(requireParent(a, seq1));

        // Add two children.
        const auto seq2 = std::make_shared<PatternNode>(4, Sequence{});
        root->addChild(seq2);
        WITH_CONTEXT(requireParent(seq2, root));

        const auto x = std::make_shared<PatternNode>(5, CharacterSequence{impl::Char{U'x'}});
        const auto y = std::make_shared<PatternNode>(6, CharacterSequence{impl::Char{U'y'}});
        seq2->addChild(x);
        seq2->addChild(y);
        WITH_CONTEXT(requireParent(x, seq2));
        WITH_CONTEXT(requireParent(y, seq2));

        // Replace last child must update the parent.
        const auto z = std::make_shared<PatternNode>(7, CharacterSequence{impl::Char{U'z'}});
        seq2->replaceLastChild(z);
        WITH_CONTEXT(requireParent(z, seq2));
    }

    void testParserIdTreeSimple() {
        parseTree(EL_STR("abc"));
        WITH_CONTEXT(requireValidIdTree(node));
    }

    void testParserIdTreeComplexPatterns() {
        const std::vector<StringView> patterns = {
            EL_STR("a|b|c"),
            EL_STR("(ab)c"),
            EL_STR("(?:ab)+"),
            EL_STR("(a(bc)d)e"),
            EL_STR("^a.*b$"),
            EL_STR("[a-zA-Z0-9_]+"),
            EL_STR("(?im)^a.+?b$"),
            EL_STR("((a)|(b(c)?))+"),
        };
        for (const auto &pattern : patterns) {
            runWithContext(
                SOURCE_LOCATION(),
                [&] {
                    parseTree(pattern);
                    requireValidIdTree(node);
                },
                [&]() -> std::string { return std::format("pattern: \"{}\"", StringDecoder{pattern}.toSafeString()); });
        }
    }
};
