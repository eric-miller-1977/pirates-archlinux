#!/usr/bin/env python3
"""Regression contracts for the UTF-8 Russian credits asset and its runtime path."""

import hashlib
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
CREDITS_PATH = ROOT / "localization/ru/Credits_ENU.txt"
CREDITS_CP1251_PATH = ROOT / "localization/ru/Credits_CP1251_ENU.txt"
EXPECTED_UTF8_SHA256 = "e76f49b6229a379fb8117b223ab9e734d9e69cc5219f73941f3fecfb2f2d40d0"


class CreditsUtf8RuntimeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.raw = CREDITS_PATH.read_bytes()
        cls.text = cls.raw.decode("utf-8", errors="strict")

    def test_resource_is_bomless_nul_free_utf8_with_exact_decoded_content(self):
        self.assertFalse(self.raw.startswith(b"\xef\xbb\xbf"))
        self.assertNotIn(b"\x00", self.raw)
        self.assertEqual(len(self.raw), 12185)
        self.assertEqual(hashlib.sha256(self.raw).hexdigest(), EXPECTED_UTF8_SHA256)
        self.assertEqual(self.text.encode("utf-8"), self.raw)
        self.assertEqual(len(self.text), 9087)

    def test_line_boundaries_and_empty_lines_are_preserved(self):
        self.assertEqual(self.text.count("\r\n"), 556)
        self.assertEqual(self.text.count("\n"), 556)
        self.assertEqual(self.text.count("\r"), 556)
        self.assertEqual(len(self.text.splitlines()), 556)
        self.assertEqual(sum(not line for line in self.text.splitlines()), 179)
        self.assertTrue(self.text.endswith("\r\n"))

    def test_credits_formatting_directives_and_font_references_are_valid(self):
        lines = self.text.splitlines()
        directives = [line for line in lines if "|" in line]
        self.assertEqual(len(directives), 126)
        for line_number, line in enumerate(lines, start=1):
            if "|" not in line:
                continue
            with self.subTest(line=line_number):
                self.assertTrue(line.startswith("|"))
                self.assertEqual(line.count("|"), 2)
                fields = line[1:line.index("|", 1)].split(";")
                self.assertIn(len(fields), (1, 2))
                self.assertTrue(fields[0].isdigit())
                if len(fields) == 2:
                    self.assertEqual(fields[1], "capt kidd 48pt")
                self.assertTrue(line.rsplit("|", 1)[1])

    def test_cyrillic_latin_names_and_supported_punctuation_are_unchanged(self):
        self.assertIn("Дизайнер/Программист", self.text)
        self.assertIn("Sid Meier", self.text)
        self.assertIn("Firaxis Games", self.text)
        self.assertIn("Casey O’Toole", self.text)
        self.assertIn("“Apprentice”", self.text)

    def test_cp1251_companion_is_exact_and_preserves_credit_layout(self):
        cp1251_raw = CREDITS_CP1251_PATH.read_bytes()
        self.assertFalse(cp1251_raw.startswith(b"\xef\xbb\xbf"))
        self.assertNotIn(b"\x00", cp1251_raw)
        cp1251_text = cp1251_raw.decode("cp1251", errors="strict")
        self.assertEqual(cp1251_text, self.text)
        self.assertEqual(cp1251_text.count("\r\n"), 556)
        self.assertEqual(cp1251_text.count("\n"), 556)
        self.assertEqual(cp1251_text.count("\r"), 556)
        self.assertEqual(len(cp1251_text.splitlines()), 556)
        self.assertEqual(sum(not line for line in cp1251_text.splitlines()), 179)
        self.assertEqual(sum("|" in line for line in cp1251_text.splitlines()), 126)
        self.assertTrue(cp1251_text.endswith("\r\n"))

    def test_show_credits_selects_encoding_specific_resource_before_reading(self):
        source = (ROOT / "src/ui/HallOfFame.cpp").read_text(encoding="utf-8")
        show_start = source.index("void ShowCredits()")
        show_end = source.index("String GetRetirementPortraitPath", show_start)
        show = source[show_start:show_end]

        self.assertIn('#include "ui/CreditsResource.h"', source)
        self.assertIn(
            "String languageCode = g_textFormatter.GetLanguageCode();\n"
            '    path = "Credits" + languageCode + ".txt";\n'
            "    const char* russianCreditsPath = GetRussianCreditsResourcePath(g_textFormatter.m_language == LANGUAGE_RUSSIAN, languageCode.m_chars);\n"
            "    if (russianCreditsPath != NULL) {\n"
            "        path = russianCreditsPath;\n"
            "    }",
            show,
        )
        self.assertIn(
            "#ifdef PIRATES_MODERN\n"
            "    ReadCreditsTextLines<NiTArray<String>, String>(\n"
            "        &lines, path.m_chars, ReadUtf8TextAsset, ReadTextAssetLines);\n"
            "#else\n"
            "    ReadTextAssetLines(&lines, path.m_chars, true);\n"
            "#endif",
            show,
        )
        self.assertIn("GetHudTextHeight(fonts[i], line.m_chars)", show)
        self.assertIn("DrawHudText(fonts[i], text,", show)




if __name__ == "__main__":
    unittest.main()
