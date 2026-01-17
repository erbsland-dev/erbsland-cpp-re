// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "U32StringInput.hpp"


#include "U32StringMatch.hpp"


namespace erbsland::re::impl {


auto U32StringInput::read() -> CharAndPosition {
    const auto start = _position;
    if (_position >= _str.size()) {
        return {0U, start};
    }
    const auto character = _str[_position];
    _position += 1;
    return {character, start};
}


auto U32StringInput::peek() -> CharAndPosition {
    if (_position >= _str.size()) {
        return {0U, _position};
    }
    return {_str[_position], _position};
}


void U32StringInput::skip(const std::size_t characterCount) {
    const auto remaining = _str.size() - std::min(_str.size(), _position);
    const auto toSkip = std::min(remaining, characterCount);
    _position += toSkip;
}


auto U32StringInput::createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> Match32Ptr {
    const auto captureBegin = captureGroupList[0].begin();
    const auto captureEnd = captureGroupList[0].end();
    const auto len = captureEnd - captureBegin;
    std::u32string capturedText;
    if (len > 0) {
        capturedText = _str.substr(captureBegin, len);
    }
    return std::make_shared<U32StringMatch>(
        std::move(regEx),
        std::move(captureGroupList),
        captureBegin,
        std::move(capturedText));
}


}
