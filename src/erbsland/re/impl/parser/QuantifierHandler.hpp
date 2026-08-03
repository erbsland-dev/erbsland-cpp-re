// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "ParserState.hpp"

namespace erbsland::re::impl::parser {

/// Handle optional repetition after any expression.
/// Tests for `+`, `+?`, `*`, `*?`, `?`, `??`, `{n,m}`
/// If a repetition is found, encloses the last node in the current sequence
/// @param repeatedNode The node to be repeated.
/// @return The repeated node wrapped in a repetition node, if no repetition is found, returns nullptr.
[[nodiscard]] inline auto handleQuantifier(ParserState &state, const PatternNodePtr &repeatedNode) -> PatternNodePtr {
    using node_data::Quantifier;
    if (state.currentChar().isRepetitionStart()) {
        // if the character is followed by a repetition or is optional, put it into a repetition container.
        Quantifier::Count minimum = 0;
        Quantifier::Count maximum = 1U;
        auto mode = Quantifier::Mode::Greedy;
        if (state.currentChar() == U'?') {
            state.readNext(); // 0-1 is already set.
        } else if (state.currentChar() == U'*') {
            state.readNext();
            maximum = Quantifier::infinitelyMany();
        } else if (state.currentChar() == U'+') {
            state.readNext();
            minimum = 1;
            maximum = Quantifier::infinitelyMany();
        } else if (state.currentChar() == U'{') {
            state.readNext();
            std::string minString;
            std::string maxString;
            if (state.currentChar().isDigit()) {
                while (state.currentChar().isDigit()) {
                    if (minString.size() >= 5) {
                        state.throwParsingError("Quantifier is too large. A maximum of five digits is allowed");
                    }
                    state.currentChar().appendTo(minString);
                    state.readNext();
                }
                if (state.currentChar() == U',') {
                    state.readNext();
                    minimum = static_cast<uint16_t>(std::stoi(minString));
                    if (state.currentChar().isDigit()) {
                        while (state.currentChar().isDigit()) {
                            if (maxString.size() >= 5) {
                                state.throwParsingError("Quantifier is too large. A maximum of five digits is allowed");
                            }
                            state.currentChar().appendTo(maxString);
                            state.readNext();
                        }
                        if (state.currentChar() == U'}') {
                            state.readNext();
                            maximum = static_cast<uint16_t>(std::stoi(maxString));
                            if (maximum < minimum) {
                                state.throwParsingError(
                                    "The maximum repetition count must be greater than or equal to the minimum "
                                    "repetition count");
                            }
                            // success
                        } else {
                            state.throwParsingError("Expected '}' after quantifier");
                        }
                    } else if (state.currentChar() == U'}') {
                        state.readNext();
                        maximum = Quantifier::infinitelyMany();
                        // success
                    } else {
                        state.throwParsingError("Expected digit or '}' after ',' in quantifier");
                    }
                } else if (state.currentChar() == U'}') {
                    state.readNext();
                    minimum = static_cast<uint16_t>(std::stoi(minString));
                    maximum = minimum;
                    // success
                } else {
                    state.throwParsingError("Expected ',' or '}' after quantifier");
                }
            } else if (state.currentChar() == U',') {
                state.readNext();
                minimum = 0;
                if (!state.currentChar().isDigit()) {
                    state.throwParsingError("Expected digit after ',' in quantifier");
                }
                if (state.currentChar().isDigit()) {
                    while (state.currentChar().isDigit()) {
                        if (maxString.size() >= 5) {
                            state.throwParsingError("Quantifier is too large. A maximum of five digits is allowed");
                        }
                        state.currentChar().appendTo(maxString);
                        state.readNext();
                    }
                    if (state.currentChar() == U'}') {
                        state.readNext();
                        maximum = static_cast<uint16_t>(std::stoi(maxString));
                        // success
                    } else {
                        state.throwParsingError("Expected '}' after quantifier");
                    }
                } else {
                    state.throwParsingError("Expected digit or '}' after ',' in quantifier");
                }
            } else {
                state.throwParsingError("Expected ',' or digit after '{' quantifier");
            }
        }
        if (state.currentChar() == U'?') {
            state.readNext();
            mode = Quantifier::Mode::Lazy;
        } else if (state.currentChar() == U'+') {
            state.readNext();
            mode = Quantifier::Mode::Possessive;
        }
        if (minimum == 1 && maximum == 1) {
            return repeatedNode; // a{1,1} equals a
        }
        if (minimum > state.settings().maximumQuantifierCount()) {
            state.throwParsingError(
                std::format(
                    "Minimum exceeds the maximum allowed quantifier count of {} repetitions",
                    state.settings().maximumQuantifierCount()));
        }
        if (maximum != Quantifier::infinitelyMany() && maximum > state.settings().maximumQuantifierCount()) {
            state.throwParsingError(
                std::format(
                    "Maximum exceeds the maximum allowed quantifier count of {} repetitions",
                    state.settings().maximumQuantifierCount()));
        }

        // Calculate the counter-index based on the current quantifier nesting level (ancestor quantifiers).
        Quantifier::CounterIndex counterIndex = 0;
        auto parent = repeatedNode->parent();
        while (parent != nullptr) {
            if (parent->isQuantifier()) {
                counterIndex = std::get<Quantifier>(parent->data()).counterIndex + 1;
                break;
            }
            parent = parent->parent();
        }
        ERBSLAND_RE_REQUIRE_SAFETY(counterIndex < limits::maximumCounterCount, "Counter index exceeds maximum");

        // nest the repeated node in a new quantifier node.
        auto quantifier = Quantifier{repeatedNode, counterIndex, minimum, maximum, mode};
        if (mode == Quantifier::Mode::Possessive) {
            quantifier.atomicGroupId = state.nextAtomicGroupId();
        }
        auto newNode = state.createNode(std::move(quantifier));
        repeatedNode->setParent(newNode);

        // Recalculate all counter indices in the newly nested subtree so each quantifier gets
        // an index based on its final nesting level.
        {
            Quantifier::CounterIndex nestingLevel = counterIndex;
            newNode->traverse(
                [&nestingLevel](PatternNode &node, int) {
                    if (node.isQuantifier()) {
                        auto &q = std::get<Quantifier>(node.data());
                        q.counterIndex = nestingLevel;
                        ERBSLAND_RE_REQUIRE_SAFETY(
                            q.counterIndex < limits::maximumCounterCount, "Counter index exceeds maximum");
                        nestingLevel += 1;
                    }
                },
                [&nestingLevel](PatternNode &node, int) {
                    if (node.isQuantifier()) {
                        nestingLevel -= 1;
                    }
                });
        }
        return newNode;
    }
    return repeatedNode;
}

}
