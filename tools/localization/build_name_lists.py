#!/usr/bin/env python3
"""Build CP1251 name-list overlays from the Russian 1C assets."""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

NAME_FILES = {
    "citynames_enu.txt": "CityNames_ENU.txt",
    "location_names_enu.txt": "Location_Names_ENU.txt",
    "shipnames_enu.txt": "ShipNames_ENU.txt",
    "piratenames_enu.txt": "PirateNames_ENU.txt",
}
GENDERED_FILES = {"citynames_enu.txt", "location_names_enu.txt", "shipnames_enu.txt"}


def read_utf8(path: Path) -> str:
    """Read an extracted text resource, removing an optional UTF-8 BOM."""
    data = path.read_bytes()
    try:
        return data.decode("utf-8-sig")
    except UnicodeDecodeError as error:
        raise ValueError(f"{path}: expected a UTF-8 text file") from error


def structure(text: str, resource: str) -> list[tuple[str, str]]:
    """Describe line types and section labels, and validate localized gender markers."""
    result = []
    for line_number, line in enumerate(text.splitlines(), start=1):
        if not line.strip():
            result.append(("blank", ""))
        elif line.startswith("#"):
            result.append(("section", line))
        elif line.startswith(";"):
            result.append(("comment", line))
        else:
            if resource in GENDERED_FILES:
                parts = line.rsplit(",", 1)
                if len(parts) != 2 or parts[1].strip() not in {"M", "F", "N"}:
                    raise ValueError(
                        f"{resource}:{line_number}: expected a name followed by its M/F/N gender"
                    )
            result.append(("data", ""))
    return result


def encode_runtime_text(text: str, resource: str) -> bytes:
    """Encode CP1251 text after removing 1C-only markup; retain supported Russian letters."""
    # The 1C files mark some title-case fragments as ^U[text]. The game parser
    # does not understand that markup in name records, so keep only the visible text.
    text = re.sub(r"\^U\[([^\]]+)\]", r"\1", text)
    try:
        return text.encode("cp1251")
    except UnicodeEncodeError as error:
        character = text[error.start:error.end]
        raise ValueError(
            f"{resource}: character {character!r} cannot be represented in CP1251"
        ) from error


def build_name_lists(gog_unpacked: Path, one_c_source: Path, output: Path) -> list[Path]:
    """Validate the 1C lists against GOG's structure and write game-ready files."""
    written = []
    for source_name, output_name in NAME_FILES.items():
        original_path = gog_unpacked / "lang0" / source_name
        translated_path = one_c_source / source_name
        original = read_utf8(original_path)
        translated = read_utf8(translated_path)

        if structure(original, source_name) != structure(translated, source_name):
            raise ValueError(
                f"{source_name}: Russian 1C file does not match the GOG list structure "
                "(line types, section names or entry counts differ)"
            )

        destination = output / output_name
        destination.parent.mkdir(parents=True, exist_ok=True)
        destination.write_bytes(encode_runtime_text(translated, source_name))
        written.append(destination)
    return written


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--gog-unpacked",
        required=True,
        type=Path,
        help="root of extracted GOG resources (contains lang0/)",
    )
    parser.add_argument(
        "--one-c-source",
        required=True,
        type=Path,
        help="Assets/ALLFILES directory from pirates-archlinux-rus",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=Path(__file__).resolve().parents[2] / "localization" / "ru",
        help="runtime locale directory (default: localization/ru)",
    )
    args = parser.parse_args()

    try:
        written = build_name_lists(args.gog_unpacked, args.one_c_source, args.output)
    except (OSError, UnicodeError, ValueError) as error:
        parser.error(str(error))

    for path in written:
        print(path)
    print(f"Built {len(written)} Russian name lists in CP1251.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
