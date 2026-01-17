// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "StringInput.hpp"


#include "StringMatch.hpp"


namespace erbsland::re::impl {


auto StringInput::read() -> CharAndPosition {
    const auto position = _position;
    const auto character = StringDecoder::decodeChar(_str, _position).raw();
    return {character, position};
}


auto StringInput::peek() -> CharAndPosition {
    auto position = _position;
    const auto character = StringDecoder::decodeChar(_str, position).raw();
    return {character, _position};
}


void StringInput::skip(const std::size_t characterCount) {
    for (std::size_t i = 0; i < characterCount; ++i) {
        StringDecoder::skipChar(_str, _position);
    }
}


auto StringInput::createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> MatchPtr {
    ERBSLAND_RE_REQUIRE_SAFETY(!captureGroupList.empty(), "Capture group list must contain at least one element (the whole string)");
    const auto captureBegin = captureGroupList.front().begin();
    ERBSLAND_RE_REQUIRE_SAFETY(captureBegin <= _str.size(), "Capture group begin index out of bounds");
    const auto captureEnd = captureGroupList.front().end();
    ERBSLAND_RE_REQUIRE_SAFETY(captureEnd <= _str.size(), "Capture group end index out of bounds");
    // In contrast to the string view variant, here we create a copy of the captured substring.
    return std::make_shared<StringMatch>(
        regEx,
        std::move(captureGroupList),
        captureBegin,
        _str.substr(captureBegin, captureEnd - captureBegin));
}


}


