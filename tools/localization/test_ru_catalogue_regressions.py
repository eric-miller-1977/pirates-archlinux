"""Regression tests for the Russian runtime translation catalogues."""

from __future__ import annotations

import csv
import re
import unittest
from collections import Counter
from pathlib import Path

from validate_string_catalog import validate_catalogue

ROOT = Path(__file__).resolve().parents[2]
RU = ROOT / "localization" / "ru"
STRINGS = RU / "strings.tsv"
DYNAMIC = RU / "strings-dynamic.tsv"
TEXT_INI = RU / "text.ini"

GENDER_SUFFIXES = (
    "__FEMALE",
    "__NEUTER",
    "__MALE",
    "__MP",
    "__FP",
    "__NP",
)
ALLOWED_GENDER_SUFFIXES = {
    "__GEN": set(GENDER_SUFFIXES),
    "__PER": {"__MALE", "__FEMALE"},
    "__MALE": {"__MALE"},
    "__FEMALE": {"__FEMALE"},
    "__NEUTER": {"__NEUTER"},
    "__MP": {"__MP"},
    "__FP": {"__FP"},
    "__NP": {"__NP"},
    "__SING": {"__MALE", "__FEMALE", "__NEUTER"},
    "__PLUR": {"__MP", "__FP", "__NP"},
}
README = RU / "README.md"

UNSUPPORTED_GLYPHS = re.compile(r"[—–]")
STATIC_SINGULAR_ERRORS = (
    re.compile(r"(?<![\w@])1\s+дней\b"),
    re.compile(r"(?<![\w@])1\s+золотых\b"),
)
PLACEHOLDER = re.compile(r"@[A-Z_][A-Z0-9_]*")
NATIONALITY_MASCULINE = (
    "английский|испанский|французский|голландский|индейский|"
    "пиратский|поселенческий|иезуитский"
)
BAD_BRIGANTINE_AGREEMENT = re.compile(
    rf"\b(?:{NATIONALITY_MASCULINE})\s+бригантин(?:а|ы|е|у|ой|ою)\b",
    re.IGNORECASE,
)
BAD_CANOE_AGREEMENT = re.compile(
    rf"\b(?:{NATIONALITY_MASCULINE})\s+боев(?:ое|ая|ый)\s+каноэ\b",
    re.IGNORECASE,
)
BAD_NEUTER_CANOE_MODIFIER = re.compile(
    r"\bнеплохой\s+(?:английское|испанское|французское|голландское|индейское|"
    r"пиратское|поселенческое|иезуитское)\s+боевое\s+каноэ\b",
    re.IGNORECASE,
)

def read_rows(path: Path) -> list[dict[str, str]]:
    with path.open("r", encoding="utf-8-sig", newline="") as stream:
        return list(csv.DictReader(stream, delimiter="\t"))


def normalized_placeholders(value: str) -> Counter[str]:
    return Counter(
        re.sub(r"__(?:MALE|FEMALE|NEUTER)(?=\d)", "__GENDER", token)
        for token in PLACEHOLDER.findall(value)
    )


class RussianCatalogueRegressionTests(unittest.TestCase):
    def test_static_catalogue_count_matches_documented_coverage(self):
        self.assertEqual(len(read_rows(STRINGS)), 18_397)
        readme = README.read_text(encoding="utf-8")
        self.assertEqual(readme.count("18,397 unique translations"), 1)
        self.assertEqual(readme.count("18,397 unique code-embedded translations"), 1)

    def test_validator_accepts_both_runtime_catalogues(self):
        # Also checks source hashes, duplicate hashes across both files,
        # unsupported typographic dashes and CP1251 encodability.
        self.assertGreater(validate_catalogue(STRINGS), 18_397)

    def test_tavern_war_status_template_is_translated(self):
        rows = {
            row["hash"].upper(): row
            for row in read_rows(DYNAMIC)
            if row.get("hash")
        }
        row = rows.get("7E0BD30A")
        self.assertIsNotNone(row, "tavern war-status template is missing")
        self.assertEqual(row["source"], "@NATION0 is at war with @NATION1")
        self.assertEqual(
            row["translation"],
            "@NATION0 и @NATION1 находятся в состоянии войны",
        )

    def test_catalogue_headers_and_record_shapes_are_stable(self):
        expected = ["hash", "source", "translation", "source_encoding"]
        for path in (STRINGS, DYNAMIC):
            with self.subTest(catalogue=path.name):
                with path.open("r", encoding="utf-8-sig", newline="") as stream:
                    reader = csv.DictReader(stream, delimiter="\t")
                    self.assertEqual(reader.fieldnames, expected)
                    for row in reader:
                        self.assertEqual(set(row), set(expected))
                        self.assertTrue(row["hash"])

    def test_translations_do_not_use_unsupported_typographic_dashes(self):
        for path in (STRINGS, DYNAMIC):
            with self.subTest(catalogue=path.name):
                for row in read_rows(path):
                    translation = row.get("translation") or ""
                    self.assertIsNone(
                        UNSUPPORTED_GLYPHS.search(translation),
                        f"{path.name}: unsupported glyph in hash {row.get('hash')}",
                    )

    def test_russian_yo_letters_are_not_classified_as_unsupported(self):
        self.assertIsNone(UNSUPPORTED_GLYPHS.search("Ёж и ёлка"))

    def test_fixed_singular_quantities_use_singular_russian_forms(self):
        for path in (STRINGS, DYNAMIC):
            with self.subTest(catalogue=path.name):
                for row in read_rows(path):
                    translation = row.get("translation") or ""
                    for pattern in STATIC_SINGULAR_ERRORS:
                        self.assertIsNone(
                            pattern.search(translation),
                            f"{path.name}: fixed singular quantity has plural form "
                            f"in hash {row.get('hash')}: {translation!r}",
                        )

    def test_variable_number_templates_are_not_mistaken_for_fixed_quantities(self):
        translations = [
            row.get("translation") or ""
            for path in (STRINGS, DYNAMIC)
            for row in read_rows(path)
        ]
        self.assertTrue(any(re.search(r"@__NUM1 д(?:ень|ней)", value) for value in translations))
        self.assertTrue(any("@__NUM1 золотых" in value for value in translations))
        self.assertTrue(any("@__NUM1 день" in value for value in translations))

    def test_ship_type_adjectives_match_brigantine_and_canoe_grammatical_gender(self):
        for path in (STRINGS, DYNAMIC):
            with self.subTest(catalogue=path.name):
                for row in read_rows(path):
                    translation = row.get("translation") or ""
                    for pattern in (
                        BAD_BRIGANTINE_AGREEMENT,
                        BAD_CANOE_AGREEMENT,
                        BAD_NEUTER_CANOE_MODIFIER,
                    ):
                        self.assertIsNone(
                            pattern.search(translation),
                            f"{path.name}: ship-type agreement error in hash "
                            f"{row.get('hash')}: {translation!r}",
                        )

    def test_all_known_source_entries_preserve_runtime_placeholders(self):
        for path in (STRINGS, DYNAMIC):
            with self.subTest(catalogue=path.name):
                for row in read_rows(path):
                    source = row.get("source") or ""
                    if not source:
                        continue
                    self.assertEqual(
                        normalized_placeholders(source),
                        normalized_placeholders(row.get("translation") or ""),
                        f"{path.name}: placeholder mismatch in hash {row.get('hash')}",
                    )

    def test_fluet_ship_name_translation_preserves_runtime_placeholders(self):
        rows = {
            row["hash"].upper(): row
            for row in read_rows(DYNAMIC)
            if row.get("hash")
        }
        row = rows.get("85444142")
        self.assertIsNotNone(row, "dynamic entry 85444142 is missing")
        self.assertIn("@SHIPNAME__FEMALE0", row["source"])
        self.assertIn("@SHIPNAME__FEMALE0", row["translation"])
        self.assertEqual(
            normalized_placeholders(row["source"]),
            normalized_placeholders(row["translation"]),
        )


    def test_all_placeholders_reference_declared_text_ini_groups(self):
        declared_types = {}
        current_group = None
        for line in TEXT_INI.read_text(encoding="cp1251").splitlines():
            section = re.match(r"^\s*\[([A-Za-z0-9_]+)\]\s*$", line)
            if section:
                current_group = section.group(1).upper()
                continue
            value_type = re.match(r"^\s*Type\s*=\s*(__[A-Za-z]+)\s*$", line, re.IGNORECASE)
            if current_group and value_type:
                declared_types[current_group] = value_type.group(1).upper()

        self.assertTrue(declared_types, "text.ini contains no parsed token declarations")
        unique_tokens = set()
        for path in (STRINGS, DYNAMIC):
            for row in read_rows(path):
                translation = row.get("translation") or ""
                for match in PLACEHOLDER.finditer(translation):
                    token = re.sub(r"\d+$", "", match.group(0)[1:].upper())
                    suffix = None
                    if token.startswith("__"):
                        group = token[2:]
                    else:
                        suffix = next(
                            (candidate for candidate in GENDER_SUFFIXES if token.endswith(candidate)),
                            None,
                        )
                        group = token[:-len(suffix)] if suffix else token

                    key = (group, suffix)
                    if key in unique_tokens:
                        continue
                    unique_tokens.add(key)
                    self.assertIn(
                        group,
                        declared_types,
                        f"{path.name}: {match.group(0)} references missing text.ini group {group}",
                    )
                    declared_type = declared_types[group]
                    if suffix:
                        self.assertIn(
                            suffix,
                            ALLOWED_GENDER_SUFFIXES.get(declared_type, set()),
                            f"{path.name}: {match.group(0)} is incompatible with "
                            f"{group} type {declared_type}",
                        )


    def test_opening_cinematics_use_the_edited_russian_text(self):
        rows = {
            (row["resource"], row["key"]): row["translation"]
            for row in read_rows(RU / "catalogue.tsv")
        }
        self.assertEqual(
            rows[("lang0/piratesopening1_enu.txt", "4")],
            "Много лет семья оставалась в долгу перед маркизом де ла Монтальбаном,",
        )
        self.assertEqual(
            rows[("lang0/piratesopening1_enu.txt", "16")],
            "- поклявшись спасти семью и однажды\\nотомстить маркизу за его гнусный поступок.",
        )
        self.assertEqual(
            rows[("lang0/piratesopening2_enu.txt", "3")],
            "Плавание через океан обернулось чередой ужасов и жестокостей.",
        )
        self.assertEqual(
            rows[("lang0/piratesopening2_enu.txt", "10")],
            "Возмездие еще впереди.",
        )

    def test_city_trade_descriptions_use_consistent_editorial_language(self):
        rows = {
            row["key"]: row["translation"]
            for row in read_rows(RU / "catalogue.tsv")
            if row["resource"] == "text.ini" and row["key"].startswith("UNIQUES:")
        }
        self.assertEqual(len(rows), 44)
        self.assertEqual(rows["UNIQUES:3"], "Сахара здесь обычно в избытке.")
        self.assertEqual(
            rows["UNIQUES:23"],
            "В Панаме торговля подчинена строгим правилам. Ее купцы обычно имеют дело лишь с благонадежными испанскими моряками.",
        )


if __name__ == "__main__":
    unittest.main()
