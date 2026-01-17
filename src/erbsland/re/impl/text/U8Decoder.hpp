// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "Char.hpp"

#include "../../Error.hpp"

#include "../utilities/HashHelper.hpp"

#include <cstdint>
#include <format>
#include <span>
#include <string>


namespace erbsland::re::impl {


/// A safe and reliable UTF-8 decoder.
template<typename T>
requires (std::is_integral_v<T> && sizeof(T) == 1)
class U8Decoder final {
public:
    constexpr explicit U8Decoder(const std::span<T> buffer)
        : _buffer{buffer} {
    }
    constexpr explicit U8Decoder(const std::basic_string<std::remove_const_t<T>> &text)
        : _buffer{std::span<T>(text.data(), text.size())} {
    }
    constexpr explicit U8Decoder(const std::basic_string_view<std::remove_const_t<T>> text)
        : _buffer{std::span<T>(text.data(), text.size())} {
    }

    // prevent assign and copy
    U8Decoder(const U8Decoder &) = delete;
    U8Decoder(U8Decoder &&) = delete;
    auto operator=(const U8Decoder &) -> U8Decoder & = delete;
    auto operator=(U8Decoder &&) -> U8Decoder & = delete;

public: // Accessor
    /// Access the buffer.
    [[nodiscard]] auto buffer() const noexcept -> const std::span<T>& {
        return _buffer;
    }

public:
    /// Decode all characters using a custom function.
    /// @throws Error If the buffer contains an encoding error.
    template<typename Function> requires std::invocable<Function, Char>
    void decodeAll(Function &&decodeFn) const {
        std::size_t position = 0;
        while (position < _buffer.size()) {
            decodeFn(decodeChar(_buffer, position));
        }
    }

    /// Count all characters in the buffer.
    /// @throws Error If the buffer contains an encoding error.
    [[nodiscard]] auto countAll() const -> std::size_t {
        if (_buffer.empty()) {
            return 0;
        }
        std::size_t count = 0;
        std::size_t position = 0;
        while (position < _buffer.size()) {
            skipChar(_buffer, position);
            count += 1;
        }
        return count;
    }

    /// Verify the encoding in the buffer.
    [[nodiscard]] auto verify() const noexcept -> bool {
        try {
            decodeAll([](const Char&) -> void {});
            return true;
        } catch (const Error&) {
            return false;
        }
    }

    /// Convert a string into a test or error string.
    [[nodiscard]] auto toSafeString(
        const std::size_t maxLength = std::numeric_limits<std::size_t>::max()) const noexcept -> std::string {

        if (_buffer.empty()) {
            return {};
        }
        std::string result;
        result.reserve(_buffer.size());
        std::size_t position = 0;
        std::size_t count = 0;
        while (position < _buffer.size() && count < maxLength) {
            const auto character = decodeChar(_buffer, position);
            character.appendToSafeString(result);
            count += 1;
        }
        return result;
    }

    /// Create a hash for a case-folded string.
    [[nodiscard]] auto caseFoldedHash() const noexcept -> std::size_t {
        std::size_t hash = 0;
        decodeAll([&hash](const Char character) -> void {
            hash = combineHash(hash, std::hash<char32_t>{}(character.toCaseFolded().raw()));
        });
        return hash;
    }

    /// Case-folded comparison.
    [[nodiscard]] auto compareCaseFolded(const std::span<T> other) const noexcept -> std::strong_ordering {
        std::size_t thisIndex = 0;
        std::size_t otherIndex = 0;
        while (thisIndex < _buffer.size() && otherIndex < other.size()) {
            auto thisChar = decodeChar(_buffer, thisIndex);
            auto otherChar = decodeChar(other, otherIndex);
            const auto result = thisChar.compare(otherChar, true);
            if (result != std::strong_ordering::equal) {
                return result;
            }
        }
        if (thisIndex < _buffer.size()) {
            return std::strong_ordering::less;
        }
        if (otherIndex < other.size()) {
            return std::strong_ordering::greater;
        }
        return std::strong_ordering::equal;
    }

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

    /// Decode a single UTF-8 character in the buffer and advance the position.
    /// @param buffer The byte buffer to decode.
    /// @param position The read position that is advanced after a successful read.
    /// @throws Error if there is an encoding error in the data.
    ///     The position is only advanced when a character is successfully read.
    [[nodiscard]] static auto decodeChar(std::span<T> buffer, std::size_t &position) -> Char {
        if (position >= buffer.size()) {
            return Char{0U};
        }
        auto index = position;
        auto c = static_cast<std::uint8_t>(buffer[index]);
        index += 1;
        if (c < 0x80U) { // 7-bit ASCII?
            const auto result = Char{static_cast<char32_t>(c)};
            position = index;
            return result;
        }
        std::size_t cSize = 0;
        char32_t unicodeValue{};
        if ((c & 0b11100000U) == 0b11000000U && c >= 0b11000010U) {
            cSize = 2; // 2-byte sequence
            unicodeValue = static_cast<char32_t>(c & 0b00011111U);
        } else if ((c & 0b11110000U) == 0b11100000U) {
            cSize = 3; // 3-byte sequence
            unicodeValue = static_cast<char32_t>(c & 0b00001111U);
        } else if ((c & 0b11111000U) == 0b11110000U && c < 0b11110101U) {
            cSize = 4; // 4-byte sequence
            unicodeValue = static_cast<char32_t>(c & 0b00000111U);
        } else {
            throwEncodingError("Invalid or out-of-range start byte sequence", index);
        }
        for (std::size_t i = 1; i < cSize; ++i) {
            if (index >= buffer.size()) {
                throwEncodingError("Unexpected end of the data", buffer.size());
            }
            c = static_cast<std::uint8_t>(buffer[index]);
            index += 1;
            if ((c & 0b11000000U) != 0b10000000U) {
                throwEncodingError("Unexpected continuation byte", index);
            }
            unicodeValue <<= 6;
            unicodeValue |= static_cast<char32_t>(c & 0b00111111U);
        }
        if ((cSize == 3 && unicodeValue < 0x800) || (cSize == 4 && unicodeValue < 0x10000)) {
            throwEncodingError("Overlong encoding", index);
        }
        const auto result = Char{unicodeValue};
        if (!result.isValidUnicode()) {
            throwEncodingError("Invalid Unicode character", index);
        }
        position = index;
        return result;
    }
    [[nodiscard]] auto decodeChar(std::size_t &position) const -> Char {
        return decodeChar(_buffer, position);
    }

    /// Skip a UTF-8 character in the buffer and advance the position.
    ///
    /// This method is faster than `decodeChar` but does not detect all encoding errors.
    ///
    /// @param buffer The byte buffer to decode.
    /// @param position The read position that is advanced after a successful read.
    /// @throws Error if there is an encoding error in the data. The position is
    ///     only advanced when a character is successfully read.
    ///
    static void skipChar(std::span<T> buffer, std::size_t &position) {
        if (position >= buffer.size()) {
            return;
        }
        auto index = position;
        auto c = static_cast<std::uint8_t>(buffer[index]);
        index += 1;
        if (c < 0x80U) { // 7-bit ASCII?
            position = index;
            return;
        }
        std::size_t cSize = 0;
        if ((c & 0b11100000U) == 0b11000000U && c >= 0b11000010U) {
            cSize = 2; // 2-byte sequence
        } else if ((c & 0b11110000U) == 0b11100000U) {
            cSize = 3; // 3-byte sequence
        } else if ((c & 0b11111000U) == 0b11110000U && c < 0b11110101U) {
            cSize = 4; // 4-byte sequence
        }
        if (cSize < 2) {
            throwEncodingError("Invalid or out-of-range start byte sequence", index);
        }
        for (std::size_t i = 1; i < cSize; ++i) {
            if (index >= buffer.size()) {
                throwEncodingError("Unexpected end of the data", buffer.size());
            }
            c = static_cast<std::uint8_t>(buffer[index]);
            index += 1;
            if ((c & 0b11000000U) != 0b10000000U) {
                throwEncodingError("Unexpected continuation byte", index);
            }
        }
        position = index;
    }

private:
    std::span<T> _buffer;
};


U8Decoder(const std::string&) -> U8Decoder<const char>;
U8Decoder(std::string_view) -> U8Decoder<const char>;
U8Decoder(const std::u8string&) -> U8Decoder<const char8_t>;
U8Decoder(std::u8string_view) -> U8Decoder<const char8_t>;


[[nodiscard]] inline auto toSafeString(
    const std::string_view &text,
    const std::size_t maxLength = 200U) noexcept -> std::string {

    return U8Decoder{text}.toSafeString(maxLength);
}
[[nodiscard]] inline auto toSafeString(
    const std::u8string_view &text,
    const std::size_t maxLength = 200U) noexcept -> std::string {

    return U8Decoder{text}.toSafeString(maxLength);
}


}

