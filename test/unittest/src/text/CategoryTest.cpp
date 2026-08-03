// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include <erbsland/re/impl/text/Category.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <array>
#include <bit>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>

using namespace el::re;
using impl::Category;

TESTED_TARGETS(Category)
TAGS(Text Categories)
class CategoryTest final : public el::UnitTest {
public:
    void testDefaultAndValueAndOperators() {
        // Default constructed Category uses the None value
        Category def{};
        REQUIRE_EQUAL(def.raw(), Category::None);

        // Equality / inequality operators
        Category otherDef{};
        REQUIRE(def == otherDef);
        REQUIRE_FALSE(def != otherDef);

        Category letter{Category::Letter};
        Category number{Category::Number};
        REQUIRE(letter != number);
        REQUIRE_FALSE(letter == number);
    }

    void testFromStringKnownAndUnknown() {
        // Long Unicode general category names
        auto letterLong = Category::fromString("letter");
        REQUIRE_EQUAL(letterLong.raw(), Category::Letter);

        auto otherLetterLong = Category::fromString("otherletter");
        REQUIRE_EQUAL(otherLetterLong.raw(), Category::OtherLetter);

        // Short one and two letter Unicode categories
        auto letterShort = Category::fromString("l");
        REQUIRE_EQUAL(letterShort.raw(), Category::Letter);

        auto uppercaseShort = Category::fromString("lu");
        REQUIRE_EQUAL(uppercaseShort.raw(), Category::UppercaseLetter);

        // Unknown names fall back to None
        auto unknown = Category::fromString("doesnotexist");
        REQUIRE_EQUAL(unknown.raw(), Category::None);

        auto empty = Category::fromString("");
        REQUIRE_EQUAL(empty.raw(), Category::None);
    }

    void testFromUnprocessedString() {
        // Valid long name
        WITH_CONTEXT(requireParsedRaw("Letter", Category::Letter));

        // Valid short name
        WITH_CONTEXT(requireParsedRaw("Lu", Category::UppercaseLetter));

        // Normalized name (case folding and underscore removal)
        WITH_CONTEXT(requireParsedRaw("Other_Letter", Category::OtherLetter));
        WITH_CONTEXT(requireParsedRaw("uppercase_letter", Category::UppercaseLetter));

        // Invalid characters (triggers line 47 in Category.cpp)
        REQUIRE_THROWS_AS(std::out_of_range, Category::fromUnprocessedString("letter123"));
        REQUIRE_THROWS_AS(std::out_of_range, Category::fromUnprocessedString("letter!"));
        REQUIRE_THROWS_AS(std::out_of_range, Category::fromUnprocessedString("letter-name"));

        // Valid characters but unknown category name (triggers line 53 in Category.cpp)
        REQUIRE_THROWS_AS(std::out_of_range, Category::fromUnprocessedString("unknown_category"));
    }

    void testToLongAndShortStringMappedValues() {
        // A value that is present in the valueToNameMap
        Category letter{Category::Letter};
        WITH_CONTEXT(requireNames(letter, "Letter", "L"));

        Category control{Category::Control};
        WITH_CONTEXT(requireNames(control, "Control", "Cc"));

        // RegExp specific classes have dedicated name mappings as well
        Category reUnicodeDigit{Category::DigitUnicode};
        Category reAsciiDigit{Category::DigitAscii};
        WITH_CONTEXT(requireNames(reUnicodeDigit, "DigitUnicode", "DigitUnicode"));
        WITH_CONTEXT(requireNames(reAsciiDigit, "DigitAscii", "DigitAscii"));

        Category reUnicodeWord{Category::WordUnicode};
        Category reAsciiWord{Category::WordAscii};
        WITH_CONTEXT(requireNames(reUnicodeWord, "WordUnicode", "WordUnicode"));
        WITH_CONTEXT(requireNames(reAsciiWord, "WordAscii", "WordAscii"));

        Category reUnicodeSpace{Category::SpaceUnicode};
        Category reAsciiSpace{Category::SpaceAscii};
        WITH_CONTEXT(requireNames(reUnicodeSpace, "SpaceUnicode", "SpaceUnicode"));
        WITH_CONTEXT(requireNames(reAsciiSpace, "SpaceAscii", "SpaceAscii"));

        Category reUnicodeSpaceDotAll{Category::SpaceUnicodeDotAll};
        Category reAsciiSpaceDotAll{Category::SpaceAsciiDotAll};
        WITH_CONTEXT(requireNames(reUnicodeSpaceDotAll, "SpaceUnicodeDotAll", "SpaceUnicodeDotAll"));
        WITH_CONTEXT(requireNames(reAsciiSpaceDotAll, "SpaceAsciiDotAll", "SpaceAsciiDotAll"));

        Category reHorizUnicode{Category::HorizontalSpaceUnicode};
        Category reHorizAscii{Category::HorizontalSpaceAscii};
        WITH_CONTEXT(requireNames(reHorizUnicode, "HorizontalSpaceUnicode", "HorizontalSpaceUnicode"));
        WITH_CONTEXT(requireNames(reHorizAscii, "HorizontalSpaceAscii", "HorizontalSpaceAscii"));

        Category reVertUnicode{Category::VerticalSpaceUnicode};
        Category reVertAscii{Category::VerticalSpaceAscii};
        WITH_CONTEXT(requireNames(reVertUnicode, "VerticalSpaceUnicode", "VerticalSpaceUnicode"));
        WITH_CONTEXT(requireNames(reVertAscii, "VerticalSpaceAscii", "VerticalSpaceAscii"));

        Category reAny{Category::Any};
        Category reAnyDotAll{Category::AnyDotAll};
        WITH_CONTEXT(requireNames(reAny, "Any", "Any"));
        WITH_CONTEXT(requireNames(reAnyDotAll, "AnyDotAll", "AnyDotAll"));
    }

    void testToLongAndShortStringForNone() {
        // The None value is not present in the name map and must return empty strings
        Category none{}; // default is None
        REQUIRE_EQUAL(none.raw(), Category::None);

        const auto &longName = none.toLongString();
        const auto &shortName = none.toShortString();
        REQUIRE_EQUAL(longName, "");
        REQUIRE_EQUAL(shortName, "");
    }

    void testIncludes() {
        REQUIRE(Category{Category::Letter}.includes(Category{Category::Letter}));
        REQUIRE(Category{Category::Letter}.includes(Category{Category::UppercaseLetter}));
        REQUIRE(Category{Category::Letter}.includes(Category{Category::LowercaseLetter}));
        REQUIRE_FALSE(Category{Category::LowercaseLetter}.includes(Category{Category::Letter}));
        REQUIRE(Category{Category::SpaceUnicode}.includes(Category{Category::SpaceAscii}));
        REQUIRE_FALSE(Category{Category::SpaceAscii}.includes(Category{Category::SpaceUnicode}));
    }

private:
    void requireParsedRaw(const std::string_view text, const Category::Value expected) {
        const auto actual = Category::fromUnprocessedString(text).raw();
        REQUIRE_EQUAL(actual, expected);
    }

    void requireNames(
        const Category category, const std::string_view expectedLong, const std::string_view expectedShort) {
        const auto actualLong = category.toLongString();
        const auto actualShort = category.toShortString();
        REQUIRE_EQUAL(actualLong, expectedLong);
        REQUIRE_EQUAL(actualShort, expectedShort);
    }
};
