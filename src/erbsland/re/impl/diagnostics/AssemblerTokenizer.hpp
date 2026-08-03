// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "AssemblerToken.hpp"
#include "DataSection.hpp"
#include "OperationData.hpp"

#include "../Limits.hpp"
#include "../text/U8Decoder.hpp"

#include <set>
#include <string_view>

namespace erbsland::re::impl {

/// A simple tokenizer to safely read assembly code.
class AssemblerTokenizer {
public:
    /// The maximum length of keywords, identifiers, and labels.
    constexpr static std::size_t maxIdentifierLength = 16U;

public:
    explicit constexpr AssemblerTokenizer(const std::string_view &line) noexcept : _decoder{line} {}

    // disable assign and copy
    ~AssemblerTokenizer() = default;
    AssemblerTokenizer(const AssemblerTokenizer &) = delete;
    AssemblerTokenizer(AssemblerTokenizer &&) = delete;
    auto operator=(const AssemblerTokenizer &) -> AssemblerTokenizer & = delete;
    auto operator=(AssemblerTokenizer &&) -> AssemblerTokenizer & = delete;

public:
    /// Return all tokens for the given line.
    [[nodiscard]] auto tokens() -> AssemblerTokens {
        ERBSLAND_RE_REQUIRE_DEBUG(_readPos == 0, "Don't call 'tokens()' twice");
        if (_decoder.buffer().empty()) {
            return {};
        }
        readNextSkipSpacing();
        while (!_character.isEndOfData()) {
            auto token = nextToken();
            if (token.type() != AssemblerToken::Comment) {
                _tokens.emplace_back(std::move(token));
            }
        }
        return std::move(_tokens);
    }

private: // char-level
    void readNext() {
        if (_column >= limits::maximumAssemblerLineLength) {
            throwError("Line too long");
        }
        _column += 1;
        _character = _decoder.decodeChar(_readPos);
    }

    void skipSpacing() {
        while (_character.isSpacing()) {
            readNext();
        }
    }

    void readNextSkipSpacing() {
        readNext();
        skipSpacing();
    }

    [[nodiscard]] auto isValidTokenEnd() const noexcept -> bool {
        return _character.isEndOfData() || _character.isSpacing() || _character == U';' || _character == U',' ||
            _character == U'-';
    }

    void requireValidTokenEnd() {
        if (!isValidTokenEnd()) {
            throwError("Unexpected character");
        }
    }

    [[noreturn]] void throwError(
        const std::string_view message, const std::size_t offset = ErrorSupplements::cNoValue) const {

        throw Error{ErrorCategory::Assembler, message, {.column = (_column + offset)}};
    }

private: // token-level
    [[nodiscard]] auto createToken(const AssemblerToken::Type type, AssemblerToken::Value value) const
        -> AssemblerToken {
        return AssemblerToken{type, std::move(value), _tokenStartColumn};
    }

    [[nodiscard]] auto nextToken() -> AssemblerToken {
        _tokenStartColumn = _column;
        if (_character.isDigit()) {
            return readInteger();
        }
        if (_character == U'"') {
            return readText();
        }
        if (_character == U'\'') {
            return readCharacter();
        }
        if (_character.isLetter()) {
            return readKeywordOrLabel();
        }
        if (_character == U'%') {
            return readLabel();
        }
        if (_character == U'$') {
            return readOffset();
        }
        if (_character == U'&') {
            return readIdentifier();
        }
        if (_character == U'.') {
            return readCommand();
        }
        if (_character == U',') {
            readNextSkipSpacing();
            return createToken(AssemblerToken::Comma, 0U);
        }
        if (_character == U'-') {
            readNextSkipSpacing();
            return createToken(AssemblerToken::Minus, 0U);
        }
        if (_character == U';') {
            // skip the rest of the line but read every character to detect encoding errors.
            while (!_character.isEndOfData()) {
                readNext();
            }
            return createToken(AssemblerToken::Comment, std::string{});
        }
        throwError("Unexpected character");
    }

    [[nodiscard]] auto readInteger() -> AssemblerToken {
        std::string integerStr;
        while (_character.isDigit(NumberBase::Decimal)) {
            if (integerStr.size() >= std::numeric_limits<uint32_t>::digits10) {
                throwError("Integer too large");
            }
            _character.appendTo(integerStr);
            readNext();
        }
        requireValidTokenEnd();
        skipSpacing(); // skip any spacing to the next token.
        std::size_t convertPos = 0;
        const auto value = static_cast<uint32_t>(std::stoul(integerStr, &convertPos, 10));
        if (convertPos != integerStr.size()) {
            throwError("Invalid integer format"); // coverage: should never happen.
        }
        return createToken(AssemblerToken::Integer, value);
    }

    [[nodiscard]] auto readText() -> AssemblerToken {
        std::string text;
        readNext(); // consume `"`
        std::size_t offset = 0;
        while (_character != U'"') {
            if (text.size() > 2000U) {
                throwError("Text literal too long");
            }
            if (_character.isEndOfData()) {
                throwError("Unterminated text literal");
            }
            if (!_character.isSafeUnicode()) {
                throwError("Invalid character in text literal", offset);
            }
            if (_character == U'\\') {
                readNext();
                if (_character.isEndOfData()) {
                    throwError("Unterminated text literal");
                }
                // clang-format off
                switch (_character.raw()) {
                case U'n': text.push_back('\n'); break;
                case U'r': text.push_back('\r'); break;
                case U't': text.push_back('\t'); break;
                case U'\\': text.push_back('\\'); break;
                case U'\'': text.push_back('\''); break;
                case U'"': text.push_back('"'); break;
                default:
                    throwError("Invalid escape sequence", offset);
                }
                // clang-format on

                readNext(); // consume the escape character.
                offset += 1;
                continue;
            }
            _character.appendTo(text);
            readNext();
            offset += 1;
        }
        readNext();    // consume the ending `"`.
        requireValidTokenEnd();
        skipSpacing(); // skip any spacing to the next token.
        return createToken(AssemblerToken::Text, std::move(text));
    }

    [[nodiscard]] auto readCharacter() -> AssemblerToken {
        readNext(); // consume `'`
        Char character;
        while (_character != U'\'') {
            if (!character.isEndOfData()) {
                throwError("Character literal must have a single code-point");
            }
            if (_character.isEndOfData()) {
                throwError("Unterminated character literal");
            }
            if (!_character.isSafeUnicode()) {
                throwError("Invalid character in character literal");
            }
            if (_character == U'\\') {
                readNext();
                if (_character.isEndOfData()) {
                    throwError("Unterminated character literal");
                }
                switch (_character.raw()) {
                case U'n':
                    character = Char{U'\n'};
                    break;
                case U'r':
                    character = Char{U'\r'};
                    break;
                case U't':
                    character = Char{U'\t'};
                    break;
                case U'\\':
                    character = Char{U'\\'};
                    break;
                case U'\'':
                    character = Char{U'\''};
                    break;
                case U'"':
                    character = Char{U'"'};
                    break;
                default:
                    throwError("Invalid escape sequence");
                }
                readNext(); // consume the escape character.
                continue;
            }
            character = _character;
            readNext();
        }
        readNext(); // consume `'`
        requireValidTokenEnd();
        skipSpacing();
        return createToken(AssemblerToken::Char, static_cast<uint32_t>(character.raw()));
    }

    [[nodiscard]] auto readKeywordOrLabel() -> AssemblerToken {
        std::string keyword;
        while (_character.isLetter() || _character.isDigit(NumberBase::Decimal) || _character == U'_') {
            if (keyword.size() >= maxIdentifierLength) {
                throwError("Keyword or label too long");
            }
            _character.toLowerCase().appendTo(keyword);
            readNext();
        }
        if (_tokens.empty()) { // if we are at the start of the line, test for a label.
            const auto save = std::make_pair(_readPos, _character);
            if (_character.isSpacing()) {
                readNextSkipSpacing();
            }
            if (_character == U':') { // This is a label.
                readNext();           // consume that.
                skipSpacing();
                return createToken(AssemblerToken::Label, std::move(keyword));
            }
            std::tie(_readPos, _character) = save;
        }
        requireValidTokenEnd();
        skipSpacing(); // skip any spacing to the next token.
        if (keyword == "true") {
            return createToken(AssemblerToken::Boolean, true);
        }
        if (keyword == "false") {
            return createToken(AssemblerToken::Boolean, false);
        }
        if (keyword == "not") {
            return createToken(AssemblerToken::Modifier, OperationModifier::Negated);
        }
        if (keyword == "assert") {
            return createToken(AssemblerToken::Modifier, OperationModifier::Assert);
        }
        if (keyword == "ci") {
            return createToken(AssemblerToken::Modifier, OperationModifier::CaseInsensitive);
        }
        if (keyword == "skip") {
            return createToken(AssemblerToken::Modifier, OperationModifier::Skip);
        }
        if (keyword == "add") {
            return createToken(AssemblerToken::Modifier, OperationModifier::Add);
        }
        if (keyword == "start") {
            return createToken(AssemblerToken::Modifier, OperationModifier::Start);
        }
        if (keyword == "stop") {
            return createToken(AssemblerToken::Modifier, OperationModifier::Stop);
        }
        try {
            const auto operation = baseOperationForString(keyword);
            return createToken(AssemblerToken::Operation, operation);
        } catch (const std::out_of_range &) {
            throwError(std::format("Unknown keyword '{}'", keyword));
        }
    }

    [[nodiscard]] auto readLabel() -> AssemblerToken {
        readNext(); // consume `%`
        std::string label;
        if (_character.isEndOfData() || _character.isSpacing() || _character == U',') {
            throwError("Expected a label after '%'");
        }
        if (!_character.isLetter()) {
            throwError("Unexpected character after '%'. Expected a letter");
        }
        while (_character.isLetter() || _character.isDigit(NumberBase::Decimal) || _character == U'_') {
            if (label.size() >= maxIdentifierLength) {
                throwError("label too long");
            }
            _character.toLowerCase().appendTo(label);
            readNext();
        }
        requireValidTokenEnd();
        skipSpacing(); // skip any spacing to the next token.
        return createToken(AssemblerToken::Label, std::move(label));
    }

    [[nodiscard]] auto readOffset() -> AssemblerToken {
        readNext(); // consume `$`
        std::string offset;
        while (_character.isDigit(NumberBase::Hexadecimal)) {
            if (offset.size() >= 8) {
                throwError("Offset has too many digits");
            }
            _character.appendTo(offset);
            readNext();
        }
        if (offset.empty()) {
            throwError("Missing offset after '$'");
        }
        requireValidTokenEnd();
        skipSpacing(); // skip any spacing to the next token.
        std::size_t convertPos = 0;
        const auto value = static_cast<uint32_t>(std::stoul(offset, &convertPos, 16));
        if (convertPos != offset.size()) {
            throwError("Invalid offset format");
        }
        return createToken(AssemblerToken::Offset, value);
    }

    [[nodiscard]] auto readIdentifier() -> AssemblerToken {
        readNext(); // consume `&`
        std::string identifier;
        while (_character.isLetter() || _character.isDigit() || _character == U'_') {
            if (identifier.size() >= maxIdentifierLength) {
                throwError("identifier too long");
            }
            _character.appendTo(identifier);
            readNext();
        }
        if (identifier.empty()) {
            throwError("Missing identifier after '&'");
        }
        requireValidTokenEnd();
        skipSpacing(); // skip any spacing to the next token.
        return createToken(AssemblerToken::Identifier, std::move(identifier));
    }

    [[nodiscard]] auto readCommand() -> AssemblerToken {
        readNext(); // consume `.`
        std::string command;
        while (_character.isLetter()) {
            if (command.size() >= maxIdentifierLength) {
                throwError("command too long");
            }
            _character.appendTo(command);
            readNext();
        }
        if (command.empty()) {
            throwError("Missing command after '.'");
        }
        requireValidTokenEnd();
        skipSpacing();
        return createToken(AssemblerToken::Command, std::move(command));
    }

private:
    U8Decoder<const char> _decoder;
    std::size_t _column = 0;
    std::size_t _readPos = 0;
    std::size_t _tokenStartColumn = 0;
    Char _character{};
    AssemblerTokens _tokens;
};

}
