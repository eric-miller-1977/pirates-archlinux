import tempfile
import unittest
from pathlib import Path

from build_long_text import (
    build_long_text,
    encode_runtime_text,
    validate_credits,
    validate_pedia,
)


class LongTextBuilderTests(unittest.TestCase):
    def test_preserves_yo_and_cp1251_punctuation_exactly(self):
        text = "Ёж и ёлка; йод; O’Toole — “quote”… №"
        self.assertEqual(encode_runtime_text(text, "test"), text.encode("cp1251"))

    def test_rejects_unrepresentable_symbols_without_transliteration(self):
        for text, codepoint in (("карта 🧭", r"U\+1F9ED"), ("Café", r"U\+00E9")):
            with self.subTest(text=text):
                with self.assertRaisesRegex(ValueError, codepoint):
                    encode_runtime_text(text, "test")

    def test_validates_pedia_article_and_link_markers(self):
        validate_pedia(
            "%Порт%\n#pedia_port.dds, 0, 0, 256, 256, 75\n"
            "Город <L:Антигуа>Антигуа</L> на острове.\n"
        )

    def test_accepts_single_prefix_pedia_article_title_marker(self):
        validate_pedia(
            "%Курсы к ветру\n#pedia_diagram_wind.dds, 0, 0, 1024, 512, 75\n"
            "Описание схемы.\n"
        )

    def test_rejects_empty_pedia_article_title_marker(self):
        with self.assertRaisesRegex(ValueError, "malformed article title marker"):
            validate_pedia("%\n#pedia_port.dds, 0, 0, 256, 256, 75\n")

    def test_rejects_unbalanced_pedia_links(self):
        with self.assertRaisesRegex(ValueError, "unbalanced"):
            validate_pedia("%Порт%\n#pedia_port.dds, 0, 0, 256, 256, 75\nОписание <L:Антигуа>Антигуа.\n")

    def test_validates_credits_format_directives(self):
        validate_credits("|100|Дизайнер\nSid Meier\n|75;capt kidd 48pt|Производство\n")

    def test_rejects_malformed_credits_directive(self):
        with self.assertRaisesRegex(ValueError, "malformed"):
            validate_credits("|100;capt kidd 48pt Производство\n")

    def test_builds_utf8_and_cp1251_credits_and_utf8_pedia_without_bom(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            source = root / "one-c"
            output = root / "locale"
            source.mkdir()
            (source / "credits_enu.txt").write_text(
                "\ufeff|100|Ёж и O’Toole — “Apprentice”\r\nИмя\r\n", encoding="utf-8"
            )
            (source / "opedia_enu.txt").write_text(
                "\ufeff%Ёж%\r\n#pedia_hedgehog.dds, 0, 0, 256, 256, 75\r\n"
                "Короткий текст с <L:йод>йодом</L>.\r\n",
                encoding="utf-8",
            )

            written = build_long_text(source, output)

            self.assertEqual(
                [path.name for path in written],
                ["Credits_ENU.txt", "Credits_CP1251_ENU.txt", "opedia_ENU.txt"],
            )
            credits_utf8 = (output / "Credits_ENU.txt").read_bytes()
            credits_cp1251 = (output / "Credits_CP1251_ENU.txt").read_bytes()
            pedia = (output / "opedia_ENU.txt").read_bytes()
            for data in (credits_utf8, credits_cp1251, pedia):
                self.assertFalse(data.startswith(b"\xef\xbb\xbf"))
                self.assertNotIn(b"\x00", data)

            decoded_credits = credits_utf8.decode("utf-8", errors="strict")
            self.assertEqual(
                decoded_credits,
                "|100|Ёж и O’Toole — “Apprentice”\r\nИмя\r\n",
            )
            self.assertEqual(credits_cp1251.decode("cp1251"), decoded_credits)
            self.assertEqual(decoded_credits.count("\r\n"), 2)
            self.assertEqual(decoded_credits.count("|"), 2)
            self.assertEqual(decoded_credits.encode("utf-8"), credits_utf8)
            decoded_pedia = pedia.decode("utf-8")
            self.assertIn("Ёж", decoded_pedia)
            self.assertIn("йод", decoded_pedia)
            self.assertEqual(decoded_pedia.encode("utf-8"), pedia)


    def test_build_localizes_english_credit_role_labels(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            source = root / "one-c"
            output = root / "locale"
            source.mkdir()
            (source / "credits_enu.txt").write_text(
                "|100|CEO компании Firaxis Games\nJeff Briggs\n"
                "|100|Маркетинг и PR\nKelley Gilmore\n"
                "|100|IT-менеджер\nKen Ford\n"
                "|100|PR\nАнатолий Субботин\n"
                "The Civ IV Team\n",
                encoding="utf-8",
            )
            (source / "opedia_enu.txt").write_text(
                "%Порт%\n#pedia_port.dds, 0, 0, 256, 256, 75\n"
                "Город <L:Антигуа>Антигуа</L>.\n",
                encoding="utf-8",
            )

            build_long_text(source, output)
            credits_utf8 = (output / "Credits_ENU.txt").read_bytes().decode("utf-8")
            credits_cp1251 = (output / "Credits_CP1251_ENU.txt").read_bytes().decode("cp1251")
            self.assertEqual(credits_cp1251, credits_utf8)
            credits = credits_utf8

            self.assertIn("|100|Генеральный директор компании Firaxis Games", credits)
            self.assertIn("|100|Маркетинг и связи с общественностью", credits)
            self.assertIn("|100|Менеджер по информационным технологиям", credits)
            self.assertIn("|100|Связи с общественностью", credits)
            self.assertIn("Команда Civ IV", credits)
            self.assertIn("Jeff Briggs", credits)
            self.assertNotIn("CEO компании Firaxis Games", credits)
            self.assertNotIn("IT-менеджер", credits)


if __name__ == "__main__":
    unittest.main()
