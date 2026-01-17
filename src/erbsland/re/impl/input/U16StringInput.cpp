// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "U16StringInput.hpp"


#include "U16StringMatch.hpp"


namespace erbsland::re::impl {


auto U16StringInput::read() -> CharAndPosition {
    const auto position = _position;
    const auto character = U16Decoder{_str}.decodeChar(_position);
    return {character.raw(), position};
}


auto U16StringInput::peek() -> CharAndPosition {
    auto position = _position;
    const auto character = U16Decoder{_str}.decodeChar(position);
    return {character.raw(), _position};
}


void U16StringInput::skip(const std::size_t characterCount) {
    for (std::size_t i = 0; i < characterCount; ++i) {
        U16Decoder<const char16_t>::skipChar(_str, _position);
    }
}


auto U16StringInput::createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> Match16Ptr {
    const auto captureBegin = captureGroupList[0].begin();
    const auto captureEnd = captureGroupList[0].end();
    const auto len = captureEnd - captureBegin;
    std::u16string capturedText;
    if (len > 0) {
        capturedText = _str.substr(captureBegin, len);
    }
    return std::make_shared<U16StringMatch>(
        std::move(regEx),
        std::move(captureGroupList),
        captureBegin,
        std::move(capturedText));
}


}
