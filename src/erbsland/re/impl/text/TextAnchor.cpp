// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "TextAnchor.hpp"


#include "U8Decoder.hpp"


namespace erbsland::re::impl {


auto TextAnchor::toString() const -> const std::string & {
    static std::string empty;
    for (const auto &[value, name] : valueToNameList()) {
        if (value == _value) {
            return name;
        }
    }
    return empty;
}


auto TextAnchor::fromString(std::string_view str) -> TextAnchor {
    for (const auto &[value, name] : valueToNameList()) {
        if (U8Decoder(name).compareCaseFolded(str) == std::strong_ordering::equal) {
            return value;
        }
    }
    throw std::out_of_range{"Invalid text anchor name"};
}


auto TextAnchor::valueToNameList() noexcept -> const ValueToNameList& {
    static const ValueToNameList list = {
        {Start, "Start"},
        {End, "End"},
        {LineStart, "LineStart"},
        {LineEnd, "LineEnd"},
        {UnicodeWordBoundary, "UnicodeWordBoundary"},
        {AsciiWordBoundary, "AsciiWordBoundary"},
        {NonUnicodeWordBoundary, "NonUnicodeWordBoundary"},
        {NonAsciiWordBoundary, "NonAsciiWordBoundary"},
        // Short aliases for the Assembler.
        {UnicodeWordBoundary, "UWordBoundary"},
        {AsciiWordBoundary, "AWordBoundary"},
        {NonUnicodeWordBoundary, "NUWordBoundary"},
        {NonAsciiWordBoundary, "NAWordBoundary"},
    };
    return list;
}


}
