#!/usr/bin/env python3
#  Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
#  SPDX-License-Identifier: Apache-2.0

"""
Generate `UnicodeData.cpp` from the Unicode Character Database.

The generated table is stored in `src/erbsland/re/impl/UnicodeData.cpp`.
"""

from __future__ import annotations

import argparse
import bisect
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, List


class ScriptError(Exception):
    """Script error used for error reporting."""


@dataclass
class UnicodeData:
    code_point: int
    mask_expr: str
    case_folding_delta: int = 0


@dataclass
class WorkingSet:
    """All state required to generate the Unicode mask table."""

    project_dir: Path
    unicode_data_path: Path
    output_path: Path
    verbose: bool = False

    # Maximum valid Unicode scalar value.
    MAX_CODE_POINT: int = 0x10FFFF

    def log(self, message: str) -> None:
        if self.verbose:
            print(message)

    # --- Parsing UnicodeData.txt -------------------------------------------------

    def _read_unicode_general_categories(self) -> list[str]:
        """Return a list ``gc[code_point] -> general_category``.

        * For every code point that appears in ``UnicodeData.txt`` we use the
          given general category (field 2).
        * Ranges marked with ``<... First>`` / ``<... Last>`` are expanded.
        * All other code points are treated as unassigned (``Cn``).
        """

        self.log(f"Reading UnicodeData from {self.unicode_data_path}")
        if not self.unicode_data_path.is_file():
            raise ScriptError(f"Unicode data not found: {self.unicode_data_path}")

        # Default to Cn (unassigned) for all scalar values.
        gc: List[str] = ["Cn"] * (self.MAX_CODE_POINT + 1)

        first_range_start: int | None = None
        first_range_gc: str | None = None

        for line in self.unicode_data_path.read_text(encoding="utf-8").splitlines():
            line = line.strip()
            if not line or line.startswith("#"):
                continue

            fields = line.split(";")
            if len(fields) < 3:
                # Malformed line; keep behavior simple and fail fast.
                raise ScriptError(f"Malformed line in UnicodeData.txt: {line!r}")

            code_hex = fields[0]
            name = fields[1]
            category = fields[2]

            try:
                code_point = int(code_hex, 16)
            except ValueError as exc:  # pragma: no cover - defensive
                raise ScriptError(f"Invalid code point in UnicodeData.txt: {code_hex!r}") from exc

            if code_point > self.MAX_CODE_POINT:
                # Ignore values outside the Unicode scalar range.
                continue

            is_first = name.endswith(", First>")
            is_last = name.endswith(", Last>")

            if is_first and is_last:
                raise ScriptError(f"Entry marked as both First and Last: {line!r}")

            if is_first:
                if first_range_start is not None:
                    raise ScriptError("Nested <First> ranges are not supported")
                first_range_start = code_point
                first_range_gc = category
                continue

            if is_last:
                if first_range_start is None or first_range_gc is None:
                    raise ScriptError(f"<Last> without matching <First>: {line!r}")
                if category != first_range_gc:
                    raise ScriptError(
                        "Mismatched general category between <First> and <Last> entries"
                    )
                for cp in range(first_range_start, code_point + 1):
                    gc[cp] = category
                first_range_start = None
                first_range_gc = None
                continue

            # Regular single code point entry.
            gc[code_point] = category

        if first_range_start is not None:
            raise ScriptError("Unterminated <First> range in UnicodeData.txt")

        return gc

    # --- Building Category masks ------------------------------------------------

    @staticmethod
    def _category_to_enum_name() -> dict[str, str]:
        """Mapping from UCD general category to `Category::Value` enum name.

        The keys are the short general category identifiers from
        `UnicodeData.txt` (column 3), the values are the corresponding
        enum identifiers defined in `Category::Value`.
        """

        return {
            # Other
            "Cc": "Category::Cc",  # Control
            "Cf": "Category::Cf",  # Format
            "Cn": "Category::Cn",  # Unassigned
            "Co": "Category::Co",  # PrivateUse
            "Cs": "Category::Cs",  # Surrogate
            # Letter
            "Ll": "Category::Ll",  # LowercaseLetter
            "Lm": "Category::Lm",  # ModifierLetter
            "Lo": "Category::Lo",  # OtherLetter
            "Lt": "Category::Lt",  # TitlecaseLetter
            "Lu": "Category::Lu",  # UppercaseLetter
            # Mark
            "Mc": "Category::Mc",  # SpacingMark
            "Me": "Category::Me",  # EnclosingMark
            "Mn": "Category::Mn",  # NonspacingMark
            # Number
            "Nd": "Category::Nd",  # DecimalNumber
            "Nl": "Category::Nl",  # LetterNumber
            "No": "Category::No",  # OtherNumber
            # Punctuation
            "Pc": "Category::Pc",  # ConnectorPunctuation
            "Pd": "Category::Pd",  # DashPunctuation
            "Pe": "Category::Pe",  # ClosePunctuation
            "Pf": "Category::Pf",  # FinalPunctuation
            "Pi": "Category::Pi",  # InitialPunctuation
            "Po": "Category::Po",  # OtherPunctuation
            "Ps": "Category::Ps",  # OpenPunctuation
            # Symbol
            "Sc": "Category::Sc",  # CurrencySymbol
            "Sk": "Category::Sk",  # ModifierSymbol
            "Sm": "Category::Sm",  # MathSymbol
            "So": "Category::So",  # OtherSymbol
            # Separator
            "Zl": "Category::Zl",  # LineSeparator
            "Zp": "Category::Zp",  # ParagraphSeparator
            "Zs": "Category::Zs",  # SpaceSeparator
        }

    def _build_masks_for_all_code_points(self, gc: List[str]) -> List[str]:
        """Return a list ``mask_expr[cp] -> C++ mask expression as string``.

        Each expression is a combination of `Category::Value` enumerators
        using the ``|`` operator, e.g. ``"Nd | ReUnicodeDigit | ReUnicodeWord"``.
        """

        cat_to_enum = self._category_to_enum_name()

        def build_mask(cp: int, category: str) -> str:
            if category not in cat_to_enum:
                raise ScriptError(f"Unknown general category {category!r} for code point U+{cp:04X}")

            components: List[str] = [cat_to_enum[category]]

            # --- Unicode regular-expression classes ---
            # ReUnicodeDigit is equal to Nd.
            if category == "Nd":
                components.append("Category::DigitUnicode")

            # ReUnicodeWord is equal to Nd + L + "_".
            if category.startswith("L") or category == "Nd" or cp == 0x005F:
                components.append("Category::WordUnicode")

            if category == "Zl" or category == "Zp":
                components.append("Category::SpaceUnicodeDotAll")
                components.append("Category::VerticalSpaceUnicode")

            # ReUnicodeSpace is equal to Zs.
            if category == "Zs":
                components.append("Category::SpaceUnicode")
                components.append("Category::SpaceUnicodeDotAll")
                components.append("Category::HorizontalSpaceUnicode")

            # --- ASCII specific classes ---
            # The ASCII variants are [0-9], [a-zA-Z0-9_] and for space only [space, \t].
            # Line-break controls (LF, VT, FF, CR) are NOT part of SpaceAscii/SpaceUnicode.
            # They are only present in the DotAll variants and the VerticalSpace classes.
            if 0x30 <= cp <= 0x39:
                components.append("Category::DigitAscii")
                components.append("Category::WordAscii")  # digits are also in \w

            if (0x41 <= cp <= 0x5A) or (0x61 <= cp <= 0x7A) or cp == 0x005F:
                components.append("Category::WordAscii")

            # Include the ASCII space and TAB in all space classes.
            if cp in {0x0020, 0x0009}:
                components.append("Category::SpaceAscii")
                components.append("Category::SpaceAsciiDotAll")
                components.append("Category::SpaceUnicode")
                components.append("Category::SpaceUnicodeDotAll")
                components.append("Category::HorizontalSpaceAscii")

            if cp == 0x00A0:
                components.append("Category::HorizontalSpaceAscii")

            # VT, FF, CR are vertical ASCII controls; not SpaceAscii, but part of DotAll and vertical sets.
            if cp in {0x000B, 0x000C, 0x000D}:
                components.append("Category::SpaceAsciiDotAll")
                components.append("Category::SpaceUnicodeDotAll")
                components.append("Category::VerticalSpaceAscii")

            if cp in {0x000A, 0x000B, 0x000C, 0x000D, 0x0085}:
                components.append("Category::VerticalSpaceUnicode")

            # LF is also part of the DotAll and ASCII vertical sets.
            if cp == 0x000A:
                components.append("Category::SpaceAsciiDotAll")
                components.append("Category::SpaceUnicodeDotAll")
                components.append("Category::VerticalSpaceAscii")
            else:
                components.append("Category::Any")

            components.append("Category::AnyDotAll")

            # De-duplicate and sort components.
            seen = set()
            ordered_components: List[str] = []
            for comp in components:
                if comp not in seen:
                    seen.add(comp)
                    ordered_components.append(comp)
            ordered_components.sort()

            return " | ".join(ordered_components)

        masks: List[str] = [""] * (self.MAX_CODE_POINT + 1)
        for cp in range(self.MAX_CODE_POINT + 1):
            masks[cp] = build_mask(cp, gc[cp])
        return masks

    def _build_case_folding_indices(self, gc: List[str]) -> tuple[List[int], List[int]]:
        """Build an 8-bit index for case folding deltas for each code point.

        Only C and S entries from CaseFolding.txt are considered. Multi-code-point
        mappings are ignored. For a mapping ``src -> dst`` the delta is
        ``dst - src`` and is collected into a unique delta table. Each code point
        stores an index into that table (index 0 is always delta 0). If no mapping
        exists for a code point, the index is 0.

        Returns:
            - indices: list ``indices[cp] -> uint8 index into delta_table``
            - delta_table: list of int32 deltas, where ``delta_table[0] == 0``
        """

        case_folding_path = self.project_dir / "utilities" / "data" / "CaseFolding.txt"
        self.log(f"Reading CaseFolding data from {case_folding_path}")
        if not case_folding_path.is_file():
            raise ScriptError(f"Case folding data not found: {case_folding_path}")

        # Collect raw deltas per code point first (int32), default to 0
        per_cp_delta: List[int] = [0] * (self.MAX_CODE_POINT + 1)

        # Collect candidate one-to-one mappings for statuses C and S.
        candidates: list[tuple[int, int]] = []  # (src, dst)

        for raw_line in case_folding_path.read_text(encoding="utf-8").splitlines():
            line = raw_line.strip()
            if not line or line.startswith('#'):
                continue

            # Format: <code>; <status>; <mapping>; # <name>
            # We split on semicolons first, then handle mapping tokens.
            parts = [p.strip() for p in line.split(';')]
            if len(parts) < 3:
                raise ScriptError(f"Malformed line in CaseFolding.txt: {raw_line!r}")

            try:
                src = int(parts[0], 16)
            except ValueError as exc:
                raise ScriptError(f"Invalid code point in CaseFolding.txt: {parts[0]!r}") from exc

            if src > self.MAX_CODE_POINT:
                continue

            status = parts[1]
            if status not in {"C", "S"}:  # ignore F and T entries
                continue

            mapping_field = parts[2]
            # mapping may be like "0061" or "0073 0073". We only accept single target.
            mapping_tokens = [tok for tok in mapping_field.split() if tok]
            if len(mapping_tokens) != 1:
                # Skip multi-code-point mappings — cannot represent with a delta.
                continue

            try:
                dst = int(mapping_tokens[0], 16)
            except ValueError as exc:
                raise ScriptError(f"Invalid mapping code point in CaseFolding.txt: {mapping_tokens[0]!r}") from exc

            if dst > self.MAX_CODE_POINT:
                continue

            candidates.append((src, dst))

        # Apply deltas to per-code-point array
        for src, dst in candidates:
            per_cp_delta[src] = dst - src

        # Build unique delta table. Ensure 0 is present at index 0.
        unique: List[int] = []
        seen: set[int] = set()
        def add_delta(value: int) -> None:
            if value not in seen:
                seen.add(value)
                unique.append(value)

        add_delta(0)
        for cp in range(self.MAX_CODE_POINT + 1):
            d = per_cp_delta[cp]
            if d != 0:
                add_delta(d)

        # Safety: ensure we can encode in uint8
        if len(unique) > 256:
            raise ScriptError(f"Too many unique case folding deltas for 8-bit index: {len(unique)}")

        # Map value -> index
        index_of: Dict[int, int] = {v: i for i, v in enumerate(unique)}

        indices: List[int] = [0] * (self.MAX_CODE_POINT + 1)
        for cp in range(self.MAX_CODE_POINT + 1):
            indices[cp] = index_of[per_cp_delta[cp]]

        return indices, unique

    def _compress_data_to_ranges(self, masks: List[str], case_folding_deltas: list[int]) -> list[UnicodeData]:
        """Compress per-codepoint masks into ranges.

        Returns a list of ``UnicodeData`` entries ordered by ascending ``start_code_point``.
        An additional sentinel entry at ``0x110000`` is appended with the mask ``Cn``.
        """

        if len(masks) != self.MAX_CODE_POINT + 1:
            raise ScriptError("Unexpected masks size when compressing ranges")

        ranges: list[UnicodeData] = []
        prev_data: tuple[str, int] | None = None

        for cp in range(self.MAX_CODE_POINT + 1):
            mask = masks[cp]
            case_folding_delta = case_folding_deltas[cp]
            if prev_data is None or (mask, case_folding_delta) != prev_data:
                ranges.append(UnicodeData(cp, mask, case_folding_delta))
                prev_data = (mask, case_folding_delta)

        # Add sentinel one past the Unicode scalar range. It marks the end of the final range and is never used.
        ranges.append(UnicodeData(0x110000, "Category::Cn", 0))
        return ranges

    def _build_mask_table(self, ranges: list[UnicodeData]) -> list[str]:
        mask_table = []
        for data in ranges:
            mask_expr = data.mask_expr
            if mask_expr not in mask_table:
                mask_table.append(mask_expr)
            index = mask_table.index(mask_expr)
            data.mask_expr = f"0x{index:02X}U"
        return mask_table

    # --- C++ source generation ---------------------------------------------------

    def _render_cpp(self, ranges: list[UnicodeData], delta_table: list[int], mask_table: list[str]) -> str:
        """Render the complete `CharClassUnicode.cpp` file as a string."""

        def data_for(code_point: int) -> UnicodeData:
            starts = [entry.code_point for entry in ranges]
            index = bisect.bisect_right(starts, code_point) - 1
            if index < 0:
                raise ScriptError(f"Unicode data table does not start at U+0000 (lookup for U+{code_point:04X})")
            return ranges[index]

        ascii_table: list[UnicodeData] = []
        for cp in range(128):
            data = data_for(cp)
            ascii_table.append(UnicodeData(cp, data.mask_expr, data.case_folding_delta))

        non_ascii_ranges: list[UnicodeData] = [entry for entry in ranges if entry.code_point >= 0x80]
        if not non_ascii_ranges:
            raise ScriptError("Non-ASCII unicode data table is empty")
        if non_ascii_ranges[0].code_point != 0x80:
            data = data_for(0x80)
            non_ascii_ranges.insert(0, UnicodeData(0x80, data.mask_expr, data.case_folding_delta))

        count = len(non_ascii_ranges)
        lines: list[str] = [
            "// Copyright (c) 2026 Tobias Erbsland - https://erbsland.dev",
            "// SPDX-License-Identifier: Apache-2.0",
            "#include \"UnicodeData.hpp\"",
            "",
            "",
            "#include \"Category.hpp\"",
            "",
            "#include <array>",
            "",
            "",
            "// !!! WARNING - THIS IS A GENERATED FILE - DO NOT EDIT MANUALLY !!!",
            "// This file was generated by the `generate_unicode_data.py` script.",
            "",
            "",
            "namespace erbsland::re::impl {", "", "",
            "constexpr auto build(const uint32_t codePoint, const uint8_t maskIndex, const uint8_t foldingIndex = 0) noexcept -> UnicodeData {",
            "    return UnicodeData{static_cast<UnicodeData::CodePoint>(codePoint), maskIndex, foldingIndex};", "}",
        ]

        # Emit dense ASCII table
        lines.extend([
            "",
            "auto asciiUnicodeDataTable() noexcept -> std::span<const UnicodeData> {",
            "    static constexpr auto table = std::array<const UnicodeData, 128>{",
        ])
        for entry in ascii_table:
            if entry.case_folding_delta != 0:
                lines.append(f"        build(0x{entry.code_point:06X}U, {entry.mask_expr}, 0x{entry.case_folding_delta:02X}U),")
            else:
                lines.append(f"        build(0x{entry.code_point:06X}U, {entry.mask_expr}),")
        lines.extend([
            "    };",
            "    return table;",
            "}",
        ])

        # Emit unicode data map (range-compressed)
        lines.extend([
            "",
            "auto unicodeDataMap() noexcept -> std::span<const UnicodeData> {",
            "    static const auto data = std::array<const UnicodeData, " + str(count) + ">{",
        ])
        for entry in non_ascii_ranges:
            if entry.case_folding_delta != 0:
                lines.append(f"        build(0x{entry.code_point:06X}U, {entry.mask_expr}, 0x{entry.case_folding_delta:02X}U),")
            else:
                lines.append(f"        build(0x{entry.code_point:06X}U, {entry.mask_expr}),")
        lines.extend([
            "    };",
            "    return data;",
            "}",
            "",
            "",
            "auto foldingDeltaTable() noexcept -> std::span<const int32_t> {",
            f"    static constexpr std::array<int32_t, {len(delta_table)}> table{{",
        ])
        for value in delta_table:
            lines.append(f"        {value},")
        lines.extend([
            "    };",
            "    return table;",
            "}",
            "",
            "",
            "auto categoryMaskTable() noexcept -> std::span<const uint32_t> {",
            f"    static constexpr std::array<uint32_t, {len(mask_table)}> table{{",
        ])
        for value in mask_table:
            lines.append(f"        {value},")
        lines.extend([
            "    };",
            "    return table;",
            "}",
            "",
            "",
            "}",
            "",
            "",
        ])
        return "\n".join(lines)

    # --- Public API --------------------------------------------------------------

    def generate(self) -> None:
        """Generate `CharClassUnicode.cpp` in the project tree."""

        self.log("Collecting Unicode general categories")
        gc = self._read_unicode_general_categories()

        self.log("Building masks per code point")
        masks = self._build_masks_for_all_code_points(gc)

        self.log("Collecting case folding indices")
        case_folding_indices, delta_table = self._build_case_folding_indices(gc)

        self.log("Compressing masks into ranges")
        ranges = self._compress_data_to_ranges(masks, case_folding_indices)

        self.log("Building mask table")
        mask_table = self._build_mask_table(ranges)

        self.log(f"Writing output to {self.output_path}")
        self.output_path.parent.mkdir(parents=True, exist_ok=True)
        cpp_source = self._render_cpp(ranges, delta_table, mask_table)
        self.output_path.write_text(cpp_source, encoding="utf-8")


def parse_cmd() -> WorkingSet:
    """Parse the command line arguments and initialise the working set.

    No arguments are required; an optional ``-v`` / ``--verbose`` flag
    enables progress output. All paths are derived from the script
    location to make the tool run out of the box.
    """

    parser = argparse.ArgumentParser(
        description="Generate UnicodeData.cpp",
    )
    parser.add_argument("-v", "--verbose", action="store_true", help="Enable verbose output")
    args = parser.parse_args()

    project_dir = Path(__file__).resolve().parent.parent
    unicode_data_path = project_dir / "utilities" / "data" / "UnicodeData.txt"
    output_path = project_dir / "src" / "erbsland" / "re" / "impl" / "text" / "UnicodeData.cpp"

    ws = WorkingSet(
        project_dir=project_dir,
        unicode_data_path=unicode_data_path,
        output_path=output_path,
        verbose=args.verbose,
    )
    return ws


def main() -> None:
    ws = parse_cmd()
    ws.generate()


if __name__ == "__main__":  # pragma: no cover - CLI entry point
    try:
        main()
    except ScriptError as error:
        print(f"Error: {error}")
        raise SystemExit(1)
