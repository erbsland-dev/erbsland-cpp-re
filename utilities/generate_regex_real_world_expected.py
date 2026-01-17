#!/usr/bin/env python3
# Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
# SPDX-License-Identifier: Apache-2.0

"""Generate static expected-result files for `RegExRealWorldTest`.

This script is intentionally NOT executed by the unit tests.

It extracts the same data from `test/unittest/data/shakespeare.html` using Python's `re`
engine and writes deterministic line-by-line expected files under:

    test/unittest/data/regex_real_world/

The unit test then loads these files via `readDataLines(...)` and compares them with
`requireLines(...)`.

Python compatibility note:
  - The possessive-quantifier example uses `++`, which requires Python >= 3.11.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path


PROJECT_ROOT = Path(__file__).resolve().parents[1]
INPUT_HTML = PROJECT_ROOT / "test" / "unittest" / "data" / "shakespeare.html"
OUTPUT_DIR = PROJECT_ROOT / "test" / "unittest" / "data" / "regex_real_world"


def extract_lines(text: str, pattern: str, group_indices: list[int]) -> list[str]:
    regex = re.compile(pattern)
    lines: list[str] = []
    for m in regex.finditer(text):
        parts = [m.group(i) for i in group_indices]
        lines.append("|".join(parts))
    return lines


def write_lines(path: Path, lines: list[str]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main() -> int:
    if not INPUT_HTML.exists():
        print(f"Input HTML not found: {INPUT_HTML}", file=sys.stderr)
        return 2

    text = INPUT_HTML.read_text(encoding="utf-8")

    toc_pattern = r'<a href="#(chap([0-9]{2}))" class="pginternal">([^<]+)</a>'
    toc_group_indices = [1, 2, 3]
    toc_lines = extract_lines(text, toc_pattern, toc_group_indices)
    if len(toc_lines) != 44:
        print(f"Unexpected TOC link count: {len(toc_lines)} (expected 44)", file=sys.stderr)
        return 3
    write_lines(OUTPUT_DIR / "toc_links.txt", toc_lines)

    # Possessive-quantifier variant.
    # Requires Python >= 3.11.
    try:
        toc_possessive_pattern = r'<a href="#(chap([0-9]{2}))" class="pginternal">([^<]++)</a>'
        toc_possessive_lines = extract_lines(text, toc_possessive_pattern, toc_group_indices)
    except re.error as e:
        print(
            "Python's `re` module failed to compile the possessive-quantifier pattern.\n"
            "This requires Python 3.11+ (possessive quantifiers / atomic groups).\n"
            f"Error: {e}",
            file=sys.stderr,
        )
        return 4

    if toc_possessive_lines != toc_lines:
        print("Possessive TOC extraction differs from the non-possessive one.", file=sys.stderr)
        return 5
    write_lines(OUTPUT_DIR / "toc_links_possessive.txt", toc_possessive_lines)

    license_pattern = r'<div id="(([^-\"]+)-([^-\"]+)-([^\"]+))">([^<]+)</div>'
    license_group_indices = [1, 2, 3, 4, 5]
    license_lines = extract_lines(text, license_pattern, license_group_indices)
    if len(license_lines) != 1:
        print(f"Unexpected license div match count: {len(license_lines)} (expected 1)", file=sys.stderr)
        return 6
    write_lines(OUTPUT_DIR / "license_div.txt", license_lines)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
