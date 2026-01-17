// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include "Flags.hpp"
#include "Input.hpp"
#include "Input16.hpp"
#include "Input16ForView.hpp"
#include "Input32.hpp"
#include "Input32ForView.hpp"
#include "Match.hpp"
#include "Match16.hpp"
#include "Match16View.hpp"
#include "Match32.hpp"
#include "Match32View.hpp"
#include "MatchView.hpp"
#include "Settings.hpp"

#include "impl/Definitions.hpp"
#include "impl/engine/Engine.hpp"

#include <memory>


namespace erbsland::re {


class RegEx;
/// A shared pointer to a compiled regular expression.
using RegExPtr = std::shared_ptr<RegEx>;
/// A shared pointer to an immutable compiled regular expression.
using ConstRegExPtr = std::shared_ptr<const RegEx>;
namespace diagnostics {
    class Assembler;
    class Disassembler;
}


/// A regular expression.
class RegEx final : public std::enable_shared_from_this<RegEx> {
    friend class diagnostics::Disassembler;
    friend class diagnostics::Assembler;

public:
    using ReplaceFn = std::function<String(MatchViewPtr)>;

public:
    /// Compile a regular expression.
    ///
    /// The default behavior is:
    /// - `^` and `$` only match at the beginning and end of the text. Change it with `Flag::Multiline`.
    /// - The text is matches case-sensitive. Change it with `Flag::IgnoreCase`.
    /// - `\\d`, `\\w` and `\\s` match the full Unicode ranges. Change it with `Flag::Ascii`.
    /// - `.` does not match line-break characters. Change it with `Flag::DotAll`.
    ///
    /// @param pattern The regular expression pattern.
    /// @param flags The initial flags for the regular expression.
    /// @param settings The settings for compiling the regular expression and for the resulting engine.
    /// @return A shared pointer to the compiled regular expression.
    /// @throws Error If the pattern is invalid.
    ///
    [[nodiscard]] static auto compile(
        StringView pattern,
        Flags flags = {},
        Settings settings = {}) -> RegExPtr;

    // defaults
    ~RegEx() = default;
    RegEx(const RegEx &) = default;
    RegEx(RegEx &&) = default;
    auto operator=(const RegEx &) -> RegEx& = default;
    auto operator=(RegEx &&) -> RegEx& = default;

public:
    /// Try to match this regular expression at the start of the given string view.
    ///
    /// @warning If you like to access the content of the capture groups, the underlying string *must* be valid
    /// for the duration of the match *and* while reading the contents of the capture groups.
    /// Use `match` if you like to keep copies of the result in the match.
    ///
    /// @param view The string view to match against. Must be valid for the duration of the match.
    /// @return A match result or nullptr if there was no match.
    [[nodiscard]] auto matchView(StringView view) const -> MatchViewPtr;

    /// Try to match this regular expression at the start of the given UTF-16 string view.
    [[nodiscard]] auto matchView(std::u16string_view view) const -> Match16ViewPtr;

    /// Try to match this regular expression at the start of the given UTF-32 string view.
    [[nodiscard]] auto matchView(std::u32string_view view) const -> Match32ViewPtr;

    /// Try to match this regular expression at the start of the given string.
    ///
    /// @note This method creates a copy of the captured matching string. Use `matchView` for a more memory-efficient
    /// variant that only stores references to the original string.
    ///
    /// @param str The string to match against.
    /// @return A match result or nullptr if there was no match.
    [[nodiscard]] auto match(const String &str) const -> MatchPtr;

    /// Try to match this regular expression at the start of the given UTF-16 string.
    [[nodiscard]] auto match(const std::u16string &str) const -> Match16Ptr;

    /// Try to match this regular expression at the start of the given UTF-32 string.
    [[nodiscard]] auto match(const std::u32string &str) const -> Match32Ptr;

    /// Try to match this regular expression at the start of the given input.
    ///
    /// @param input Your custom input object.
    /// @return A match result or nullptr if there was no match.
    [[nodiscard]] auto match(const InputPtr &input) const -> MatchPtr;

    /// Try to match this regular expression at the start of the given UTF-16 input.
    [[nodiscard]] auto match(const Input16Ptr &input) const -> Match16Ptr;

    /// Try to match this regular expression at the start of the given UTF-32 input.
    [[nodiscard]] auto match(const Input32Ptr &input) const -> Match32Ptr;

    /// Try to match this regular expression for the full given string view.
    ///
    /// @warning If you like to access the content of the capture groups, the underlying string *must* be valid
    /// for the duration of the match *and* while reading the contents of the capture groups.
    /// Use `fullMatch` if you like to keep copies of the result in the match.
    ///
    /// @param str The string view to match against. Must be valid for the duration of the match.
    /// @return A match result or nullptr if there was no match.
    [[nodiscard]] auto fullMatchView(const StringView &str) const -> MatchViewPtr;

    /// Try to match this regular expression for the full given UTF-16 string view.
    [[nodiscard]] auto fullMatchView(const std::u16string_view &str) const -> Match16ViewPtr;

    /// Try to match this regular expression for the full given UTF-32 string view.
    [[nodiscard]] auto fullMatchView(const std::u32string_view &str) const -> Match32ViewPtr;

    /// Try to match this regular expression for the full given string.
    ///
    /// @note This method creates a copy of the captured matching string. Use `matchView` for a more memory-efficient
    /// variant that only stores references to the original string.
    ///
    /// @param str The string to match against.
    /// @return A match result or nullptr if there was no match.
    [[nodiscard]] auto fullMatch(const String &str) const -> MatchPtr;

    /// Try to match this regular expression for the full given UTF-16 string.
    [[nodiscard]] auto fullMatch(const std::u16string &str) const -> Match16Ptr;

    /// Try to match this regular expression for the full given UTF-32 string.
    [[nodiscard]] auto fullMatch(const std::u32string &str) const -> Match32Ptr;

    /// Try to match this regular expression for the full input.
    ///
    /// The regular expression must match the full input from start to end to be successful.
    ///
    /// @param input Your custom input object.
    /// @return A match result or nullptr if there was no match.
    [[nodiscard]] auto fullMatch(const InputPtr &input) const -> MatchPtr;

    /// Try to match this regular expression for the full given UTF-16 input.
    [[nodiscard]] auto fullMatch(const Input16Ptr &input) const -> Match16Ptr;

    /// Try to match this regular expression for the full given UTF-32 input.
    [[nodiscard]] auto fullMatch(const Input32Ptr &input) const -> Match32Ptr;


    /// Find the first match of this regular expression in the given string view.
    ///
    /// @warning If you like to access the content of the capture groups, the underlying string *must* be valid
    /// for the duration of the match *and* while reading the contents of the capture groups.
    /// Use `findFirst` if you like to keep copies of the result in the match.
    ///
    /// @param view The string view to search. Must be valid for the duration of the match.
    /// @return A match result or nullptr if there was no match.
    [[nodiscard]] auto findFirstView(StringView view) const -> MatchViewPtr;

    /// Find the first match of this regular expression in the given UTF-16 string view.
    [[nodiscard]] auto findFirstView(std::u16string_view view) const -> Match16ViewPtr;

    /// Find the first match of this regular expression in the given UTF-32 string view.
    [[nodiscard]] auto findFirstView(std::u32string_view view) const -> Match32ViewPtr;

    /// Find the first match of this regular expression in the given string.
    ///
    /// @note This method creates a copy of the captured matching string. Use `findFirstInView` for a more
    /// memory-efficient variant that only stores references to the original string.
    ///
    /// @param str The string to search.
    /// @return A match result or nullptr if there was no match.
    [[nodiscard]] auto findFirst(const String &str) const -> MatchPtr;

    /// Find the first match of this regular expression in the given UTF-16 string.
    [[nodiscard]] auto findFirst(const std::u16string &str) const -> Match16Ptr;

    /// Find the first match of this regular expression in the given UTF-32 string.
    [[nodiscard]] auto findFirst(const std::u32string &str) const -> Match32Ptr;

    /// Find the first match of this regular expression in the given input.
    ///
    /// @param input Your custom input object.
    /// @return A match result or nullptr if there was no match.
    [[nodiscard]] auto findFirst(const InputPtr &input) const -> MatchPtr;

    /// Find the first match of this regular expression in the given UTF-16 input.
    [[nodiscard]] auto findFirst(const Input16Ptr &input) const -> Match16Ptr;

    /// Find the first match of this regular expression in the given UTF-32 input.
    [[nodiscard]] auto findFirst(const Input32Ptr &input) const -> Match32Ptr;

    /// Find all matches of this regular expression in the given string view.
    ///
    /// @warning If you like to access the content of the capture groups, the underlying string *must* be valid
    /// for the duration of the match *and* while reading the contents of the capture groups.
    /// Use `findAll` if you like to keep copies of the result in the match.
    ///
    /// @param view The string view to search. Must be valid for the duration of the match.
    /// @return A generator that yields all matches.
    [[nodiscard]] auto findAllView(StringView view) const -> MatchViewGenerator;

    /// Find all matches of this regular expression in the given UTF-16 string view.
    [[nodiscard]] auto findAllView(std::u16string_view view) const -> Match16ViewGenerator;

    /// Find all matches of this regular expression in the given UTF-32 string view.
    [[nodiscard]] auto findAllView(std::u32string_view view) const -> Match32ViewGenerator;

    /// Find all matches of this regular expression in the given string.
    ///
    /// @note This method creates a copy of the captured matching string. Use `findAllInView` for a more
    /// memory-efficient variant that only stores references to the original string.
    ///
    /// @param str The string to search.
    /// @return A generator that yields all matches.
    [[nodiscard]] auto findAll(const String &str) const -> MatchGenerator;

    /// Find all matches of this regular expression in the given UTF-16 string.
    [[nodiscard]] auto findAll(const std::u16string &str) const -> Match16Generator;

    /// Find all matches of this regular expression in the given UTF-32 string.
    [[nodiscard]] auto findAll(const std::u32string &str) const -> Match32Generator;

    /// Find all matches of this regular expression in the given input.
    ///
    /// @param input Your custom input object.
    /// @return A generator that yields all matches.
    [[nodiscard]] auto findAll(InputPtr input) const -> MatchGenerator;

    /// Find all matches of this regular expression in the given UTF-16 input.
    [[nodiscard]] auto findAll(Input16Ptr input) const -> Match16Generator;

    /// Find all matches of this regular expression in the given UTF-32 input.
    [[nodiscard]] auto findAll(Input32Ptr input) const -> Match32Generator;

    /// Collect all matches of this regular expression in the given string view into a vector.
    ///
    /// @warning If you like to access the content of the capture groups, the underlying string *must* be valid
    /// for the duration of the match *and* while reading the contents of the capture groups.
    /// Use `collectAll` if you like to keep copies of the result in the match.
    ///
    /// @param view The string view to search. Must be valid for the duration of the match.
    /// @return A vector containing all matches.
    [[nodiscard]] auto collectAllView(StringView view) const -> MatchViewList;

    /// Collect all matches of this regular expression in the given UTF-16 string view into a vector.
    [[nodiscard]] auto collectAllView(std::u16string_view view) const -> Match16ViewList;

    /// Collect all matches of this regular expression in the given UTF-32 string view into a vector.
    [[nodiscard]] auto collectAllView(std::u32string_view view) const -> Match32ViewList;

    /// Collect all matches of this regular expression in the given string into a vector.
    ///
    /// @note This method creates a copy of the captured matching string. Use `collectAllInView` for a more
    /// memory-efficient variant that only stores references to the original string.
    ///
    /// @param str The string to search.
    /// @return A vector containing all matches.
    [[nodiscard]] auto collectAll(const String &str) const -> MatchList;

    /// Collect all matches of this regular expression in the given UTF-16 string into a vector.
    [[nodiscard]] auto collectAll(const std::u16string &str) const -> Match16List;

    /// Collect all matches of this regular expression in the given UTF-32 string into a vector.
    [[nodiscard]] auto collectAll(const std::u32string &str) const -> Match32List;

    /// Collect all matches of this regular expression in the given input into a vector.
    ///
    /// @param input Your custom input object.
    /// @return A vector containing all matches.
    [[nodiscard]] auto collectAll(const InputPtr &input) const -> MatchList;

    /// Collect all matches of this regular expression in the given UTF-16 input into a vector.
    [[nodiscard]] auto collectAll(const Input16Ptr &input) const -> Match16List;

    /// Collect all matches of this regular expression in the given UTF-32 input into a vector.
    [[nodiscard]] auto collectAll(const Input32Ptr &input) const -> Match32List;

    /// Replace all matches of this regular expression in the given string view with the replacement string.
    ///
    /// Use `{n}` to refer to captured group contents in the replacement string, where `n` stands for a decimal
    /// number referring to the captured group. Use `{0}` to refer to the entire match.
    /// Use `{name}` to refer to captured group contents by name in the replacement string.
    /// To use `{` or `}` in the replacement text, escape them by doubling them `{{` and `}}`.
    ///
    /// @param view The string view to search and replace in.
    /// @param replacementExpression The replacement expression.
    /// @return A new string with all matches replaced.
    /// @throws Error if the replacement string contains invalid group references.
    [[nodiscard]] auto replaceAll(StringView view, StringView replacementExpression) const -> String;

    /// Replace all matches of this regular expression with the result of the given replacement function.
    ///
    /// @param view The string view to search and replace in.
    /// @param replaceFn The replacement function. It must take one parameter with the match (never nullptr) and
    ///     return the replacement string. Throwing an exception is this function is fine, it will safely
    ///     terminate the replacement process and pass the exception to the caller.
    /// @return A new string with all matches replaced.
    [[nodiscard]] auto replaceAll(StringView view, const ReplaceFn &replaceFn) const -> String;

    /// Escape text to use it as literal text in a regular expression.
    /// @param text The text to escape.
    /// @return The escaped text.
    [[nodiscard]] static auto escapeText(StringView text) noexcept -> String;

private: // internal API
    struct PrivateTag {};
    [[nodiscard]] auto engine() const noexcept -> const impl::ConstEnginePtr&;

public:
    /// @internal
    /// Create a new instance of the RegEx object.
    explicit RegEx(impl::ConstEnginePtr engine, PrivateTag) noexcept;

private:
    impl::ConstEnginePtr _engine; ///< The compiled regular expression engine.
};


}

