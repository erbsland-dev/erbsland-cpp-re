// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <type_traits>

namespace erbsland::re::impl {

#define ERBSLAND_RE_ENUM_FLAGS_CTOR(EnumClass)                                                                         \
    template <typename... Args>                                                                                        \
        requires(std::is_same_v<Args, EnumFlag> && ...) && (sizeof...(Args) > 1)                                       \
    explicit constexpr EnumClass(Args... args) {                                                                       \
        (..., (_flags |= static_cast<Mask>(args)));                                                                    \
    }                                                                                                                  \
    constexpr EnumClass(const EnumFlag flag) : EnumFlags{static_cast<Mask>(flag), PrivateTag{}} {                      \
    }                                                                                                                  \
    constexpr EnumClass(const Mask mask, PrivateTag) noexcept : EnumFlags{mask, PrivateTag{}} {                        \
    }                                                                                                                  \
    EnumClass() = default;                                                                                             \
    ~EnumClass() = default;                                                                                            \
    EnumClass(const EnumClass &) = default;                                                                            \
    EnumClass(EnumClass &&) = default;                                                                                 \
    auto operator=(const EnumClass &)->EnumClass & = default;                                                          \
    auto operator=(EnumClass &&)->EnumClass & = default;

/// Base class for flag objects that are based on enums.
template <typename TargetClass, typename tEnumFlag, typename tMask = std::underlying_type_t<tEnumFlag>>
class EnumFlags {
public:
    using EnumFlag = tEnumFlag;
    using Mask = tMask;

public:
    /// Create a flags object by combining multiple flags.
    template <typename... Args>
        requires(std::is_same_v<Args, EnumFlag> && ...) && (sizeof...(Args) > 1)
    explicit constexpr EnumFlags(Args... args) {
        (..., (_flags |= static_cast<Mask>(args)));
    }

    /// Create a flags object from a single flag.
    constexpr EnumFlags(const EnumFlag flag) : _flags{flag} {} // NOLINT(*-explicit-constructor)
    // defaults
    EnumFlags() = default;
    ~EnumFlags() = default;
    EnumFlags(const EnumFlags &) = default;
    EnumFlags(EnumFlags &&) = default;
    auto operator=(const EnumFlags &) -> EnumFlags & = default;
    auto operator=(EnumFlags &&) -> EnumFlags & = default;

public: // operators
    auto operator==(const EnumFlags &other) const noexcept -> bool { return _flags == other._flags; }
    auto operator!=(const EnumFlags &other) const noexcept -> bool { return _flags != other._flags; }
    [[nodiscard]] auto operator|(const EnumFlags &other) const noexcept -> TargetClass {
        return TargetClass{static_cast<Mask>(_flags | other._flags), PrivateTag{}};
    }
    [[nodiscard]] auto operator|(const EnumFlag flag) const noexcept -> TargetClass {
        return TargetClass{static_cast<Mask>(_flags | static_cast<Mask>(flag)), PrivateTag{}};
    }
    [[nodiscard]] friend auto operator|(const EnumFlag lhs, const EnumFlags &rhs) noexcept -> TargetClass {
        return TargetClass{static_cast<Mask>(lhs | static_cast<Mask>(rhs._flags)), PrivateTag{}};
    }
    auto operator|=(const EnumFlags &other) noexcept -> TargetClass & {
        _flags |= other._flags;
        return *this;
    }
    auto operator|=(const EnumFlag flag) noexcept -> TargetClass & {
        _flags |= static_cast<Mask>(flag);
        return *this;
    }
    [[nodiscard]] auto operator&(const EnumFlags &other) const noexcept -> TargetClass {
        return TargetClass{static_cast<Mask>(_flags & other._flags), PrivateTag{}};
    }
    [[nodiscard]] auto operator&(const EnumFlag flag) const noexcept -> TargetClass {
        return TargetClass{static_cast<Mask>(_flags & static_cast<Mask>(flag)), PrivateTag{}};
    }
    [[nodiscard]] friend auto operator&(const EnumFlag lhs, const EnumFlags &rhs) noexcept -> TargetClass {
        return TargetClass{static_cast<Mask>(lhs & static_cast<Mask>(rhs._flags)), PrivateTag{}};
    }
    auto operator&=(const EnumFlags &other) noexcept -> TargetClass & {
        _flags &= other._flags;
        return *this;
    }
    auto operator&=(const EnumFlag flag) noexcept -> TargetClass & {
        _flags &= static_cast<Mask>(flag);
        return *this;
    }

public: // accessors
    [[nodiscard]] constexpr auto isNone() const noexcept -> bool { return _flags == 0; }
    [[nodiscard]] constexpr auto isSet(const EnumFlag flag) const noexcept -> bool {
        return (_flags & static_cast<Mask>(flag)) != 0;
    }
    [[nodiscard]] constexpr auto isCleared(const EnumFlag flag) const noexcept -> bool {
        return (_flags & static_cast<Mask>(flag)) == 0;
    }
    [[nodiscard]] constexpr auto raw() const noexcept -> Mask { return _flags; }

public: // modification
    void clear(const EnumFlag flag) noexcept { _flags &= ~static_cast<Mask>(flag); }
    void set(const EnumFlag flag) noexcept { _flags |= static_cast<Mask>(flag); }
    void toggle(const EnumFlag flag) noexcept { _flags ^= static_cast<Mask>(flag); }
    void clearAll() noexcept { _flags = 0U; }

protected:
    struct PrivateTag {};
    constexpr EnumFlags(const Mask flags, PrivateTag) : _flags{flags} {}

protected:
    Mask _flags = 0U;
};

}
