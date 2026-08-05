// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "../../Error.hpp"

#include <format>
#include <string_view>

namespace erbsland::re::impl {

/// Throw an internal error.
/// This dedicated method exists as a convenient breakpoint for debugging.
/// @param message The error message.
template <typename Fwd>
    requires std::is_constructible_v<std::string, Fwd>
[[noreturn]] void throwInternalError(Fwd &&message) {
    throw Error{ErrorCategory::Internal, std::forward<Fwd>(message)};
}

// A test that is performed at runtime.
// We perform these tests at places where we want to ensure correctness for safety reasons.
#define ERBSLAND_RE_REQUIRE_SAFETY(condition, message)                                                                 \
    do {                                                                                                               \
        if (!(condition)) [[unlikely]] {                                                                               \
            ::erbsland::re::impl::throwInternalError(message);                                                         \
        }                                                                                                              \
    } while (false)
// A test that is only performed in debug builds.
// We perform these tests just to get better debugging information, but the program would fail safely otherwise.
#if defined(_DEBUG) || !defined(NDEBUG) || defined(ERBSLAND_UNITTEST_BUILD)
#define ERBSLAND_RE_REQUIRE_DEBUG(condition, message)                                                                  \
    do {                                                                                                               \
        if (!(condition)) [[unlikely]] {                                                                               \
            ::erbsland::re::impl::throwInternalError(message);                                                         \
        }                                                                                                              \
    } while (false)
#else
#define ERBSLAND_RE_REQUIRE_DEBUG(condition, message)                                                                  \
    do {                                                                                                               \
    } while (false)
#endif

}
