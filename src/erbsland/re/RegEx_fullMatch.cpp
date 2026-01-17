// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "RegEx.hpp"


#include "impl/input/StringInput.hpp"
#include "impl/input/StringViewInput.hpp"
#include "impl/input/U16StringInput.hpp"
#include "impl/input/U16StringViewInput.hpp"
#include "impl/input/U32StringInput.hpp"
#include "impl/input/U32StringViewInput.hpp"


namespace erbsland::re {


auto RegEx::fullMatchView(const StringView &str) const -> MatchViewPtr {
    const auto input = impl::StringViewInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    auto state = _engine->createState(input);
    if (_engine->fullMatch(*state) == impl::EngineHasMatch::No) {
        return {};
    }
    auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
    auto match = input->createMatch(shared_from_this(), std::move(captureGroups));
    ERBSLAND_RE_REQUIRE_SAFETY(match != nullptr, "Expected match, got null");
    return match;
}


auto RegEx::fullMatchView(const std::u16string_view &str) const -> Match16ViewPtr {
    const auto input = impl::U16StringViewInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    auto state = _engine->createState(input);
    if (_engine->fullMatch(*state) == impl::EngineHasMatch::No) {
        return {};
    }
    auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
    auto match = input->createMatch(shared_from_this(), std::move(captureGroups));
    ERBSLAND_RE_REQUIRE_SAFETY(match != nullptr, "Expected match, got null");
    return match;
}


auto RegEx::fullMatchView(const std::u32string_view &str) const -> Match32ViewPtr {
    const auto input = impl::U32StringViewInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    auto state = _engine->createState(input);
    if (_engine->fullMatch(*state) == impl::EngineHasMatch::No) {
        return {};
    }
    auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
    auto match = input->createMatch(shared_from_this(), std::move(captureGroups));
    ERBSLAND_RE_REQUIRE_SAFETY(match != nullptr, "Expected match, got null");
    return match;
}


auto RegEx::fullMatch(const String &str) const -> MatchPtr {
    const auto input = impl::StringInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    return fullMatch(input);
}


auto RegEx::fullMatch(const std::u16string &str) const -> Match16Ptr {
    const auto input = impl::U16StringInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    return fullMatch(input);
}


auto RegEx::fullMatch(const std::u32string &str) const -> Match32Ptr {
    const auto input = impl::U32StringInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    return fullMatch(input);
}


auto RegEx::fullMatch(const InputPtr &input) const -> MatchPtr {
    if (input == nullptr) {
        throw std::invalid_argument("Input cannot be null");
    }
    auto state = _engine->createState(input);
    if (_engine->fullMatch(*state) == impl::EngineHasMatch::No) {
        return {};
    }
    auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
    return input->createMatch(shared_from_this(), std::move(captureGroups));
}


auto RegEx::fullMatch(const Input16Ptr &input) const -> Match16Ptr {
    if (input == nullptr) {
        throw std::invalid_argument("Input cannot be null");
    }
    auto state = _engine->createState(input);
    if (_engine->fullMatch(*state) == impl::EngineHasMatch::No) {
        return {};
    }
    auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
    return input->createMatch(shared_from_this(), std::move(captureGroups));
}


auto RegEx::fullMatch(const Input32Ptr &input) const -> Match32Ptr {
    if (input == nullptr) {
        throw std::invalid_argument("Input cannot be null");
    }
    auto state = _engine->createState(input);
    if (_engine->fullMatch(*state) == impl::EngineHasMatch::No) {
        return {};
    }
    auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
    return input->createMatch(shared_from_this(), std::move(captureGroups));
}


}
