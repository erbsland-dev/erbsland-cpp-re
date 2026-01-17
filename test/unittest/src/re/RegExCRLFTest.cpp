// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"


using namespace el::re;


TESTED_TARGETS(RegEx) TAGS(Api Newlines)
class RegExCRLFTest final : public UNITTEST_SUBCLASS(RegExBase) {
public:

    void testFoldingMatch() {
        // Test that \r\n is matched by \n in the pattern when Flag::CRLF is set.
        WITH_CONTEXT(requireCompile(EL_STR("\n"), Flags{Flag::CRLF}));

        WITH_CONTEXT(requireMatch(EL_STR("\r\n")));
        // Range should be 0-2 because \r\n is 2 bytes.
        // Even though it is folded to \n, the original bytes are preserved in capture groups.
        // RegExBase::createGroupLines uses toSafeString, which escapes \r and \n.
        const auto expectedGroups = std::vector<std::string>{
            "00: 0000-0002 '\\u000D\\u000A'",
        };
        WITH_CONTEXT(requireGroups(expectedGroups));
    }

    void testNoFoldingWithoutFlag() {
        // Test that \r\n is NOT matched by \n in the pattern when Flag::CRLF is NOT set.
        WITH_CONTEXT(requireCompile(EL_STR("\n"), Flags{}));

        WITH_CONTEXT(requireNoMatch(EL_STR("\r\n")));
    }

    void testPreserveLoneCR() {
        // Test that a lone \r is NOT folded.
        WITH_CONTEXT(requireCompile(EL_STR("\r"), Flags{Flag::CRLF}));
        WITH_CONTEXT(requireMatch(EL_STR("\r")));
        
        const auto expectedGroups = std::vector<std::string>{
            "00: 0000-0001 '\\u000D'",
        };
        WITH_CONTEXT(requireGroups(expectedGroups));

        WITH_CONTEXT(requireCompile(EL_STR("\n"), Flags{Flag::CRLF}));
        WITH_CONTEXT(requireNoMatch(EL_STR("\r")));
    }

    void testMultipleFolding() {
        WITH_CONTEXT(requireCompile(EL_STR("a\nb\nc"), Flags{Flag::CRLF}));

        WITH_CONTEXT(requireMatch(EL_STR("a\r\nb\nc")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0006 'a\\u000D\\u000Ab\\u000Ac'",
        }));

        WITH_CONTEXT(requireMatch(EL_STR("a\nb\r\nc")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0006 'a\\u000Ab\\u000D\\u000Ac'",
        }));

        WITH_CONTEXT(requireMatch(EL_STR("a\r\nb\r\nc")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0007 'a\\u000D\\u000Ab\\u000D\\u000Ac'",
        }));
    }

    void testDotMatchesCRLF() {
        // When CRLF is folded to \n, the dot operator behavior depends on DotAll.
        // By default, dot does not match \n.
        WITH_CONTEXT(requireCompile(EL_STR("."), Flags{Flag::CRLF}));
        WITH_CONTEXT(requireNoMatch(EL_STR("\r\n")));

        // With DotAll, dot matches \n, so it should match the folded \r\n.
        WITH_CONTEXT(requireCompile(EL_STR("."), Flags{Flag::CRLF, Flag::DotAll}));
        WITH_CONTEXT(requireMatch(EL_STR("\r\n")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0002 '\\u000D\\u000A'",
        }));
    }

    void testFoldingInCaptureGroups() {
        // Test capture without folding
        WITH_CONTEXT(requireCompile(EL_STR("(a)"), Flags{}));
        WITH_CONTEXT(requireMatch(EL_STR("a")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0001 'a'",
            "01: 0000-0001 'a'",
        }));

        // Very simple capture with folding
        WITH_CONTEXT(requireCompile(EL_STR("(\n)"), Flags{Flag::CRLF}));
        WITH_CONTEXT(requireMatch(EL_STR("\r\n")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0002 '\\u000D\\u000A'",
            "01: 0000-0002 '\\u000D\\u000A'",
        }));

        // Test with single group around the folded character
        WITH_CONTEXT(requireCompile(EL_STR("a(\n)b"), Flags{Flag::CRLF}));
        WITH_CONTEXT(requireMatch(EL_STR("a\r\nb")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0004 'a\\u000D\\u000Ab'",
            "01: 0001-0003 '\\u000D\\u000A'",
        }));

        // Test with multiple groups
        WITH_CONTEXT(requireCompile(EL_STR("(a)\n(b)"), Flags{Flag::CRLF}));
        WITH_CONTEXT(requireMatch(EL_STR("a\r\nb")));
        WITH_CONTEXT(requireGroups({
            "00: 0000-0004 'a\\u000D\\u000Ab'",
            "01: 0000-0001 'a'",
            "02: 0003-0004 'b'",
        }));
    }

    void testAnchorsWithCRLF() {
        // Multiline mode: ^ and $ match around \n.
        // With CRLF folding, they should match around \r\n.
        WITH_CONTEXT(requireCompile(EL_STR("^abc$"), Flags{Flag::Multiline, Flag::CRLF}));

        WITH_CONTEXT(requireMatch(EL_STR("abc")));
        WITH_CONTEXT(requireFindFirst(EL_STR("\r\nabc\r\n")));
        WITH_CONTEXT(requireGroups({
            "00: 0002-0005 'abc'",
        }));
    }

    void testLiteralCRLF() {
        WITH_CONTEXT(requireCompile(EL_STR("\r\n"), Flags{Flag::CRLF}));
        WITH_CONTEXT(requireNoMatch(EL_STR("\r\n")));
    }
};
