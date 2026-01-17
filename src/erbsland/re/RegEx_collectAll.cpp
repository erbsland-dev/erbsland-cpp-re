// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "RegEx.hpp"


#include "impl/input/StringInput.hpp"
#include "impl/input/U16StringInput.hpp"
#include "impl/input/U32StringInput.hpp"


namespace erbsland::re {


auto RegEx::collectAllView(const StringView view) const -> MatchViewList {
    MatchViewList result;
    for (auto match : findAllView(view)) {
        result.emplace_back(std::move(match));
    }
    return result;
}


auto RegEx::collectAllView(const std::u16string_view view) const -> Match16ViewList {
    Match16ViewList result;
    for (auto match : findAllView(view)) {
        result.emplace_back(std::move(match));
    }
    return result;
}


auto RegEx::collectAllView(const std::u32string_view view) const -> Match32ViewList {
    Match32ViewList result;
    for (auto match : findAllView(view)) {
        result.emplace_back(std::move(match));
    }
    return result;
}


auto RegEx::collectAll(const String &str) const -> MatchList {
    const auto input = impl::StringInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    return collectAll(input);
}


auto RegEx::collectAll(const std::u16string &str) const -> Match16List {
    const auto input = impl::U16StringInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    return collectAll(input);
}


auto RegEx::collectAll(const std::u32string &str) const -> Match32List {
    const auto input = impl::U32StringInput::create(str);
    ERBSLAND_RE_REQUIRE_SAFETY(input != nullptr, "Expected input, got null");
    return collectAll(input);
}


auto RegEx::collectAll(const InputPtr &input) const -> MatchList {
    if (input == nullptr) {
        throw std::invalid_argument("Input cannot be null");
    }
    MatchList result;
    for (auto match : findAll(input)) {
        result.emplace_back(std::move(match));
    }
    return result;
}


auto RegEx::collectAll(const Input16Ptr &input) const -> Match16List {
    if (input == nullptr) {
        throw std::invalid_argument("Input cannot be null");
    }
    Match16List result;
    for (auto match : findAll(input)) {
        result.emplace_back(std::move(match));
    }
    return result;
}


auto RegEx::collectAll(const Input32Ptr &input) const -> Match32List {
    if (input == nullptr) {
        throw std::invalid_argument("Input cannot be null");
    }
    Match32List result;
    for (auto match : findAll(input)) {
        result.emplace_back(std::move(match));
    }
    return result;
}


}
