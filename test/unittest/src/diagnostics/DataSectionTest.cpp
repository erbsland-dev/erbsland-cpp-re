// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include <erbsland/re/impl/diagnostics/DataSection.hpp>
#include <erbsland/unittest/UnitTest.hpp>

using namespace el::re;
using impl::DataSection;

TESTED_TARGETS(DataSection)
TAGS(Diagnostics)
class DataSectionTest final : public el::UnitTest {
public:
    void testToString() {
        const auto programText = impl::toString(DataSection::Program);
        const auto sequenceText = impl::toString(DataSection::Sequence);
        const auto classText = impl::toString(DataSection::Class);
        REQUIRE_EQUAL(programText, "program");
        REQUIRE_EQUAL(sequenceText, "sequence");
        REQUIRE_EQUAL(classText, "class");
    }

    void testFormat() {
        const auto programText = std::format("{}", DataSection::Program);
        const auto sequenceText = std::format("{}", DataSection::Sequence);
        const auto classText = std::format("{}", DataSection::Class);
        REQUIRE_EQUAL(programText, "program");
        REQUIRE_EQUAL(sequenceText, "sequence");
        REQUIRE_EQUAL(classText, "class");
    }

    void testToDataSection() {
        const auto program = impl::toDataSection("program");
        const auto sequence = impl::toDataSection("sequence");
        const auto classSection = impl::toDataSection("class");
        const auto unknown = impl::toDataSection("unknown");
        REQUIRE_EQUAL(program, DataSection::Program);
        REQUIRE_EQUAL(sequence, DataSection::Sequence);
        REQUIRE_EQUAL(classSection, DataSection::Class);
        REQUIRE_EQUAL(unknown, DataSection::Program); // Default
    }
};
