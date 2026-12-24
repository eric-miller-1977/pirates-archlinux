#!/usr/bin/env python3
"""Check Russian runtime resource encodings and shipped font glyph coverage."""

from pathlib import Path
import unittest

from validate_string_catalog import read_bitmap_font_glyphs


ROOT = Path(__file__).resolve().parents[2]
RUNTIME_TEXT_FILES_CP1251 = (
    "localization/ru/CityNames_ENU.txt",
    "localization/ru/Location_Names_ENU.txt",
    "localization/ru/PirateNames_ENU.txt",
    "localization/ru/ShipNames_ENU.txt",
    "localization/ru/text.ini",
)
CREDITS_UTF8 = "localization/ru/Credits_ENU.txt"
CREDITS_CP1251 = "localization/ru/Credits_CP1251_ENU.txt"
OPENING_SUBTITLE_FILES_UTF8 = (
    "localization/ru/lang0/piratesopening1_enu.txt",
    "localization/ru/lang0/piratesopening2_enu.txt",
)
PEDIA_UTF8 = "localization/ru/opedia_ENU.txt"

RUSSIAN_FONTS = (
    "localization/ru/capt kidd 30pt.fnt",
    "localization/ru/capt kidd 48pt.fnt",
    "localization/ru/newfontwithbuttons_150.fnt",
    "localization/ru/pirateshand.fnt",
    "localization/ru/signupfont_48pt.fnt",
)


class RuntimeTextEncodingTests(unittest.TestCase):
    def test_legacy_runtime_text_files_remain_cp1251(self):
        for relative_path in RUNTIME_TEXT_FILES_CP1251:
            with self.subTest(path=relative_path):
                data = (ROOT / relative_path).read_bytes()
                self.assertFalse(data.startswith(bytes.fromhex("efbbbf")))
                with self.assertRaises(UnicodeDecodeError,
                                       msg=f"{relative_path} unexpectedly became UTF-8"):
                    data.decode("utf-8")
                decoded = data.decode("cp1251")
                self.assertRegex(decoded, r"[А-Яа-я]")

    def test_credits_utf8_and_cp1251_resources_have_identical_text(self):
        utf8_data = (ROOT / CREDITS_UTF8).read_bytes()
        cp1251_data = (ROOT / CREDITS_CP1251).read_bytes()
        for data in (utf8_data, cp1251_data):
            self.assertFalse(data.startswith(bytes.fromhex("efbbbf")))
            self.assertNotIn(b"\x00", data)

        utf8_text = utf8_data.decode("utf-8", errors="strict")
        cp1251_text = cp1251_data.decode("cp1251", errors="strict")
        self.assertEqual(cp1251_text, utf8_text)
        self.assertRegex(utf8_text, r"[А-Яа-я]")
        self.assertIn("Дизайнер/Программист", utf8_text)
        self.assertIn("Firaxis Games", utf8_text)
        self.assertEqual(utf8_text.count("\r\n"), cp1251_text.count("\r\n"))
        self.assertEqual(utf8_text.count("|"), cp1251_text.count("|"))
        self.assertEqual(
            sum(not line for line in utf8_text.splitlines()),
            sum(not line for line in cp1251_text.splitlines()),
        )

    def test_pirateopedia_is_utf8_without_bom(self):
        data = (ROOT / PEDIA_UTF8).read_bytes()
        self.assertFalse(data.startswith(bytes.fromhex("efbbbf")),
                         "the explicit UTF-8 Pedia loader strips a BOM")
        text = data.decode("utf-8", errors="strict")
        self.assertIn("Порт", text)
        self.assertNotIn("\\x00", text)

    def test_opening_movie_subtitles_are_valid_utf8_without_bom(self):
        for relative_path in OPENING_SUBTITLE_FILES_UTF8:
            with self.subTest(path=relative_path):
                data = (ROOT / relative_path).read_bytes()
                self.assertFalse(data.startswith(bytes.fromhex("efbbbf")))
                decoded = data.decode("utf-8")
                self.assertNotIn("\x00", decoded)
                self.assertRegex(decoded, r"[А-Яа-я]")

    def test_runtime_text_files_use_glyphs_shared_by_all_russian_fonts(self):
        glyph_tables = [
            read_bitmap_font_glyphs(ROOT / relative_path)
            for relative_path in RUSSIAN_FONTS
        ]
        supported = set.intersection(*glyph_tables)
        ignored = set(b" \t\r\n")
        all_runtime_files = (
            RUNTIME_TEXT_FILES_CP1251
            + (CREDITS_UTF8, CREDITS_CP1251)
            + OPENING_SUBTITLE_FILES_UTF8
        )
        for relative_path in all_runtime_files:
            data = (ROOT / relative_path).read_bytes()
            if relative_path == CREDITS_UTF8 or relative_path in OPENING_SUBTITLE_FILES_UTF8:
                # Modern rendering maps UTF-8 scalars to legacy font slots; subtitle behaviour is unchanged.
                data = data.decode("utf-8").encode("cp1251")
            # Vertical bars in either credits file delimit formatting directives; they are not drawn glyphs.
            if relative_path in (CREDITS_UTF8, CREDITS_CP1251):
                ignored.add(ord("|"))
            missing = sorted(set(data) - supported - ignored)
            with self.subTest(path=relative_path):
                self.assertFalse(
                    missing,
                    f"{relative_path} contains bytes without shared Russian font glyphs: "
                    + ", ".join(f"0x{value:02X}" for value in missing),
                )


if __name__ == "__main__":
    unittest.main()
