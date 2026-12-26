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
        if len(legacy_fallbacks) != expected:
            raise AssertionError(
                f"{path}: {len(legacy_fallbacks)} source-backed legacy fallback calls; expected {expected}"
            )
        setters = sum(name.startswith("Set") for name in operations)
        appenders = len(operations) - setters
        print(
            f"{path.relative_to(ROOT)}: {len(operations)} operations "
            f"({setters} Set, {appenders} Append), all with legacy fallback"
        )

    helper = (ROOT / "src" / "town" / "TownUtf8Chain.h").read_text(encoding="utf-8")
    for required in ("FormatUtf8Literal", "FormatUtf8(", "AppendUtf8TextToBuffer",
                     "CopyUtf8TextToBuffer", "WordWrap(width, indent)"):
        if required not in helper:
            raise AssertionError(f"TownUtf8Chain is missing required production boundary: {required}")
    print("Package 3C source-scope guard passed: all 68 audited operations are represented.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (AssertionError, OSError) as error:
        print(f"Package 3C source-scope guard FAILED: {error}", file=sys.stderr)
        raise SystemExit(1)
