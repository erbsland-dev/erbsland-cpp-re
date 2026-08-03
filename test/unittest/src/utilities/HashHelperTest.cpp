// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "erbsland/re/impl/utilities/HashHelper.hpp"

#include "../TestHelper.hpp"

#include <string>
#include <vector>

using namespace el::re;
using namespace el::re::impl;

TESTED_TARGETS(HashHelper)
TAGS(Utilities)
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
        const std::size_t combinedAgain = combineHash(h1, h2);
        REQUIRE_EQUAL(combined, combinedAgain);

        // Order matters in hash combination
        const std::size_t reversed = combineHash(h2, h1);
        REQUIRE_NOT_EQUAL(combined, reversed);
    }

    void testAdvanceHash() {
        std::size_t hash = 0;
        const int value = 42;
        advanceHash(hash, value);

        REQUIRE_NOT_EQUAL(hash, std::size_t{0});
        const std::size_t valueHash = std::hash<int>{}(value);
        const std::size_t expectedValueHash = combineHash(0, valueHash);
        REQUIRE_EQUAL(hash, expectedValueHash);

        const std::size_t previousHash = hash;
        const std::string text = "hello";
        advanceHash(hash, text);

        REQUIRE_NOT_EQUAL(hash, previousHash);
        const std::size_t textHash = std::hash<std::string>{}(text);
        const std::size_t expectedTextHash = combineHash(previousHash, textHash);
        REQUIRE_EQUAL(hash, expectedTextHash);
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
        const std::size_t singleHash = createHash(i);
        const std::size_t integerHash = std::hash<int>{}(i);
        const std::size_t expectedSingleHash = combineHash(0, integerHash);
        REQUIRE_EQUAL(singleHash, expectedSingleHash);

        const std::size_t h2 = createHash(i, s);
        std::size_t expected2 = 0;
        advanceHash(expected2, i);
        advanceHash(expected2, s);
        REQUIRE_EQUAL(h2, expected2);
    }

    void testConsistency() {
        // Ensure that hashing same values produces same results
        const std::size_t integerHash = createHash(1, 2, 3);
        const std::size_t repeatedIntegerHash = createHash(1, 2, 3);
        REQUIRE_EQUAL(integerHash, repeatedIntegerHash);

        const std::string a{"a"};
        const std::string b{"b"};
        const std::size_t stringHash = createHash(a, b);
        const std::size_t repeatedStringHash = createHash(a, b);
        REQUIRE_EQUAL(stringHash, repeatedStringHash);

        // Ensure that different values produce different results (highly likely)
        const std::size_t reversedIntegerHash = createHash(3, 2, 1);
        REQUIRE_NOT_EQUAL(integerHash, reversedIntegerHash);

        const std::size_t shorterIntegerHash = createHash(1, 2);
        REQUIRE_NOT_EQUAL(integerHash, shorterIntegerHash);
    }
};
