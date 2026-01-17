// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/Error.hpp>
#include <erbsland/re/RegEx.hpp>
#include <erbsland/re/diagnostics/Assembler.hpp>
#include <erbsland/re/diagnostics/Disassembler.hpp>
#include <erbsland/unittest/UnitTest.hpp>


using namespace el::re;
using namespace el::re::diagnostics;


TESTED_TARGETS(Assembler Disassembler) TAGS(Api Diagnostics)
class DiagnosticsApiTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testAssemblerCompile() {
        Assembler assembler;
        auto regEx = assembler.compile({"None", "Match"});
        REQUIRE(regEx != nullptr);
    }

    void testAssemblerError() {
        Assembler assembler;
        REQUIRE_THROWS_AS(el::re::Error, assembler.compile({"INVALID_OP"}));
    }

    void testDisassembler() {
        auto regEx = RegEx::compile(EL_STR("a|b"));
        REQUIRE(regEx != nullptr);

        Disassembler disassembler{regEx};
        auto lines = disassembler.disassemble();

        REQUIRE_FALSE(lines.empty());

        // Basic check if it contains something expected
        bool foundMatch = false;
        for (const auto &line : lines) {
            if (line.find("MATCH") != std::string::npos) {
                foundMatch = true;
                break;
            }
        }
        REQUIRE(foundMatch);
    }

    void testAssemblerAndDisassembler() {
        Assembler assembler;
        auto regEx = assembler.compile({"Char 'x'", "Match"});
        REQUIRE(regEx != nullptr);

        Disassembler disassembler{regEx};
        auto lines = disassembler.disassemble();

        REQUIRE_FALSE(lines.empty());

        bool foundChar = false;
        for (const auto &line : lines) {
            if (line.find("CHAR 'x'") != std::string::npos) {
                foundChar = true;
                break;
            }
        }
        REQUIRE(foundChar);
    }
};
