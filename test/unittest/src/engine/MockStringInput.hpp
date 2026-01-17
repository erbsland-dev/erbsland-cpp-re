// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "MockStringMatch.hpp"

#include <erbsland/re/Input.hpp>


using namespace erbsland::re;


class MockStringInput;
using MockStringInputPtr = std::shared_ptr<MockStringInput>;


class MockStringInput : public Input {
public:
    explicit MockStringInput(String str) noexcept : str{std::move(str)} {}

public:
    [[nodiscard]] auto read() -> CharAndPosition override {
        callLog.emplace_back("read()");
        const auto startPosition = position;
        const auto character = StringDecoder::decodeChar(str, position).raw();
        return {character, startPosition};
    }

    [[nodiscard]] auto peek() -> CharAndPosition override {
        callLog.emplace_back("peek()");
        const auto startPosition = position;
        const auto character = StringDecoder::decodeChar(str, position).raw();
        position = startPosition;
        return {character, startPosition};
    }

    void skip(std::size_t characterCount) override {
        callLog.emplace_back(std::format("skip({})", characterCount));
        for (std::size_t i = 0; i < characterCount; ++i) {
            StringDecoder::skipChar(str, position);
        }
    }

    [[nodiscard]] auto createMatch(ConstRegExPtr regEx, CaptureGroupList captureGroupList) -> MatchPtr override {
        callLog.emplace_back("createMatch()");
        return std::make_shared<MockStringMatch>(regEx, std::move(captureGroupList), str);
    }

public:
    String str;
    InputPosition position = 0;
    mutable std::vector<std::string> callLog;
};

