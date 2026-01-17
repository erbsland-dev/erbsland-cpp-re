// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "EngineBase.hpp"


TESTED_TARGETS(Engine) TAGS(Matching)
class EngineClassTest final : public UNITTEST_SUBCLASS(EngineBase) {
public:
    void testOneCharClass() {
        WITH_CONTEXT(assembleProgram({
            "           .section &class",
            "class1:    .class           ; starts a new class",
            "               .data 'a'    ; adds the range a-a to the class",
            "           .section &program",
            "           CLASS %class1",
            "end:       MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("a"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("abc"), 1));
        WITH_CONTEXT(requireNoMatch(EL_STR("")));
        WITH_CONTEXT(requireNoMatch(EL_STR("A")));
        WITH_CONTEXT(requireNoMatch(EL_STR("ä")));
        WITH_CONTEXT(requireNoMatch(EL_STR("Ä")));
        WITH_CONTEXT(requireNoMatch(EL_STR("z")));
        WITH_CONTEXT(requireNoMatch(EL_STR("😀")));
    }

    void testOneCiCharClass() {
        WITH_CONTEXT(assembleProgram({
            "           .section &class",
            "class1:    .class           ; starts a new class",
            "               .data 'a'    ; adds the range a-a to the class",
            "           .section &program",
            "           CI CLASS %class1 ; CI = Case Insensitive",
            "end:       MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("a"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("A"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("abc"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("ABC"), 1));
        WITH_CONTEXT(requireNoMatch(EL_STR("")));
        WITH_CONTEXT(requireNoMatch(EL_STR("z")));
        WITH_CONTEXT(requireNoMatch(EL_STR("Ä")));
        WITH_CONTEXT(requireNoMatch(EL_STR("😀")));
    }

    void testOneNotCharClass() {
        WITH_CONTEXT(assembleProgram({
            "           .section &class",
            "class1:    .class           ; starts a new class",
            "               .data 'a'    ; adds the range a-a to the class",
            "           .section &program",
            "           NOT CLASS %class1 ; NOT = Negation",
            "end:       MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("z"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("A"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("Ä"), 2));
        WITH_CONTEXT(requireMatch(EL_STR("😀"), 4));
        WITH_CONTEXT(requireMatch(EL_STR("ABC"), 1));
        WITH_CONTEXT(requireNoMatch(EL_STR("a")));
        WITH_CONTEXT(requireNoMatch(EL_STR("abc")));
        WITH_CONTEXT(requireNoMatch(EL_STR("")));
    }

    void testOneNotCiCharClass() {
        WITH_CONTEXT(assembleProgram({
            "           .section &class",
            "class1:    .class           ; starts a new class",
            "               .data 'a'    ; adds the range a-a to the class",
            "           .section &program",
            "           NOT CI CLASS %class1 ; NOT = Negation, CI = Case Insensitive",
            "end:       MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("z"), 1));
        WITH_CONTEXT(requireMatch(EL_STR("Ä"), 2));
        WITH_CONTEXT(requireMatch(EL_STR("😀"), 4));
        WITH_CONTEXT(requireNoMatch(EL_STR("a")));
        WITH_CONTEXT(requireNoMatch(EL_STR("A")));
        WITH_CONTEXT(requireNoMatch(EL_STR("abc")));
        WITH_CONTEXT(requireNoMatch(EL_STR("ABC")));
        WITH_CONTEXT(requireNoMatch(EL_STR("")));
    }

    void testManyClasses() {
        WITH_CONTEXT(assembleProgram({
            "           .section &class",
            "class1:    .class           ; starts a new class",
            "               .data 'a'    ; adds the range a-a to the class",
            "               .data 'x'    ; adds the range a-a to the class",
            "               .data '_'    ; adds the range a-a to the class",
            "class2:    .class",
            "               .data 128515 ; 😃",
            "class3:    .class",
            "               .data $2190  ; ←",
            "               .data $2191  ; ↑",
            "               .data $2192  ; →",
            "               .data $2193  ; ↓",
            "class4:    .class",
            "               .data 65-90  ; A-Z",
            "class5:    .class",
            "               .data 'a'-'z'",
            "class6:    .class",
            "               .data \"'123456789\"",
            "           .section &program",
            "           CLASS %class6",
            "           CLASS %class5",
            "           CLASS %class4",
            "           CLASS %class3",
            "           CLASS %class2",
            "           CLASS %class1",
            "end:       MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("8fX→😃a"), 11));
        WITH_CONTEXT(requireMatch(EL_STR("'zQ↓😃_"), 11));
        WITH_CONTEXT(requireMatch(EL_STR("1aA←😃x"), 11));

        WITH_CONTEXT(requireNoMatch(EL_STR("")));
        WITH_CONTEXT(requireNoMatch(EL_STR("8fX→😃"))); // missing last class
        WITH_CONTEXT(requireNoMatch(EL_STR("0fX→😃a"))); // class6 doesn't include '0'
        WITH_CONTEXT(requireNoMatch(EL_STR("8FX→😃a"))); // class5 is lowercase only
        WITH_CONTEXT(requireNoMatch(EL_STR("8f0→😃a"))); // class4 is A-Z only
        WITH_CONTEXT(requireNoMatch(EL_STR("8fX↔😃a"))); // arrow not in class3
        WITH_CONTEXT(requireNoMatch(EL_STR("8fX→😀a"))); // emoji not in class2
        WITH_CONTEXT(requireNoMatch(EL_STR("8fX→😃b"))); // class1 is a/x/_ only
    }

    void testCaseFoldedClassDefinition_WithCiAndNot() {
        // Note: For CI, the class *definition* must already be case-folded.
        // Here we define the class using only lowercase characters.
        WITH_CONTEXT(assembleProgram({
            "           .section &class",
            "folded:    .class",
            "               .data 'a'-'z'",
            "               .data $00E4       ; ä",
            "           .section &program",
            "           CLASS %folded",
            "           CI CLASS %folded",
            "           NOT CLASS %folded",
            "           NOT CI CLASS %folded",
            "end:       MATCH",
        }));

        // 1) CLASS: must match only lowercase (case-sensitive).
        // 2) CI CLASS: must match uppercase too.
        // 3) NOT CLASS: must treat uppercase as different.
        // 4) NOT CI CLASS: must treat uppercase as equal after case-folding.
        WITH_CONTEXT(requireMatch(EL_STR("aAA0"), 4));
        WITH_CONTEXT(requireNoMatch(EL_STR("aAAA")));
        WITH_CONTEXT(requireNoMatch(EL_STR("AAAA")));

        // Same idea with a non-ASCII character that folds to lowercase.
        WITH_CONTEXT(requireMatch(EL_STR("äÄÄ0"), 7));
        WITH_CONTEXT(requireNoMatch(EL_STR("äÄÄÄ")));
    }

    void testSameClassDefinition_CanBeUsedWithAnyModifier_NoInference() {
        // This is a regression-style test: the engine must not "infer" or cache the `CI`/`NOT` flags into
        // the class definition itself.
        //
        // If `CI CLASS` would permanently mark the class as case-insensitive, the subsequent `CLASS` or
        // `NOT CI CLASS` instructions could behave incorrectly.
        WITH_CONTEXT(assembleProgram({
            "           .section &class",
            "c:         .class",
            "               .data 'a'",
            "           .section &program",
            "           CLASS %c",         // must *not* match 'A'
            "           CI CLASS %c",      // must match 'A'
            "           NOT CLASS %c",     // must match 'A'
            "           NOT CI CLASS %c",  // must *not* match 'A'
            "end:       MATCH",
        }));
        WITH_CONTEXT(requireMatch(EL_STR("aAAz"), 4));
        WITH_CONTEXT(requireNoMatch(EL_STR("aAAA")));
    }
};


