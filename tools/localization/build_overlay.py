#!/usr/bin/env python3
"""Build a CP1251 loose-file localization overlay from a UTF-8 translation catalogue."""

from __future__ import annotations

import argparse
import csv
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CATALOGUE = ROOT / "localization" / "ru" / "catalogue.tsv"
TEXT_INI_SOURCE = Path("Pak1") / "text.ini"

GROUP_RE = re.compile(r"^\s*\[([^\]]+)\]\s*(?:\r?\n)?$")
VALUE_RE = re.compile(r"^(\s*Value\s*=\s*)(.*?)(\r?\n)?$")


def read_catalogue(path: Path) -> dict[str, dict[str, tuple[str, str]]]:
    """Return resource -> key -> (expected source, translated text)."""
    result: dict[str, dict[str, tuple[str, str]]] = defaultdict(dict)
    with path.open("r", encoding="utf-8-sig", newline="") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        required = {"resource", "key", "source", "translation"}
        if reader.fieldnames is None or not required.issubset(reader.fieldnames):
            raise ValueError("catalogue header must contain resource, key, source, translation")
        for row in reader:
            resource = (row.get("resource") or "").strip()
            key = (row.get("key") or "").strip()
            source = row.get("source") or ""
            translation = row.get("translation") or ""
            if not any((resource, key, source, translation)):
                continue
            if not resource or not key or not source or not translation:
                raise ValueError(f"line {reader.line_num}: all four columns must be filled")
            if resource.startswith("/") or ".." in Path(resource).parts:
                raise ValueError(f"line {reader.line_num}: invalid resource path {resource!r}")
            if key in result[resource]:
                raise ValueError(f"line {reader.line_num}: duplicate key {resource}:{key}")
            result[resource][key] = (source, translation)
    return dict(result)


def decode_source(path: Path) -> str:
    """Read GOG text: UTF-8 BOM files as UTF-8, otherwise Windows-1252."""
    data = path.read_bytes()
    if data.startswith(b"\xef\xbb\xbf"):
        return data.decode("utf-8-sig")
    try:
        return data.decode("utf-8")
    except UnicodeDecodeError:
        return data.decode("cp1252")


def encode_runtime_text(text: str, resource: str) -> bytes:
    try:
        return text.encode("cp1251")
    except UnicodeEncodeError as error:
        bad = text[error.start:error.end]
        raise ValueError(f"{resource}: character {bad!r} cannot be represented in CP1251") from error


def apply_text_ini(source_text: str, translations: dict[str, tuple[str, str]]) -> tuple[str, set[str]]:
    """Replace selected Value= entries, addressed by group name and zero-based value index."""
    lines = source_text.splitlines(keepends=True)
    group = ""
    indices: dict[str, int] = defaultdict(int)
    used: set[str] = set()
    output: list[str] = []
    for line in lines:
        group_match = GROUP_RE.match(line)
        if group_match:
            group = group_match.group(1)
            output.append(line)
            continue
        value_match = VALUE_RE.match(line)
        if not value_match or not group:
            output.append(line)
            continue
        key = f"{group}:{indices[group]}"
        indices[group] += 1
        entry = translations.get(key)
        if entry is None:
            output.append(line)
            continue
        expected_source, translated = entry
        original = value_match.group(2).strip()
        if original != expected_source:
            raise ValueError(
                f"text.ini {key}: source mismatch; expected {expected_source!r}, found {original!r}"
            )
        newline = value_match.group(3) or ""
        output.append(value_match.group(1) + translated + newline)
        used.add(key)
    unused = set(translations) - used
    if unused:
        raise ValueError(f"text.ini catalogue keys not found: {', '.join(sorted(unused))}")
    return "".join(output), used


def apply_timed_text(source_text: str, translations: dict[str, tuple[str, str]], resource: str) -> tuple[str, set[str]]:
    """Replace the fifth comma-separated field (subtitle) on requested one-based line numbers."""
    lines = source_text.splitlines(keepends=True)
    output: list[str] = []
    used: set[str] = set()
    for line_number, line in enumerate(lines, start=1):
        newline = ""
        body = line
        if body.endswith("\n"):
            body, newline = body[:-1], "\n"
            if body.endswith("\r"):
                body, newline = body[:-1], "\r\n"
        entry = translations.get(str(line_number))
        if entry is None or body.lstrip().startswith(";") or body.lstrip().startswith("#"):
            output.append(line)
            continue
        fields = body.split(",", 4)
        if len(fields) != 5:
            raise ValueError(f"{resource}:{line_number}: expected five comma-separated fields")
        expected_source, translated = entry
        original = fields[4].strip()
        if original != expected_source:
            raise ValueError(
                f"{resource}:{line_number}: source mismatch; expected {expected_source!r}, found {original!r}"
            )
        fields[4] = translated
        output.append(",".join(fields) + newline)
        used.add(str(line_number))
    unused = set(translations) - used
    if unused:
        raise ValueError(f"{resource} catalogue lines not found: {', '.join(sorted(unused))}")
    return "".join(output), used


def build_overlay(unpacked: Path, catalogue: Path, output: Path) -> list[Path]:
    translations = read_catalogue(catalogue)
    written: list[Path] = []
    for resource, entries in translations.items():
        if resource == "text.ini":
            source_path = unpacked / TEXT_INI_SOURCE
            destination = output / "text.ini"
            source_text = decode_source(source_path)
            result, _ = apply_text_ini(source_text, entries)
        elif resource.startswith("lang0/"):
            relative = Path(resource)
            if relative.suffix.lower() not in {".txt", ".ini"}:
                raise ValueError(f"unsupported loose text resource: {resource}")
            source_path = unpacked / relative
            destination = output / relative
            source_text = decode_source(source_path)
            result, _ = apply_timed_text(source_text, entries, resource)
        else:
            raise ValueError(f"unsupported resource in catalogue: {resource}")
        destination.parent.mkdir(parents=True, exist_ok=True)
        destination.write_bytes(encode_runtime_text(result, resource))
        written.append(destination)
    return written


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--unpacked", required=True, type=Path,
                        help="root of extracted GOG resources (contains Pak1/ and lang0/)")
    parser.add_argument("--catalogue", type=Path, default=CATALOGUE,
                        help=f"UTF-8 TSV catalogue (default: {CATALOGUE})")
    parser.add_argument("--output", type=Path, default=ROOT / "localization" / "ru",
                        help="runtime overlay output directory")
    args = parser.parse_args()
    try:
        written = build_overlay(args.unpacked, args.catalogue, args.output)
    except (OSError, UnicodeError, ValueError, csv.Error) as error:
        parser.error(str(error))
    for path in written:
        print(path)
    print(f"Built {len(written)} localized resources in CP1251.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
