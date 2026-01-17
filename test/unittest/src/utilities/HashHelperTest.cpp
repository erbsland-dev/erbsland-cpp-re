// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "../TestHelper.hpp"
#include "erbsland/re/impl/utilities/HashHelper.hpp"

#include <string>
#include <vector>


using namespace el::re;
using namespace el::re::impl;


TESTED_TARGETS(HashHelper) TAGS(Utilities)
class HashHelperTest : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testCombineHash() {
        const std::size_t h1 = 12345;
        const std::size_t h2 = 67890;
        const std::size_t combined = combineHash(h1, h2);

        // Basic property: combined hash should be different from inputs
        REQUIRE_NOT_EQUAL(combined, h1);
        REQUIRE_NOT_EQUAL(combined, h2);

        // Combining same hashes should be deterministic
        REQUIRE_EQUAL(combined, combineHash(h1, h2));

        // Order matters in hash combination
        REQUIRE_NOT_EQUAL(combineHash(h1, h2), combineHash(h2, h1));
    }

    void testAdvanceHash() {
        std::size_t hash = 0;
        const int value = 42;
        advanceHash(hash, value);

        REQUIRE_NOT_EQUAL(hash, static_cast<std::size_t>(0));
        REQUIRE_EQUAL(hash, combineHash(0, std::hash<int>{}(value)));

        const std::size_t prev_hash = hash;
        const std::string text = "hello";
        advanceHash(hash, text);

        REQUIRE_NOT_EQUAL(hash, prev_hash);
        REQUIRE_EQUAL(hash, combineHash(prev_hash, std::hash<std::string>{}(text)));
    }

    void testCreateHash() {
        const int i = 42;
        const std::string s = "hello";
        const double d = 3.14;

        const std::size_t h = createHash(i, s, d);

        std::size_t expected = 0;
        advanceHash(expected, i);
        advanceHash(expected, s);
        advanceHash(expected, d);

        REQUIRE_EQUAL(h, expected);

        // Test with different number of arguments
        REQUIRE_EQUAL(createHash(i), combineHash(0, std::hash<int>{}(i)));
        
        const std::size_t h2 = createHash(i, s);
        std::size_t expected2 = 0;
        advanceHash(expected2, i);
        advanceHash(expected2, s);
        REQUIRE_EQUAL(h2, expected2);
    }

    void testConsistency() {
        // Ensure that hashing same values produces same results
        REQUIRE_EQUAL(createHash(1, 2, 3), createHash(1, 2, 3));
        REQUIRE_EQUAL(createHash(std::string("a"), std::string("b")), createHash(std::string("a"), std::string("b")));

        // Ensure that different values produce different results (highly likely)
        REQUIRE_NOT_EQUAL(createHash(1, 2, 3), createHash(3, 2, 1));
        REQUIRE_NOT_EQUAL(createHash(1, 2, 3), createHash(1, 2));
    }
};

