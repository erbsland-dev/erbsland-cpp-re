// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#include "Disassembler.hpp"


#include "GenericProgramReader.hpp"
#include "OperationData.hpp"

#include <format>


namespace erbsland::re::impl {


void Disassembler::setLabel(const LabelTarget target, std::string label) {
    _labels[target] = std::move(label);
}


auto Disassembler::disassemble() -> Lines {
    if (_data == nullptr) {
        return Lines{};
    }
    _lines.clear();
    writeSequence();
    writeClasses();
    writeProgram();
    return _lines;
}


auto Disassembler::disassembleSequence() -> Lines {
    _lines.clear();
    writeSequence();
    return _lines;
}


auto Disassembler::disassembleClasses() -> Lines {
    _lines.clear();
    writeClasses();
    return _lines;
}


auto Disassembler::disassembleProgram() -> Lines {
    _lines.clear();
    writeProgram();
    return _lines;
}


void Disassembler::writeSequence() {
    if (_data == nullptr || _data->sequenceData.empty()) {
        return;
    }
    // scan for all references into the sequence.
    std::set<SequenceIndex> referencedSequenceIndexes;
    const GenericProgramReader reader{_data->program};
    ProgramCounter programCounter = 0;
    while (programCounter < _data->program.size()) {
        const auto operation = reader.peekOperation(programCounter);
        if (operation == Operation::Sequence) {
            const auto [sequenceIndex, sequenceLength] = reader.readSequence(programCounter);
            referencedSequenceIndexes.insert(sequenceIndex);
        } else {
            reader.skipOperation(programCounter);
        }
    }
    writeTitle("Sequence");
    _lines.emplace_back(".section &sequence");
    SequenceIndex sequenceIndex = 0U;
    auto groupStart = sequenceIndex;
    std::string groupedSequence;
    auto writeGroup = [&]() -> void {
        writeLineLayout(
            createTarget(LabelTarget{DataSection::Sequence, groupStart}),
            {},
            std::format(".data \"{}\"", groupedSequence),
            {});
        groupedSequence.clear();
    };
    for (const auto &character : _data->sequenceData) {
        if ((referencedSequenceIndexes.contains(sequenceIndex) || !character.isSafeUnicode()) && !groupedSequence.empty()) {
            writeGroup();
        }
        if (!character.isSafeUnicode()) {
            writeLineLayout(
                createTarget(LabelTarget{DataSection::Sequence, sequenceIndex}),
                {},
                std::format(".data ${:06X}", static_cast<uint32_t>(character.raw())),
                {});
        } else {
            if (groupedSequence.empty()) {
                groupStart = sequenceIndex;
            }
            character.appendTo(groupedSequence);
        }
        sequenceIndex += 1;
    }
    if (!groupedSequence.empty()) {
        writeGroup();
    }
}


void Disassembler::writeClasses() {
    if (_data == nullptr || _data->charClassData.empty()) {
        return;
    }
    writeTitle("Character classes");
    _lines.emplace_back(".section &class");
    CharClassIndex index = 0U;
    for (const auto &classData : _data->charClassData) {
        auto comment = std::format("; [{}]", classData.toString());
        if (comment.size() > 40) {
            comment = comment.substr(0, 37) + "...";
        }
        writeLineLayout(
            createTarget(LabelTarget{DataSection::Class, index}),
            {},
            ".class",
            comment);
        for (const auto &range : classData.ranges()) {
            auto dataStr = std::format(
                ".data ${:06X}-${:06X}",
                 static_cast<uint32_t>(range.first()),
                 static_cast<uint32_t>(range.last()));
            writeLineLayout(
                createTarget(LabelTarget{DataSection::Class, index}),
                {},
                dataStr,
                {});
        }
        ++index;
    }
}


void Disassembler::writeProgram() {
    if (_data == nullptr) {
        return;
    }
    // 0123456789012345678901234567890123456789012345678901234567890123456789
    // long_label_name1: 000000000 000000000   CAPTURE START, 1
    const GenericProgramReader reader{_data->program};
    ProgramCounter programCounter = 0;
    writeTitle("Program");
    if (!_data->charClassData.empty() || !_data->sequenceData.empty()) {
        _lines.emplace_back(".section &program");
    }
    while (programCounter < _data->program.size()) {
        auto targetStr = createTarget(LabelTarget{DataSection::Program, programCounter});
        // read the operation.
        const auto operationStart = programCounter;
        auto [operation, arguments] = reader.readOperation(programCounter);
        // read the raw codes.
        const auto operationSize = static_cast<std::size_t>(programCounter - operationStart);
        std::string codesStr;
        programCounter = operationStart;
        for (std::size_t i = 0; i < operationSize; ++i) {
            if (i > 0) {
                codesStr += ' ';
            }
            codesStr += std::format("{:08x}", _data->program.readCode(programCounter));
        }
        const auto operationData = dataForOperation(operation);
        auto operationStr = std::string(operationData.displayName);
        ERBSLAND_RE_REQUIRE_SAFETY(operationData.argumentCount() == arguments.size(), "Invalid number of arguments");
        for (std::size_t i = 0; i < arguments.size(); ++i) {
            if (i == 0) {
                operationStr += ' ';
            }
            const auto &definition = operationData.arguments[i];
            const auto &value = arguments[i];
            if (i > 0) {
                operationStr += ", ";
            }
            ERBSLAND_RE_REQUIRE_SAFETY(definition.type == argumentTypeFromValue(value), "Unexpected argument type");
            operationStr += formatArgument(operation, definition.kind, value);
        }
        writeLineLayout(targetStr, codesStr, operationStr, {});
    }
}


void Disassembler::writeTitle(std::string_view title) {
    if (_flags.isSet(DisassemblerFlag::TestOutput)) {
        return;
    }
    _lines.emplace_back(std::format("; {}", title));
    _lines.emplace_back(std::format("; {}", std::string(76, '=')));
}


void Disassembler::writeLineLayout(
    std::string_view location,
    std::string_view code,
    std::string_view operation,
    std::string_view comment) {

    if (_flags.isSet(DisassemblerFlag::TestOutput)) {
        _lines.emplace_back(std::format("{} {}", location, operation));
        return;
    }
    if (comment.empty()) {
        _lines.emplace_back(std::format(
            "{:<17} {:<21} {:<}",
            location,
            code,
            operation
        ));
        return;
    }
    _lines.emplace_back(std::format(
        "{:<17} {:<21} {:<19} {:<}",
        location,
        code,
        operation,
        comment
    ));
}


auto Disassembler::createTarget(LabelTarget target) const -> std::string {
    if (_flags.isCleared(DisassemblerFlag::TestOutput) && _labels.contains(target)) {
        return _labels.at(target) + ':';
    }
    return std::format("${:04X}:", target.offset);
}


auto Disassembler::createLabel(LabelTarget target) const -> std::string {
    if (_flags.isCleared(DisassemblerFlag::TestOutput) && _labels.contains(target)) {
        return '%' + _labels.at(target);
    }
    return std::format("${:04X}", target.offset);
}


auto Disassembler::formatArgument(
    Operation operation,
    ArgumentKind argumentKind,
    ArgumentValue value) const -> std::string {
    std::string result;
    switch (argumentKind) {
    case ArgumentKind::ProgramCounter:
        switch (operation.raw()) {
            case Operation::Sequence:
            case Operation::CiSequence:
                result = createLabel(LabelTarget{DataSection::Sequence, std::get<uint32_t>(value)});
                break;
            case Operation::Class:
            case Operation::CiClass:
            case Operation::NotClass:
            case Operation::NotCiClass:
                result = createLabel(LabelTarget{DataSection::Class, std::get<uint32_t>(value)});
                break;
            case Operation::Jump:
            case Operation::Split:
            default:
                result = createLabel(LabelTarget{DataSection::Program, std::get<uint32_t>(value)});
                break;
        }
        break;
    case ArgumentKind::Char: {
        const auto unicodeValue = std::get<uint32_t>(value);
        const auto character = Char(unicodeValue);
        if (character.isSafeUnicode()) {
            result += '\'';
            character.appendToSafeString(result);
            result += '\'';
        } else {
            result = std::format("${:06X}", unicodeValue);
        }
        break;
    }
    case ArgumentKind::CaptureGroup:
        result = std::format("{}", std::get<uint32_t>(value));
        break;
    case ArgumentKind::Anchor: {
        const auto anchor = TextAnchor(static_cast<TextAnchor::Value>(std::get<uint32_t>(value)));
        result += '&';
        result += anchor.toString();
        break;
    }
    case ArgumentKind::Category: {
        const auto category = Category(static_cast<Category::Value>(std::get<uint32_t>(value)));
        result += '&';
        result += category.toLongString();
        break;
    }
    case ArgumentKind::SequenceIndex:
        result = std::format("${:04x}", std::get<uint32_t>(value));
        break;
    case ArgumentKind::SequenceLength:
        result = std::format("${:02x}", std::get<uint32_t>(value));
        break;
    case ArgumentKind::CharClassIndex:
        result = std::format("${:04x}", std::get<uint32_t>(value));
        break;
    case ArgumentKind::CounterIndex:
    case ArgumentKind::CounterValue:
    case ArgumentKind::AtomicGroupId:
        result = std::format("{}", std::get<uint32_t>(value));
        break;
    default:
        break;
    }
    return result;
}


}

