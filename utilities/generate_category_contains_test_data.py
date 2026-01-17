#!/usr/bin/env python3
#  Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
#  SPDX-License-Identifier: Apache-2.0

"""Generate test data for `Category::contains()`.

This script reads the Unicode Character Database file
`utilities/data/UnicodeData.txt` and uses the same classification rules
as `generate_unicode_data.py` to build the bitmask of `Category::Value`
enumerators for every Unicode scalar value.

From this per-code-point information it derives a compact set of sample
code points that exercise *every* mask range:

* for every contiguous range of identical masks it emits up to three
  sample code points: the range start, the range end, and one interior
  code point (middle) where applicable

The result is written as a plain text file used by the unit test
`CategoryContainsTest`:

    test/unittest/data/CategoryContainsTestData.txt

Each non-comment line in the output file has the format::

    XXXXXXX;MaskExpr

where ``XXXXXXX`` is the Unicode code point in upper-case hex
(``%06X``) and ``MaskExpr`` is the C++ mask expression string used in
`UnicodeData.cpp`, e.g.::

    000030;Nd | DigitUnicode | WordUnicode | DigitAscii | WordAscii

The unit test parses this expression and reconstructs the expected
`Category::Mask` value, which is then compared against the actual
behavior of `Category::contains()` for every `Category::Value`.

The script is intentionally lightweight and has no build-system
integration. Re-run it manually whenever the Unicode database or the
mask-generation rules change.
"""

from __future__ import annotations

import argparse
from pathlib import Path
from typing import Iterable, List, Tuple


def _read_unicode_general_categories(unicode_data_path: Path) -> Tuple[List[str], int]:
    """Return (general_categories, max_code_point).

    The implementation mirrors `WorkingSet._read_unicode_general_categories`
    in `generate_unicode_masks.py` but is kept local here to avoid
    importing private helpers from that script.

    * All scalar values default to "Cn" (unassigned).
    * Ranges marked with ``<... First>`` / ``<... Last>`` are expanded.
    * Entries beyond the maximum scalar value are ignored.
    """

    # Maximum valid Unicode scalar value (U+10FFFF).
    max_code_point = 0x10FFFF

    if not unicode_data_path.is_file():
        raise SystemExit(f"Unicode data not found: {unicode_data_path}")

    gc: List[str] = ["Cn"] * (max_code_point + 1)

    first_range_start: int | None = None
    first_range_gc: str | None = None

    for line in unicode_data_path.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue

        fields = line.split(";")
        if len(fields) < 3:
            raise SystemExit(f"Malformed line in UnicodeData.txt: {line!r}")

        code_hex = fields[0]
        name = fields[1]
        category = fields[2]

        try:
            code_point = int(code_hex, 16)
        except ValueError as exc:  # pragma: no cover - defensive
            raise SystemExit(f"Invalid code point in UnicodeData.txt: {code_hex!r}") from exc

        if code_point > max_code_point:
            # Ignore values outside the Unicode scalar range.
            continue

        is_first = name.endswith(", First>")
        is_last = name.endswith(", Last>")

        if is_first and is_last:
            raise SystemExit(f"Entry marked as both First and Last: {line!r}")

        if is_first:
            if first_range_start is not None:
                raise SystemExit("Nested <First> ranges are not supported")
            first_range_start = code_point
            first_range_gc = category
            continue

        if is_last:
            if first_range_start is None or first_range_gc is None:
                raise SystemExit(f"<Last> without matching <First>: {line!r}")
            if category != first_range_gc:
                raise SystemExit(
                    "Mismatched general category between <First> and <Last> entries",
                )
            for cp in range(first_range_start, code_point + 1):
                gc[cp] = category
            first_range_start = None
            first_range_gc = None
            continue

        # Regular single code point entry.
        gc[code_point] = category

    if first_range_start is not None:
        raise SystemExit("Unterminated <First> range in UnicodeData.txt")

    return gc, max_code_point


def _category_to_enum_name() -> dict[str, str]:
    """Mapping from UCD general category to `Category::Value` enum name.

    The keys are the short general category identifiers from
    `UnicodeData.txt` (column 3), the values are the corresponding
    enum identifiers defined in `Category::Value`.

    This mapping mirrors `WorkingSet._category_to_enum_name()` in
    `generate_unicode_data.py` and must be kept in sync with
    `Category::Value`.
    """

    return {
        # Other
        "Cc": "Cc",  # Control
        "Cf": "Cf",  # Format
        "Cn": "Cn",  # Unassigned
        "Co": "Co",  # PrivateUse
        "Cs": "Cs",  # Surrogate
        # Letter
        "Ll": "Ll",  # LowercaseLetter
        "Lm": "Lm",  # ModifierLetter
        "Lo": "Lo",  # OtherLetter
        "Lt": "Lt",  # TitlecaseLetter
        "Lu": "Lu",  # UppercaseLetter
        # Mark
        "Mc": "Mc",  # SpacingMark
        "Me": "Me",  # EnclosingMark
        "Mn": "Mn",  # NonspacingMark
        # Number
        "Nd": "Nd",  # DecimalNumber
        "Nl": "Nl",  # LetterNumber
        "No": "No",  # OtherNumber
        # Punctuation
        "Pc": "Pc",  # ConnectorPunctuation
        "Pd": "Pd",  # DashPunctuation
        "Pe": "Pe",  # ClosePunctuation
        "Pf": "Pf",  # FinalPunctuation
        "Pi": "Pi",  # InitialPunctuation
        "Po": "Po",  # OtherPunctuation
        "Ps": "Ps",  # OpenPunctuation
        # Symbol
        "Sc": "Sc",  # CurrencySymbol
        "Sk": "Sk",  # ModifierSymbol
        "Sm": "Sm",  # MathSymbol
        "So": "So",  # OtherSymbol
        # Separator
        "Zl": "Zl",  # LineSeparator
        "Zp": "Zp",  # ParagraphSeparator
        "Zs": "Zs",  # SpaceSeparator
    }


def _build_mask_for_code_point(cp: int, category: str) -> str:
    """Return the C++ mask expression string for a code point.

    The logic mirrors `WorkingSet._build_masks_for_all_code_points()` in
    `generate_unicode_data.py` so that this script stays in sync with
    the implementation used for `UnicodeData.cpp`.
    """

    cat_to_enum = _category_to_enum_name()

    if category not in cat_to_enum:
        raise SystemExit(f"Unknown general category {category!r} for code point U+{cp:04X}")

    components: List[str] = [cat_to_enum[category]]

    # --- Unicode regular-expression classes ---
    # DigitUnicode is equal to Nd.
    if category == "Nd":
        components.append("DigitUnicode")

    # WordUnicode is equal to Nd + L + "_".
    if category.startswith("L") or category == "Nd" or cp == 0x005F:
        components.append("WordUnicode")

    # Line/paragraph separators are vertical space and are excluded from dot (unless DotAll).
    if category == "Zl" or category == "Zp":
        components.append("SpaceUnicodeDotAll")
        components.append("VerticalSpaceUnicode")

    # SpaceUnicode is equal to Zs; also contributes to DotAll and HorizontalSpaceUnicode.
    if category == "Zs":
        components.append("SpaceUnicode")
        components.append("SpaceUnicodeDotAll")
        components.append("HorizontalSpaceUnicode")

    # --- ASCII specific classes ---
    # The ASCII variants are [0-9], [a-zA-Z0-9_] and for space only [space, \t].
    # Line-break controls (LF, VT, FF, CR) are NOT part of SpaceAscii/SpaceUnicode.
    # They are only present in the DotAll variants and the VerticalSpace classes.
    if 0x30 <= cp <= 0x39:
        components.append("DigitAscii")
        components.append("WordAscii")  # digits are also in \w

    if (0x41 <= cp <= 0x5A) or (0x61 <= cp <= 0x7A) or cp == 0x005F:
        components.append("WordAscii")

    # Include the ASCII space and TAB in all space classes.
    if cp in {0x0020, 0x0009}:
        components.append("SpaceAscii")
        components.append("SpaceAsciiDotAll")
        components.append("SpaceUnicode")
        components.append("SpaceUnicodeDotAll")
        components.append("HorizontalSpaceAscii")

    # Non-breaking space is considered horizontal space.
    if cp == 0x00A0:
        components.append("HorizontalSpaceAscii")

    # VT, FF, CR are vertical ASCII controls; not SpaceAscii, but part of DotAll and vertical sets.
    if cp in {0x000B, 0x000C, 0x000D}:
        components.append("SpaceAsciiDotAll")
        components.append("SpaceUnicodeDotAll")
        components.append("VerticalSpaceAscii")

    # Vertical Unicode line breaks
    if cp in {0x000A, 0x000B, 0x000C, 0x000D, 0x0085}:
        components.append("VerticalSpaceUnicode")

    # DotAll variants
    # LF is also part of the DotAll and ASCII vertical sets.
    if cp == 0x000A:
        components.append("SpaceAsciiDotAll")
        components.append("SpaceUnicodeDotAll")
        components.append("VerticalSpaceAscii")
    else:
        components.append("Any")

    components.append("AnyDotAll")

    # De-duplicate while preserving order.
    seen = set()
    ordered_components: List[str] = []
    for comp in components:
        if comp not in seen:
            seen.add(comp)
            ordered_components.append(comp)

    # Keep a stable order to simplify diffs.
    ordered_components.sort()
    return " | ".join(ordered_components)


def _build_masks_for_all_code_points(gc: List[str]) -> List[str]:
    """Return a list ``mask_expr[cp] -> C++ mask expression as string``."""

    max_code_point = len(gc) - 1
    masks: List[str] = [""] * (max_code_point + 1)
    for cp in range(max_code_point + 1):
        masks[cp] = _build_mask_for_code_point(cp, gc[cp])
    return masks


def _sample_code_points(masks: List[str]) -> Iterable[tuple[int, str]]:
    """Yield `(code_point, mask_expr)` samples for every mask range.

    For each contiguous range of identical mask expressions we emit:

    * the first code point of the range
    * the last code point of the range
    * one interior point (the midpoint), if the range length is >= 3
    """

    max_code_point = len(masks) - 1
    if max_code_point < 0:
        return []

    current_mask = masks[0]
    range_start = 0

    def emit_range(start: int, end: int, mask_expr: str) -> Iterable[tuple[int, str]]:
        if start > end:
            return []
        if start == end:
            return [(start, mask_expr)]
        # Always test the boundaries.
        samples: list[tuple[int, str]] = [(start, mask_expr), (end, mask_expr)]
        if end - start >= 2:
            mid = (start + end) // 2
            if mid != start and mid != end:
                samples.append((mid, mask_expr))
        return samples

    samples: list[tuple[int, str]] = []

    for cp in range(1, max_code_point + 1):
        mask = masks[cp]
        if mask != current_mask:
            samples.extend(emit_range(range_start, cp - 1, current_mask))
            range_start = cp
            current_mask = mask

    # Final range
    samples.extend(emit_range(range_start, max_code_point, current_mask))

    return samples


def generate(output_path: Path, unicode_data_path: Path) -> None:
    gc, _ = _read_unicode_general_categories(unicode_data_path)
    masks = _build_masks_for_all_code_points(gc)
    samples = list(_sample_code_points(masks))

    output_path.parent.mkdir(parents=True, exist_ok=True)

    with output_path.open("w", encoding="utf-8", newline="\n") as f:
        f.write("# CategoryContainsTest data\n")
        f.write("# Generated from UnicodeData.txt using utilities/generate_category_contains_test_data.py\n")
        f.write("# Format: HEX_CODE_POINT;MaskExpr (where MaskExpr uses Category::Value enumerator names)\n")
        for cp, mask_expr in samples:
            f.write(f"{cp:06X};{mask_expr}\n")


def main(argv: list[str] | None = None) -> None:
    parser = argparse.ArgumentParser(description="Generate Category::contains() test data")
    parser.add_argument(
        "--unicode-data",
        type=Path,
        default=Path("utilities/data/UnicodeData.txt"),
        help="Path to UnicodeData.txt (default: utilities/data/UnicodeData.txt)",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=Path("test/unittest/data/CategoryContainsTestData.txt"),
        help=(
            "Output path for the generated test data "
            "(default: test/unittest/data/CategoryContainsTestData.txt)"
        ),
    )

    args = parser.parse_args(argv)
    generate(args.output, args.unicode_data)


if __name__ == "__main__":  # pragma: no cover - script entry point
    main()

