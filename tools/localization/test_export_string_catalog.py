import csv
import struct
import tempfile
import unittest
from pathlib import Path

from export_string_catalog import export_catalogue, source_hash
from validate_string_catalog import validate_catalogue


def make_stbl(entries):
    encoded = [(key, text.encode("cp1251")) for key, text in entries]
    width = max((len(text) for _, text in encoded), default=0)
    count = len(encoded)
    index = bytearray()
    data = bytearray()
    for position, (key, text) in enumerate(encoded):
        index.extend(struct.pack("<II", key, position))
        data.extend(struct.pack("<I", len(text)))
        data.extend(text)
        data.extend(b"\0" * (width - len(text)))
    header = struct.pack("<4s6I", b"STBL", 1, 25, 0, count, width, count * 8)
    return header + index + data


class StringCatalogueTests(unittest.TestCase):
    def test_import_preserves_legacy_hashes_and_curated_source_rows(self):
        hello_hash = source_hash("Hello", "ascii")
        legacy_hash = source_hash("Legacy phrase", "ascii")
        base = make_stbl([
            (hello_hash, "Старый перевод"),
            (legacy_hash, "Перевод 1С"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            table = Path(directory) / "str_RUS.STR"
            catalogue = Path(directory) / "strings.tsv"
            table.write_bytes(base)
            with catalogue.open("w", encoding="utf-8", newline="") as stream:
                writer = csv.DictWriter(stream, fieldnames=("source", "translation", "source_encoding"),
                                        delimiter="\t", lineterminator="\n")
                writer.writeheader()
                writer.writerow({"source": "Hello", "translation": "Привет", "source_encoding": "ascii"})

            self.assertEqual(export_catalogue(table, catalogue, expected_count=2), 2)
            with catalogue.open("r", encoding="utf-8", newline="") as stream:
                rows = list(csv.DictReader(stream, delimiter="\t"))

            by_hash = {int(row["hash"], 16): row for row in rows}
            self.assertEqual(by_hash[hello_hash]["translation"], "Привет")
            self.assertEqual(by_hash[legacy_hash]["translation"], "Перевод 1С")
            self.assertEqual(by_hash[legacy_hash]["source"], "")
            self.assertEqual(validate_catalogue(catalogue), 2)

    def test_validator_detects_a_source_hash_mismatch(self):
        with tempfile.TemporaryDirectory() as directory:
            catalogue = Path(directory) / "strings.tsv"
            catalogue.write_text(
                "hash\tsource\ttranslation\tsource_encoding\n"
                "00000001\tHello\tПривет\tcp1252\n",
                encoding="utf-8",
            )
            with self.assertRaisesRegex(ValueError, "source hashes to"):
                validate_catalogue(catalogue)

    def test_validator_rejects_typographic_dashes(self):
        for character in ("—", "–"):
            with self.subTest(character=character), tempfile.TemporaryDirectory() as directory:
                catalogue = Path(directory) / "strings.tsv"
                catalogue.write_text(
                    "hash\tsource\ttranslation\tsource_encoding\n"
                    f"00000001\t\tТекст {character} символ\t\n",
                    encoding="utf-8",
                )
                with self.assertRaisesRegex(ValueError, "Russian bitmap font"):
                    validate_catalogue(catalogue)

    def test_multiline_and_quoted_fields_survive_export(self):
        source_hash_value = source_hash("first\nsecond", "ascii")
        base = make_stbl([(source_hash_value, "первая\nвторая")])
        with tempfile.TemporaryDirectory() as directory:
            table = Path(directory) / "table.STR"
            catalogue = Path(directory) / "strings.tsv"
            table.write_bytes(base)
            with catalogue.open("w", encoding="utf-8", newline="") as stream:
                writer = csv.DictWriter(stream, fieldnames=("source", "translation"),
                                        delimiter="\t", lineterminator="\n")
                writer.writeheader()
            export_catalogue(table, catalogue, expected_count=1)
            with catalogue.open("r", encoding="utf-8", newline="") as stream:
                rows = list(csv.DictReader(stream, delimiter="\t"))
            self.assertEqual(rows[0]["translation"], "первая\nвторая")


if __name__ == "__main__":
    unittest.main()
