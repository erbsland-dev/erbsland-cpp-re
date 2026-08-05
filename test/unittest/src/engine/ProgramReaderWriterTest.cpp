// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "erbsland/re/impl/engine/ProgramReader.hpp"
#include "erbsland/re/impl/engine/ProgramWriter.hpp"

#include <erbsland/re/impl/engine/Program.hpp>
#include <erbsland/re/impl/Limits.hpp>
#include <erbsland/unittest/UnitTest.hpp>

using namespace el::re;
using impl::AtomicGroupId;
using impl::Category;
using impl::Char;
using impl::Operation;
using impl::Program;
using impl::ProgramCounter;
using impl::ProgramPtr;
using impl::ProgramReader;
using impl::ProgramWriter;
using impl::TextAnchor;

TESTED_TARGETS(ProgramReader ProgramWriter)
TAGS(Matching)
class ProgramReaderWriterTest final : public el::UnitTest {
public:
    Program program;
    ProgramCounter programCounter;
    ProgramReader reader{program};
    ProgramWriter writer{program, programCounter};
    Operation operation;

    void setUp() override {
        program.clear();
        programCounter = 0;
    }

    void testSetup() {
        // make sure they share the same program.
        REQUIRE_EQUAL(programCounter, writer.programCounter());
        programCounter = 123;
        REQUIRE_EQUAL(programCounter, writer.programCounter());
    }

    void testNone() {
        writer.writeNone();
        REQUIRE_EQUAL(programCounter, 1U);
        REQUIRE_EQUAL(program.size(), 1U);
        REQUIRE_EQUAL(program.data()[0], 0x00000000U);
        programCounter = 0;
        operation = reader.peekOperation(programCounter);
        REQUIRE_EQUAL(operation, Operation::None);
    }

    void testMatchNoMatchSuccessFailureAny() {
        writer.writeMatch();
        writer.writeNotMatch();
        writer.writeSuccess();
        writer.writeFailure();
        writer.writeAny();

        REQUIRE_EQUAL(programCounter, 5U);
        REQUIRE_EQUAL(program.size(), 5U);

        const auto matchCode = Operation{Operation::Match}.toCode();
        const auto notMatchCode = Operation{Operation::NotMatch}.toCode();
        const auto successCode = Operation{Operation::Success}.toCode();
        const auto failureCode = Operation{Operation::Failure}.toCode();
        const auto anyCode = Operation{Operation::Any}.toCode();
        REQUIRE_EQUAL(program.data()[0], matchCode);
        REQUIRE_EQUAL(program.data()[1], notMatchCode);
        REQUIRE_EQUAL(program.data()[2], successCode);
        REQUIRE_EQUAL(program.data()[3], failureCode);
        REQUIRE_EQUAL(program.data()[4], anyCode);

        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::Match));
        reader.skipOperation(programCounter);
        WITH_CONTEXT(requireOperation(Operation::NotMatch));
        reader.skipOperation(programCounter);
        WITH_CONTEXT(requireOperation(Operation::Success));
        reader.skipOperation(programCounter);
        WITH_CONTEXT(requireOperation(Operation::Failure));
        reader.skipOperation(programCounter);
        WITH_CONTEXT(requireOperation(Operation::Any));
        reader.skipOperation(programCounter);
        REQUIRE_EQUAL(programCounter, 5U);
    }

    void testSplit() {
        const ProgramCounter a = 0x1234U;
        const ProgramCounter b = 0x00ABU;
        writer.writeSplit(a, b);
        REQUIRE_EQUAL(programCounter, 2U);
        REQUIRE_EQUAL(program.size(), 2U);
        // First word encodes op + low 24-bit payload (here: a)
        const auto expectedSplitCode = static_cast<Program::Code>(Operation{Operation::Split}.toCode() | a);
        REQUIRE_EQUAL(program.data()[0], expectedSplitCode);
        // Second word is the raw B target
        const auto expectedTarget = static_cast<Program::Code>(b);
        REQUIRE_EQUAL(program.data()[1], expectedTarget);

        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::Split));
        auto [ra, rb] = reader.readSplit(programCounter);
        const auto expectedA = static_cast<ProgramCounter>(a & 0xFFFFU);
        REQUIRE_EQUAL(ra, expectedA);
        REQUIRE_EQUAL(rb, b);
        REQUIRE_EQUAL(programCounter, 2U);
    }

    void testJump() {
        const ProgramCounter dest = 0x3456U;
        writer.writeJump(dest);
        REQUIRE_EQUAL(programCounter, 1U);
        REQUIRE_EQUAL(program.size(), 1U);
        const auto expectedCode = static_cast<Program::Code>(Operation{Operation::Jump}.toCode() | dest);
        REQUIRE_EQUAL(program.data()[0], expectedCode);
        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::Jump));
        const auto rd = reader.readJump(programCounter);
        const auto expectedDestination = static_cast<ProgramCounter>(dest & 0xFFFFU);
        REQUIRE_EQUAL(rd, expectedDestination);
        REQUIRE_EQUAL(programCounter, 1U);
    }

    void testAnchor() {
        const auto anchor = TextAnchor::LineEnd;
        writer.writeAnchor(anchor);
        REQUIRE_EQUAL(programCounter, 1U);
        REQUIRE_EQUAL(program.size(), 1U);
        const auto expectedCode = static_cast<Program::Code>(
            Operation{Operation::Anchor}.toCode() | (static_cast<Program::Code>(anchor) & 0xFFU));
        REQUIRE_EQUAL(program.data()[0], expectedCode);
        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::Anchor));
        const auto ra = reader.readAnchor(programCounter);
        REQUIRE(ra == TextAnchor::LineEnd);
        REQUIRE_EQUAL(programCounter, 1U);
    }

    void testStartStopCapture() {
        const std::size_t startIdx = 7U;
        const std::size_t stopIdx = 8U;

        writer.writeStartCapture(startIdx);
        writer.writeStopCapture(stopIdx);

        REQUIRE_EQUAL(programCounter, 2U);
        REQUIRE_EQUAL(program.size(), 2U);
        const auto startCode =
            static_cast<Program::Code>(Operation{Operation::StartCapture}.toCode() | (startIdx & 0xFFFFU));
        REQUIRE_EQUAL(program.data()[0], startCode);
        const auto stopCode =
            static_cast<Program::Code>(Operation{Operation::StopCapture}.toCode() | (stopIdx & 0xFFFFU));
        REQUIRE_EQUAL(program.data()[1], stopCode);

        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::StartCapture));
        const auto rs = reader.readCapture(programCounter);
        const auto expectedStartIndex = startIdx & 0xFFU;
        REQUIRE_EQUAL(rs, expectedStartIndex);

        WITH_CONTEXT(requireOperation(Operation::StopCapture));
        const auto re = reader.readCapture(programCounter);
        const auto expectedStopIndex = stopIdx & 0xFFU;
        REQUIRE_EQUAL(re, expectedStopIndex);

        REQUIRE_EQUAL(programCounter, 2U);
    }

    void testStartStopAtomic() {
        const AtomicGroupId atomicGroupId = 42;
        writer.writeStartAtomic(atomicGroupId);
        writer.writeStopAtomic(atomicGroupId);

        REQUIRE_EQUAL(programCounter, 2U);
        REQUIRE_EQUAL(program.size(), 2U);

        const auto startCode = Operation{Operation::StartAtomic}.toCode() | (atomicGroupId & 0xFFFFU);
        const auto stopCode = Operation{Operation::StopAtomic}.toCode() | (atomicGroupId & 0xFFFFU);
        REQUIRE_EQUAL(program.data()[0], startCode);
        REQUIRE_EQUAL(program.data()[1], stopCode);

        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::StartAtomic));
        const auto startGroupId = reader.readAtomic(programCounter);
        REQUIRE_EQUAL(startGroupId, atomicGroupId);
        WITH_CONTEXT(requireOperation(Operation::StopAtomic));
        const auto stopGroupId = reader.readAtomic(programCounter);
        REQUIRE_EQUAL(stopGroupId, atomicGroupId);
        REQUIRE_EQUAL(programCounter, 2U);
    }

    void testChar() {
        const Char ch{'A'};
        writer.writeChar(ch);
        REQUIRE_EQUAL(programCounter, 1U);
        REQUIRE_EQUAL(program.size(), 1U);
        const auto expectedCode = static_cast<Program::Code>(
            Operation{Operation::Char}.toCode() | (static_cast<Program::Code>(ch.raw()) & 0x00FFFFFFU));
        REQUIRE_EQUAL(program.data()[0], expectedCode);
        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::Char));
        const auto rc = reader.readChar(programCounter);
        const auto expectedCharacter = ch.raw();
        REQUIRE_EQUAL(rc.raw(), expectedCharacter);
        REQUIRE_EQUAL(programCounter, 1U);
    }

    void testNegatedAndCaseInsensitiveChar() {
        const Char ch{U'Z'};
        writer.writeCiChar(ch);
        writer.writeNotChar(ch);
        writer.writeNotCiChar(ch);

        REQUIRE_EQUAL(programCounter, 3U);
        REQUIRE_EQUAL(program.size(), 3U);
        const auto ciCharCode = Operation{Operation::CiChar}.toCode() | (ch.raw() & 0x00FFFFFFU);
        const auto notCharCode = Operation{Operation::NotChar}.toCode() | (ch.raw() & 0x00FFFFFFU);
        const auto notCiCharCode = Operation{Operation::NotCiChar}.toCode() | (ch.raw() & 0x00FFFFFFU);
        REQUIRE_EQUAL(program.data()[0], ciCharCode);
        REQUIRE_EQUAL(program.data()[1], notCharCode);
        REQUIRE_EQUAL(program.data()[2], notCiCharCode);

        programCounter = 0;
        const auto expectedCharacter = ch.raw();
        WITH_CONTEXT(requireOperation(Operation::CiChar));
        const auto ciChar = reader.readChar(programCounter);
        REQUIRE_EQUAL(ciChar.raw(), expectedCharacter);
        WITH_CONTEXT(requireOperation(Operation::NotChar));
        const auto notChar = reader.readChar(programCounter);
        REQUIRE_EQUAL(notChar.raw(), expectedCharacter);
        WITH_CONTEXT(requireOperation(Operation::NotCiChar));
        const auto notCiChar = reader.readChar(programCounter);
        REQUIRE_EQUAL(notCiChar.raw(), expectedCharacter);
        REQUIRE_EQUAL(programCounter, 3U);
    }

    void testCategory() {
        const Category category{Category::WordAscii};
        writer.writeCategory(category);
        writer.writeNotCategory(category);

        REQUIRE_EQUAL(programCounter, 2U);
        REQUIRE_EQUAL(program.size(), 2U);
        const auto categoryCode = Operation{Operation::Category}.toCode() | (category.mask() & 0x00FFFFFFU);
        const auto notCategoryCode = Operation{Operation::NotCategory}.toCode() | (category.mask() & 0x00FFFFFFU);
        REQUIRE_EQUAL(program.data()[0], categoryCode);
        REQUIRE_EQUAL(program.data()[1], notCategoryCode);

        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::Category));
        REQUIRE(reader.readCategory(programCounter) == category);
        WITH_CONTEXT(requireOperation(Operation::NotCategory));
        REQUIRE(reader.readCategory(programCounter) == category);
        REQUIRE_EQUAL(programCounter, 2U);
    }

    void testClass() {
        const std::size_t classIndex = 0x00B5U; // within 16-bit
        writer.writeClass(classIndex);
        writer.writeCiClass(classIndex);
        writer.writeNotClass(classIndex);
        writer.writeNotCiClass(classIndex);

        REQUIRE_EQUAL(programCounter, 4U);
        REQUIRE_EQUAL(program.size(), 4U);
        const auto expectedClassIndex = classIndex & 0xFFFFU;
        const auto classCode = Operation{Operation::Class}.toCode() | expectedClassIndex;
        const auto ciClassCode = Operation{Operation::CiClass}.toCode() | expectedClassIndex;
        const auto notClassCode = Operation{Operation::NotClass}.toCode() | expectedClassIndex;
        const auto notCiClassCode = Operation{Operation::NotCiClass}.toCode() | expectedClassIndex;
        REQUIRE_EQUAL(program.data()[0], classCode);
        REQUIRE_EQUAL(program.data()[1], ciClassCode);
        REQUIRE_EQUAL(program.data()[2], notClassCode);
        REQUIRE_EQUAL(program.data()[3], notCiClassCode);

        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::Class));
        const auto classResult = reader.readClass(programCounter);
        REQUIRE_EQUAL(classResult, expectedClassIndex);
        WITH_CONTEXT(requireOperation(Operation::CiClass));
        const auto ciClassResult = reader.readClass(programCounter);
        REQUIRE_EQUAL(ciClassResult, expectedClassIndex);
        WITH_CONTEXT(requireOperation(Operation::NotClass));
        const auto notClassResult = reader.readClass(programCounter);
        REQUIRE_EQUAL(notClassResult, expectedClassIndex);
        WITH_CONTEXT(requireOperation(Operation::NotCiClass));
        const auto notCiClassResult = reader.readClass(programCounter);
        REQUIRE_EQUAL(notCiClassResult, expectedClassIndex);
        REQUIRE_EQUAL(programCounter, 4U);
    }

    void testSequence() {
        const uint32_t offset = 0xBEEFU; // uses low 16 bits
        const uint32_t length = 0x7FU;   // uses 8 bits (bit 16..23)

        writer.writeSequence(offset, length);
        REQUIRE_EQUAL(programCounter, 1U);
        REQUIRE_EQUAL(program.size(), 1U);

        const auto expected = static_cast<Program::Code>(
            Operation{Operation::Sequence}.toCode() | static_cast<Program::Code>(offset & 0x0000FFFFU) |
            static_cast<Program::Code>((length & 0x000000FFU) << 16));
        REQUIRE_EQUAL(program.data()[0], expected);

        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::Sequence));
        const auto [roffset, rlength] = reader.readSequence(programCounter);
        const auto expectedOffset = static_cast<uint32_t>(offset & 0x0000FFFFU);
        const auto expectedLength = static_cast<uint32_t>(length & 0x000000FFU);
        REQUIRE_EQUAL(roffset, expectedOffset);
        REQUIRE_EQUAL(rlength, expectedLength);
        REQUIRE_EQUAL(programCounter, 1U);
    }

    void testWriteProgramAtEnd() {
        writer.writeNone();
        auto other = Program{};
        auto otherCounter = ProgramCounter{};
        other.writeCode(Operation{Operation::Match}.toCode(), otherCounter);
        other.writeCode(Operation{Operation::Success}.toCode(), otherCounter);

        writer.writeProgram(other);
        REQUIRE_EQUAL(programCounter, ProgramCounter{3U});
        REQUIRE_EQUAL(program.size(), std::size_t{3U});
        REQUIRE_EQUAL(program.data()[0], Operation{Operation::None}.toCode());
        REQUIRE_EQUAL(program.data()[1], Operation{Operation::Match}.toCode());
        REQUIRE_EQUAL(program.data()[2], Operation{Operation::Success}.toCode());
    }

    void testWriteProgramRejectsNonTailPosition() {
        writer.writeNone();
        writer.writeMatch();
        auto other = Program{};
        auto otherCounter = ProgramCounter{};
        other.writeCode(Operation{Operation::Success}.toCode(), otherCounter);

        writer.setProgramCounter(0U);
        REQUIRE_THROWS_AS(Error, writer.writeProgram(other));
        REQUIRE_EQUAL(program.size(), std::size_t{2U});
        REQUIRE_EQUAL(programCounter, ProgramCounter{});
    }

    void testWriteProgramRejectsLengthOverflow() {
        writer.writeNone();
        auto other = Program{};
        other.reserve(impl::limits::maximumProgramLength);
        auto otherCounter = ProgramCounter{};
        for (auto i = std::size_t{}; i < impl::limits::maximumProgramLength; ++i) {
            other.writeCode(Operation{Operation::None}.toCode(), otherCounter);
        }

        REQUIRE_THROWS_AS(Error, writer.writeProgram(other));
        REQUIRE_EQUAL(program.size(), std::size_t{1U});
        REQUIRE_EQUAL(programCounter, ProgramCounter{1U});
    }

    void testPatch() {
        writer.writeJump(0x0001U);
        writer.writeJump(0x0002U);
        writer.writeJump(0x0003U);
        writer.writeSplit(0x0004U, 0x0005U);
        writer.writeSplit(0x0006U, 0x0007U);
        writer.writeSequence(0x1111U, 0x22U);
        writer.writeCiSequence(0x2222U, 0x33U);
        writer.writeClass(0x4444U);
        writer.writeCiClass(0x5555U);
        writer.writeNone();
        REQUIRE_EQUAL(programCounter, 12U);
        REQUIRE_EQUAL(program.size(), 12U);

        writer.setProgramCounter(0x0001U);
        writer.patchOffset(0xabcdU, 0);
        writer.setProgramCounter(0x0003U);
        writer.patchOffset(0x1234U, 0);
        writer.setProgramCounter(0x0003U);
        writer.patchOffset(0x5678U, 1);
        writer.setProgramCounter(0x0007U); // Sequence
        writer.patchOffset(0x9999U, 0);
        writer.setProgramCounter(0x0008U); // CiSequence
        writer.patchOffset(0x8888U, 0);
        writer.setProgramCounter(0x0009U); // Class
        writer.patchOffset(0xaaaaU, 0);
        writer.setProgramCounter(0x000AU); // CiClass
        writer.patchOffset(0xbbbbU, 0);

        REQUIRE_EQUAL(program.size(), 12U);

        programCounter = 0;
        WITH_CONTEXT(requireOperation(Operation::Jump));
        const auto firstJump = reader.readJump(programCounter);
        REQUIRE_EQUAL(firstJump, 0x0001U);
        WITH_CONTEXT(requireOperation(Operation::Jump));
        const auto secondJump = reader.readJump(programCounter);
        REQUIRE_EQUAL(secondJump, 0xabcdU);
        WITH_CONTEXT(requireOperation(Operation::Jump));
        const auto thirdJump = reader.readJump(programCounter);
        REQUIRE_EQUAL(thirdJump, 0x0003U);

        WITH_CONTEXT(requireOperation(Operation::Split));
        auto [a, b] = reader.readSplit(programCounter);
        REQUIRE_EQUAL(a, 0x1234U);
        REQUIRE_EQUAL(b, 0x5678U);

        WITH_CONTEXT(requireOperation(Operation::Split));
        std::tie(a, b) = reader.readSplit(programCounter);
        REQUIRE_EQUAL(a, 0x0006U);
        REQUIRE_EQUAL(b, 0x0007U);

        WITH_CONTEXT(requireOperation(Operation::Sequence));
        const auto [seqOffset, seqLength] = reader.readSequence(programCounter);
        REQUIRE_EQUAL(seqOffset, 0x9999U);
        REQUIRE_EQUAL(seqLength, 0x22U);

        WITH_CONTEXT(requireOperation(Operation::CiSequence));
        const auto [ciSeqOffset, ciSeqLength] = reader.readSequence(programCounter);
        REQUIRE_EQUAL(ciSeqOffset, 0x8888U);
        REQUIRE_EQUAL(ciSeqLength, 0x33U);

        WITH_CONTEXT(requireOperation(Operation::Class));
        const auto classIndex = reader.readClass(programCounter);
        REQUIRE_EQUAL(classIndex, 0xaaaaU);

        WITH_CONTEXT(requireOperation(Operation::CiClass));
        const auto ciClassIndex = reader.readClass(programCounter);
        REQUIRE_EQUAL(ciClassIndex, 0xbbbbU);

        WITH_CONTEXT(requireOperation(Operation::None));

        writer.setProgramCounter(0x0004U);              // -> Split (second word of first Split)
        REQUIRE_THROWS(writer.patchOffset(0x0001U, 0));
        writer.setProgramCounter(0x000BU);              // -> None
        REQUIRE_THROWS(writer.patchOffset(0x0001U, 0)); // None can't be patched.
    }

private:
    void requireOperation(const Operation expectedOperation) {
        const auto actualOperation = reader.peekOperation(programCounter);
        REQUIRE_EQUAL(actualOperation, expectedOperation);
    }
};
