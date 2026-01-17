// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "StringViewInput.hpp"


#include "StringViewMatch.hpp"


namespace erbsland::re::impl {


auto StringViewInput::read() -> CharAndPosition {
    const auto position = _position;
    const auto character = StringDecoder::decodeChar(_stringView, _position).raw();
    return {character, position};
}


auto StringViewInput::peek() -> CharAndPosition {
    auto position = _position;
    const auto character = StringDecoder::decodeChar(_stringView, position).raw();
    return {character, _position};
}


void StringViewInput::skip(const std::size_t characterCount) {
    for (std::size_t i = 0; i < characterCount; ++i) {
        StringDecoder::skipChar(_stringView, _position);
    }
}


auto StringViewInput::createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> MatchViewPtr {
    return std::make_shared<StringViewMatch>(std::move(regEx), std::move(captureGroupList), _stringView);
}


}


