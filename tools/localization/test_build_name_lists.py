import tempfile
import unittest
from pathlib import Path

from build_name_lists import build_name_lists


class NameListBuilderTests(unittest.TestCase):
    def write_sources(self, root: Path, translated: dict[str, str] | None = None) -> tuple[Path, Path]:
        gog = root / "gog"
        one_c = root / "one-c"
        (gog / "lang0").mkdir(parents=True)
        one_c.mkdir(parents=True)

        originals = {
            "citynames_enu.txt": "#CITY_NAMES\nAntigua, M\nBarbados, M\n",
            "location_names_enu.txt": "#SPANISH VILLAGE NAMES\nHavana, M\nAlbuquerque-Nuevo, M\n",
            "shipnames_enu.txt": "#SPANISH MERCHANT SHIPS\nNina, M\nAntonio, M\n",
            "piratenames_enu.txt": "; Names stay in this order\n#TOP10\nHenry Morgan\nCaptain Kidd\n",
        }
        for name, original in originals.items():
            (gog / "lang0" / name).write_text(original, encoding="utf-8-sig")
            value = (translated or {}).get(name)
            if value is None:
                value = (
                    original.replace("Antigua", "Антигуа")
                    .replace("Barbados", "Барбадос")
                    .replace("Havana", "Гавана")
                    .replace("Albuquerque-Nuevo", "Альбукерке-Нуэво")
                    .replace("Nina", "Нинья")
                    .replace("Antonio", "Антонио")
                    .replace("Henry Morgan", "Генри Морган")
                    .replace("Captain Kidd", "Кэп Инкогнито")
                )
            (one_c / name).write_text(value, encoding="utf-8-sig")
        return gog, one_c

    def test_builds_four_root_level_cp1251_files_without_bom(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            output = root / "output"

            written = build_name_lists(gog, one_c, output)

            self.assertEqual(
                [path.name for path in written],
                [
                    "CityNames_ENU.txt",
                    "Location_Names_ENU.txt",
                    "ShipNames_ENU.txt",
                    "PirateNames_ENU.txt",
                ],
            )
            data = (output / "CityNames_ENU.txt").read_bytes()
            self.assertFalse(data.startswith(b"\xef\xbb\xbf"))
            self.assertIn("Антигуа".encode("cp1251"), data)

            expected_names = {
                "Location_Names_ENU.txt": "Альбукерке-Нуэво",
                "PirateNames_ENU.txt": "Кэп Инкогнито",
                "ShipNames_ENU.txt": "Антонио",
            }
            for filename, expected in expected_names.items():
                runtime_data = (output / filename).read_bytes()
                self.assertIn(expected.encode("cp1251"), runtime_data)
                self.assertEqual(
                    runtime_data.decode("cp1251").encode("cp1251"),
                    runtime_data,
                )
                self.assertFalse(runtime_data.startswith(b"\xef\xbb\xbf"))

    def test_generated_name_lists_preserve_yo_letters(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(
                root,
                {"citynames_enu.txt": "#CITY_NAMES\\nЁж, M\\nёлка, F\\n"},
            )
            output = root / "output"

            build_name_lists(gog, one_c, output)

            data = (output / "CityNames_ENU.txt").read_bytes()
            self.assertIn("Ёж".encode("cp1251"), data)
            self.assertIn("ёлка".encode("cp1251"), data)
            self.assertEqual(data.decode("cp1251").encode("cp1251"), data)

    def test_allows_russian_grammatical_gender_to_differ_from_english(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            path = one_c / "citynames_enu.txt"
            path.write_text(
                "#CITY_NAMES\nАнтигуа, F\nБарбадос, M\n", encoding="utf-8-sig"
            )

            written = build_name_lists(gog, one_c, root / "output")

            self.assertEqual(len(written), 4)
            self.assertIn(
                "Антигуа, F".encode("cp1251"),
                (root / "output" / "CityNames_ENU.txt").read_bytes(),
            )

    def test_rejects_a_different_section_layout(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            path = one_c / "shipnames_enu.txt"
            path.write_text("#FRENCH MERCHANT SHIPS\nНинья, F\n", encoding="utf-8-sig")

            with self.assertRaisesRegex(ValueError, "structure"):
                build_name_lists(gog, one_c, root / "output")

    def test_rejects_an_invalid_gender_marker(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            path = one_c / "citynames_enu.txt"
            path.write_text("#CITY_NAMES\nАнтигуа, X\nБарбадос, M\n", encoding="utf-8-sig")

            with self.assertRaisesRegex(ValueError, "M/F/N"):
                build_name_lists(gog, one_c, root / "output")

    def test_strips_1c_uppercase_markup_from_names(self):
        from build_name_lists import encode_runtime_text

        result = encode_runtime_text(
            "^U[Сент]-Киттс, M; ^U[Пор]-^U[де]-Пэ, M",
            "citynames_enu.txt",
        )
        self.assertEqual(
            result.decode("cp1251"),
            "Сент-Киттс, M; Пор-де-Пэ, M",
        )

    def test_rejects_characters_outside_cp1251(self):
        from build_name_lists import encode_runtime_text

        with self.assertRaisesRegex(ValueError, "cannot be represented"):
            encode_runtime_text("Pirate Ω", "sample.txt")


if __name__ == "__main__":
    unittest.main()
