// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "U32StringViewInput.hpp"


#include "U32StringViewMatch.hpp"


namespace erbsland::re::impl {


auto U32StringViewInput::read() -> CharAndPosition {
    const auto start = _position;
    if (_position >= _str.size()) {
        return {0U, start};
    }
    const auto character = _str[_position];
    _position += 1;
    return {character, start};
}


auto U32StringViewInput::peek() -> CharAndPosition {
    if (_position >= _str.size()) {
        return {0U, _position};
    }
    return {_str[_position], _position};
}


void U32StringViewInput::skip(const std::size_t characterCount) {
    const auto remaining = _str.size() - std::min(_str.size(), _position);
    const auto toSkip = std::min<std::size_t>(remaining, characterCount);
    _position += static_cast<InputPosition>(toSkip);
}


auto U32StringViewInput::createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> Match32ViewPtr {
    return std::make_shared<U32StringViewMatch>(std::move(regEx), std::move(captureGroupList), _str);
}


}
