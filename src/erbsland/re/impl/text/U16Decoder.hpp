// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "Char.hpp"

#include "../../Error.hpp"

#include <cstdint>
#include <span>
#include <string>


namespace erbsland::re::impl {


/// A safe and reliable UTF-16 decoder.
template<typename T>
requires (std::is_integral_v<T> && sizeof(T) == 2)
class U16Decoder final {
public:
    constexpr explicit U16Decoder(const std::span<T> buffer) : _buffer{buffer} {
    }
    constexpr explicit U16Decoder(const std::basic_string<std::remove_const_t<T>> &text) : _buffer{text} {
    }
    constexpr explicit U16Decoder(const std::basic_string_view<std::remove_const_t<T>> text) : _buffer{text} {
    }

    U16Decoder(const U16Decoder &) = delete;
    U16Decoder(U16Decoder &&) = delete;
    auto operator=(const U16Decoder &) -> U16Decoder& = delete;
    auto operator=(U16Decoder &&) -> U16Decoder& = delete;

public:
    /// Throw an encoding error at the current document position.
    /// @param message The diagnostic text.
    /// @param index The index of the error.
    /// @throws Error Always thrown.
    static void throwEncodingError(
        const std::string_view message,
        const std::size_t index = ErrorSupplements::cNoValue) {

        throw Error(ErrorCategory::Encoding, message, {.index=index});
    }

    /// Decode a single UTF-16 character in the buffer and advance the position.
    /// @param buffer The UTF-16 buffer to decode.
    /// @param position The read position that is advanced after a successful read.
    /// @throws Error if there is an encoding error in the data.
    ///     The position is only advanced when a character is successfully read.
    [[nodiscard]] static auto decodeChar(std::span<T> buffer, std::size_t &position) -> Char {
        if (position >= buffer.size()) {
            return Char{0U};
        }
        const auto index = position;
        const auto u0 = static_cast<std::uint16_t>(buffer[index]);
        if (u0 >= 0xD800U && u0 <= 0xDBFFU) {
            // High surrogate.
            if (index + 1 >= buffer.size()) {
                throwEncodingError("Unexpected end of the data", buffer.size());
            }
            const auto u1 = static_cast<std::uint16_t>(buffer[index + 1]);
            if (u1 < 0xDC00U || u1 > 0xDFFFU) {
                throwEncodingError("Invalid surrogate pair", index + 2);
            }
            const auto high = static_cast<char32_t>(u0 - 0xD800U);
            const auto low = static_cast<char32_t>(u1 - 0xDC00U);
            const auto codePoint = static_cast<char32_t>(0x10000U + (high << 10) + low);
            const auto result = Char{codePoint};
            if (!result.isValidUnicode()) {
                throwEncodingError("Invalid Unicode character", index + 2);
            }
            position = index + 2;
            return result;
        }
        if (u0 >= 0xDC00U && u0 <= 0xDFFFU) {
            // Lone low surrogate.
            throwEncodingError("Invalid surrogate", index + 1);
        }
        const auto result = Char{static_cast<char32_t>(u0)};
        if (!result.isValidUnicode()) {
            throwEncodingError("Invalid Unicode character", index + 1);
        }
        position = index + 1;
        return result;
    }

    [[nodiscard]] auto decodeChar(std::size_t &position) const -> Char {
        return decodeChar(_buffer, position);
    }

    /// Skip a UTF-16 character in the buffer and advance the position.
    /// @param buffer The UTF-16 buffer.
    /// @param position The read position.
    /// @throws Error if there is an encoding error in the data.
    static void skipChar(std::span<T> buffer, std::size_t &position) {
        if (position >= buffer.size()) {
            return;
        }
        const auto index = position;
        const auto u0 = static_cast<std::uint16_t>(buffer[index]);
        if (u0 >= 0xD800U && u0 <= 0xDBFFU) {
            if (index + 1 >= buffer.size()) {
                throwEncodingError("Unexpected end of the data", buffer.size());
            }
            const auto u1 = static_cast<std::uint16_t>(buffer[index + 1]);
            if (u1 < 0xDC00U || u1 > 0xDFFFU) {
                throwEncodingError("Invalid surrogate pair", index);
            }
            position = index + 2;
            return;
        }
        if (u0 >= 0xDC00U && u0 <= 0xDFFFU) {
            throwEncodingError("Invalid surrogate", index);
        }
        position = index + 1;
    }

private:
    std::span<T> _buffer;
};


U16Decoder(const std::u16string&) -> U16Decoder<const char16_t>;
U16Decoder(std::u16string_view) -> U16Decoder<const char16_t>;


}
