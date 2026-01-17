// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include <erbsland/re/impl/text/Category.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <array>
#include <bit>
#include <stdexcept>
#include <string>
#include <unordered_set>


using namespace el::re;
using impl::Category;


TESTED_TARGETS(Category) TAGS(Text Categories)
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
        REQUIRE_EQUAL(Category::fromUnprocessedString("Letter").raw(), Category::Letter);
        
        // Valid short name
        REQUIRE_EQUAL(Category::fromUnprocessedString("Lu").raw(), Category::UppercaseLetter);

        // Normalized name (case folding and underscore removal)
        REQUIRE_EQUAL(Category::fromUnprocessedString("Other_Letter").raw(), Category::OtherLetter);
        REQUIRE_EQUAL(Category::fromUnprocessedString("uppercase_letter").raw(), Category::UppercaseLetter);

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
        REQUIRE_EQUAL(letter.toLongString(), std::string("Letter"));
        REQUIRE_EQUAL(letter.toShortString(), std::string("L"));

        Category control{Category::Control};
        REQUIRE_EQUAL(control.toLongString(), std::string("Control"));
        REQUIRE_EQUAL(control.toShortString(), std::string("Cc"));

        // RegExp specific classes have dedicated name mappings as well
        Category reUnicodeDigit{Category::DigitUnicode};
        Category reAsciiDigit{Category::DigitAscii};
        REQUIRE_EQUAL(reUnicodeDigit.toLongString(), std::string("DigitUnicode"));
        REQUIRE_EQUAL(reAsciiDigit.toLongString(), std::string("DigitAscii"));
        REQUIRE_EQUAL(reUnicodeDigit.toShortString(), std::string("DigitUnicode"));
        REQUIRE_EQUAL(reAsciiDigit.toShortString(), std::string("DigitAscii"));

        Category reUnicodeWord{Category::WordUnicode};
        Category reAsciiWord{Category::WordAscii};
        REQUIRE_EQUAL(reUnicodeWord.toLongString(), std::string("WordUnicode"));
        REQUIRE_EQUAL(reAsciiWord.toLongString(), std::string("WordAscii"));
        REQUIRE_EQUAL(reUnicodeWord.toShortString(), std::string("WordUnicode"));
        REQUIRE_EQUAL(reAsciiWord.toShortString(), std::string("WordAscii"));

        Category reUnicodeSpace{Category::SpaceUnicode};
        Category reAsciiSpace{Category::SpaceAscii};
        REQUIRE_EQUAL(reUnicodeSpace.toLongString(), std::string("SpaceUnicode"));
        REQUIRE_EQUAL(reAsciiSpace.toLongString(), std::string("SpaceAscii"));
        REQUIRE_EQUAL(reUnicodeSpace.toShortString(), std::string("SpaceUnicode"));
        REQUIRE_EQUAL(reAsciiSpace.toShortString(), std::string("SpaceAscii"));

        Category reUnicodeSpaceDotAll{Category::SpaceUnicodeDotAll};
        Category reAsciiSpaceDotAll{Category::SpaceAsciiDotAll};
        REQUIRE_EQUAL(reUnicodeSpaceDotAll.toLongString(), std::string("SpaceUnicodeDotAll"));
        REQUIRE_EQUAL(reAsciiSpaceDotAll.toLongString(), std::string("SpaceAsciiDotAll"));
        REQUIRE_EQUAL(reUnicodeSpaceDotAll.toShortString(), std::string("SpaceUnicodeDotAll"));
        REQUIRE_EQUAL(reAsciiSpaceDotAll.toShortString(), std::string("SpaceAsciiDotAll"));

        Category reHorizUnicode{Category::HorizontalSpaceUnicode};
        Category reHorizAscii{Category::HorizontalSpaceAscii};
        REQUIRE_EQUAL(reHorizUnicode.toLongString(), std::string("HorizontalSpaceUnicode"));
        REQUIRE_EQUAL(reHorizAscii.toLongString(), std::string("HorizontalSpaceAscii"));
        REQUIRE_EQUAL(reHorizUnicode.toShortString(), std::string("HorizontalSpaceUnicode"));
        REQUIRE_EQUAL(reHorizAscii.toShortString(), std::string("HorizontalSpaceAscii"));

        Category reVertUnicode{Category::VerticalSpaceUnicode};
        Category reVertAscii{Category::VerticalSpaceAscii};
        REQUIRE_EQUAL(reVertUnicode.toLongString(), std::string("VerticalSpaceUnicode"));
        REQUIRE_EQUAL(reVertAscii.toLongString(), std::string("VerticalSpaceAscii"));
        REQUIRE_EQUAL(reVertUnicode.toShortString(), std::string("VerticalSpaceUnicode"));
        REQUIRE_EQUAL(reVertAscii.toShortString(), std::string("VerticalSpaceAscii"));

        Category reAny{Category::Any};
        Category reAnyDotAll{Category::AnyDotAll};
        REQUIRE_EQUAL(reAny.toLongString(), std::string("Any"));
        REQUIRE_EQUAL(reAnyDotAll.toLongString(), std::string("AnyDotAll"));
        REQUIRE_EQUAL(reAny.toShortString(), std::string("Any"));
        REQUIRE_EQUAL(reAnyDotAll.toShortString(), std::string("AnyDotAll"));
    }

    void testToLongAndShortStringForNone() {
        // The None value is not present in the name map and must return empty strings
        Category none{}; // default is None
        REQUIRE_EQUAL(none.raw(), Category::None);

        const auto &longName = none.toLongString();
        const auto &shortName = none.toShortString();
        REQUIRE_EQUAL(longName, std::string(""));
        REQUIRE_EQUAL(shortName, std::string(""));
    }

    void testIncludes() {
        REQUIRE(Category{Category::Letter}.includes(Category{Category::Letter}));
        REQUIRE(Category{Category::Letter}.includes(Category{Category::UppercaseLetter}));
        REQUIRE(Category{Category::Letter}.includes(Category{Category::LowercaseLetter}));
        REQUIRE_FALSE(Category{Category::LowercaseLetter}.includes(Category{Category::Letter}));
        REQUIRE(Category{Category::SpaceUnicode}.includes(Category{Category::SpaceAscii}));
        REQUIRE_FALSE(Category{Category::SpaceAscii}.includes(Category{Category::SpaceUnicode}));
    }
};
