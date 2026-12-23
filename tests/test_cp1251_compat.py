"""Tests for the production CP1251 compatibility encoder."""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
NORMALISATION = str.maketrans({"Ё": "Е", "ё": "е", "–": "-", "—": "-"})
SPECIAL_BYTES = range(0x80, 0xC0)

HARNESS = r"""
#include "core/Cp1251.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

int main(int argc, char** argv) {
    if (argc == 2 && std::strcmp(argv[1], "null") == 0) {
        std::printf("%d\n", Cp1251::EncodeCodePoint(U'A', nullptr) ? 1 : 0);
        return 0;
    }
    if (argc != 1) {
        return 2;
    }

    char line[64];
    while (std::fgets(line, sizeof(line), stdin) != nullptr) {
        char* end = nullptr;
        const unsigned long long value = std::strtoull(line, &end, 16);
        if (end == line) {
            return 3;
        }

        unsigned char output = 0xA5;
        const bool encoded = Cp1251::EncodeCodePoint(static_cast<char32_t>(value), &output);
        if (encoded) {
            std::printf("1 %02x\n", static_cast<unsigned int>(output));
        } else {
            std::printf("0\n");
        }
    }
    return 0;
}
"""


class Cp1251CompatibilityTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        cpp = Path(cls.temp.name) / "cp1251_compat_harness.cpp"
        cls.exe = Path(cls.temp.name) / "cp1251_compat_harness"
        cpp.write_text(HARNESS, encoding="utf-8")
        result = subprocess.run(
            [
                compiler,
                "-std=c++17",
                "-Wall",
                "-Wextra",
                "-pedantic",
                "-I",
                str(ROOT / "src"),
                str(cpp),
                "-o",
                str(cls.exe),
            ],
            capture_output=True,
            text=True,
            timeout=180,
        )
        if result.returncode:
            raise AssertionError("CP1251 production header compilation failed:\n" + result.stderr)

    def run_codepoints(self, codepoints):
        payload = "".join(f"{codepoint:x}\n" for codepoint in codepoints)
        result = subprocess.run(
            [str(self.exe)],
            input=payload,
            capture_output=True,
            text=True,
            timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        return result.stdout.splitlines()

    @staticmethod
    def codec_reference(codepoint):
        if codepoint == 0 or codepoint == 0xFFFD:
            return "0"
        if codepoint > 0x10FFFF or 0xD800 <= codepoint <= 0xDFFF:
            return "0"
        character = chr(codepoint).translate(NORMALISATION)
        try:
            encoded = character.encode("cp1251")
        except UnicodeEncodeError:
            return "0"
        if len(encoded) != 1:
            return "0"
        return f"1 {encoded[0]:02x}"

    def test_every_defined_cp1251_byte_mapping_matches_python_codec(self):
        codepoints = []
        expected = []
        for byte in range(256):
            try:
                character = bytes((byte,)).decode("cp1251")
            except UnicodeDecodeError:
                # CP1251 has one undefined byte, 0x98.
                continue
            codepoint = ord(character)
            codepoints.append(codepoint)
            expected.append(self.codec_reference(codepoint))
        self.assertEqual(self.run_codepoints(codepoints), expected)

    def test_all_entries_in_the_special_mapping_table(self):
        codepoints = []
        for byte in SPECIAL_BYTES:
            if byte == 0x98:
                # The legacy table contains U+FFFD at this position; it is deliberately rejected.
                codepoints.append(0xFFFD)
            else:
                codepoints.append(ord(bytes((byte,)).decode("cp1251")))
        self.assertEqual(
            self.run_codepoints(codepoints),
            [self.codec_reference(codepoint) for codepoint in codepoints],
        )

    def test_ascii_and_both_cyrillic_ranges(self):
        codepoints = (
            list(range(0x01, 0x80))
            + list(range(0x0410, 0x0430))
            + list(range(0x0430, 0x0450))
        )
        expected = (
            [f"1 {codepoint:02x}" for codepoint in range(0x01, 0x80)]
            + [f"1 {0xC0 + offset:02x}" for offset in range(0x20)]
            + [f"1 {0xE0 + offset:02x}" for offset in range(0x20)]
        )
        self.assertEqual(self.run_codepoints(codepoints), expected)

    def test_yo_and_typographic_dashes_keep_legacy_normalisation(self):
        self.assertEqual(
            self.run_codepoints([0x0401, 0x0451, 0x2013, 0x2014]),
            ["1 c5", "1 e5", "1 2d", "1 2d"],
        )

    def test_rejects_null_replacement_surrogates_and_values_above_unicode(self):
        codepoints = [0x0000, 0xFFFD, 0xD800, 0xDFFF, 0x110000, 0xFFFFFFFF]
        self.assertEqual(self.run_codepoints(codepoints), ["0"] * len(codepoints))

    def test_rejects_unsupported_chinese_latin_and_emoji(self):
        codepoints = [0x4E2D, 0x00E9, 0x1F600]
        self.assertEqual(self.run_codepoints(codepoints), ["0"] * len(codepoints))

    def test_rejects_a_null_output_pointer(self):
        result = subprocess.run(
            [str(self.exe), "null"],
            capture_output=True,
            text=True,
            timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.strip(), "0")


if __name__ == "__main__":
    unittest.main()
