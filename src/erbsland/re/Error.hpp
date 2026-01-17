// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "ErrorCategory.hpp"

#include <format>
#include <limits>
#include <stdexcept>
#include <type_traits>


namespace erbsland::re {


/// Additional supplements for error messages.
struct ErrorSupplements {
    /// Marker for fields that have no value.
    constexpr static auto cNoValue = std::numeric_limits<std::size_t>::max();

    /// Index in the original text (character-based), if available.
    std::size_t index{cNoValue};
    /// Line number (1-based), if available.
    std::size_t line{cNoValue};
    /// Column number (1-based), if available.
    std::size_t column{cNoValue};
};


/// The error class for all regular expression operations.
class Error final : public std::runtime_error {
public:
    /// Create a new error.
    /// @param errorCategory The error category.
    /// @param msg The error message.
    /// @param supplements Optional position information.
    template<typename MsgFwd>
    requires std::is_constructible_v<std::string, MsgFwd>
	Error(
	    const ErrorCategory errorCategory,
	    MsgFwd &&msg,
	    ErrorSupplements supplements = {})
    :
        std::runtime_error(stringFromMessage(errorCategory, msg, supplements)),
        _category{errorCategory},
        _message{std::forward<MsgFwd>(msg)},
        _supplements{supplements} {
	}
	~Error() override = default;

public:
	/// Get the error category.
	[[nodiscard]] auto category() const noexcept -> ErrorCategory { return _category; }
    /// Get the original error message without the automatically formatted category/position prefix.
    [[nodiscard]] auto message() const noexcept -> const std::string& { return _message; }
    /// Get the character index associated with the error, or `ErrorSupplements::cNoValue`.
    [[nodiscard]] auto index() const noexcept -> std::size_t { return _supplements.index; }
    /// Get the line associated with the error, or `ErrorSupplements::cNoValue`.
    [[nodiscard]] auto line() const noexcept -> std::size_t { return _supplements.line; }
    /// Get the column associated with the error, or `ErrorSupplements::cNoValue`.
    [[nodiscard]] auto column() const noexcept -> std::size_t { return _supplements.column; }

private:
    [[nodiscard]] static auto stringFromMessage(
        const ErrorCategory errorCategory,
        const std::string_view message,
        const ErrorSupplements &supplements) noexcept -> std::string {

        auto result = std::string(re::toString(errorCategory));
        result += ": ";
        result += message;
        if (supplements.index != ErrorSupplements::cNoValue) {
            result += std::format(" at index {}", supplements.index);
        }
        if (supplements.line != ErrorSupplements::cNoValue) {
            result += std::format(" at line {}", supplements.line);
        }
        if (supplements.column != ErrorSupplements::cNoValue) {
            result += std::format(" at column {}", supplements.column);
        }
        return result;
    }

private:
	ErrorCategory _category{ErrorCategory::Internal};
    std::string _message;
	ErrorSupplements _supplements;
};


}


template <>
struct std::formatter<erbsland::re::Error> : std::formatter<std::string> {
    auto format(const erbsland::re::Error &error, std::format_context &ctx) const {
        return std::formatter<std::string>::format(error.what(), ctx);
    }
};

