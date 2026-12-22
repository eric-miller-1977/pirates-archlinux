"""Encoding contract for the original English runtime text resources.

The files are maintained as UTF-8, then narrowed to Windows-1252 at runtime for the
original single-byte English bitmap-font map.
"""

from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]
ENGLISH_TEXT_FILES = (
    "resources/Assets/Pak1/text.ini",
    "resources/Assets/lang0/citynames_enu.txt",
    "resources/Assets/lang0/credits_enu.txt",
    "resources/Assets/lang0/keymap_enu.ini",
    "resources/Assets/lang0/laptop_enu.ini",
    "resources/Assets/lang0/location_names_enu.txt",
    "resources/Assets/lang0/opedia_enu.txt",
    "resources/Assets/lang0/piratenames_enu.txt",
    "resources/Assets/lang0/piratesopening1_enu.txt",
    "resources/Assets/lang0/piratesopening2_enu.txt",
    "resources/Assets/lang0/shipnames_enu.txt",
)


class EnglishRuntimeTextEncodingTests(unittest.TestCase):
    def test_english_runtime_text_resources_are_utf8_with_bom(self):
        for relative_path in ENGLISH_TEXT_FILES:
            with self.subTest(path=relative_path):
                data = (ROOT / relative_path).read_bytes()
                self.assertTrue(
                    data.startswith(bytes.fromhex("efbbbf")),
                    "English runtime text must declare UTF-8 with a BOM",
                )
                text = data[3:].decode("utf-8")
                try:
                    text.encode("cp1252")
                except UnicodeEncodeError as error:
                    self.fail(
                        f"{relative_path} contains a character outside the legacy "
                        f"Windows-1252 font map: {error}"
                    )

    def test_english_credits_keep_cp1252_smart_punctuation(self):
        data = (ROOT / "resources/Assets/lang0/credits_enu.txt").read_bytes()
        credits = data[3:].decode("utf-8")
        for character in ("’", "“", "”", "©", "®"):
            with self.subTest(character=character):
                self.assertIn(character, credits)


if __name__ == "__main__":
    unittest.main()
