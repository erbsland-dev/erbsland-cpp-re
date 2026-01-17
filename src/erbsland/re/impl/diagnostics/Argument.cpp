// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "Argument.hpp"


#include <unordered_map>


namespace erbsland::re::impl {


auto toString(ArgumentKind argumentKind) noexcept -> std::string_view {
    static std::unordered_map<ArgumentKind, std::string_view> stringMap = {
        {ArgumentKind::Unknown, "Unknown"},
        {ArgumentKind::ProgramCounter, "Program Counter"},
        {ArgumentKind::Char, "Char"},
        {ArgumentKind::CaptureGroup, "Capture Group"},
        {ArgumentKind::Anchor, "Anchor"},
        {ArgumentKind::Category, "Category"},
        {ArgumentKind::SequenceIndex, "Sequence Index"},
        {ArgumentKind::SequenceLength, "Sequence Length"},
        {ArgumentKind::CharClassIndex, "Char Class Index"},
        {ArgumentKind::CounterIndex, "Counter Index"},
        {ArgumentKind::CounterValue, "Counter Value"},
        {ArgumentKind::AtomicGroupId, "Atomic Group ID"},
    };
    if (stringMap.contains(argumentKind)) {
        return stringMap.at(argumentKind);
    }
    return {};
}


auto toString(ArgumentType argumentType) noexcept -> std::string_view {
    static std::unordered_map<ArgumentType, std::string_view> stringMap = {
        {ArgumentType::Text, "Text"},
        {ArgumentType::Integer, "Integer"},
        {ArgumentType::Boolean, "Boolean"},
    };
    if (stringMap.contains(argumentType)) {
        return stringMap.at(argumentType);
    }
    return {};
}


auto argumentTypeFromValue(const ArgumentValue &value) noexcept -> ArgumentType {
    return std::visit(
        []<typename T>(const T &) -> ArgumentType {
            if constexpr (std::is_same_v<T, std::string>) {
                return ArgumentType::Text;
            } else if constexpr (std::is_same_v<T, uint32_t>) {
                return ArgumentType::Integer;
            } else if constexpr (std::is_same_v<T, bool>) {
                return ArgumentType::Boolean;
            }
        },
        value);
}


}


