#!/usr/bin/env python3
"""Build a UTF-8 Pirateopedia and CP1251 credits overlay from the Russian 1C assets."""

from __future__ import annotations

import argparse
import sys
import unicodedata
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
RESOURCE_FILES = {
    "credits_enu.txt": "Credits_ENU.txt",
    "opedia_enu.txt": "opedia_ENU.txt",
}

CREDIT_LABEL_TRANSLATIONS = {
    "|100|CEO компании Firaxis Games": "|100|Генеральный директор компании Firaxis Games",
    "|100|Маркетинг и PR": "|100|Маркетинг и связи с общественностью",
    "|100|IT-менеджер": "|100|Менеджер по информационным технологиям",
    "|100|PR": "|100|Связи с общественностью",
    "The Civ IV Team": "Команда Civ IV",
}


def localize_credits(text: str) -> str:
    """Translate remaining English role labels while preserving names and layout."""
    for source, translation in CREDIT_LABEL_TRANSLATIONS.items():
        text = text.replace(source, translation)
    return text


def read_utf8(path: Path) -> str:
    """Read a UTF-8 1C resource, removing its optional UTF-8 BOM."""
    try:
        return path.read_bytes().decode("utf-8-sig")
    except UnicodeDecodeError as error:
        raise ValueError(f"{path}: expected a UTF-8 text file") from error


def encode_runtime_text(text: str, resource: str) -> bytes:
    """Encode legacy game text as CP1251 while preserving supported Russian glyphs."""
    result: list[str] = []
    for character in text:
        try:
            character.encode("cp1251")
        except UnicodeEncodeError as error:
            name = unicodedata.name(character, "")
            if name.startswith("LATIN "):
                decomposed = unicodedata.normalize("NFKD", character)
                base = next(
                    (item for item in decomposed if item.isascii() and item.isalpha()),
                    None,
                )
                if base is not None:
                    result.append(base)
                    continue
            codepoint = f"U+{ord(character):04X}"
            raise ValueError(
                f"{resource}: character {character!r} ({codepoint}) "
                "cannot be represented by the game's CP1251 text renderer"
            ) from error
        result.append(character)
    return "".join(result).encode("cp1251")


def validate_pedia(text: str) -> None:
    """Check article markers and inline links before writing the encyclopedia."""
    titles = 0
    images = 0
    for line_number, line in enumerate(text.splitlines(), start=1):
        if line.startswith("%"):
            # The resource uses both %Title% and %Title forms. A doubled
            # prefix (%%Section) is also used for section headings.
            if line.startswith("%%"):
                title = line[2:].strip()
            else:
                title = line[1:].strip()
                if title.endswith("%"):
                    title = title[:-1].strip()
            if not title or "%" in title:
                raise ValueError(
                    f"opedia_enu.txt:{line_number}: malformed article title marker"
                )
            titles += 1
        elif line.startswith("#"):
            if not line[1:].split(",", 1)[0].strip():
                raise ValueError(f"opedia_enu.txt:{line_number}: empty image resource")
            images += 1

    if titles == 0 or images == 0:
        raise ValueError("opedia_enu.txt: no article titles or image resources found")
    if text.count("<L:") != text.count("</L>"):
        raise ValueError("opedia_enu.txt: unbalanced encyclopedia link markers")


def validate_credits(text: str) -> None:
    """Check the inline formatting directives consumed by ShowCredits()."""
    directives = 0
    for line_number, line in enumerate(text.splitlines(), start=1):
        if "|" not in line:
            continue
        if not line.startswith("|") or line.count("|") != 2:
            raise ValueError(f"credits_enu.txt:{line_number}: malformed format directive")
        size = line[1:].split("|", 1)[0].split(";", 1)[0]
        if not size.isdigit():
            raise ValueError(f"credits_enu.txt:{line_number}: invalid text size")
        directives += 1

    if directives == 0:
        raise ValueError("credits_enu.txt: no formatting directives found")


def build_long_text(source_dir: Path, output_dir: Path) -> list[Path]:
    """Build root-level credits and Pirateopedia files for the Russian locale."""
    sources = {name: read_utf8(source_dir / name) for name in RESOURCE_FILES}
    sources["credits_enu.txt"] = localize_credits(sources["credits_enu.txt"])
    validate_credits(sources["credits_enu.txt"])
    validate_pedia(sources["opedia_enu.txt"])

    output_dir.mkdir(parents=True, exist_ok=True)
    written = []
    for source_name, output_name in RESOURCE_FILES.items():
        if source_name == "opedia_enu.txt":
            # Pedia now reads an explicitly validated UTF-8 document; retain Ё/ё and all source text.
            data = sources[source_name].encode("utf-8")
        else:
            # Credits still use the legacy byte-oriented CP1251 renderer.
            data = encode_runtime_text(sources[source_name], source_name)
        path = output_dir / output_name
        path.write_bytes(data)
        written.append(path)
    return written


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--one-c-source",
        type=Path,
        required=True,
        help="directory containing the 1C credits_enu.txt and opedia_enu.txt files",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=ROOT / "localization" / "ru",
        help="output locale directory (default: localization/ru)",
    )
    args = parser.parse_args()

    try:
        written = build_long_text(args.one_c_source, args.output)
    except (OSError, ValueError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1

    for path in written:
        print(f"wrote {path}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
