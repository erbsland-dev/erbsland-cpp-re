// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "U16StringViewInput.hpp"


#include "U16StringViewMatch.hpp"


namespace erbsland::re::impl {


auto U16StringViewInput::read() -> CharAndPosition {
    const auto position = _position;
    const auto character= U16Decoder{_str}.decodeChar(_position);
    return {character.raw(), position};
}


auto U16StringViewInput::peek() -> CharAndPosition {
    auto position = _position;
    const auto c = U16Decoder{_str}.decodeChar(position);
    return {static_cast<char32_t>(c), _position};
}


void U16StringViewInput::skip(const std::size_t characterCount) {
    for (std::size_t i = 0; i < characterCount; ++i) {
        U16Decoder<const char16_t>::skipChar(_str, _position);
    }
}


auto U16StringViewInput::createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> Match16ViewPtr {
    return std::make_shared<U16StringViewMatch>(std::move(regEx), std::move(captureGroupList), _str);
}


}
