"""Behavioural tests for the runtime catalogue loader in src/core/StringTable.cpp."""

import csv
import io
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BEGIN = "static bool ParseTsv("
END = "static int LoadDynamicCatalogue("
NORMALISATION = str.maketrans({"Ё": "Е", "ё": "е", "–": "-", "—": "-"})

DRIVER = r"""
static int HexDigit(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
static bool HexDecode(const std::string& line, std::string* out) {
    if (line.size() % 2) return false;
    out->clear();
    for (size_t i = 0; i < line.size(); i += 2) {
        int hi = HexDigit((unsigned char)line[i]);
        int lo = HexDigit((unsigned char)line[i + 1]);
        if (hi < 0 || lo < 0) return false;
        out->push_back((char)(hi * 16 + lo));
    }
    return true;
}
static void PrintHex(const std::string& data) {
    for (unsigned char c : data) std::printf("%02x", c);
}
static std::string ReadAll() {
    std::string data;
    char buffer[65536];
    size_t n;
    while ((n = std::fread(buffer, 1, sizeof buffer, stdin)) != 0) data.append(buffer, n);
    return data;
}
static std::vector<std::string> ReadLines() {
    std::vector<std::string> lines;
    std::string line;
    int c;
    while ((c = std::fgetc(stdin)) != EOF) {
        if (c == '\n') { lines.push_back(line); line.clear(); }
        else if (c != '\r') line.push_back((char)c);
    }
    if (!line.empty()) lines.push_back(line);
    return lines;
}
int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::string mode = argv[1];
    if (mode == "convert" || mode == "hash") {
        for (const std::string& line : ReadLines()) {
            std::string input, output;
            if (!HexDecode(line, &input)) { std::printf("BADINPUT\n"); continue; }
            if (mode == "convert") {
                if (Utf8ToCp1251(input, &output)) { PrintHex(output); std::printf("\n"); }
                else std::printf("ERR\n");
            } else {
                unsigned int value = 0;
                if (ParseHash(input, &value)) std::printf("%08x\n", value);
                else std::printf("ERR\n");
            }
        }
        return 0;
    }
    if (mode == "tsv") {
        std::vector<std::vector<std::string>> rows;
        if (!ParseTsv(ReadAll(), &rows)) { std::printf("ERR\n"); return 0; }
        for (const auto& row : rows) {
            for (size_t i = 0; i < row.size(); i++) {
                if (i) std::printf("\t");
                PrintHex(row[i]);
            }
            std::printf("\n");
        }
        return 0;
    }
    if (mode == "catalogue") {
        std::unordered_map<unsigned int, std::string> translations;
        int result = LoadCatalogue(ReadAll(), &translations);
        std::printf("%d\n", result);
        if (result == STE_OK) {
            for (const auto& entry : translations) {
                std::printf("%08x\t", entry.first);
                PrintHex(entry.second);
                std::printf("\n");
            }
        }
        return 0;
    }
    return 2;
}
"""


class StringCatalogueRuntimeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++")
                         if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        source = (ROOT / "src/core/StringTable.cpp").read_text(encoding="utf-8")
        header = (ROOT / "src/core/StringTable.h").read_text(encoding="utf-8")
        begin, end = source.find(BEGIN), source.find(END)
        if begin < 0 or end <= begin:
            raise AssertionError("catalogue loader markers not found; update the extraction")
        enum = re.search(r"enum eStringTableError\s*\{[^}]*\};", header)
        if not enum:
            raise AssertionError("eStringTableError not found in StringTable.h")
        cls.errors = {name: int(value) for name, value in
                      re.findall(r"(STE_\w+)\s*=\s*(\d+)", enum.group(0))}

        prefix = (
            "#include <cstddef>\n#include <cstdio>\n#include <string>\n"
            "#include <unordered_map>\n#include <utility>\n#include <vector>\n"
        )
        harness = prefix + enum.group(0) + "\n" + source[begin:end] + "\n" + DRIVER
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        cpp = Path(cls.temp.name) / "catalogue_harness.cpp"
        cls.exe = Path(cls.temp.name) / "catalogue_harness"
        cpp.write_text(harness, encoding="utf-8")
        result = subprocess.run(
            [compiler, "-std=c++17", "-O1", "-w", str(cpp), "-o", str(cls.exe)],
            capture_output=True, text=True, timeout=180
        )
        if result.returncode:
            raise AssertionError("catalogue harness compilation failed:\n" + result.stderr)

    def run_driver(self, mode, data):
        result = subprocess.run([str(self.exe), mode], input=data, capture_output=True, timeout=120)
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        return result.stdout.decode("ascii")

    def run_lines(self, mode, inputs):
        return self.run_driver(mode, ("\n".join(inputs) + "\n").encode("ascii")).split("\n")[:-1]

    def catalogue(self, text):
        lines = self.run_driver("catalogue", text.encode("utf-8")).splitlines()
        code, entries = int(lines[0]), {}
        for line in lines[1:]:
            key, value = line.split("\t")
            entries[int(key, 16)] = bytes.fromhex(value)
        return code, entries

    def test_cp1251_repertoire_matches_python_exhaustively(self):
        inputs, expected = [], []
        for byte in range(256):
            # CP1251 leaves 0x98 undefined; Python correctly refuses to decode it.
            if byte == 0x98:
                continue
            char = bytes([byte]).decode("cp1251")
            inputs.append(char.encode("utf-8").hex())
            if byte == 0:
                expected.append("ERR")
            else:
                expected.append(char.translate(NORMALISATION).encode("cp1251").hex())
        self.assertEqual(self.run_lines("convert", inputs), expected)

    def test_utf8_validation_and_unmappable_codepoints(self):
        cases = {
            "48656c6c6f": "48656c6c6f",
            "d09fd180d0b8d0b2d0b5d182": "cff0e8e2e5f2",
            "c0af": "ERR", "e080af": "ERR", "f08080af": "ERR",
            "c2": "ERR", "e282": "ERR", "f09f98": "ERR",
            "eda080": "ERR", "edbfbf": "ERR", "f4908080": "ERR",
            "f888808080": "ERR", "80": "ERR", "c241": "ERR",
            "e228a1": "ERR", "efbbbf": "ERR", "c280": "ERR",
            "c298": "ERR", "c3bf": "ERR", "f48fbfbf": "ERR", "efbfbd": "ERR",
        }
        self.assertEqual(self.run_lines("convert", list(cases)), list(cases.values()))

    def test_tsv_parser(self):
        cases = [
            (b"hash\ttranslation\n", [[b"hash", b"translation"]]),
            (b"\xef\xbb\xbfhash\ttranslation\n", [[b"hash", b"translation"]]),
            (b"a\tb\r\nc\td\r\n", [[b"a", b"b"], [b"c", b"d"]]),
            (b"a\rb\n", [[b"a"], [b"b"]]),
            (b'a\t"b\tc"\n', [[b"a", b"b\tc"]]),
            (b'"a\nb"\tx\n', [[b"a\nb", b"x"]]),
            (b'"a""b"\n', [[b'a"b']]),
            (b'""\tx\n', [[b"", b"x"]]),
            (b'a"b\n', [[b'a"b']]),
            (b"a\n\nb\n", [[b"a"], [b"b"]]),
            (b"a\tb", [[b"a", b"b"]]),
            (b"\n\n", []),
            (b'"unterminated', None),
        ]
        for data, expected in cases:
            with self.subTest(data=data):
                output = self.run_driver("tsv", data)
                actual = None if output == "ERR\n" else [
                    [bytes.fromhex(field) for field in line.split("\t")]
                    for line in output.splitlines()
                ]
                self.assertEqual(actual, expected)

    def test_hash_parser(self):
        cases = {
            "0": "00000000", "00000001": "00000001", "12345678": "12345678",
            "ffffffff": "ffffffff", "FFFFFFFF": "ffffffff",
            "0x1234abcd": "1234abcd", "0XFFFFFFFF": "ffffffff",
            "": "ERR", "0x": "ERR", "0x0": "ERR",
            "123456789": "ERR", "0x123456789": "ERR",
            " 1": "ERR", "1 ": "ERR", "gg": "ERR", "-1": "ERR",
        }
        self.assertEqual(self.run_lines("hash", [value.encode("ascii").hex() for value in cases]),
                         list(cases.values()))

    def test_load_catalogue_valid_input(self):
        code, entries = self.catalogue("hash\ttranslation\n00000001\tHello\n")
        self.assertEqual(code, self.errors["STE_OK"])
        self.assertEqual(entries, {1: b"Hello"})

        code, entries = self.catalogue(
            "source\thash\tsource_encoding\ttranslation\nHello\t0x00000002\tcp1252\tПривет\n"
        )
        self.assertEqual(code, self.errors["STE_OK"])
        self.assertEqual(entries, {2: "Привет".encode("cp1251")})

        code, entries = self.catalogue("hash\ttranslation\n\n0000000A\tЁё–—\n\n")
        self.assertEqual(code, self.errors["STE_OK"])
        self.assertEqual(entries, {10: "Ее--".encode("cp1251")})

    def test_load_catalogue_error_codes(self):
        cases = [
            ("", "STE_BAD_FORMAT"),
            ("hash\ttranslation\n", "STE_BAD_FORMAT"),
            ("hash\tsource\n00000001\tX\n", "STE_BAD_FORMAT"),
            ("translation\tsource\nX\tY\n", "STE_BAD_FORMAT"),
            ("hash\ttranslation\n00000001\n", "STE_BAD_FORMAT"),
            ("hash\ttranslation\nZZ\tX\n", "STE_BAD_HASH"),
            ("hash\ttranslation\n00000001\t中文\n", "STE_BAD_ENCODING"),
            ("hash\ttranslation\n00000001\tA\n00000001\tB\n", "STE_DUPLICATE_HASH"),
        ]
        for text, error in cases:
            with self.subTest(text=text):
                code, _ = self.catalogue(text)
                self.assertEqual(code, self.errors[error])

    def test_checked_in_russian_catalogues_match_python_reference(self):
        for name in ("strings.tsv", "strings-dynamic.tsv"):
            path = ROOT / "localization/ru" / name
            if not path.is_file():
                continue
            with self.subTest(catalogue=name):
                data = path.read_bytes()
                text = data.decode("utf-8-sig")
                output = self.run_driver("catalogue", data).splitlines()
                self.assertEqual(int(output[0]), self.errors["STE_OK"], f"{name} failed to load")
                actual = {}
                for line in output[1:]:
                    key, value = line.split("\t")
                    actual[int(key, 16)] = bytes.fromhex(value)

                rows = list(csv.reader(io.StringIO(text, newline=""), delimiter="\t"))
                rows = [row for row in rows if row and not (len(row) == 1 and row[0] == "")]
                hash_column = rows[0].index("hash")
                translation_column = rows[0].index("translation")
                expected = {}
                for row in rows[1:]:
                    key = int(row[hash_column], 16)
                    self.assertNotIn(key, expected, f"duplicate hash in {name}")
                    expected[key] = row[translation_column].translate(NORMALISATION).encode("cp1251")
                self.assertTrue(actual)
                self.assertEqual(actual, expected)


if __name__ == "__main__":
    unittest.main()
