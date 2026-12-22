"""Behavioural tests for TextFileStream::DetectEncoding (src/core/TextFile.cpp).

The BOM detector decides whether a text asset is read as 8-bit or UTF-16. The Vim map ships as UTF-8 with a BOM
and the WASD map as UTF-16 LE. The test compiles the verbatim production function against an in-memory stream
fixture in two variants: PIRATES_BUGFIX (the modern build) and the original behaviour. UTF-32 LE shares the
UTF-16 LE prefix and is therefore intentionally characterized as UTF-16 with a two-byte offset.
Skipped without a C++ compiler.
"""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER_TEMPLATE = r"""
#include <cstdio>
#include <cstring>
#include <string>
typedef unsigned long DWORD;
typedef long LONG;
#define FILE_BEGIN 0
#define FILE_CURRENT 1

struct AssetStream {
    std::string buf;
    size_t pos = 0;
    DWORD Seek(LONG distance, DWORD origin) {
        if (origin == FILE_BEGIN) {
            pos = (size_t)distance;
        } else if (origin == FILE_CURRENT) {
            pos += (size_t)distance;
        }
        return (DWORD)pos;
    }
};

struct TextFileStream : AssetStream {
    int m_bWide;
    int m_bUtf8;
    int m_textStart;
    TextFileStream() : m_bWide(0), m_bUtf8(0), m_textStart(0) {}
    void DetectEncoding();
};

static DWORD ReadRawText(TextFileStream* file, void* destination, DWORD count) {
    size_t available = file->buf.size() - file->pos;
    if (available > count) {
        available = count;
    }
    if (available != 0) {
        memcpy(destination, file->buf.data() + file->pos, available);
        file->pos += available;
    }
    return (DWORD)available;
}

static void SeekRawText(TextFileStream* file, DWORD position) {
    file->pos = position;
}

__DETECT__

static int HexDigit(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static bool DecodeHex(const std::string& line, std::string* output) {
    if (line.size() % 2 != 0) return false;
    output->clear();
    for (size_t i = 0; i < line.size(); i += 2) {
        int high = HexDigit(line[i]);
        int low = HexDigit(line[i + 1]);
        if (high < 0 || low < 0) return false;
        output->push_back((char)(high * 16 + low));
    }
    return true;
}

int main() {
    std::string line;
    int c;
    while (true) {
        line.clear();
        while ((c = std::fgetc(stdin)) != EOF && c != '\n') {
            if (c != '\r') line.push_back((char)c);
        }
        if (c == EOF && line.empty()) break;
        std::string bytes;
        if (!DecodeHex(line, &bytes)) return 2;
        TextFileStream file;
        file.buf = bytes;
        file.DetectEncoding();
        std::printf("%d %d %zu\n", file.m_bWide, file.m_bUtf8, file.pos);
        std::fflush(stdout);
    }
    return 0;
}
"""



DECODER_DRIVER_TEMPLATE = r"""
#include <cstdio>
#include <cstddef>
#include <string>
#include <iostream>

__DECODER__

static int HexDigit(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static bool DecodeHex(const std::string& line, std::string* output) {
    if (line.size() % 2 != 0) return false;
    output->clear();
    for (size_t i = 0; i < line.size(); i += 2) {
        int high = HexDigit(line[i]);
        int low = HexDigit(line[i + 1]);
        if (high < 0 || low < 0) return false;
        output->push_back((char)(high * 16 + low));
    }
    return true;
}

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string bytes;
        if (!DecodeHex(line, &bytes)) return 2;
        size_t outputLength = 0;
        char* data = bytes.empty() ? NULL : &bytes[0];
        const bool ok = DecodeUtf8ToWindows1252(data, bytes.size(), &outputLength);
        std::printf("%d ", ok ? 1 : 0);
        const size_t length = ok ? outputLength : bytes.size();
        for (size_t i = 0; i < length; ++i) {
            std::printf("%02x", (unsigned char)(ok ? data[i] : bytes[i]));
        }
        std::printf("\n");
    }
    return 0;
}
"""


class TextEncodingTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        source = (ROOT / "src/core/TextFile.cpp").read_text(encoding="utf-8")
        marker = "void TextFileStream::DetectEncoding() {"
        start = source.find(marker)
        if start < 0:
            raise AssertionError("DetectEncoding not found in TextFile.cpp; update the harness extraction")
        end = source.find("\n}", start)
        if end < 0:
            raise AssertionError("DetectEncoding closing brace not found")
        function = source[start:end + 2]

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        driver = DRIVER_TEMPLATE.replace("__DETECT__", function)
        (directory / "driver.cpp").write_text(driver, encoding="utf-8")

        cls.executables = {}
        for variant, flags in (("bugfix", ["-DPIRATES_BUGFIX"]), ("original", [])):
            executable = directory / ("text-" + variant)
            result = subprocess.run(
                [compiler, "-std=gnu++17", "-w", "-O0", *flags, str(directory / "driver.cpp"), "-o", str(executable)],
                capture_output=True,
                text=True,
                timeout=180,
            )
            if result.returncode != 0:
                raise AssertionError(
                    "failed to compile the TextFileStream harness (" + variant + "):\n" + result.stderr
                )
            cls.executables[variant] = executable

        decoder_marker = "static bool DecodeUtf8ToWindows1252("
        decoder_start = source.find(decoder_marker)
        if decoder_start < 0:
            raise AssertionError("DecodeUtf8ToWindows1252 not found in TextFile.cpp")
        decoder_end = source.find("\n}", decoder_start)
        if decoder_end < 0:
            raise AssertionError("UTF-8 decoder closing brace not found")
        decoder = source[decoder_start:decoder_end + 2]
        decoder_driver = DECODER_DRIVER_TEMPLATE.replace("__DECODER__", decoder)
        (directory / "decoder.cpp").write_text(decoder_driver, encoding="utf-8")
        cls.decoder_executable = directory / "decoder"
        result = subprocess.run(
            [compiler, "-std=gnu++17", "-w", "-O0", str(directory / "decoder.cpp"), "-o",
             str(cls.decoder_executable)],
            capture_output=True,
            text=True,
            timeout=180,
        )
        if result.returncode != 0:
            raise AssertionError("failed to compile the UTF-8 decoder harness:\n" + result.stderr)

    def detect(self, variant, hex_inputs):
        payload = ("\n".join(hex_inputs) + "\n").encode("ascii")
        result = subprocess.run(
            [str(self.executables[variant])],
            input=payload,
            capture_output=True,
            timeout=60,
        )
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        lines = result.stdout.decode("ascii").splitlines()
        return [tuple(int(part) for part in line.split()) for line in lines]

    def decode_utf8(self, samples):
        payload = ("\n".join(samples) + "\n").encode("ascii")
        result = subprocess.run(
            [str(self.decoder_executable)],
            input=payload,
            capture_output=True,
            timeout=60,
        )
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        lines = result.stdout.decode("ascii").splitlines()
        decoded = []
        for line in lines:
            ok_text, _, hex_text = line.partition(" ")
            decoded.append((ok_text == "1", bytes.fromhex(hex_text)))
        return decoded

    def test_utf8_bom_is_narrow_and_marked_for_decoding_only_under_bugfix(self):
        for sample in ("efbbbf", "efbbbf616263"):
            self.assertEqual(self.detect("bugfix", [sample]), [(0, 1, 3)])
            self.assertEqual(self.detect("original", [sample]), [(1, 0, 3)])

    def test_utf16_little_and_big_endian_boms_are_wide(self):
        for sample in ("fffe", "fffe61006200", "feff", "feff00610062"):
            self.assertEqual(self.detect("bugfix", [sample]), [(1, 0, 2)])
            self.assertEqual(self.detect("original", [sample]), [(1, 0, 2)])

    def test_utf32_big_endian_bom_is_wide_and_skips_four_bytes(self):
        sample = "0000feff00000061"
        self.assertEqual(self.detect("bugfix", [sample]), [(1, 0, 4)])
        self.assertEqual(self.detect("original", [sample]), [(1, 0, 4)])

    def test_utf32_little_endian_prefix_is_characterized_as_utf16(self):
        # FF FE 00 00 matches the UTF-16 LE branch first in the current production function.
        sample = "fffe000061000000"
        self.assertEqual(self.detect("bugfix", [sample]), [(1, 0, 2)])
        self.assertEqual(self.detect("original", [sample]), [(1, 0, 2)])

    def test_no_bom_is_narrow(self):
        for sample in ("616263", "00", "0061"):
            self.assertEqual(self.detect("bugfix", [sample]), [(0, 0, 0)])
            self.assertEqual(self.detect("original", [sample]), [(0, 0, 0)])

    def test_empty_and_partial_boms_fall_through_to_narrow(self):
        for sample in ("", "efbb", "ef", "ff", "fe"):
            self.assertEqual(self.detect("bugfix", [sample]), [(0, 0, 0)])
            self.assertEqual(self.detect("original", [sample]), [(0, 0, 0)])


    def test_utf8_to_windows1252_maps_english_punctuation(self):
        samples = (
            "5069726174657321",  # Pirates!
            "5468652066616d696c79e28099732070726f73706572697479",  # The family’s prosperity
            "e282ac20c2a920e28093c2ae",  # € © – ®
            "436166c3a9",  # Café
        )
        expected = (
            b"Pirates!",
            b"The family\\x92s prosperity",
            bytes.fromhex("8020a9209620ae"),
            b"Cafe\\xe9",
        )
        decoded = self.decode_utf8(samples)
        self.assertEqual([ok for ok, _ in decoded], [True] * len(samples))
        self.assertEqual([value for _, value in decoded], list(expected))

    def test_invalid_or_unrepresentable_utf8_is_left_unchanged(self):
        samples = ("e280", "c0af", "eda080", "f09f9880", "80")
        decoded = self.decode_utf8(samples)
        self.assertEqual(
            decoded,
            [(False, bytes.fromhex(sample)) for sample in samples],
        )


if __name__ == "__main__":
    unittest.main()
