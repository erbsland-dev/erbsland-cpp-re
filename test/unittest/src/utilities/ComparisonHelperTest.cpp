// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0

#include "erbsland/re/impl/utilities/ComparisonHelper.hpp"

#include "../TestHelper.hpp"

#include <compare>

using namespace el::re;
using namespace el::re::impl;

class MemberComparable final {
public:
    explicit MemberComparable(const int value) noexcept : _value{value} {}

    ERBSLAND_RE_COMPARE_MEMBER(const int right, _value, right)

private:
    int _value;
};

class ConstexprMemberComparable final {
public:
    constexpr explicit ConstexprMemberComparable(const int value) noexcept : _value{value} {}

    ERBSLAND_RE_CONSTEXPR_COMPARE_MEMBER(const int right, _value, right)

private:
    int _value;
};

class FriendComparable final {
public:
    constexpr explicit FriendComparable(const int value) noexcept : _value{value} {}

    ERBSLAND_RE_COMPARE_FRIEND(const FriendComparable &left, const int right, left._value, right)

private:
    int _value;
};

TESTED_TARGETS(ComparisonHelper)
TAGS(Utilities) class ComparisonHelperTest final : public UNITTEST_SUBCLASS(TestHelper) {
public:
    void testCompareMemberOperators() {
        const MemberComparable v{10};

        REQUIRE(v == 10);
        REQUIRE_FALSE(v != 10);
        REQUIRE(v != 11);

        REQUIRE(v < 11);
        REQUIRE(v <= 10);
        REQUIRE(v <= 11);

        REQUIRE(v > 9);
        REQUIRE(v >= 10);
        REQUIRE(v >= 9);

        const auto greaterOrdering = v <=> 9;
        const auto equalOrdering = v <=> 10;
        const auto lessOrdering = v <=> 11;
        REQUIRE_EQUAL(greaterOrdering, std::strong_ordering::greater);
        REQUIRE_EQUAL(equalOrdering, std::strong_ordering::equal);
        REQUIRE_EQUAL(lessOrdering, std::strong_ordering::less);
    }

    void testConstexprCompareMemberOperators() {
        constexpr ConstexprMemberComparable v{10};

        static_assert((v <=> 10) == std::strong_ordering::equal);
        static_assert((v <=> 9) == std::strong_ordering::greater);
        static_assert((v <=> 11) == std::strong_ordering::less);
        static_assert(v == 10);
        static_assert(v != 11);
        static_assert(v < 11);
        static_assert(v > 9);

        REQUIRE(v == 10);
        REQUIRE(v < 11);
        REQUIRE(v > 9);
    }

    void testCompareFriendOperators() {
        constexpr FriendComparable v{10};

        static_assert((v <=> 10) == std::strong_ordering::equal);
        static_assert(v == 10);
        static_assert(v != 11);
        static_assert(v < 11);
        static_assert(v <= 10);
        static_assert(v > 9);
        static_assert(v >= 10);

        const auto ordering = v <=> 10;
        REQUIRE_EQUAL(ordering, std::strong_ordering::equal);
        REQUIRE(v == 10);
        REQUIRE(v < 11);
        REQUIRE(v > 9);
    }
};
