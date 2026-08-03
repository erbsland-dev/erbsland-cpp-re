// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "../StringHelper.hpp"
#include "../TestHelper.hpp"

#include <erbsland/re/impl/utilities/CaseFoldedMap.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <string>
#include <string_view>

using namespace erbsland;
using namespace el::re;
using namespace string_helper;
using impl::CaseFoldedMap;

TESTED_TARGETS(CaseFoldedMap)
TAGS(Utilities CaseFolding) class CaseFoldedMapTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testStdStringKeys() {
        // Basic ASCII case-folding behavior
        CaseFoldedMap<std::string, int> map;

        auto [it1, inserted1] = map.emplace(std::string{"Hello"}, 1);
        REQUIRE(inserted1);
        REQUIRE_EQUAL(map.size(), 1U);

        // Lookup with different casings must hit the same entry
        auto itFind1 = map.find(std::string{"HELLO"});
        REQUIRE(itFind1 != map.end());
        REQUIRE_EQUAL(itFind1->second, 1);

        auto itFind2 = map.find(std::string{"hElLo"});
        REQUIRE(itFind2 != map.end());
        REQUIRE_EQUAL(itFind2->second, 1);

        // Emplacing with different casing must NOT insert a second entry
        auto [it2, inserted2] = map.emplace(std::string{"hELLo"}, 2);
        REQUIRE_FALSE(inserted2);
        REQUIRE_EQUAL(map.size(), 1U);
        REQUIRE_EQUAL(it2->second, 1);

        // operator[] with a different casing must update the same entry
        map[std::string{"HELLO"}] = 3;
        REQUIRE_EQUAL(map.size(), 1U);
        const auto updatedValue = map.at(std::string{"hello"});
        REQUIRE_EQUAL(updatedValue, 3);

        // Different content must not match
        REQUIRE(map.find(std::string{"world"}) == map.end());

        // Non-ASCII: "Äpfel" (U+00C4)
        // Use explicit UTF-8 bytes to avoid source-encoding issues for std::string
        const std::string a_umlaut_pfel = bytesToStdString({0xC3, 0x84, 'p', 'f', 'e', 'l'}); // "Äpfel"
        map.clear();
        map.emplace(a_umlaut_pfel, 10);
        // Lowercase variant: "äPFEL" -> bytes: U+00E4 (\xC3\xA4)
        const std::string lower_mixed = bytesToStdString({0xC3, 0xA4, 'P', 'F', 'E', 'L'});
        auto itFind3 = map.find(lower_mixed);
        REQUIRE(itFind3 != map.end());
        REQUIRE_EQUAL(itFind3->second, 10);
    }

    void testU8StringKeys() {
        CaseFoldedMap<std::u8string, int> map;

        // Insert lowercase
        auto [it1, inserted1] = map.emplace(std::u8string{u8"test"}, 5);
        REQUIRE(inserted1);
        REQUIRE_EQUAL(map.size(), 1U);

        // Find with uppercase
        auto itFind1 = map.find(std::u8string{u8"TEST"});
        REQUIRE(itFind1 != map.end());
        REQUIRE_EQUAL(itFind1->second, 5);

        // Emplace with mixed case should not create a duplicate
        auto [it2, inserted2] = map.emplace(std::u8string{u8"TeSt"}, 7);
        REQUIRE_FALSE(inserted2);
        REQUIRE_EQUAL(map.size(), 1U);
        REQUIRE_EQUAL(it2->second, 5);

        // Update through another casing
        map[std::u8string{u8"TEST"}] = 9;
        REQUIRE_EQUAL(map.size(), 1U);
        const auto updatedValue = map.at(std::u8string{u8"test"});
        REQUIRE_EQUAL(updatedValue, 9);

        // Unicode multi-byte example: "Äpfel"
        map.clear();
        map.emplace(std::u8string{u8"Äpfel"}, 11);
        auto itFind2 = map.find(std::u8string{u8"äPFEL"});
        REQUIRE(itFind2 != map.end());
        REQUIRE_EQUAL(itFind2->second, 11);
    }
};
