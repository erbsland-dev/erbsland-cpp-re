// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0
#pragma once


#include <string>


namespace erbsland::re {


// required forward declaration.
namespace impl {
template<typename T>
requires (std::is_integral_v<T> && sizeof(T) == 1)
class U8Decoder;
}


/// The std library string class to use for this library.
/// Can be either `std::string` or `std::u8string`.
#ifndef ERBSLAND_RE_USE_U8STRING
using String = std::string;
using StringView = std::string_view;
using StringDecoder = impl::U8Decoder<const char>;
// this macro is used in unittests to create string literals that work for both configurations.
#define ERBSLAND_RE_STRING_LITERAL(literal) literal
#define ERBSLAND_RE_CHAR_LITERAL(literal) literal
#else
using String = std::u8string;
using StringView = std::u8string_view;
using StringDecoder = impl::U8Decoder<const char8_t>;
// this macro is used in unittests to create string literals that work for both configurations.
#define ERBSLAND_RE_STRING_LITERAL(literal) u8 ## literal
#define ERBSLAND_RE_CHAR_LITERAL(literal) u8 ## literal
#endif


}


// Allow disabling the short namespace if it causes conflicts.
#ifndef ERBSLAND_NO_SHORT_NAMESPACE
#ifdef ERBSLAND_SHORT_NAMESPACE
namespace ERBSLAND_SHORT_NAMESPACE = erbsland;
#else
namespace el = erbsland;
#endif
#endif

