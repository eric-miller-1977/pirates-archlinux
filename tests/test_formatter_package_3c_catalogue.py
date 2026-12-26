#!/usr/bin/env python3
"""Static catalogue contract for the 87 Russian Formatter Package 3C keys.

This validator reconstructs source lookup keys with the production legacy hash
(signed CP1251 bytes, accumulator modulo 2**32), then checks exact catalogue
membership, source-backed family membership, placeholder indices and the one
audited placeholder reorder. Runtime resolver behavior is tested separately
by formatter_package_3c_check.
"""

from __future__ import annotations

import csv
import re
import sys
from collections import Counter
from dataclasses import dataclass
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
TEXT_INI = ROOT / "localization" / "ru" / "text.ini"
STRINGS_TSV = ROOT / "localization" / "ru" / "strings.tsv"
GAME_TYPES = ROOT / "src" / "game" / "GameTypes.h"

BENIGN_REORDER = "306D04D1"
ORDER_CONTROL = "D17701D0"

EXPECTED_UPGRADE_VALUES = (
    "Медная обшивка",
    "Хлопковые паруса",
    "Тройные гамаки",
    "Железный набор корпуса",
    "Цепные ядра",
    "Картечь",
    "Мелкозернистый порох",
    "Бронзовые пушки",
)
EXPECTED_UPGRADED_VALUES = (
    "быстрее поворачивать",
    "ходить под парусами быстрее",
    "брать на борт больше команды",
    "лучше выдерживать повреждения",
    "повреждать паруса противника",
    "наносить урон команде противника",
    "стрелять на большее расстояние",
    "стрелять точнее",
)

PLACEHOLDER = re.compile(
    r"@(?P<token>EVILNAME|NPCNAME|TOP10|CITYNAME|__NUM)"
    r"(?:__(?P<gender>MALE|FEMALE)(?P<gender_index>[0-9]+))?"
    r"(?P<index>[0-9]+)?"
)


@dataclass(frozen=True)
class ExpectedKey:
    family: str
    key: str
    placeholders: tuple[tuple[str, str, int], ...]

    @property
    def hash(self) -> str:
        return legacy_hash(self.key)


def fail(message: str) -> None:
    raise AssertionError(message)


def read_token_values(path: Path) -> dict[str, list[str]]:
    sections: dict[str, list[str]] = {}
    current: str | None = None
    with path.open("r", encoding="cp1251", newline="") as stream:
        for raw_line in stream:
            line = raw_line.rstrip("\r\n")
            heading = re.fullmatch(r"\[([A-Z0-9_]+)\]", line.strip())
            if heading:
                current = heading.group(1)
                sections[current] = []
                continue
            if current is not None and line.startswith("Value ="):
                # The text.ini Value rows are stored in the legacy CP1251
                # code page. Do not normalize whitespace inside a token value.
                sections[current].append(line[len("Value ="):].lstrip())
    return sections


def read_catalogue(path: Path) -> list[dict[str, str]]:
    with path.open("r", encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream, delimiter="\t", quotechar='"'))
    required = {"hash", "source", "translation", "source_encoding"}
    if not rows or not required.issubset(rows[0]):
        fail(f"{path}: missing required TSV columns")
    return rows


def legacy_hash(text: str) -> str:
    """TextFormatter::Translate hash: h = h * 33 + signed char(byte)."""
    try:
        raw = text.encode("cp1251")
    except UnicodeEncodeError as error:
        fail(f"lookup key is not representable in CP1251: {error}")
    value = 0
    for byte in raw:
        signed_byte = byte if byte < 0x80 else byte - 0x100
        value = (value * 33 + signed_byte) & 0xFFFFFFFF
    return f"{value:08X}"


def placeholders(text: str) -> tuple[tuple[str, str, int], ...]:
    found: list[tuple[str, str, int]] = []
    covered: list[tuple[int, int]] = []
    for match in PLACEHOLDER.finditer(text):
        token = match.group("token")
        gender = match.group("gender") or ""
        raw_index = match.group("gender_index") or match.group("index")
        if raw_index is None:
            fail(f"placeholder lacks an argument index: {match.group(0)!r}")
        found.append((token, gender, int(raw_index)))
        covered.append(match.span())

    # Every @ in a Package 3C translation is a typed formatter placeholder.
    at_positions = [index for index, character in enumerate(text) if character == "@"]
    if len(at_positions) != len(covered):
        fail(f"unrecognized or malformed placeholder in translation: {text!r}")
    for at in at_positions:
        if not any(start == at for start, _ in covered):
            fail(f"unrecognized @ placeholder at offset {at}: {text!r}")
    return tuple(found)


def expected_keys(tokens: dict[str, list[str]]) -> list[ExpectedKey]:
    for token, count in (("ITEM", 7), ("UPGRADE", 8), ("UPGRADED", 8)):
        actual = len(tokens.get(token, []))
        if actual != count:
            fail(f"text.ini [{token}] has {actual} Value rows; expected {count}")

    expected: list[ExpectedKey] = []

    def add(
        family: str,
        key: str,
        arguments: tuple[tuple[str, str, int], ...] = (),
    ) -> None:
        expected.append(ExpectedKey(family, key, arguments))

    genders = ("MALE", "FEMALE")

    # The NameRecord arguments in TownGossip are forced to male for the three
    # rival/name families. CityName slots retain their independent gender
    # metadata. TownGossip's daysAgo is always >= 2, so the __NUM slot is used.
    for branch in ("A", "B"):
        for name_token in ("EVILNAME", "NPCNAME", "TOP10"):
            for first_gender in genders:
                for second_gender in genders:
                    name = f"@{name_token}__MALE0"
                    first_city = f"@CITYNAME__{first_gender}1"
                    second_city = f"@CITYNAME__{second_gender}2"
                    prefix = "The evil Mr. " if name_token == "NPCNAME" else "The evil "
                    if branch == "A":
                        key = (
                            f"{prefix}{name} is on his way to {first_city}, he set sail from "
                            f"{second_city} @__NUM0 days ago.\n"
                        )
                        args = (
                            (name_token, "MALE", 0),
                            ("CITYNAME", first_gender, 1),
                            ("CITYNAME", second_gender, 2),
                            ("__NUM", "", 0),
                        )
                    else:
                        key = (
                            f"{prefix}{name} was seen in {first_city}, but set sail @__NUM0 days ago "
                            f"in the direction of {second_city}.\n"
                        )
                        args = (
                            (name_token, "MALE", 0),
                            ("CITYNAME", first_gender, 1),
                            ("__NUM", "", 0),
                            ("CITYNAME", second_gender, 2),
                        )
                    add(f"Villain{branch}", key, args)

    # @ITEM is a list token, so its ordered text.ini Value is expanded into
    # the lookup key. @NUM has a deliberate runtime distinction: numeric 1 is
    # a literal "1" in the key; greater values use @__NUM0.
    remote_descriptions = (
        "small wealthy city like",
        "small but prosperous city like",
        "large wealthy city like",
        "large prosperous city like",
    )
    for good_index in range(2, 6):
        item_value = tokens["ITEM"][good_index]
        description = remote_descriptions[good_index - 2]
        for gender in genders:
            city = f"@CITYNAME__{gender}0"
            for number_key in ("1", "@__NUM0"):
                numeric_args = () if number_key == "1" else (("__NUM", "", 0),)
                city_args = (("CITYNAME", gender, 0),)
                add(
                    "GoodsLocal",
                    f"'The best place to sell the {item_value} you're hauling is right here in "
                    f"{city}, the merchant's paying {number_key} \x01 per ton.'",
                    city_args + numeric_args,
                )
                add(
                    "GoodsRemote",
                    f"'The best place to sell the {item_value} you're hauling is a {description} "
                    f"{city}, they're paying {number_key} \x01 per ton.'",
                    city_args + numeric_args,
                )

    # @UPGRADE and @UPGRADED expand from their ordered Value lists. Link is
    # descriptive metadata only; LoadTokens consumes these ordered rows.
    for gender in genders:
        for upgrade in tokens["UPGRADE"]:
            add(
                "UpgradeSet",
                f"'The shipwright in @CITYNAME__{gender}0 can upgrade your ship with "
                f"{upgrade} if you like. ",
                (("CITYNAME", gender, 0),),
            )

    for upgraded in tokens["UPGRADED"]:
        add("UpgradeAppend", f"Your ship will {upgraded}.'\n")

    for gender in genders:
        add(
            "DaughterIntroduced",
            f"'I hear you've been introduced to the governor of @CITYNAME__{gender}0's daughter? "
            "Ain't she a real beauty!'",
            (("CITYNAME", gender, 0),),
        )
        add(
            "DaughterNotIntroduced",
            f"'Have you been introduced to the governor of @CITYNAME__{gender}0's daughter? "
            "They say she's a real beauty.'",
            (("CITYNAME", gender, 0),),
        )

    add("LiteralHmmmm", " Hmmmm, I'll note that in my log.\n")
    add(
        "LiteralDaughterIntroduced",
        "'I hear you've been introduced to the governor's daughter. Ain't she a real beauty!'",
    )
    add(
        "LiteralDaughterNotIntroduced",
        "'Have you been introduced to the governor's daughter? They say she's a real beauty.'",
    )
    return expected


def validate_upgrade_enum() -> None:
    source = GAME_TYPES.read_text(encoding="utf-8")
    match = re.search(r"enum\s+eShipUpgrades\s*\{(?P<body>.*?)\};", source, re.S)
    if match is None:
        fail("GameTypes.h: enum eShipUpgrades was not found")
    assignments = re.findall(r"\b(SU_[A-Za-z0-9_]+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*,", match.group("body"))
    upgrades = [(name, int(value, 0)) for name, value in assignments if name != "SU_None"]
    expected_bits = [1 << index for index in range(8)]
    if [value for _, value in upgrades[:8]] != expected_bits:
        fail(f"eShipUpgrades bit/index order changed: {upgrades[:8]}")


def validate() -> None:
    tokens = read_token_values(TEXT_INI)
    rows = read_catalogue(STRINGS_TSV)
    expected = expected_keys(tokens)
    if len(expected) != 87:
        fail(f"generated {len(expected)} Package 3C keys; expected 87")

    expected_by_hash: dict[str, ExpectedKey] = {}
    for entry in expected:
        if entry.hash in expected_by_hash:
            fail(f"Package 3C source preimages collide at {entry.hash}")
        expected_by_hash[entry.hash] = entry
    expected_hashes = set(expected_by_hash)

    all_hashes = [row["hash"].upper() for row in rows]
    duplicates = sorted(key for key, count in Counter(all_hashes).items() if count > 1)
    if duplicates:
        fail(f"strings.tsv contains duplicate hashes: {', '.join(duplicates[:12])}")

    by_hash = {row["hash"].upper(): row for row in rows}
    missing = sorted(expected_hashes - set(by_hash))
    if missing:
        fail(f"missing Package 3C catalogue keys: {', '.join(missing)}")

    # Verify source-backed families independently. This catches accidental
    # extra rows and missing rows even if an unrelated translation happens to
    # contain similar Russian wording.
    expected_goods = {
        entry.hash for entry in expected if entry.family in {"GoodsLocal", "GoodsRemote"}
    }
    item_values = set(tokens["ITEM"][2:6])
    actual_goods = {
        row["hash"].upper()
        for row in rows
        if row["source"]
        and row["source"].startswith("'The best place to sell the ")
        and "you're hauling" in row["source"]
        and "per ton." in row["source"]
        and any(item in row["source"] for item in item_values)
    }
    if actual_goods != expected_goods:
        fail(
            "goods source-row set differs: "
            f"extra={sorted(actual_goods - expected_goods)}, "
            f"missing={sorted(expected_goods - actual_goods)}"
        )

    missing_currency_mark = sorted(
        key for key in expected_goods if "\\x01" not in by_hash[key]["translation"]
    )
    if missing_currency_mark:
        fail(
            "goods translations dropped the required currency control byte 0x01: "
            f"{missing_currency_mark}"
        )

    expected_upgrade_set = {
        entry.hash for entry in expected if entry.family == "UpgradeSet"
    }
    actual_upgrade_set = {
        row["hash"].upper()
        for row in rows
        if row["source"]
        and row["source"].startswith("'The shipwright in ")
        and "can upgrade your ship with " in row["source"]
    }
    if actual_upgrade_set != expected_upgrade_set:
        fail(
            "UPGRADE SetText source-row set differs: "
            f"extra={sorted(actual_upgrade_set - expected_upgrade_set)}, "
            f"missing={sorted(expected_upgrade_set - actual_upgrade_set)}"
        )

    expected_upgrade_append = {
        entry.hash for entry in expected if entry.family == "UpgradeAppend"
    }
    actual_upgrade_append = {
        row["hash"].upper()
        for row in rows
        if row["source"] and row["source"].startswith("Your ship will ")
    }
    if actual_upgrade_append != expected_upgrade_append:
        fail(
            "UPGRADED AppendText source-row set differs: "
            f"extra={sorted(actual_upgrade_append - expected_upgrade_append)}, "
            f"missing={sorted(expected_upgrade_append - actual_upgrade_append)}"
        )

    expected_hmmm = {entry.hash for entry in expected if entry.family == "LiteralHmmmm"}
    actual_hmmm = {
        row["hash"].upper()
        for row in rows
        if row["source"] == " Hmmmm, I'll note that in my log.\n"
    }
    if actual_hmmm != expected_hmmm:
        fail(
            "literal Hmmmm source-row set differs: "
            f"extra={sorted(actual_hmmm - expected_hmmm)}, "
            f"missing={sorted(expected_hmmm - actual_hmmm)}"
        )

    # Villain and daughter rows have intentionally blank source columns in
    # this catalogue. Select only their audited semantic families and exclude
    # Tavern's separately owned prefixed remarks.
    villain_a = {
        row["hash"].upper()
        for row in rows
        if not row["source"]
        and "Трактирщик подзывает" not in row["translation"]
        and re.search(r"@(EVILNAME|NPCNAME|TOP10)__MALE0", row["translation"])
        and re.search(r"@CITYNAME__(MALE|FEMALE)1", row["translation"])
        and re.search(r"@CITYNAME__(MALE|FEMALE)2", row["translation"])
        and "@__NUM0" in row["translation"]
        and re.search(r"на пути в город|направляется в город", row["translation"])
    }
    expected_villain_a = {entry.hash for entry in expected if entry.family == "VillainA"}
    if villain_a != expected_villain_a:
        fail(
            "villain branch-A translation family differs: "
            f"extra={sorted(villain_a - expected_villain_a)}, "
            f"missing={sorted(expected_villain_a - villain_a)}"
        )

    villain_b = {
        row["hash"].upper()
        for row in rows
        if not row["source"]
        and "Трактирщик подзывает" not in row["translation"]
        and re.search(r"@(EVILNAME|NPCNAME|TOP10)__MALE0", row["translation"])
        and re.search(r"@CITYNAME__(MALE|FEMALE)1", row["translation"])
        and re.search(r"@CITYNAME__(MALE|FEMALE)2", row["translation"])
        and "@__NUM0" in row["translation"]
        and re.search(r"был замечен|видели в городе|замечен в городе", row["translation"])
    }
    expected_villain_b = {entry.hash for entry in expected if entry.family == "VillainB"}
    if villain_b != expected_villain_b:
        fail(
            "villain branch-B translation family differs: "
            f"extra={sorted(villain_b - expected_villain_b)}, "
            f"missing={sorted(expected_villain_b - villain_b)}"
        )

    expected_daughter_dynamic = {
        entry.hash for entry in expected
        if entry.family in {"DaughterIntroduced", "DaughterNotIntroduced"}
    }
    actual_daughter_dynamic = {
        row["hash"].upper()
        for row in rows
        if not row["source"]
        and "Трактирщик подзывает" not in row["translation"]
        and (
            "представили губернаторской дочке из города @CITYNAME__" in row["translation"]
            or "знаком с дочкой губернатора @CITYNAME__" in row["translation"]
            or "представлены дочери губернатора города @CITYNAME__" in row["translation"]
        )
    }
    if actual_daughter_dynamic != expected_daughter_dynamic:
        fail(
            "dynamic daughter translation family differs: "
            f"extra={sorted(actual_daughter_dynamic - expected_daughter_dynamic)}, "
            f"missing={sorted(expected_daughter_dynamic - actual_daughter_dynamic)}"
        )

    expected_daughter_literals = {
        entry.hash for entry in expected
        if entry.family in {"LiteralDaughterIntroduced", "LiteralDaughterNotIntroduced"}
    }
    actual_daughter_literals = {
        row["hash"].upper()
        for row in rows
        if not row["source"]
        and "@CITYNAME__" not in row["translation"]
        and (
            "представили губернаторской дочке." in row["translation"]
            or "представлены дочери губернатора?" in row["translation"]
        )
    }
    if actual_daughter_literals != expected_daughter_literals:
        fail(
            "literal daughter translation family differs: "
            f"extra={sorted(actual_daughter_literals - expected_daughter_literals)}, "
            f"missing={sorted(expected_daughter_literals - actual_daughter_literals)}"
        )

    reordered: list[str] = []
    for key, entry in expected_by_hash.items():
        row = by_hash[key]
        actual_sequence = placeholders(row["translation"])
        expected_sequence = entry.placeholders

        # The sequence may differ only at the one source-audited benign
        # indexed reorder. Its multiset must still be identical.
        if Counter(actual_sequence) != Counter(expected_sequence):
            fail(
                f"{key} placeholder kinds/indices differ: "
                f"source={expected_sequence}, translation={actual_sequence}"
            )
        if actual_sequence != expected_sequence:
            allowed_order = (
                ("EVILNAME", "MALE", 0),
                ("CITYNAME", "MALE", 1),
                ("__NUM", "", 0),
                ("CITYNAME", "MALE", 2),
            )
            if key != BENIGN_REORDER or actual_sequence != allowed_order:
                fail(
                    f"{key} placeholder order differs: "
                    f"source={expected_sequence}, translation={actual_sequence}"
                )
            reordered.append(key)

        if key == ORDER_CONTROL and actual_sequence != expected_sequence:
            fail("D17701D0 is the branch-B control and must preserve placeholder order")

        for token, gender, index in actual_sequence:
            if token in {"EVILNAME", "NPCNAME", "TOP10"}:
                if gender != "MALE" or index != 0:
                    fail(f"{key}: invalid {token} placeholder index or gender")
            elif token == "CITYNAME":
                if gender not in {"MALE", "FEMALE"} or index not in {0, 1, 2}:
                    fail(f"{key}: invalid CITYNAME placeholder index or gender")
            elif token == "__NUM":
                if gender or index != 0:
                    fail(f"{key}: invalid numeric placeholder index")
            else:
                fail(f"{key}: unexpected placeholder token {token}")

        if row["source"]:
            if row["source_encoding"].lower() != "cp1251":
                fail(f"{key}: source-backed package row must declare CP1251 encoding")
            if legacy_hash(row["source"]) != key:
                fail(f"{key}: source column does not reproduce its stored lookup hash")

    if reordered != [BENIGN_REORDER]:
        fail(f"expected only 306D04D1 as the benign reorder; found {reordered}")

    # Link is descriptive only at runtime, so the ordered Value rows must
    # explicitly remain aligned with the eight eShipUpgrades bit positions.
    if tuple(tokens["UPGRADE"]) != EXPECTED_UPGRADE_VALUES:
        fail(f"UPGRADE values no longer match eShipUpgrades[0..7]: {tokens['UPGRADE']}")
    if tuple(tokens["UPGRADED"]) != EXPECTED_UPGRADED_VALUES:
        fail(f"UPGRADED values no longer match eShipUpgrades[0..7]: {tokens['UPGRADED']}")

    validate_upgrade_enum()
    print(
        "Package 3C catalogue contract passed: 87 keys, "
        "86 source-order-preserving, 306D04D1 benign reorder, "
        "D17701D0 order-preserving control."
    )


if __name__ == "__main__":
    try:
        validate()
    except (AssertionError, OSError, UnicodeError, csv.Error) as error:
        print(f"Package 3C catalogue contract FAILED: {error}", file=sys.stderr)
        raise SystemExit(1)
