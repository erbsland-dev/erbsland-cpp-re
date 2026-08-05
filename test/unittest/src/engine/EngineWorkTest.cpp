// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../TestHelper.hpp"

#include <erbsland/re/impl/engine/EngineWork.hpp>

using namespace el::re::impl;

TESTED_TARGETS(EngineWork)
TAGS(Engine)
class EngineWorkTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testPendingWorkUsesDepthFirstPriority() {
        auto manager = CaptureGroupManager::create(1U, false);
        auto work = EngineWork{manager};
        work.initialize();
        work.initWorkList(EngineThread{1U});
        work.addWork(EngineThread{2U});
        work.addWork(EngineThread{3U});

        REQUIRE_EQUAL(work.currentWork().programCounter, ProgramCounter{1U});
        work.popWork();
        REQUIRE_EQUAL(work.currentWork().programCounter, ProgramCounter{3U});
        work.popWork();
        REQUIRE_EQUAL(work.currentWork().programCounter, ProgramCounter{2U});
        work.popWork();
        REQUIRE_FALSE(work.hasWork());
    }

    void testPruneKeepsCurrentAndUnrelatedPendingWork() {
        auto manager = CaptureGroupManager::create(1U, false);
        manager->initialize();
        const auto currentReference = manager->createGroupSet(0U);
        const auto prunedReference = manager->createGroupSet(1U);
        const auto retainedReference = manager->createGroupSet(2U);

        auto work = EngineWork{manager};
        work.initialize();
        auto current = EngineThread{1U};
        current.captureGroupSet = currentReference;
        work.initWorkList(current);
        auto pruned = EngineThread{2U};
        pruned.captureGroupSet = prunedReference;
        work.addWork(pruned);
        auto retained = EngineThread{3U};
        retained.captureGroupSet = retainedReference;
        work.addWork(retained);

        work.prune({prunedReference});
        REQUIRE_EQUAL(work.currentWork().programCounter, ProgramCounter{1U});

        manager->release(currentReference);
        work.popWork();
        REQUIRE_EQUAL(work.currentWork().programCounter, ProgramCounter{3U});
        work.endWorkWithoutMatch(work.currentWork());
        REQUIRE_FALSE(work.hasWork());
    }
};
