// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include <erbsland/re/impl/text/CharSequence.hpp>
#include <erbsland/re/impl/utilities/HashHelper.hpp>
#include <erbsland/unittest/UnitTest.hpp>

using namespace el::re;
using impl::Char;
using impl::CharSequence;
using impl::combineHash;

TESTED_TARGETS(CharSequence)
TAGS(Text CharSequences)
class CharSequenceTest final : public el::UnitTest {
public:
    CharSequence seq;

    void testDefault() {
        seq = {};
        REQUIRE_EQUAL(seq.size(), std::size_t{0});
        REQUIRE(seq.sequence() != nullptr);
        REQUIRE_EQUAL(seq.hash(), std::size_t{0});
        REQUIRE(seq.begin() == seq.end());
    }

    void testAppendAndHash() {
        seq = {};
        // Append a few characters and check size/content/hash
        std::vector<Char> expected{Char{U'a'}, Char{U'\n'}, Char{0x1F600U}}; // 'a', newline, 😀
        std::size_t expectedHash = 0;
        for (const auto &ch : expected) {
            expectedHash = combineHash(expectedHash, std::hash<Char>{}(ch));
            seq.append(ch);
        }

        const auto expectedSize = expected.size();
        REQUIRE_EQUAL(seq.size(), expectedSize);

        // verify contents by iterating begin/end
        auto it = seq.begin();
        for (const auto &ch : expected) {
            REQUIRE(it != seq.end());
            const auto actualChar = static_cast<char32_t>(*it);
            const auto expectedChar = static_cast<char32_t>(ch);
            REQUIRE_EQUAL(actualChar, expectedChar);
            ++it;
        }
        REQUIRE(it == seq.end());

        // verify hash accessor and std::hash specialization
        REQUIRE_EQUAL(seq.hash(), expectedHash);
        const auto standardHash = std::hash<CharSequence>{}(seq);
        REQUIRE_EQUAL(standardHash, expectedHash);
    }

    void testComparison() {
        // same instance (shared_ptr identity fast-path)
        CharSequence a;
        a.append(Char{U'x'});
        a.append(Char{U'y'});

        CharSequence b = a; // b shares the same underlying vector and hash
        REQUIRE(a == b);
        REQUIRE_FALSE(a != b);

        // different instance with identical content (forces vector compare branch)
        CharSequence c;
        c.append(Char{U'x'});
        c.append(Char{U'y'});
        REQUIRE(a == c); // same hash, different SequencePtr, vector compare true
        REQUIRE_FALSE(a != c);

        // different content -> different hash -> early false
        CharSequence d;
        d.append(Char{U'x'});
        d.append(Char{U'z'});
        REQUIRE_FALSE(a == d);
        REQUIRE(a != d);
    }

    void testConditionalDetachOnCopy() {
        CharSequence original;
        original.append(Char{U'1'});
        original.append(Char{U'2'});

        CharSequence copy = original; // shared state
        // Initially both sequences must point to the same buffer
        REQUIRE(original.sequence() == copy.sequence());
        const auto copyHash = copy.hash();
        REQUIRE_EQUAL(original.hash(), copyHash);

        // Mutate the copy: must detach and not affect the original
        copy.append(Char{U'3'}); // triggers conditionalDetach()
        REQUIRE(original.sequence() != copy.sequence());

        // Contents diverge now
        REQUIRE_EQUAL(original.size(), std::size_t{2});
        REQUIRE_EQUAL(copy.size(), std::size_t{3});

        // Hashes diverge accordingly
        REQUIRE(original.hash() != copy.hash());

        // Ensure original content intact
        std::vector<char32_t> oc;
        for (auto ch : original)
            oc.push_back(static_cast<char32_t>(ch));
        REQUIRE_EQUAL(oc.size(), std::size_t{2});
        REQUIRE_EQUAL(oc[0], U'1');
        REQUIRE_EQUAL(oc[1], U'2');
    }
};
