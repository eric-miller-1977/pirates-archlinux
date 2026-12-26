#!/usr/bin/env python3
"""Source-scope guard for the accepted Formatter Package 3C migration."""

from __future__ import annotations

import re
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
COUNTS = {
    ROOT / "src" / "town" / "TownLeaders.cpp": 58,
    ROOT / "src" / "town" / "TownGossip.cpp": 10,
}
OPERATION = re.compile(r"\btext\.(SetLiteral|SetTokens|AppendLiteral|AppendTokens)\s*\(")
LEGACY = re.compile(r"\bg_textFormatter\.(SetText|AppendText)\s*\(")


def main() -> int:
    for path, expected in COUNTS.items():
        source = path.read_text(encoding="utf-8")
        operations = OPERATION.findall(source)
        legacy_fallbacks = LEGACY.findall(source)
        if len(operations) != expected:
            raise AssertionError(f"{path}: {len(operations)} chain operations; expected {expected}")
        # Modern uses the captured callbacks for atomic fallback; the matching
        # configuration keeps a direct legacy call in its #else branch.
        if len(legacy_fallbacks) != expected * 2:
            raise AssertionError(
                f"{path}: {len(legacy_fallbacks)} legacy calls across modern callbacks "
                f"and matching branches; expected {expected * 2}"
            )
        setters = sum(name.startswith("Set") for name in operations)
        appenders = len(operations) - setters
        print(
            f"{path.relative_to(ROOT)}: {len(operations)} operations "
            f"({setters} Set, {appenders} Append), modern replay + matching direct legacy path"
        )

    helper = (ROOT / "src" / "town" / "TownUtf8Chain.h").read_text(encoding="utf-8")
    for required in ("FormatUtf8Literal", "FormatUtf8(", "AppendUtf8TextToBuffer",
                     "CopyUtf8TextToBuffer", "WordWrap(width, indent)"):
        if required not in helper:
            raise AssertionError(f"TownUtf8Chain is missing required production boundary: {required}")

    # The matching-oracle branch must remain parseable by its pre-C++11 compiler.
    matching_branch = helper.split("#else\nclass TownUtf8Chain", 1)[1]
    forbidden_matching_facilities = (
        "std::function", "std::optional", "std::initializer_list",
        "std::string_view", "std::vector",
    )
    for facility in forbidden_matching_facilities:
        if facility in matching_branch:
            raise AssertionError(
                f"TownUtf8Chain matching branch unexpectedly depends on {facility}"
            )

    modern_header = helper.split("#endif", 1)[0]
    for include in ("<functional>", "<initializer_list>", "<optional>",
                    "<string_view>", "<utility>", "<vector>"):
        if include not in modern_header:
            raise AssertionError(
                f"TownUtf8Chain modern-only dependency {include} is not gated by PIRATES_MODERN"
            )

    for path in COUNTS:
        lines = path.read_text(encoding="utf-8").splitlines()
        for line_number, line in enumerate(lines, 1):
            if OPERATION.search(line):
                previous = lines[line_number - 2] if line_number > 1 else ""
                if not re.match(r"\s*#\s*ifdef\s+PIRATES_MODERN\b", previous):
                    raise AssertionError(
                        f"{path}:{line_number}: typed chain operation is not immediately gated by PIRATES_MODERN"
                    )
    print("Package 3C source-scope guard passed: all 68 operations have both build paths.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (AssertionError, OSError) as error:
        print(f"Package 3C source-scope guard FAILED: {error}", file=sys.stderr)
        raise SystemExit(1)
