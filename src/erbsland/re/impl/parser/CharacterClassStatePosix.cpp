// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "CharacterClassState.hpp"

#include <format>
#include <unordered_map>

namespace erbsland::re::impl::parser {

void CharClassHandlerState::handlePosixCharacterClass() {
    std::size_t classCount = 1;
    while (currentChar() == U'[') {
        if (isNegated()) {
            throwParsingError(
                "Negated POSIX character classes must not be combined. "
                "Use alternatives '(?:a|b)' to combine them");
        }
        readNext();
        expectMore();
        if (classCount == 1 && (hasStartLiteral() || hasContent() || currentChar() != U':')) {
            throwParsingError("Unexpected '[' inside of a character class. Please escape the '[' for clarity");
        }
        readNext();
        expectMore();
        // At this point, it seems we got '[:'
        if (!hasFeature(Feature::PosixClasses)) {
            throwParsingError("POSIX character classes are not supported");
        }
        std::string posixName;
        // Test for negation
        if (currentChar() == U'^') {
            if (classCount > 1) {
                throwParsingError(
                    "Negated POSIX character classes must not be combined. "
                    "Use alternatives '(?:a|b)' to combine them");
            }
            readNext();
            setNegated(true);
        }
        while (!isAtEnd() && currentChar().isLetter()) {
            currentChar().toLowerCase().appendTo(posixName);
            readNext();
        }
        expectMore();
        if (posixName.empty()) {
            throwParsingError("Expected POSIX character class name after '[:' in character class");
        }
        if (currentChar() == U':') {
            readNext();
            expectMore();
            if (currentChar() == U']') {
                readNext();
                expectMore();
                if (currentChar() == U']' || currentChar() == U'[') {
                    // do not consume this.
                    // It either marks the end of the character class or the start of a new one.
                    processPosixRangesFor(posixName);
                    classCount += 1;
                    continue;
                }
                throwParsingError("You cannot mix POSIX character classes with normal characters");
            }
        }
        throwParsingError("Expected ':]' after POSIX character class name");
    }
}

void CharClassHandlerState::processPosixRangesFor(const std::string_view name) {
    // The definitions of the character sets are commonly expected sets for engines like PCRE.
    // They do not follow any formal rule and are only provided for compatibility.
    struct PosixRangeDefinition {
        std::vector<CharRange> ranges{};
        std::vector<Category> categories{};
    };
    static const std::unordered_map<std::string_view, PosixRangeDefinition> unicodePosixRanges = {
        {"alnum", {.categories = {Category::L, Category::Nl, Category::Nd}}},
        {"alpha", {.categories = {Category::L, Category::Nl}}},
        {"ascii", {.ranges = {CharRange(U'\u0001', U'\u007f')}}},
        {"blank", {.ranges = {CharRange(U'\t')}, .categories = {Category::Zs}}},
        {"cntrl", {.categories = {Category::Cc}}},
        {"digit", {.categories = {Category::Nd}}},
        {"graph", {.categories = {Category::L, Category::M, Category::N, Category::P, Category::S}}},
        {"lower", {.categories = {Category::Ll}}},
        {"print", {.categories = {Category::L, Category::M, Category::N, Category::P, Category::S, Category::Z}}},
        {"punct",
            {.ranges =
                    {CharRange(U'$'),
                        CharRange(U'+'),
                        CharRange(U'<', U'>'),
                        CharRange(U'^'),
                        CharRange(U'`'),
                        CharRange(U'|'),
                        CharRange(U'~')},
                .categories = {Category::P}}},
        {"space", {.ranges = {CharRange(U'\u0009', U'\u000d')}, .categories = {Category::Z}}},
        {"upper", {.categories = {Category::Lu}}},
        {"word", {.categories = {Category::L, Category::Nl, Category::Nd, Category::Pc}}},
        {"xdigit", {.ranges = {CharRange(U'0', U'9'), CharRange(U'a', U'f'), CharRange(U'A', U'F')}}},
    };
    static const std::unordered_map<std::string_view, PosixRangeDefinition> asciiPosixRanges = {
        {"alnum", {.ranges = {CharRange(U'0', U'9'), CharRange(U'A', U'Z'), CharRange(U'a', U'z')}}},
        {"alpha", {.ranges = {CharRange(U'A', U'Z'), CharRange(U'a', U'z')}}},
        {"ascii", {.ranges = {CharRange(U'\u0001', U'\u007f')}}},
        {"blank", {.ranges = {CharRange(U' '), CharRange(U'\t')}}},
        {"cntrl", {.ranges = {CharRange(U'\u0001', U'\u001f'), CharRange(U'\u007f')}}},
        {"digit", {.ranges = {CharRange(U'0', U'9')}}},
        {"graph", {.ranges = {CharRange(U'\u0021', U'\u007e')}}},
        {"lower", {.ranges = {CharRange(U'a', U'z')}}},
        {"print", {.ranges = {CharRange(U'\u0020', U'\u007e')}}},
        {"punct",
            {.ranges = {CharRange(U'!', U'/'), CharRange(U':', U'@'), CharRange('[', U'`'), CharRange('{', U'~')}}},
        {"space", {.ranges = {CharRange(U'\u0009', U'\u000d'), CharRange(U'\u0020')}}},
        {"upper", {.ranges = {CharRange(U'A', U'Z')}}},
        {"word", {.ranges = {CharRange(U'_'), CharRange(U'a', U'z'), CharRange(U'A', U'Z'), CharRange(U'0', U'9')}}},
        {"xdigit", {.ranges = {CharRange(U'0', U'9'), CharRange(U'a', U'f'), CharRange(U'A', U'F')}}},
    };
    const auto &posixRanges = currentFlags().isSet(GroupFlag::Ascii) ? asciiPosixRanges : unicodePosixRanges;
    if (const auto foundIt = posixRanges.find(name); foundIt != posixRanges.end()) {
        for (const auto &range : foundIt->second.ranges) {
            addRange(range.first(), range.last());
        }
        for (const auto &category : foundIt->second.categories) {
            addCategory(category);
        }
    } else {
        throwParsingError(std::format("Unknown POSIX character class name '{}'", name));
    }
}

}
