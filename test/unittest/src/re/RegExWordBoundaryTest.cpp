// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "RegExBase.hpp"

#include <erbsland/re/impl/utilities/StringHelper.hpp>
#include <erbsland/unittest/FileHelper.hpp>


using namespace el::re;
using namespace el::unittest::fh;


TESTED_TARGETS(RegEx) TAGS(Api)
class RegExWordBoundaryTest final : public UNITTEST_SUBCLASS(RegExBase) {
    static auto countFindAllView(const RegEx &re, const String &text) -> std::size_t {
        std::size_t count = 0;
        for (const auto &match : re.findAllView(text)) {
            static_cast<void>(match);
            count += 1;
        }
        return count;
    }

    static auto makeRepeatedWords(const std::size_t wordCount) -> String {
        auto text = String{};
        text.reserve(wordCount * 5);
        for (std::size_t i = 0; i < wordCount; ++i) {
            text.append(EL_STR("word"));
            text.append(EL_STR(" "));
        }
        return text;
    }

public:
    TESTED_TARGETS(findFirst)
    void testFindFirstWordBoundariesInShortText() {
        requireCompile(EL_STR(R"(\b)"));
        WITH_CONTEXT(requireFindFirstNoCaptures(EL_STR("ab cd"), 0, EL_STR("")));

        requireCompile(EL_STR(R"(\B)"));
        WITH_CONTEXT(requireFindFirstNoCaptures(EL_STR("ab cd"), 1, EL_STR("")));
    }

    TESTED_TARGETS(findAll)
    void testFindAllWordBoundariesInShortText() {
        requireCompile(EL_STR(R"(\b)"));
        WITH_CONTEXT(requireFindAll(EL_STR("ab cd")));
        const auto expectedWordBoundaryLines = Lines{
            "Match 01:",
            "00: 0000-0000 ''",
            "Match 02:",
            "00: 0002-0002 ''",
            "Match 03:",
            "00: 0003-0003 ''",
            "Match 04:",
            "00: 0005-0005 ''",
        };
        WITH_CONTEXT(requireLines(matchLines, expectedWordBoundaryLines));

        requireCompile(EL_STR(R"(\B)"));
        WITH_CONTEXT(requireFindAll(EL_STR("ab cd")));
        const auto expectedNonWordBoundaryLines = Lines{
            "Match 01:",
            "00: 0001-0001 ''",
            "Match 02:",
            "00: 0004-0004 ''",
        };
        WITH_CONTEXT(requireLines(matchLines, expectedNonWordBoundaryLines));
    }

    TESTED_TARGETS(findAll)
    void testFindAllWordsInLongSyntheticText() {
        const auto text = makeRepeatedWords(10000);

        requireCompile(EL_STR(R"(\w+)"));
        const auto wordCountByW = countFindAllView(*regex, text);
        REQUIRE_EQUAL(wordCountByW, 10000);

        requireCompile(EL_STR(R"(\b\w+\b)"));
        const auto wordCountByBoundaries = countFindAllView(*regex, text);
        REQUIRE_EQUAL(wordCountByBoundaries, 10000);
    }
};
