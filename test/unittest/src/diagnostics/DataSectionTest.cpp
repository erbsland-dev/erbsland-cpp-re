// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include <erbsland/re/impl/diagnostics/DataSection.hpp>
#include <erbsland/unittest/UnitTest.hpp>


using namespace el::re;
using impl::DataSection;


TESTED_TARGETS(DataSection) TAGS(Diagnostics)
class DataSectionTest final : public el::UnitTest {
public:
    void testToString() {
        REQUIRE_EQUAL(impl::toString(DataSection::Program), "program");
        REQUIRE_EQUAL(impl::toString(DataSection::Sequence), "sequence");
        REQUIRE_EQUAL(impl::toString(DataSection::Class), "class");
    }

    void testFormat() {
        REQUIRE_EQUAL(std::format("{}", DataSection::Program), "program");
        REQUIRE_EQUAL(std::format("{}", DataSection::Sequence), "sequence");
        REQUIRE_EQUAL(std::format("{}", DataSection::Class), "class");
    }

    void testToDataSection() {
        REQUIRE_EQUAL(impl::toDataSection("program"), DataSection::Program);
        REQUIRE_EQUAL(impl::toDataSection("sequence"), DataSection::Sequence);
        REQUIRE_EQUAL(impl::toDataSection("class"), DataSection::Class);
        REQUIRE_EQUAL(impl::toDataSection("unknown"), DataSection::Program); // Default
    }
};
