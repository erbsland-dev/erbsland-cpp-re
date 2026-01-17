// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "EngineBase.hpp"


TESTED_TARGETS(Engine) TAGS(Matching)
class EngineAnyTest final : public UNITTEST_SUBCLASS(EngineBase) {
public:
    void testOneAny() {
        WITH_CONTEXT(assembleProgram({
            "          ANY",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("a"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("😄"), 4));
        WITH_CONTEXT(requireMatch(EL_STR("abc"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("😄az"), 4));
        WITH_CONTEXT(requireMatch(EL_STR("a😄z"), 1));
        WITH_CONTEXT(requireNoMatch(EL_STR("")));
    }

    void testManyAny() {
        WITH_CONTEXT(assembleProgram({
            "          ANY",
            "          ANY",
            "          ANY",
            "end:      MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("abc"), 3));
        WITH_CONTEXT(requireMatch(EL_STR("a😄z"), 6));
        WITH_CONTEXT(requireNoMatch(EL_STR("")));
        WITH_CONTEXT(requireNoMatch(EL_STR("a")));
        WITH_CONTEXT(requireNoMatch(EL_STR("ab")));
        WITH_CONTEXT(requireNoMatch(EL_STR("a😄")));
    }
};


