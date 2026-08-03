// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "OperationData.hpp"

#include "../text/U8Decoder.hpp"

namespace erbsland::re::impl {

auto operationData() noexcept -> const std::vector<OperationData> & {
    static std::vector<OperationData> data = {
        {
            Operation::None,
            Operation::None,
            "NONE",
            {},
            "NONE",
            {},
        },
        {
            Operation::Split,
            Operation::Split,
            "SPLIT",
            {},
            "SPLIT",
            {
                {ArgumentKind::ProgramCounter, ArgumentType::Integer},
                {ArgumentKind::ProgramCounter, ArgumentType::Integer},
            },
        },
        {
            Operation::Jump,
            Operation::Jump,
            "JUMP",
            {},
            "JUMP",
            {{ArgumentKind::ProgramCounter, ArgumentType::Integer}},
        },
        {
            Operation::Match,
            Operation::Match,
            "MATCH",
            {},
            "MATCH",
            {},
        },
        {
            Operation::NotMatch,
            Operation::Match,
            "MATCH",
            {OperationModifier::Negated},
            "NOT MATCH",
            {},
        },
        {
            Operation::Anchor,
            Operation::Anchor,
            "ANCHOR",
            {},
            "ANCHOR",
            {{ArgumentKind::Anchor, ArgumentType::Integer}},
        },
        {
            Operation::StartCapture,
            Operation::StartCapture,
            "CAPTURE",
            {OperationModifier::Start},
            "START CAPTURE",
            {{ArgumentKind::CaptureGroup, ArgumentType::Integer}},
        },
        {
            Operation::StopCapture,
            Operation::StartCapture,
            "CAPTURE",
            {OperationModifier::Stop},
            "STOP CAPTURE",
            {{ArgumentKind::CaptureGroup, ArgumentType::Integer}},
        },
        {
            Operation::StartAtomic,
            Operation::StartAtomic,
            "ATOMIC",
            {OperationModifier::Start},
            "START ATOMIC",
            {{ArgumentKind::AtomicGroupId, ArgumentType::Integer}},
        },
        {
            Operation::StopAtomic,
            Operation::StartAtomic,
            "ATOMIC",
            {OperationModifier::Stop},
            "STOP ATOMIC",
            {{ArgumentKind::AtomicGroupId, ArgumentType::Integer}},
        },
        {
            Operation::Counter,
            Operation::Counter,
            "COUNTER",
            {},
            "COUNTER",
            {
                {ArgumentKind::CounterIndex, ArgumentType::Integer},
                {ArgumentKind::CounterValue, ArgumentType::Integer},
            },
        },
        {
            Operation::AddCounter,
            Operation::Counter,
            "COUNTER",
            {OperationModifier::Add},
            "ADD COUNTER",
            {
                {ArgumentKind::CounterIndex, ArgumentType::Integer},
                {ArgumentKind::CounterValue, ArgumentType::Integer},
            },
        },
        {
            Operation::Maximum,
            Operation::Maximum,
            "MAXIMUM",
            {},
            "MAXIMUM",
            {
                {ArgumentKind::CounterIndex, ArgumentType::Integer},
                {ArgumentKind::CounterValue, ArgumentType::Integer},
            },
        },
        {
            Operation::SkipIfMaximum,
            Operation::Maximum,
            "MAXIMUM",
            {OperationModifier::Skip},
            "SKIP MAXIMUM",
            {
                {ArgumentKind::CounterIndex, ArgumentType::Integer},
                {ArgumentKind::CounterValue, ArgumentType::Integer},
            },
        },
        {
            Operation::Minimum,
            Operation::Minimum,
            "MINIMUM",
            {},
            "MINIMUM",
            {
                {ArgumentKind::CounterIndex, ArgumentType::Integer},
                {ArgumentKind::CounterValue, ArgumentType::Integer},
            },
        },
        {
            Operation::Success,
            Operation::Success,
            "SUCCESS",
            {},
            "SUCCESS",
            {},
        },
        {
            Operation::Failure,
            Operation::Failure,
            "FAILURE",
            {},
            "FAILURE",
            {},
        },
        {
            Operation::Char,
            Operation::Char,
            "CHAR",
            {},
            "CHAR",
            {{ArgumentKind::Char, ArgumentType::Integer}},
        },
        {
            Operation::CiChar,
            Operation::Char,
            "CHAR",
            {OperationModifier::CaseInsensitive},
            "CI CHAR",
            {{ArgumentKind::Char, ArgumentType::Integer}},
        },
        {
            Operation::NotChar,
            Operation::Char,
            "CHAR",
            {OperationModifier::Negated},
            "NOT CHAR",
            {{ArgumentKind::Char, ArgumentType::Integer}},
        },
        {
            Operation::NotCiChar,
            Operation::Char,
            "CHAR",
            {OperationModifier::CaseInsensitive, OperationModifier::Negated},
            "NOT CI CHAR",
            {{ArgumentKind::Char, ArgumentType::Integer}},
        },
        {
            Operation::Sequence,
            Operation::Sequence,
            "SEQUENCE",
            {},
            "SEQUENCE",
            {
                {ArgumentKind::SequenceIndex, ArgumentType::Integer},
                {ArgumentKind::SequenceLength, ArgumentType::Integer},
            },
        },
        {
            Operation::CiSequence,
            Operation::Sequence,
            "SEQUENCE",
            {OperationModifier::CaseInsensitive},
            "CI SEQUENCE",
            {
                {ArgumentKind::SequenceIndex, ArgumentType::Integer},
                {ArgumentKind::SequenceLength, ArgumentType::Integer},
            },
        },
        {
            Operation::Category,
            Operation::Category,
            "CATEGORY",
            {},
            "CATEGORY",
            {{ArgumentKind::Category, ArgumentType::Integer}},
        },
        {
            Operation::NotCategory,
            Operation::Category,
            "CATEGORY",
            {OperationModifier::Negated},
            "NOT CATEGORY",
            {{ArgumentKind::Category, ArgumentType::Integer}},
        },
        {
            Operation::AssertCategory,
            Operation::Category,
            "CATEGORY",
            {OperationModifier::Assert},
            "ASSERT CATEGORY",
            {{ArgumentKind::Category, ArgumentType::Integer}},
        },
        {
            Operation::NotAssertCategory,
            Operation::Category,
            "CATEGORY",
            {OperationModifier::Negated, OperationModifier::Assert},
            "NOT ASSERT CATEGORY",
            {{ArgumentKind::Category, ArgumentType::Integer}},
        },
        {
            Operation::Class,
            Operation::Class,
            "CLASS",
            {},
            "CLASS",
            {{ArgumentKind::CharClassIndex, ArgumentType::Integer}},
        },
        {
            Operation::CiClass,
            Operation::Class,
            "CLASS",
            {OperationModifier::CaseInsensitive},
            "CI CLASS",
            {{ArgumentKind::CharClassIndex, ArgumentType::Integer}},
        },
        {
            Operation::NotClass,
            Operation::Class,
            "CLASS",
            {OperationModifier::Negated},
            "NOT CLASS",
            {{ArgumentKind::CharClassIndex, ArgumentType::Integer}},
        },
        {
            Operation::NotCiClass,
            Operation::Class,
            "CLASS",
            {OperationModifier::CaseInsensitive, OperationModifier::Negated},
            "NOT CI CLASS",
            {{ArgumentKind::CharClassIndex, ArgumentType::Integer}},
        },
        {
            Operation::Any,
            Operation::Any,
            "ANY",
            {},
            "ANY",
            {},
        },
        {
            Operation::Unknown,
            Operation::Unknown,
            "???",
            {},
            "???",
            {},
        },
    };
    return data;
}

auto dataForOperation(const Operation operation) noexcept -> const OperationData & {
    for (const auto &data : operationData()) {
        if (data.operation == operation) {
            return data;
        }
    }
    return operationData().back();
}

auto baseOperationForString(const std::string_view baseName) -> Operation {
    for (const auto &data : operationData()) {
        if (U8Decoder{baseName}.compareCaseFolded(data.baseName) == std::strong_ordering::equal) {
            return data.operation;
        }
    }
    throw std::out_of_range{"Invalid operation name"};
}

auto modifiedOperation(const Operation baseOperation, const std::set<OperationModifier> &operationModifiers)
    -> Operation {

    for (const auto &data : operationData()) {
        if (data.baseOperation == baseOperation && data.modifiers == operationModifiers) {
            return data.operation;
        }
    }
    throw std::out_of_range{"Invalid operation modifiers"};
}

auto toString(const Operation operation) noexcept -> std::string_view {
    return dataForOperation(operation).displayName;
}

auto toBaseName(const Operation operation) noexcept -> std::string_view {
    return dataForOperation(operation).baseName;
}

}
