// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "DataSection.hpp"
#include "OperationData.hpp"
#include "OperationModifier.hpp"

#include <cstdint>
#include <format>
#include <string>
#include <string_view>
#include <type_traits>
#include <variant>
#include <vector>

namespace erbsland::re::impl {

class AssemblerToken {
public:
    enum Type : uint8_t {
        Integer,    ///< A positive integer. `0`, `123`, or `0x4000`
        Text,       ///< Double quoted text `"text"`.
        Char,       ///< Single quoted character `'a'`.
        Boolean,    ///< A boolean `true`, `false`
        Modifier,   ///< A modifier: `CI`, `NOT`, `START`, `STOP`
        Operation,  ///< An operator, like `JUMP`, `NONE`, `SPLIT`...
        Label,      ///< A label. `label:` (at line start) or `%label` (as argument).
        Identifier, ///< An identifier. `&identifier`.
        Offset,     ///< A hexadecimal integer. `$002f`, `$a2`, or `$1234abcd`
        Comma,      ///< A comma to separate arguments. `,` value = integer 0
        Minus,      ///< A minus sign. `-` value = integer 0
        Command,    ///< A command. `.command`
        Comment,    ///< A comment. `; comment`
    };

    using Value = std::variant<std::string, uint32_t, bool, impl::Operation, OperationModifier>;

public:
    constexpr AssemblerToken(const Type type, Value value, const std::size_t column) noexcept :
        _type{type}, _value{std::move(value)}, _column{column} {}

    // defaults
    ~AssemblerToken() = default;
    AssemblerToken(const AssemblerToken &) = default;
    AssemblerToken(AssemblerToken &&) = default;
    auto operator=(const AssemblerToken &) -> AssemblerToken & = default;
    auto operator=(AssemblerToken &&) -> AssemblerToken & = default;

public: // accessors and tests.
    [[nodiscard]] auto type() const noexcept -> Type { return _type; }
    [[nodiscard]] auto value() const noexcept -> const Value & { return _value; }
    [[nodiscard]] auto column() const noexcept -> std::size_t { return _column; }

    [[nodiscard]] constexpr auto typeName() const noexcept -> std::string_view {
        // clang-format off
        switch (_type) {
        case Integer: return "Integer";
        case Text: return "Text";
        case Char: return "Char";
        case Boolean: return "Boolean";
        case Modifier: return "Modifier";
        case Operation: return "Operation";
        case Label: return "Label";
        case Identifier: return "Identifier";
        case Offset: return "Offset";
        case Comma: return "Comma";
        case Minus: return "Minus";
        case Command: return "Command";
        case Comment: return "Comment";
        }
        return "<unknown>";
        // clang-format on
    }

    [[nodiscard]] auto toString() const -> std::string {
        auto valueString = std::string{};
        std::visit(
            [&](const auto &v) {
                using ValueType = std::decay_t<decltype(v)>;
                if constexpr (std::is_same_v<ValueType, std::string>) {
                    valueString = std::format("\"{}\"", v);
                } else if constexpr (std::is_same_v<ValueType, std::uint32_t>) {
                    valueString = std::format("{}", v);
                } else if constexpr (std::is_same_v<ValueType, bool>) {
                    valueString = std::format("{}", v);
                } else if constexpr (std::is_same_v<ValueType, impl::Operation>) {
                    valueString = std::format("{}", v);
                } else if constexpr (std::is_same_v<ValueType, OperationModifier>) {
                    valueString = std::format("{}", v);
                } else {
                    valueString = "<unprintable>";
                }
            },
            _value);
        return std::format("col={} type={} value={}", _column, typeName(), valueString);
    }

    [[nodiscard]] auto isOperation() const noexcept -> bool { return _type == Operation; }
    [[nodiscard]] auto isLabel() const noexcept -> bool { return _type == Label; }
    [[nodiscard]] auto isComma() const noexcept -> bool { return _type == Comma; }
    [[nodiscard]] auto isMinus() const noexcept -> bool { return _type == Minus; }
    [[nodiscard]] auto isCommand() const noexcept -> bool { return _type == Command; }
    [[nodiscard]] auto isInteger() const noexcept -> bool { return _type == Integer; }
    [[nodiscard]] auto isText() const noexcept -> bool { return _type == Text; }
    [[nodiscard]] auto isChar() const noexcept -> bool { return _type == Char; }
    [[nodiscard]] auto isBoolean() const noexcept -> bool { return _type == Boolean; }
    [[nodiscard]] auto isModifier() const noexcept -> bool { return _type == Modifier; }
    [[nodiscard]] auto isOffset() const noexcept -> bool { return _type == Offset; }
    [[nodiscard]] auto isIdentifier() const noexcept -> bool { return _type == Identifier; }
    [[nodiscard]] auto isArgument() const noexcept -> bool {
        return _type == Integer || _type == Text || _type == Char || _type == Boolean || _type == Label ||
            _type == Identifier || _type == Offset;
    }

    [[nodiscard]] auto getText() const noexcept -> const std::string & { return std::get<std::string>(_value); }
    [[nodiscard]] auto getInteger() const noexcept -> uint32_t { return std::get<std::uint32_t>(_value); }
    [[nodiscard]] auto getBoolean() const noexcept -> bool { return std::get<bool>(_value); }
    [[nodiscard]] auto getOperation() const noexcept -> impl::Operation { return std::get<impl::Operation>(_value); }
    [[nodiscard]] auto getModifier() const noexcept -> OperationModifier { return std::get<OperationModifier>(_value); }

private:
    Type _type;
    Value _value;
    std::size_t _column;
};

using AssemblerTokens = std::vector<AssemblerToken>;

}

template <>
struct std::formatter<erbsland::re::impl::AssemblerToken> : std::formatter<std::string> {
    auto format(const erbsland::re::impl::AssemblerToken &token, std::format_context &ctx) const {
        // Use `toString()` here so the formatter stays consistent with test output.
        return std::formatter<std::string>::format(token.toString(), ctx);
    }
};
