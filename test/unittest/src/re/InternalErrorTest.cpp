// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../TestHelper.hpp"

#include <erbsland/re/impl/utilities/InternalError.hpp>

#include <string>

using namespace el::re;

TESTED_TARGETS(InternalError)
class InternalErrorTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testRequireMessagesAreEvaluatedOnlyOnFailure() {
        auto evaluations = std::size_t{};
        const auto message = [&]() -> std::string {
            ++evaluations;
            return "Test failure";
        };
        const auto failSafety = [&]() -> void { ERBSLAND_RE_REQUIRE_SAFETY(false, message()); };
        const auto failDebug = [&]() -> void { ERBSLAND_RE_REQUIRE_DEBUG(false, message()); };

        ERBSLAND_RE_REQUIRE_SAFETY(true, message());
        ERBSLAND_RE_REQUIRE_DEBUG(true, message());
        REQUIRE_EQUAL(evaluations, std::size_t{});

        REQUIRE_THROWS_AS(Error, failSafety());
        REQUIRE_EQUAL(evaluations, std::size_t{1U});
        REQUIRE_THROWS_AS(Error, failDebug());
        REQUIRE_EQUAL(evaluations, std::size_t{2U});
    }
};
