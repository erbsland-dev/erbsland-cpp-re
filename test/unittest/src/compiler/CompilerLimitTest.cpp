// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "CompilerBase.hpp"


TESTED_TARGETS(Compiler) TAGS(Compilation)
class CompilerLimitTest final : public UNITTEST_SUBCLASS(CompilerBase) {
public:
    void testMaximumProgramLengthExceeded() {
        // Create a pattern that generates a program longer than maximumProgramLength (65534).
        // Each `^` anchor generates one ANCHOR operation.
        // We need > 65534 operations.
        
        std::string pStr;
        pStr.reserve(70000);
        for (int i = 0; i < 66000; ++i) {
            pStr += '^';
        }

        const auto pattern = String(pStr.begin(), pStr.end());

        try {
            compileAndDisassemble(pattern);
            REQUIRE(false); // Should have thrown
        } catch (const el::re::Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Limit);
            REQUIRE_EQUAL(e.message(), "The generated program exceeds the maximum program length");
        }
    }
};
