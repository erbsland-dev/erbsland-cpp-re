// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "MockStringInput.hpp"

#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/impl/diagnostics/Assembler.hpp>
#include <erbsland/re/impl/diagnostics/Disassembler.hpp>
#include <erbsland/re/impl/engine/Engine.hpp>
#include <erbsland/re/impl/utilities/StringHelper.hpp>
#include <erbsland/unittest/UnitTest.hpp>

using namespace el::re;
using impl::Assembler;
using impl::CharClassData;
using impl::ConstEngineDataPtr;
using impl::Disassembler;
using impl::Engine;
using impl::EngineHasMatch;
using impl::EnginePtr;
using impl::EngineState;
using impl::EngineStatePtr;
using impl::LinesView;
using impl::ProgramPtr;
using impl::SequenceData;

class EngineBase : public TestHelper {
public:
    ConstEngineDataPtr engineData;
    EnginePtr engine;
    EngineStatePtr state;
    MockStringInputPtr input;
    EngineHasMatch hasMatch;
    CaptureGroupList captureGroups;
    std::vector<std::string> assemblerListing;
    String text;

    auto createGroupLines() noexcept -> std::vector<std::string> {
        std::vector<std::string> result;
        for (std::size_t i = 0; i < captureGroups.size(); ++i) {
            const auto &group = captureGroups[i];
            auto line = std::format("{:02}: {:04}-{:04} '", i, group.begin(), group.end());
            if (group.begin() <= text.size() && group.end() <= text.size() && group.begin() <= group.end()) {

                line += impl::toSafeString(StringView{text}.substr(group.begin(), group.end() - group.begin()));
            } else {
                line += "<invalid range>";
            }
            line += '\'';
            result.emplace_back(line);
        }
        return result;
    }

    auto additionalErrorMessages() -> std::string override {
        try {
            std::string msg;
            msg += std::format("text = \"{}\"\n", impl::toSafeString(text));
            if (engineData != nullptr) {
                msg += "engineData =\n";
                Disassembler disassembler{engineData};
                for (const auto &line : disassembler.disassemble()) {
                    msg += line;
                    msg += '\n';
                }
            } else {
                msg += "engineData = null\n";
                if (!assemblerListing.empty()) {
                    msg += "assemblerListing =\n";
                    for (const auto &line : assemblerListing) {
                        msg += line;
                        msg += '\n';
                    }
                }
            }
            msg += std::format("hasMatch = {}\n", hasMatch == EngineHasMatch::Yes ? "Yes" : "No");
            if (!captureGroups.empty()) {
                msg += "captureGroups = \n";
                for (const auto &line : createGroupLines()) {
                    msg += line;
                    msg += '\n';
                }
            }
            return msg;
        } catch (...) {
            return "Unexpected exception while providing additional error messages";
        }
    }

    void assembleProgram(const LinesView &lines) {
        assemblerListing = {};
        for (std::size_t i = 0; i < lines.size(); ++i) {
            assemblerListing.emplace_back(std::format("{:3}: {}", i + 1, lines[i]));
        }
        Assembler assembler;
        REQUIRE_NOTHROW(engineData = assembler.compile(lines));
        engine = Engine::create(engineData);
    }

    void setUp() override {
        engineData = {};
        engine = {};
        state = std::make_unique<EngineState>();
        input = {};
        hasMatch = EngineHasMatch::No;
        captureGroups.clear();
        text.clear();
    }

    void runEngineMatch(const StringView &textToMatch) {
        text = String{textToMatch};
        input = std::make_shared<MockStringInput>(text);
        state = engine->createState(input);
        hasMatch = engine->match(*state);
        if (hasMatch == EngineHasMatch::Yes) {
            captureGroups = state->createCaptureGroups(engineData->captureGroupNames);
        } else {
            captureGroups.clear();
        }
    }

    void runEngineFullMatch(const StringView &textToMatch) {
        text = String{textToMatch};
        input = std::make_shared<MockStringInput>(text);
        state = engine->createState(input);
        hasMatch = engine->fullMatch(*state);
        if (hasMatch == EngineHasMatch::Yes) {
            captureGroups = state->createCaptureGroups(engineData->captureGroupNames);
        } else {
            captureGroups.clear();
        }
    }

    void runEngineFindFirst(const StringView &textToMatch) {
        text = String{textToMatch};
        input = std::make_shared<MockStringInput>(text);
        state = engine->createState(input);
        hasMatch = engine->findFirst(*state);
        if (hasMatch == EngineHasMatch::Yes) {
            captureGroups = state->createCaptureGroups(engineData->captureGroupNames);
        } else {
            captureGroups.clear();
        }
    }

    /// require no match with a pattern that has zero capture groups.
    void requireNoMatch(const StringView &textToMatch) {
        runEngineMatch(textToMatch);
        REQUIRE_EQUAL(hasMatch, EngineHasMatch::No);
    }

    /// require a match with the given text and no capture groups.
    void requireMatch(const StringView &textToMatch, const std::optional<std::size_t> matchEnd = std::nullopt) {
        runEngineMatch(textToMatch);
        REQUIRE_EQUAL(hasMatch, EngineHasMatch::Yes);
        REQUIRE_GREATER_EQUAL(captureGroups.size(), 1);
        REQUIRE_EQUAL(captureGroups[0].begin(), 0);
        if (matchEnd.has_value()) {
            REQUIRE_EQUAL(captureGroups[0].end(), matchEnd);
        }
    }

    /// require no match with a pattern that has zero capture groups.
    void requireNoFullMatch(const StringView &textToMatch) {
        runEngineFullMatch(textToMatch);
        REQUIRE_EQUAL(hasMatch, EngineHasMatch::No);
    }

    /// require a match with the given text and no capture groups.
    void requireFullMatch(const StringView &textToMatch, const std::optional<std::size_t> matchEnd = std::nullopt) {
        runEngineFullMatch(textToMatch);
        REQUIRE_EQUAL(hasMatch, EngineHasMatch::Yes);
        REQUIRE_GREATER_EQUAL(captureGroups.size(), 1);
        REQUIRE_EQUAL(captureGroups[0].begin(), 0);
        if (matchEnd.has_value()) {
            REQUIRE_EQUAL(captureGroups[0].end(), matchEnd);
        }
    }

    void requireNoFindFirst(const StringView &textToMatch) {
        runEngineFindFirst(textToMatch);
        REQUIRE_EQUAL(hasMatch, EngineHasMatch::No);
    }

    void requireFindFirst(const StringView &textToMatch, const std::optional<CaptureRange> &matchRange = std::nullopt) {
        runEngineFindFirst(textToMatch);
        REQUIRE_EQUAL(hasMatch, EngineHasMatch::Yes);
        REQUIRE_GREATER_EQUAL(captureGroups.size(), 1);
        if (matchRange.has_value()) {
            const auto expectedRange = matchRange.value();
            REQUIRE_EQUAL(captureGroups[0].range(), expectedRange);
        }
    }

    /// require an exception.
    void requireErrorException(const StringView &textToMatch, ErrorCategory expectedCategory) {
        try {
            runEngineMatch(textToMatch);
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), expectedCategory);
        }
    }

    void requireGroups(const std::vector<std::string> &expectedGroups) {
        const auto actualGroups = createGroupLines();
        WITH_CONTEXT(requireLines(actualGroups, expectedGroups));
    }
};
