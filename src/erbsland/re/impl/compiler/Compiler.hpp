// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "../Definitions.hpp"
#include "../../Settings.hpp"

#include "../engine/Engine.hpp"
#include "../node_data/GroupFlags.hpp"
#include "../parser/PatternNode.hpp"


namespace erbsland::re::impl {


/// A temporary class representing the compilation process.
class Compiler {
public:
    /// Create a new instance.
    /// @param pattern The pattern to parse.
    /// @param flags The initial group flags for the pattern.
    /// @param settings The settings for the compilation process.
    Compiler(
        const StringView pattern,
        const GroupFlags flags,
        Settings settings)
    :
        _pattern{pattern},
        _flags{flags},
        _settings{std::move(settings)} {
    }

    // defaults and disable copy and move.
    ~Compiler() = default;
    auto operator=(const Compiler&) -> Compiler& = delete;
    auto operator=(Compiler&&) -> Compiler& = delete;
    Compiler(const Compiler&) = delete;
    Compiler(Compiler&&) = default;

public:
    /// Parse, collect the data, and generate the engine.
    [[nodiscard]] auto buildEngine() -> EnginePtr;

private:
    /// Parse the pattern into a tree.
    void parse();
    /// Collect all character and character class data into continuous data segments.
    void collectData();
    /// Generate the engine code from the parsed pattern tree.
    void generateCode();

private:
    StringView _pattern;
    GroupFlags _flags;
    Settings _settings;
    PatternNodePtr _rootNode;
    EngineDataPtr _engineData;
    EnginePtr _engine;
};


}

