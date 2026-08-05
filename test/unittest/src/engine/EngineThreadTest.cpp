// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../TestHelper.hpp"

#include <erbsland/re/impl/engine/EngineState.hpp>
#include <erbsland/re/impl/engine/EngineThread.hpp>

using namespace el::re;
using namespace el::re::impl;

TESTED_TARGETS(EngineThread EngineState)
TAGS(Engine)
class EngineThreadTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testSameExecutionStateUsesCounterPrefix() {
        auto first = EngineThread{7U};
        auto second = EngineThread{7U};
        first.counter[0] = 3U;
        second.counter[0] = 3U;
        first.counter[1] = 4U;
        second.counter[1] = 9U;

        REQUIRE(first.hasSameExecutionState(second, 1U));
        REQUIRE_FALSE(first.hasSameExecutionState(second, 2U));
        REQUIRE_FALSE(first == second);

        second.counter[1] = first.counter[1];
        second.sequenceCounter = 1U;
        REQUIRE_FALSE(first.hasSameExecutionState(second, 1U));

        second.sequenceCounter = first.sequenceCounter;
        second.programCounter += 1U;
        REQUIRE_FALSE(first.hasSameExecutionState(second, 1U));
    }

    void testCounterCountValidation() {
        const auto createInvalidState = []() -> void {
            const auto state =
                std::make_unique<EngineState>(nullptr, 1U, EngineFlags{}, limits::maximumCounterCount + 1U);
        };
        REQUIRE_THROWS_AS(Error, createInvalidState());
    }
};
