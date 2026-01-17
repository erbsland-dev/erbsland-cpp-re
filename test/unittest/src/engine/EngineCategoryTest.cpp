// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "EngineBase.hpp"


TESTED_TARGETS(Engine) TAGS(Matching)
class EngineCategoryTest final : public UNITTEST_SUBCLASS(EngineBase) {
public:
    void testNormalCategory() {
        WITH_CONTEXT(assembleProgram({
            "          CATEGORY &Letter",
            "          CATEGORY &DecimalNumber",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("z9"), 2));
        WITH_CONTEXT(requireNoMatch(EL_STR("az")));
        WITH_CONTEXT(requireNoMatch(EL_STR("1z")));
    }

    void testNegatedCategory() {
        WITH_CONTEXT(assembleProgram({
            "          NOT CATEGORY &Letter",
            "          NOT CATEGORY &DecimalNumber",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("😄👍"), 8));
        WITH_CONTEXT(requireNoMatch(EL_STR("a😄")));
        WITH_CONTEXT(requireNoMatch(EL_STR("😄5")));
    }
};


