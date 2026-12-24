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
NORMALISATION = str.maketrans({"–": "-", "—": "-"})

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
    if (mode == "merge") {
        std::vector<std::string> lines = ReadLines();
        if (lines.size() != 2) return 3;
        std::string first, second;
        if (!HexDecode(lines[0], &first) || !HexDecode(lines[1], &second)) return 4;
        std::unordered_map<unsigned int, std::string> translations;
        int firstResult = LoadCatalogue(first, &translations);
        int secondResult = firstResult == STE_OK ? LoadCatalogue(second, &translations) : firstResult;
        std::printf("%d\t%d\n", firstResult, secondResult);
        for (const auto& entry : translations) {
            std::printf("%08x\t", entry.first);
            PrintHex(entry.second);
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
            "#include \"core/Cp1251.h\"\n"
            "#include \"core/Utf8.h\"\n"
        )
        harness = prefix + enum.group(0) + "\n" + source[begin:end] + "\n" + DRIVER
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        cpp = Path(cls.temp.name) / "catalogue_harness.cpp"
        cls.exe = Path(cls.temp.name) / "catalogue_harness"
        cpp.write_text(harness, encoding="utf-8")
        result = subprocess.run(
            [compiler, "-std=c++17", "-O1", "-w", "-I", str(ROOT / "src"), str(cpp), str(ROOT / "src/core/Utf8.cpp"), "-o", str(cls.exe)],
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

    def test_tsv_parser_preserves_empty_trailing_fields_and_literal_quotes(self):
        cases = [
            (b"a\t\n", [[b"a", b""]]),
            (b"a\t", [[b"a", b""]]),
            (b'a"b\tc\n', [[b'a"b', b'c']]),
            (b'"a"tail\tb\n', [[b'atail', b'b']]),
            (b"\xef\xbb\xbf", []),
            (b"\xef\xbb\xbf\xef\xbb\xbfhash\n", [[b"\xef\xbb\xbfhash"]]),
        ]
        for data, expected in cases:
            with self.subTest(data=data):
                output = self.run_driver("tsv", data)
                actual = None if output == "ERR\n" else [
                    [bytes.fromhex(field) for field in line.split("\t")]
                    for line in output.splitlines()
                ]
                self.assertEqual(actual, expected)

    def test_catalogue_accepts_empty_translation_and_reordered_columns(self):
        code, entries = self.catalogue(
            "translation\tsource_encoding\thash\tsource\n\tcp1252\t0000002a\tEmpty\n"
        )
        self.assertEqual(code, self.errors["STE_OK"])
        self.assertEqual(entries, {0x2A: b""})

    def test_catalogue_merge_keeps_static_and_dynamic_hashes_unique(self):
        static = "hash\ttranslation\n00000001\tStatic\n"
        dynamic = "hash\ttranslation\n00000002\tDynamic\n"
        payload = (static.encode("utf-8").hex() + "\n" +
                   dynamic.encode("utf-8").hex() + "\n").encode("ascii")
        lines = self.run_driver("merge", payload).splitlines()
        first, second = map(int, lines[0].split("\t"))
        self.assertEqual((first, second), (self.errors["STE_OK"], self.errors["STE_OK"]))
        entries = {
            int(key, 16): bytes.fromhex(value)
            for key, value in (line.split("\t") for line in lines[1:])
        }
        self.assertEqual(entries, {1: b"Static", 2: b"Dynamic"})

    def test_catalogue_merge_rejects_hash_collision_between_static_and_dynamic(self):
        static = "hash\ttranslation\n00000001\tStatic\n"
        dynamic = "hash\ttranslation\n00000001\tDynamic\n"
        payload = (static.encode("utf-8").hex() + "\n" +
                   dynamic.encode("utf-8").hex() + "\n").encode("ascii")
        lines = self.run_driver("merge", payload).splitlines()
        first, second = map(int, lines[0].split("\t"))
        self.assertEqual(first, self.errors["STE_OK"])
        self.assertEqual(second, self.errors["STE_DUPLICATE_HASH"])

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
        self.assertEqual(entries, {10: "Ёё--".encode("cp1251")})

    def test_load_catalogue_preserves_lowercase_yo_as_cp1251_byte(self):
        code, entries = self.catalogue(
            "hash\\ttranslation\\n0000000A\\tЁ\\n0000000B\\tё\\n"
        )
        self.assertEqual(code, self.errors["STE_OK"])
        self.assertEqual(entries[0x0A], b"\\xA8")
        self.assertEqual(entries[0x0B], b"\\xB8")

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




def extract_cpp_function(source, signature):
    start = source.find(signature)
    if start < 0:
        raise AssertionError(f"production function not found: {signature}")
    opening = source.find("{", start)
    if opening < 0:
        raise AssertionError(f"function body not found: {signature}")
    depth = 0
    for position in range(opening, len(source)):
        if source[position] == "{":
            depth += 1
        elif source[position] == "}":
            depth -= 1
            if depth == 0:
                return source[start:position + 1]
    raise AssertionError(f"unterminated production function: {signature}")


class StringTableStblBinaryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++")
                         if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        source = (ROOT / "src/core/StringTable.cpp").read_text(encoding="utf-8")
        header = (ROOT / "src/core/StringTable.h").read_text(encoding="utf-8")
        enum = re.search(r"enum eStringTableError\s*\{[^}]*\};", header)
        magic = re.search(r"static const DWORD STRING_TABLE_MAGIC\s*=\s*[^;]+;", source)
        key_size = re.search(r"static const unsigned int STRING_TABLE_KEY_HASH_SIZE\s*=\s*[^;]+;", source)
        if not enum or not magic or not key_size:
            raise AssertionError("STBL constants or error enum not found")
        read_header = extract_cpp_function(source, "int StringTable::ReadHeader()")
        read_index = extract_cpp_function(source, "int StringTable::ReadIndex()")
        prefix = r"""
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <vector>
using DWORD = unsigned int;
""" + enum.group(0) + "\n" + magic.group(0) + "\n" + key_size.group(0) + r"""
class FileStream {
public:
    bool open = false;
    std::vector<unsigned char> data;
    size_t position = 0;
    bool IsOpen() const { return open; }
    DWORD Read(void* destination, DWORD size) {
        size_t count = std::min<size_t>(size, data.size() - position);
        if (count) std::memcpy(destination, data.data() + position, count);
        position += count;
        return static_cast<DWORD>(count);
    }
};
template <typename K, typename V>
class NiTMap {
public:
    explicit NiTMap(unsigned int) {}
    void SetAt(K key, V value) { values[key] = value; }
    std::map<K, V> values;
};
struct StringTable {
    int m_version = 0;
    int m_language = 0;
    int m_wideChars = 0;
    unsigned int m_count = 0;
    unsigned int m_entrySize = 0;
    unsigned int m_indexSize = 0;
    FileStream m_file;
    NiTMap<unsigned int, unsigned int>* m_keys = nullptr;
    int ReadHeader();
    int ReadIndex();
};
static std::vector<unsigned char> ReadAll() {
    std::vector<unsigned char> bytes;
    int c;
    while ((c = std::getchar()) != EOF) bytes.push_back(static_cast<unsigned char>(c));
    return bytes;
}
int main(int argc, char** argv) {
    if (argc < 2) return 2;
    StringTable table;
    table.m_file.data = ReadAll();
    table.m_file.open = true;
    const char* mode = argv[1];
    if (std::strcmp(mode, "header") == 0) {
        int result = table.ReadHeader();
        std::printf("%d %d %d %d %u %u %u\n", result, table.m_version,
                    table.m_language, table.m_wideChars, table.m_count,
                    table.m_entrySize, table.m_indexSize);
        return 0;
    }
    if (std::strcmp(mode, "index") == 0 && argc == 3) {
        table.m_indexSize = static_cast<unsigned int>(std::strtoul(argv[2], nullptr, 10));
        int result = table.ReadIndex();
        std::printf("%d\n", result);
        if (table.m_keys) {
            for (const auto& entry : table.m_keys->values)
                std::printf("%08x %u\n", entry.first, entry.second);
            delete table.m_keys;
        }
        return 0;
    }
    return 2;
}
"""
        harness = prefix + "\n" + read_header + "\n" + read_index + "\n"
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        cpp = Path(cls.temp.name) / "stbl_harness.cpp"
        cls.exe = Path(cls.temp.name) / "stbl_harness"
        cpp.write_text(harness, encoding="utf-8")
        result = subprocess.run(
            [compiler, "-std=c++17", "-O1", "-w", str(cpp), "-o", str(cls.exe)],
            capture_output=True, text=True, timeout=180
        )
        if result.returncode:
            raise AssertionError("STBL harness compilation failed:\n" + result.stderr)

    def run_driver(self, mode, data, *args):
        result = subprocess.run(
            [str(self.exe), mode, *map(str, args)], input=data,
            capture_output=True, timeout=30
        )
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        return result.stdout.decode("ascii").splitlines()

    def test_read_header_accepts_stbl_and_exposes_all_header_words(self):
        data = __import__("struct").pack("<7I", 0x4C425453, 3, 9, 1, 2, 12, 16)
        lines = self.run_driver("header", data)
        self.assertEqual(
            list(map(int, lines[0].split())),
            [0, 3, 9, 1, 2, 12, 16],
        )

    def test_read_header_rejects_bad_magic_and_truncated_header(self):
        struct = __import__("struct")
        bad_magic = struct.pack("<7I", 0x12345678, 1, 6, 0, 0, 0, 0)
        self.assertEqual(int(self.run_driver("header", bad_magic)[0].split()[0]), 2)
        self.assertEqual(int(self.run_driver("header", b"ST")[0].split()[0]), 12)
        truncated = struct.pack("<3I", 0x4C425453, 1, 6)
        self.assertEqual(int(self.run_driver("header", truncated)[0].split()[0]), 12)

    def test_read_index_reads_hash_index_pairs(self):
        import struct
        data = struct.pack("<4I", 0x12345678, 0, 0xFFFFFFFF, 1)
        lines = self.run_driver("index", data, len(data))
        self.assertEqual(lines[0], "0")
        self.assertEqual(lines[1:], ["12345678 0", "ffffffff 1"])

    def test_read_index_accepts_zero_size_and_reports_truncated_pairs(self):
        self.assertEqual(self.run_driver("index", b"", 0), ["0"])
        self.assertEqual(self.run_driver("index", b"\x01\x02\x03\x04", 8), ["11"])
        self.assertEqual(
            self.run_driver("index", b"\x01\x02\x03\x04" * 2, 9),
            ["11", "04030201 67305985"],
        )

    def test_read_index_uses_eight_byte_steps_even_for_non_aligned_sizes(self):
        import struct
        one_pair = struct.pack("<2I", 0x01020304, 5)
        two_pairs = one_pair + struct.pack("<2I", 0xA0B0C0D0, 9)

        # The loop condition is read < m_indexSize, but each iteration consumes 8 bytes.
        # A declared size below 8 still consumes one complete pair.
        self.assertEqual(
            self.run_driver("index", one_pair, 7),
            ["0", "01020304 5"],
        )
        self.assertEqual(
            self.run_driver("index", two_pairs, 9),
            ["0", "01020304 5", "a0b0c0d0 9"],
        )
        self.assertEqual(
            self.run_driver("index", two_pairs, 15),
            ["0", "01020304 5", "a0b0c0d0 9"],
        )
        self.assertEqual(
            self.run_driver("index", two_pairs, 17),
            ["11", "01020304 5", "a0b0c0d0 9"],
        )




class StringTableDynamicCatalogueTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++")
                         if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        source = (ROOT / "src/core/StringTable.cpp").read_text(encoding="utf-8")
        header = (ROOT / "src/core/StringTable.h").read_text(encoding="utf-8")
        begin, end = source.find(BEGIN), source.find(END)
        dynamic = extract_cpp_function(source, "static int LoadDynamicCatalogue(")
        enum = re.search(r"enum eStringTableError\s*\{[^}]*\};", header)
        if begin < 0 or end <= begin or not enum:
            raise AssertionError("catalogue loader extraction markers not found")
        prefix = r"""
#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cctype>
#include <cstring>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include "core/Cp1251.h"
#include "core/Utf8.h"
using DWORD = unsigned int;
""" + enum.group(0) + r"""
static const int FM_Read = 0;
static const int FF_None = 0;
static const int FILE_STREAM_BUFFER_SIZE = 4096;
static int _stricmp(const char* left, const char* right) {
    while (*left && *right) {
        int a = std::tolower(static_cast<unsigned char>(*left++));
        int b = std::tolower(static_cast<unsigned char>(*right++));
        if (a != b) return a - b;
    }
    return std::tolower(static_cast<unsigned char>(*left)) -
           std::tolower(static_cast<unsigned char>(*right));
}
struct String {
    const char* m_chars;
};
class AssetStream {
public:
    inline static std::unordered_map<std::string, std::string> files;
    std::string data;
    size_t position = 0;
    int Open(const char* path, int, int, int) {
        auto found = files.find(path);
        if (found == files.end()) return -1;
        data = found->second;
        position = 0;
        return 0;
    }
    DWORD GetLength() const { return static_cast<DWORD>(data.size()); }
    DWORD Read(void* output, DWORD length) {
        size_t count = std::min<size_t>(length, data.size() - position);
        if (count) std::memcpy(output, data.data() + position, count);
        position += count;
        return static_cast<DWORD>(count);
    }
    void Close() {}
};
""" + source[begin:end] + "\n" + dynamic + r"""
static int HexDigit(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
static bool HexDecode(const std::string& line, std::string* out) {
    if (line == "-") { out->clear(); return true; }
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
static std::vector<std::string> ReadLines() {
    std::vector<std::string> lines;
    std::string line;
    int c;
    while ((c = std::getchar()) != EOF) {
        if (c == '\n') { lines.push_back(line); line.clear(); }
        else if (c != '\r') line.push_back((char)c);
    }
    if (!line.empty()) lines.push_back(line);
    return lines;
}
int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::vector<std::string> lines = ReadLines();
    if (lines.size() != 2) return 3;
    std::string staticData, dynamicData;
    if (!HexDecode(lines[0], &staticData) || !HexDecode(lines[1], &dynamicData)) return 4;
    std::unordered_map<unsigned int, std::string> translations;
    int staticResult = LoadCatalogue(staticData, &translations);
    String path = {argv[1]};
    if (lines[1] != "-") {
        std::string dynamicPath(path.m_chars);
        size_t separator = dynamicPath.find_last_of("/\\");
        size_t filename = separator == std::string::npos ? 0 : separator + 1;
        dynamicPath.replace(filename, std::string::npos, "strings-dynamic.tsv");
        AssetStream::files[dynamicPath] = dynamicData;
    }
    int dynamicResult = staticResult == STE_OK
        ? LoadDynamicCatalogue(&path, &translations) : staticResult;
    std::printf("%d\t%d\n", staticResult, dynamicResult);
    for (const auto& entry : translations) {
        std::printf("%08x\t", entry.first);
        for (unsigned char ch : entry.second) std::printf("%02x", ch);
        std::printf("\n");
    }
    return 0;
}
"""
        harness = prefix
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        cpp = Path(cls.temp.name) / "dynamic_catalogue_harness.cpp"
        cls.exe = Path(cls.temp.name) / "dynamic_catalogue_harness"
        cpp.write_text(harness, encoding="utf-8")
        result = subprocess.run(
            [compiler, "-std=c++17", "-O1", "-w", "-I", str(ROOT / "src"), str(cpp), str(ROOT / "src/core/Utf8.cpp"), "-o", str(cls.exe)],
            capture_output=True, text=True, timeout=180
        )
        if result.returncode:
            raise AssertionError("dynamic catalogue harness compilation failed:\n" + result.stderr)

    def run_dynamic(self, dynamic, path="localization/ru/strings.tsv"):
        static = "hash\ttranslation\n00000001\tStatic\n"
        payload = (static.encode("utf-8").hex() + "\n" +
                   (dynamic.encode("utf-8").hex() if dynamic is not None else "-") + "\n").encode("ascii")
        result = subprocess.run(
            [str(self.exe), path], input=payload, capture_output=True, timeout=30
        )
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        lines = result.stdout.decode("ascii").splitlines()
        status = tuple(map(int, lines[0].split("\t")))
        entries = {
            int(key, 16): bytes.fromhex(value)
            for key, value in (line.split("\t") for line in lines[1:])
        }
        return status, entries

    def test_dynamic_catalogue_missing_file_is_ignored(self):
        self.assertEqual(
            self.run_dynamic(None),
            ((0, 0), {1: b"Static"}),
        )

    def test_dynamic_catalogue_empty_file_is_bad_format(self):
        self.assertEqual(
            self.run_dynamic(""),
            ((0, 13), {1: b"Static"}),
        )

    def test_dynamic_catalogue_merges_entries_and_rejects_duplicate_hash(self):
        status, entries = self.run_dynamic("hash\ttranslation\n00000002\tDynamic\n")
        self.assertEqual(status, (0, 0))
        self.assertEqual(entries, {1: b"Static", 2: b"Dynamic"})

        status, entries = self.run_dynamic("hash\ttranslation\n00000001\tCollision\n")
        self.assertEqual(status, (0, 16))
        self.assertEqual(entries, {1: b"Static"})

    def test_dynamic_catalogue_only_applies_to_strings_tsv_basename(self):
        status, entries = self.run_dynamic(
            "hash\ttranslation\n00000002\tDynamic\n",
            path="localization/ru/other.tsv",
        )
        self.assertEqual(status, (0, 0))
        self.assertEqual(entries, {1: b"Static"})


STBL_SHORT_WCHAR_SHIM = r'''#pragma once
#define __forceinline inline __attribute__((always_inline))
#define __declspec(x)
#define _alloca __builtin_alloca
typedef long long __int64;
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <string>
#include <cstdarg>
#include <cctype>
#include <cwctype>
#include <cwchar>
#include <climits>

static inline size_t HarnessWcslen(const wchar_t* text) {
    size_t length = 0;
    while (text[length] != 0) ++length;
    return length;
}
static inline int HarnessWcscmp(const wchar_t* left, const wchar_t* right) {
    while (*left != 0 && *left == *right) { ++left; ++right; }
    return (int)*left - (int)*right;
}
static inline int HarnessWcsncmp(const wchar_t* left, const wchar_t* right, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        if (left[i] != right[i] || left[i] == 0) return (int)left[i] - (int)right[i];
    }
    return 0;
}
static inline const wchar_t* HarnessWcschr(const wchar_t* text, wchar_t value) {
    for (;; ++text) {
        if (*text == value) return text;
        if (*text == 0) return NULL;
    }
}
static inline wchar_t* HarnessWcschr(wchar_t* text, wchar_t value) {
    return const_cast<wchar_t*>(HarnessWcschr(static_cast<const wchar_t*>(text), value));
}
static inline int HarnessIswdigit(wint_t value) { return value >= L'0' && value <= L'9'; }
#define wcslen HarnessWcslen
#define wcscmp HarnessWcscmp
#define wcsncmp HarnessWcsncmp
#define wcschr HarnessWcschr
#define iswdigit HarnessIswdigit

static inline int HarnessVswprintf(wchar_t* output, const wchar_t* format, va_list args) {
    if (format[0] == L'%' && format[1] == L'S' && format[2] == 0) {
        const char* input = va_arg(args, const char*);
        int length = 0;
        if (input != NULL) {
            while (input[length] != 0) {
                output[length] = static_cast<unsigned char>(input[length]);
                ++length;
            }
        }
        output[length] = 0;
        return length;
    }
    output[0] = 0;
    return -1;
}
static inline int HarnessSwprintf(wchar_t* output, const wchar_t* format, ...) {
    va_list args;
    va_start(args, format);
    int length = HarnessVswprintf(output, format, args);
    va_end(args);
    return length;
}
static inline int HarnessVsprintf(char* output, const char* format, va_list args) {
    if (std::strcmp(format, "%S") == 0) {
        const wchar_t* input = va_arg(args, const wchar_t*);
        int length = 0;
        if (input != NULL) {
            while (input[length] != 0) {
                if (input[length] > 0x7f) return -1;
                output[length] = static_cast<char>(input[length]);
                ++length;
            }
        }
        output[length] = 0;
        return length;
    }
    if (std::strcmp(format, "%I64d|%S|%hs") == 0) {
        long long number = va_arg(args, long long);
        const wchar_t* wide = va_arg(args, const wchar_t*);
        const char* narrow = va_arg(args, const char*);
        char numberText[64];
        int numberLength = std::snprintf(numberText, sizeof(numberText), "%lld", number);
        if (numberLength < 0) return -1;
        std::memcpy(output, numberText, static_cast<size_t>(numberLength));
        int length = numberLength;
        output[length++] = '|';
        if (wide != NULL) {
            while (*wide != 0) {
                if (*wide > 0x7f) return -1;
                output[length++] = static_cast<char>(*wide++);
            }
        }
        output[length++] = '|';
        if (narrow != NULL) {
            while (*narrow != 0) output[length++] = *narrow++;
        }
        output[length] = 0;
        return length;
    }
    return std::vsnprintf(output, 8192, format, args);
}
static inline int HarnessVsnprintf(char* output, size_t size, const char* format, va_list args) {
    va_list copy;
    va_copy(copy, args);
    char temporary[8192];
    int length = HarnessVsprintf(temporary, format, copy);
    va_end(copy);
    if (length < 0) return length;
    if (output != NULL && size != 0) {
        size_t count = static_cast<size_t>(length) < size - 1 ? static_cast<size_t>(length) : size - 1;
        std::memcpy(output, temporary, count);
        output[count] = 0;
    }
    return length;
}
#define vsnprintf HarnessVsnprintf
#define vswprintf HarnessVswprintf
#define swprintf HarnessSwprintf
#define vsprintf HarnessVsprintf
extern "C" char* _strnset(char* text, int c, size_t count);
extern "C" int _wtoi(const wchar_t* text);
'''


class StringTableLookupAndEntryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++")
                         if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        source = (ROOT / "src/core/StringTable.cpp").read_text(encoding="utf-8")
        header = (ROOT / "src/core/StringTable.h").read_text(encoding="utf-8")
        crt_source = (ROOT / "linux/winshim/crt.cpp").read_text(encoding="utf-8")
        strnset = re.search(r'extern "C" char\* _strnset\(.*?\n\}', crt_source, re.S)
        wtoi = re.search(r'extern "C" int PiratesWtoi\(.*?\n\}', crt_source, re.S)
        if strnset is None or wtoi is None:
            raise AssertionError("String.cpp CRT dependencies were not found")
        enum = re.search(r"enum eStringTableError\s*\{[^}]*\};", header)
        if not enum:
            raise AssertionError("eStringTableError not found")
        lookup = extract_cpp_function(source, "bool StringTable::Lookup(")
        read_entry = extract_cpp_function(source, "bool StringTable::ReadEntry(")
        prefix = r"""
#include <algorithm>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
using DWORD = unsigned int;
using LONG = int;
static const DWORD FILE_BEGIN = 0;
""" + enum.group(0) + r"""
static int ReleaseMutex(void*) { return 1; }
struct Mutex { void* m_handle = nullptr; void Lock() {} };
static Mutex g_fileMutex;
#include "core/String.h"
class FileStream {
public:
    bool open = true;
    std::vector<unsigned char> data;
    size_t position = 0;
    DWORD reportedLength = 0;
    bool IsOpen() { return open; }
    DWORD GetLength() {
        return reportedLength != 0 ? reportedLength : static_cast<DWORD>(data.size());
    }
    DWORD Seek(LONG offset, DWORD) {
        position = offset < 0 ? 0 : static_cast<size_t>(offset);
        return static_cast<DWORD>(position);
    }
    DWORD Read(void* destination, DWORD size) {
        size_t count = position <= data.size() ? std::min<size_t>(size, data.size() - position) : 0;
        if (count) std::memcpy(destination, data.data() + position, count);
        position += count;
        return static_cast<DWORD>(count);
    }
};
template <typename K, typename V>
class NiTMap {
public:
    bool GetAt(K key, V& value) const {
        auto found = values.find(key);
        if (found == values.end()) return false;
        value = found->second;
        return true;
    }
    std::map<K, V> values;
};
class Cache {
public:
    bool Find(unsigned int, String*) { return false; }
    void Insert(unsigned int, String*) {}
};
struct StringTable {
    bool m_isUtf8Catalogue = false;
    std::unordered_map<unsigned int, std::string> m_translations;
    NiTMap<unsigned int, unsigned int>* m_keys = nullptr;
    Cache m_cache;
    void* m_block = nullptr;
    FileStream m_file;
    unsigned int m_count = 0;
    unsigned int m_entrySize = 0;
    unsigned int m_dataOffset = 0;
    int m_wideChars = 0;
    bool Lookup(unsigned int, String*);
    bool ReadEntry(unsigned int, String*);
    bool GetFromBlock(unsigned int, String*) { return false; }
};
""" + "\n"
        main = r"""
int main(int argc, char** argv) {
    if (argc < 3 || argc > 6) return 2;
    StringTable table;
    String out;
    const std::string mode(argv[1]);
    if (mode == "lookup-utf8") {
        table.m_isUtf8Catalogue = true;
        table.m_translations[7] = "translated";
        bool found = table.Lookup(static_cast<unsigned int>(std::strtoul(argv[2], nullptr, 10)), &out);
        std::printf("%d ", found ? 1 : 0);
        for (int i = 0; i < out.Length(); ++i)
            std::printf("%02x", static_cast<unsigned char>(out.m_chars[i]));
        std::printf("\n");
        return 0;
    }
    if (mode == "lookup-stbl") {
        NiTMap<unsigned int, unsigned int> keys;
        keys.values[7] = 0;
        table.m_keys = &keys;
        table.m_count = 1;
        table.m_entrySize = 9;
        table.m_dataOffset = 0;
        table.m_file.data = {3, 0, 0, 0, 'o', 'l', 'd', 0, 0, 0, 0, 0, 0};
        bool found = table.Lookup(static_cast<unsigned int>(std::strtoul(argv[2], nullptr, 10)), &out);
        std::printf("%d ", found ? 1 : 0);
        for (int i = 0; i < out.Length(); ++i)
            std::printf("%02x", static_cast<unsigned char>(out.m_chars[i]));
        std::printf("\n");
        return 0;
    }
    if (mode == "read-entry" || mode == "read-entry-wide") {
        table.m_wideChars = mode == "read-entry-wide" ? 1 : 0;
        table.m_entrySize = argc > 3
            ? static_cast<unsigned int>(std::strtoul(argv[3], nullptr, 10))
            : (table.m_wideChars ? 4u : 3u);
        table.m_count = argc > 4
            ? static_cast<unsigned int>(std::strtoul(argv[4], nullptr, 10))
            : 1u;
        table.m_dataOffset = 0;
        table.m_file.data.clear();
        int c;
        while ((c = std::getchar()) != EOF) table.m_file.data.push_back(static_cast<unsigned char>(c));
        if (argc > 5) {
            table.m_file.reportedLength = static_cast<DWORD>(std::strtoul(argv[5], nullptr, 10));
        }
        bool found = table.ReadEntry(static_cast<unsigned int>(std::strtoul(argv[2], nullptr, 10)), &out);
        std::printf("%d ", found ? 1 : 0);
        int printLength = out.Length();
        if (!found && !table.m_wideChars && printLength > 3) printLength = 3;
        for (int i = 0; i < printLength; ++i)
            std::printf("%02x", static_cast<unsigned char>(out.m_chars[i]));
        std::printf("\n");
        return 0;
    }
    return 2;
}
"""
        harness = prefix + lookup + "\n" + read_entry + "\n" + main
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        cpp = Path(cls.temp.name) / "lookup_entry_harness.cpp"
        cls.exe = Path(cls.temp.name) / "lookup_entry_harness"
        cpp.write_text(harness, encoding="utf-8")
        (Path(cls.temp.name) / "shim.h").write_text(STBL_SHORT_WCHAR_SHIM, encoding="utf-8")
        (Path(cls.temp.name) / "crt_excerpt.cpp").write_text(
            strnset.group(0) + "\n\n" + wtoi.group(0).replace("PiratesWtoi", "_wtoi") + "\n",
            encoding="utf-8",
        )
        result = subprocess.run(
            [compiler, "-std=c++17", "-fshort-wchar", "-O1", "-w", "-I", str(ROOT / "src"),
             "-include", str(Path(cls.temp.name) / "shim.h"), str(cpp),
             str(ROOT / "src/core/String.cpp"), str(Path(cls.temp.name) / "crt_excerpt.cpp"),
             "-o", str(cls.exe)],
            capture_output=True, text=True, timeout=180
        )
        if result.returncode:
            raise AssertionError("Lookup/ReadEntry harness compilation failed:\n" + result.stderr)

    def run_driver(self, mode, key, data=b"", entry_size=None, entry_count=None, reported_length=None):
        command = [str(self.exe), mode, str(key)]
        if entry_size is not None or entry_count is not None or reported_length is not None:
            default_size = 4 if mode == "read-entry-wide" else 3
            command.append(str(default_size if entry_size is None else entry_size))
            if entry_count is not None or reported_length is not None:
                command.append(str(1 if entry_count is None else entry_count))
            if reported_length is not None:
                command.append(str(reported_length))
        result = subprocess.run(
            command, input=data,
            capture_output=True, timeout=30
        )
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        return result.stdout.decode("ascii").strip()

    def test_utf8_catalogue_lookup_returns_translation_and_missing_hash_is_false(self):
        self.assertEqual(self.run_driver("lookup-utf8", 7), "1 7472616e736c61746564")
        self.assertEqual(self.run_driver("lookup-utf8", 8), "0")

    def test_legacy_stbl_lookup_uses_hash_index_and_missing_hash_is_false(self):
        self.assertEqual(self.run_driver("lookup-stbl", 7), "1 6f6c64")
        self.assertEqual(self.run_driver("lookup-stbl", 8), "0")

    def test_read_entry_reads_length_prefixed_payload_at_index(self):
        import struct
        payload = struct.pack("<I", 3) + b"old"
        self.assertEqual(self.run_driver("read-entry", 0, payload), "1 6f6c64")
        self.assertEqual(self.run_driver("read-entry", 1, payload), "0")

    def test_read_entry_accepts_a_zero_length_string_in_a_complete_slot(self):
        import struct
        empty_slot = struct.pack("<I", 0) + b"\x00" * 3
        self.assertEqual(self.run_driver("read-entry", 0, empty_slot), "1")

    def test_read_entry_rejects_partial_slot_even_when_length_is_zero(self):
        import struct
        self.assertEqual(self.run_driver("read-entry", 0, struct.pack("<I", 0)), "0")

    def test_read_entry_rejects_truncated_length_and_payload(self):
        import struct
        self.assertEqual(self.run_driver("read-entry", 0, b"\x03\x00"), "0")
        truncated_payload = struct.pack("<I", 3) + b"ab"
        self.assertEqual(self.run_driver("read-entry", 0, truncated_payload), "0")

    def test_read_entry_rejects_negative_length_and_payload_beyond_slot(self):
        import struct
        negative_length_slot = struct.pack("<i", -1) + b"\x00" * 3
        self.assertEqual(self.run_driver("read-entry", 0, negative_length_slot), "0")
        oversized_slot = struct.pack("<I", 4) + b"abcd"
        self.assertEqual(self.run_driver("read-entry", 0, oversized_slot, entry_size=3), "0")

    def test_read_entry_rejects_excessive_lengths_before_allocation(self):
        import struct
        self.assertEqual(
            self.run_driver(
                "read-entry", 0, struct.pack("<I", 0x7ffffffe),
                entry_size=0xfffffffb, reported_length=0xffffffff,
            ),
            "0",
        )

    def test_read_entry_rejects_index_whose_record_is_past_eof(self):
        import struct
        single_record = struct.pack("<I", 3) + b"old"
        self.assertEqual(
            self.run_driver("read-entry", 1, single_record, entry_size=3, entry_count=2),
            "0",
        )

    def test_read_entry_wide_length_multiplication_is_checked_before_allocation(self):
        import struct
        self.assertEqual(
            self.run_driver(
                "read-entry-wide", 0, struct.pack("<I", 0x7ffffffd),
                entry_size=0xfffffffb, reported_length=0xffffffff,
            ),
            "0",
        )
        payload = struct.pack("<I", 2) + "AB".encode("utf-16le")
        self.assertEqual(self.run_driver("read-entry-wide", 0, payload, entry_size=3), "0")

    def test_read_entry_reads_wide_stbl_payload_as_utf16(self):
        import struct
        payload = struct.pack("<I", 2) + "AB".encode("utf-16le")
        self.assertEqual(self.run_driver("read-entry-wide", 0, payload), "1 4142")


if __name__ == "__main__":
    unittest.main()
