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


auto RegEx::findAllView(const StringView view) const -> MatchViewGenerator {
    const auto input = impl::StringViewInput::create(view);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    const auto state = _engine->createState(input);
    auto lastPosition = state->current.position;
    while (_engine->findFirst(*state) == impl::EngineHasMatch::Yes) {
        auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
        ERBSLAND_RE_REQUIRE_SAFETY(!captureGroups.empty(), "Capture groups cannot be empty");
        const auto captureRange = captureGroups.front().range();
        auto match = input->createMatch(shared_from_this(), std::move(captureGroups));
        ERBSLAND_RE_REQUIRE_SAFETY(match != nullptr, "Expected match, got null");
        co_yield std::move(match);
        // Test if we reached the end for matching (moved *past* the last character).
        if (state->isAtEnd()) {
            break;
        }
        // Test if we had a zero-width match and the input position did not move.
        // In this case we have to advance the position manually for the next match.
        if (captureRange.isEmpty() && lastPosition == state->current.position) {
            state->advanceToNext();
        }
        state->resetForNextFind();
        lastPosition = state->current.position;
    }
    co_return;
}


auto RegEx::findAllView(const std::u16string_view view) const -> Match16ViewGenerator {
    const auto input = impl::U16StringViewInput::create(view);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    const auto state = _engine->createState(input);
    auto lastPosition = state->current.position;
    while (_engine->findFirst(*state) == impl::EngineHasMatch::Yes) {
        auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
        ERBSLAND_RE_REQUIRE_SAFETY(!captureGroups.empty(), "Capture groups cannot be empty");
        const auto captureRange = captureGroups.front().range();
        auto match = input->createMatch(shared_from_this(), std::move(captureGroups));
        ERBSLAND_RE_REQUIRE_SAFETY(match != nullptr, "Expected match, got null");
        co_yield std::move(match);
        if (state->isAtEnd()) {
            break;
        }
        if (captureRange.isEmpty() && lastPosition == state->current.position) {
            state->advanceToNext();
        }
        state->resetForNextFind();
        lastPosition = state->current.position;
    }
    co_return;
}


auto RegEx::findAllView(const std::u32string_view view) const -> Match32ViewGenerator {
    const auto input = impl::U32StringViewInput::create(view);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    const auto state = _engine->createState(input);
    auto lastPosition = state->current.position;
    while (_engine->findFirst(*state) == impl::EngineHasMatch::Yes) {
        auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
        ERBSLAND_RE_REQUIRE_SAFETY(!captureGroups.empty(), "Capture groups cannot be empty");
        const auto captureRange = captureGroups.front().range();
        auto match = input->createMatch(shared_from_this(), std::move(captureGroups));
        ERBSLAND_RE_REQUIRE_SAFETY(match != nullptr, "Expected match, got null");
        co_yield std::move(match);
        if (state->isAtEnd()) {
            break;
        }
        if (captureRange.isEmpty() && lastPosition == state->current.position) {
            state->advanceToNext();
        }
        state->resetForNextFind();
        lastPosition = state->current.position;
    }
    co_return;
}


auto RegEx::findAll(const String &str) const -> MatchGenerator {
    auto input = impl::StringInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    return findAll(std::move(input));
}


auto RegEx::findAll(const std::u16string &str) const -> Match16Generator {
    auto input = impl::U16StringInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    return findAll(std::move(input));
}


auto RegEx::findAll(const std::u32string &str) const -> Match32Generator {
    auto input = impl::U32StringInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    return findAll(std::move(input));
}


auto RegEx::findAll(const InputPtr input) const -> MatchGenerator {
    // Important note: `input` *must* be passed by copy because of the co-routines.
    if (input == nullptr) {
        throw std::invalid_argument("Input cannot be null");
    }
    auto state = _engine->createState(input);
    auto lastPosition = state->current.position;
    while (_engine->findFirst(*state) == impl::EngineHasMatch::Yes) {
        auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
        ERBSLAND_RE_REQUIRE_SAFETY(!captureGroups.empty(), "Capture groups cannot be empty");
        const auto captureRange = captureGroups.front().range();
        auto match = input->createMatch(shared_from_this(), std::move(captureGroups));
        ERBSLAND_RE_REQUIRE_SAFETY(match != nullptr, "Expected match, got null");
        co_yield std::move(match);
        // Test if we reached the end for matching (moved *past* the last character).
        if (state->isAtEnd()) {
            break;
        }
        // Test if we had a zero-width match and the input position did not move.
        // In this case we have to advance the position manually for the next match.
        if (captureRange.isEmpty() && lastPosition == state->current.position) {
            state->advanceToNext();
        }
        state->resetForNextFind();
        lastPosition = state->current.position;
    }
    co_return;
}


auto RegEx::findAll(const Input16Ptr input) const -> Match16Generator {
    if (input == nullptr) {
        throw std::invalid_argument("Input cannot be null");
    }
    auto state = _engine->createState(input);
    auto lastPosition = state->current.position;
    while (_engine->findFirst(*state) == impl::EngineHasMatch::Yes) {
        auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
        ERBSLAND_RE_REQUIRE_SAFETY(!captureGroups.empty(), "Capture groups cannot be empty");
        const auto captureRange = captureGroups.front().range();
        auto match = input->createMatch(shared_from_this(), std::move(captureGroups));
        ERBSLAND_RE_REQUIRE_SAFETY(match != nullptr, "Expected match, got null");
        co_yield std::move(match);
        if (state->isAtEnd()) {
            break;
        }
        if (captureRange.isEmpty() && lastPosition == state->current.position) {
            state->advanceToNext();
        }
        state->resetForNextFind();
        lastPosition = state->current.position;
    }
    co_return;
}


auto RegEx::findAll(const Input32Ptr input) const -> Match32Generator {
    if (input == nullptr) {
        throw std::invalid_argument("Input cannot be null");
    }
    auto state = _engine->createState(input);
    auto lastPosition = state->current.position;
    while (_engine->findFirst(*state) == impl::EngineHasMatch::Yes) {
        auto captureGroups = state->createCaptureGroups(_engine->captureGroupNames());
        ERBSLAND_RE_REQUIRE_SAFETY(!captureGroups.empty(), "Capture groups cannot be empty");
        const auto captureRange = captureGroups.front().range();
        auto match = input->createMatch(shared_from_this(), std::move(captureGroups));
        ERBSLAND_RE_REQUIRE_SAFETY(match != nullptr, "Expected match, got null");
        co_yield std::move(match);
        if (state->isAtEnd()) {
            break;
        }
        if (captureRange.isEmpty() && lastPosition == state->current.position) {
            state->advanceToNext();
        }
        state->resetForNextFind();
        lastPosition = state->current.position;
    }
    co_return;
}


}
