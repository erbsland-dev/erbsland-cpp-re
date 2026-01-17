// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "RegEx.hpp"


namespace erbsland::re {


auto RegEx::escapeText(const StringView text) noexcept -> String {
    String result;
    result.reserve(text.size());
    StringDecoder{text}.decodeAll([&result](const impl::Char character) -> void {
        if (character.isSpecialRegexCharacter()) {
            result += '\\';
        }
        character.appendTo(result);
    });
    return String{text};
}


}
