// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "Category.hpp"

#include "U8Decoder.hpp"
#include "UnicodeData.hpp"

#include <algorithm>
#include <array>
#include <ranges>

namespace erbsland::re::impl {

auto Category::includes(const Category &other) const noexcept -> bool {
    return (mask() & other.mask()) == mask();
}

auto Category::computeMaskFor(const Char character) noexcept -> Mask {
    if (!character.isValidUnicode()) {
        return 0U;
    }
    // Do a character lookup. It's fast: binary search with about 12 branches.
    const auto data = unicodeDataFor(character.raw());
    return categoryMaskTable()[data.maskIndex];
}

auto Category::maskFor(const Char character) noexcept -> Mask {
    constexpr auto cAsciiCharacterCount = std::size_t{128U};
    static const auto asciiMasks = []() {
        auto result = std::array<Mask, cAsciiCharacterCount>{};
        for (auto value = std::size_t{}; value < result.size(); ++value) {
            result[value] = computeMaskFor(Char{static_cast<char32_t>(value)});
        }
        return result;
    }();
    const auto value = character.raw();
    if (static_cast<std::size_t>(value) < asciiMasks.size()) {
        return asciiMasks[static_cast<std::size_t>(value)];
    }
    return computeMaskFor(character);
}

auto Category::contains(const Char character) const noexcept -> bool {
    if (!character.isValidUnicode()) {
        return false;
    }
    const auto characterMask = maskFor(character);
    return (characterMask & mask()) == mask();
}

auto Category::fromString(const std::string &str) -> Category {
    if (const auto foundId = nameToValueMap().find(str); foundId != nameToValueMap().end()) {
        return foundId->second;
    }
    return {};
}

auto Category::fromUnprocessedString(const std::string_view &str) -> Category {
    std::string normalized;
    U8Decoder{str}.decodeAll([&normalized](Char character) -> void {
        character = character.toCaseFolded();
        if (character >= U'a' && character <= U'z') {
            character.toCaseFolded().appendTo(normalized);
        } else if (character != U'_') {
            throw std::out_of_range{"Invalid category name"};
        }
    });
    if (const auto foundId = nameToValueMap().find(normalized); foundId != nameToValueMap().end()) {
        return foundId->second;
    }
    throw std::out_of_range{"Invalid category name"};
}

auto Category::toLongString() const -> const std::string & {
    static std::string empty;
    if (const auto foundName = valueToNameMap().find(_value); foundName != valueToNameMap().end()) {
        return foundName->second.unicodeLong;
    }
    return empty;
}

auto Category::toShortString() const -> const std::string & {
    static std::string empty;
    if (const auto foundName = valueToNameMap().find(_value); foundName != valueToNameMap().end()) {
        return foundName->second.unicodeShort;
    }
    return empty;
}

void Category::normalizeList(std::vector<Category> &list) noexcept {
    std::ranges::sort(list);
    list.erase(std::ranges::unique(list).begin(), list.end());
    list.erase(
        std::ranges::remove_if(
            list,
            [&](const auto &x) {
                return std::ranges::any_of(list, [&](const auto &other) { return x != other && other.includes(x); });
            })
            .begin(),
        list.end());
}

auto Category::nameToValueMap() noexcept -> const NameToValueMap & {
    static const NameToValueMap map = {
        {"other", Other},
        {"letter", Letter},
        {"mark", Mark},
        {"number", Number},
        {"punctuation", Punctuation},
        {"symbol", Symbol},
        {"separator", Separator},
        {"control", Control},
        {"format", Format},
        {"unassigned", Unassigned},
        {"privateuse", PrivateUse},
        {"surrogate", Surrogate},
        {"lowercaseletter", LowercaseLetter},
        {"modifierletter", ModifierLetter},
        {"otherletter", OtherLetter},
        {"titlecaseletter", TitlecaseLetter},
        {"uppercaseletter", UppercaseLetter},
        {"spacingmark", SpacingMark},
        {"enclosingmark", EnclosingMark},
        {"nonspacingmark", NonspacingMark},
        {"decimalnumber", DecimalNumber},
        {"letternumber", LetterNumber},
        {"othernumber", OtherNumber},
        {"connectorpunctuation", ConnectorPunctuation},
        {"dashpunctuation", DashPunctuation},
        {"closepunctuation", ClosePunctuation},
        {"finalpunctuation", FinalPunctuation},
        {"initialpunctuation", InitialPunctuation},
        {"otherpunctuation", OtherPunctuation},
        {"openpunctuation", OpenPunctuation},
        {"currencysymbol", CurrencySymbol},
        {"modifiersymbol", ModifierSymbol},
        {"mathsymbol", MathSymbol},
        {"othersymbol", OtherSymbol},
        {"lineseparator", LineSeparator},
        {"paragraphseparator", ParagraphSeparator},
        {"spaceseparator", SpaceSeparator},
        {"c", Other},
        {"l", Letter},
        {"m", Mark},
        {"n", Number},
        {"p", Punctuation},
        {"s", Symbol},
        {"z", Separator},
        {"cc", Control},
        {"cf", Format},
        {"cn", Unassigned},
        {"co", PrivateUse},
        {"cs", Surrogate},
        {"ll", LowercaseLetter},
        {"lm", ModifierLetter},
        {"lo", OtherLetter},
        {"lt", TitlecaseLetter},
        {"lu", UppercaseLetter},
        {"mc", SpacingMark},
        {"me", EnclosingMark},
        {"mn", NonspacingMark},
        {"nd", DecimalNumber},
        {"nl", LetterNumber},
        {"no", OtherNumber},
        {"pc", ConnectorPunctuation},
        {"pd", DashPunctuation},
        {"pe", ClosePunctuation},
        {"pf", FinalPunctuation},
        {"pi", InitialPunctuation},
        {"po", OtherPunctuation},
        {"ps", OpenPunctuation},
        {"sc", CurrencySymbol},
        {"sk", ModifierSymbol},
        {"sm", MathSymbol},
        {"so", OtherSymbol},
        {"zl", LineSeparator},
        {"zp", ParagraphSeparator},
        {"zs", SpaceSeparator},
        // regex classes
        {"DigitUnicode", DigitUnicode},
        {"DigitAscii", DigitAscii},
        {"WordUnicode", WordUnicode},
        {"WordAscii", WordAscii},
        {"SpaceUnicode", SpaceUnicode},
        {"SpaceAscii", SpaceAscii},
        {"SpaceUnicodeDotAll", SpaceUnicodeDotAll},
        {"SpaceAsciiDotAll", SpaceAsciiDotAll},
        {"HorizontalSpaceUnicode", HorizontalSpaceUnicode},
        {"HorizontalSpaceAscii", HorizontalSpaceAscii},
        {"VerticalSpaceUnicode", VerticalSpaceUnicode},
        {"VerticalSpaceAscii", VerticalSpaceAscii},
        {"Any", Any},
        {"AnyDotAll", AnyDotAll},
    };
    return map;
}

auto Category::valueToNameMap() noexcept -> const ValueToNameMap & {
    static const ValueToNameMap map = {
        {Other, Names{"C", "Other"}},
        {Letter, Names{"L", "Letter"}},
        {Mark, Names{"M", "Mark"}},
        {Number, Names{"N", "Number"}},
        {Punctuation, Names{"P", "Punctuation"}},
        {Symbol, Names{"S", "Symbol"}},
        {Separator, Names{"Z", "Separator"}},
        {Control, Names{"Cc", "Control"}},
        {Format, Names{"Cf", "Format"}},
        {Unassigned, Names{"Cn", "Unassigned"}},
        {PrivateUse, Names{"Co", "PrivateUse"}},
        {Surrogate, Names{"Cs", "Surrogate"}},
        {LowercaseLetter, Names{"Ll", "LowercaseLetter"}},
        {ModifierLetter, Names{"Lm", "ModifierLetter"}},
        {OtherLetter, Names{"Lo", "OtherLetter"}},
        {TitlecaseLetter, Names{"Lt", "TitlecaseLetter"}},
        {UppercaseLetter, Names{"Lu", "UppercaseLetter"}},
        {SpacingMark, Names{"Mc", "SpacingMark"}},
        {EnclosingMark, Names{"Me", "EnclosingMark"}},
        {NonspacingMark, Names{"Mn", "NonspacingMark"}},
        {DecimalNumber, Names{"Nd", "DecimalNumber"}},
        {LetterNumber, Names{"Nl", "LetterNumber"}},
        {OtherNumber, Names{"No", "OtherNumber"}},
        {ConnectorPunctuation, Names{"Pc", "ConnectorPunctuation"}},
        {DashPunctuation, Names{"Pd", "DashPunctuation"}},
        {ClosePunctuation, Names{"Pe", "ClosePunctuation"}},
        {FinalPunctuation, Names{"Pf", "FinalPunctuation"}},
        {InitialPunctuation, Names{"Pi", "InitialPunctuation"}},
        {OtherPunctuation, Names{"Po", "OtherPunctuation"}},
        {OpenPunctuation, Names{"Ps", "OpenPunctuation"}},
        {CurrencySymbol, Names{"Sc", "CurrencySymbol"}},
        {ModifierSymbol, Names{"Sk", "ModifierSymbol"}},
        {MathSymbol, Names{"Sm", "MathSymbol"}},
        {OtherSymbol, Names{"So", "OtherSymbol"}},
        {LineSeparator, Names{"Zl", "LineSeparator"}},
        {ParagraphSeparator, Names{"Zp", "ParagraphSeparator"}},
        {SpaceSeparator, Names{"Zs", "SpaceSeparator"}},
        {DigitUnicode, Names{"DigitUnicode", "DigitUnicode"}},
        {DigitAscii, Names{"DigitAscii", "DigitAscii"}},
        {WordUnicode, Names{"WordUnicode", "WordUnicode"}},
        {WordAscii, Names{"WordAscii", "WordAscii"}},
        {SpaceUnicode, Names{"SpaceUnicode", "SpaceUnicode"}},
        {SpaceAscii, Names{"SpaceAscii", "SpaceAscii"}},
        {SpaceUnicodeDotAll, Names{"SpaceUnicodeDotAll", "SpaceUnicodeDotAll"}},
        {SpaceAsciiDotAll, Names{"SpaceAsciiDotAll", "SpaceAsciiDotAll"}},
        {HorizontalSpaceUnicode, Names{"HorizontalSpaceUnicode", "HorizontalSpaceUnicode"}},
        {HorizontalSpaceAscii, Names{"HorizontalSpaceAscii", "HorizontalSpaceAscii"}},
        {VerticalSpaceUnicode, Names{"VerticalSpaceUnicode", "VerticalSpaceUnicode"}},
        {VerticalSpaceAscii, Names{"VerticalSpaceAscii", "VerticalSpaceAscii"}},
        {Any, Names{"Any", "Any"}},
        {AnyDotAll, Names{"AnyDotAll", "AnyDotAll"}},
    };
    return map;
}

}
