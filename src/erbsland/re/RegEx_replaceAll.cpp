// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "RegEx.hpp"


#include "impl/text/Replacement.hpp"


namespace erbsland::re {


auto RegEx::replaceAll(const StringView view, const StringView replacementExpression) const -> String {
    if (view.empty() && replacementExpression.empty()) {
        return String{};
    }
    const auto replacement = impl::Replacement::create(replacementExpression, _engine->captureGroupNames());
    String result;
    InputPosition lastEnd = 0;
    for (const auto &match : findAllView(view)) {
        if (match->begin() > lastEnd) {
            result += view.substr(lastEnd, match->begin() - lastEnd);
        }
        replacement.appendTo(result, match);
        lastEnd = match->end();
    }
    if (lastEnd < view.size()) {
        result += view.substr(lastEnd);
    }
    return result;
}


auto RegEx::replaceAll(const StringView view, const ReplaceFn &replaceFn) const -> String {
    String result;
    InputPosition lastEnd = 0;
    for (const auto &match : findAllView(view)) {
        if (match->begin() > lastEnd) {
            result += view.substr(lastEnd, match->begin() - lastEnd);
        }
        result += replaceFn(match);
        lastEnd = match->end();
    }
    if (lastEnd < view.size()) {
        result += view.substr(lastEnd);
    }
    return result;
}


}
