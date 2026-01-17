// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/Error.hpp>
#include <erbsland/re/impl/compiler/Compiler.hpp>
#include <erbsland/re/impl/diagnostics/Assembler.hpp>
#include <erbsland/re/impl/diagnostics/Disassembler.hpp>
#include <erbsland/unittest/UnitTest.hpp>


using namespace el::re;
using impl::EnginePtr;
using impl::Compiler;
using impl::GroupFlag;
using impl::GroupFlags;
using impl::Disassembler;
using impl::DisassemblerFlag;
using impl::Lines;


class CompilerBase : public TestHelper {
public:
    String pattern;
    GroupFlags groupFlags;
    EnginePtr engine;
    Lines lines; // disassembly lines

    auto additionalErrorMessages() -> std::string override {
        try {
            std::string result;
            result += std::format("pattern: \"{}\"\n", impl::toSafeString(pattern));
            result += std::format("groupFlags: \"{}\"\n", groupFlags.toString());
            return result;
        } catch (...) {
            return "Unexpected exception during generating additional error messages.";
        }
    }

    void setUp() override {
        engine = {};
    }

    void compileAndDisassemble(
        const StringView patternView,
        const GroupFlags flags = GroupFlags{},
        const Settings &settings = Settings{}) {

        pattern = String{patternView};
        groupFlags = flags;
        Compiler compiler{pattern, flags, settings};
        engine = compiler.buildEngine();
        Disassembler disassembler{engine->data(), DisassemblerFlag::TestOutput};
        lines = disassembler.disassemble();
    }
};

