"""Regression tests for lossless StringTable UTF-8 catalogue lookups.

The harness compiles the production TSV loaders and lookup member functions
from src/core/StringTable.cpp, plus production Utf8Text/Utf8 implementations.
"""

from __future__ import annotations

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def extract_cpp_function(source: str, signature: str) -> str:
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


PREFIX = r"""
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "core/Cp1251.h"
#include "core/Utf8.h"
#include "core/Utf8Text.h"

using DWORD = unsigned int;
using LONG = int;
static const int FM_Read = 0;
static const int FF_None = 0;
static const int FILE_STREAM_BUFFER_SIZE = 4096;
static const int FILE_CURRENT = 1;
static const unsigned int STRING_TABLE_BLOCK = 16;
enum eStringTableError {
    STE_OK = 0,
    STE_BAD_MAGIC = 2,
    STE_NO_PATH = 3,
    STE_OPEN_FAILED = 9,
    STE_NO_MEMORY = 10,
    STE_INDEX_READ_FAILED = 11,
    STE_READ_FAILED = 12,
    STE_BAD_FORMAT = 13,
    STE_BAD_ENCODING = 14,
    STE_BAD_HASH = 15,
    STE_DUPLICATE_HASH = 16,
};

static int _stricmp(const char* left, const char* right) {
    while (*left && *right) {
        const int a = std::tolower(static_cast<unsigned char>(*left++));
        const int b = std::tolower(static_cast<unsigned char>(*right++));
        if (a != b) return a - b;
    }
    return std::tolower(static_cast<unsigned char>(*left)) -
           std::tolower(static_cast<unsigned char>(*right));
}

class String {
public:
    String() : m_storage(), m_chars(m_storage.c_str()) {}
    explicit String(const char* value) : m_storage(value), m_chars(m_storage.c_str()) {}
    int Length() const { return static_cast<int>(m_storage.size()); }
    void Assign(const char* value, int length) {
        m_storage.assign(value, static_cast<std::size_t>(length));
        m_chars = m_storage.c_str();
    }
    String& operator=(const char* value) {
        m_storage = value;
        m_chars = m_storage.c_str();
        return *this;
    }
    void Clear() {
        m_storage.clear();
        m_chars = m_storage.c_str();
    }
    std::string m_storage;
    const char* m_chars;
};

class AssetStream {
public:
    inline static std::unordered_map<std::string, std::string> files;
    std::string data;
    std::size_t position = 0;
    int Open(const char* path, int, int, int) {
        const auto found = files.find(path);
        if (found == files.end()) return -1;
        data = found->second;
        position = 0;
        return 0;
    }
    DWORD GetLength() const { return static_cast<DWORD>(data.size()); }
    DWORD Read(void* output, DWORD length) {
        const std::size_t count = std::min<std::size_t>(length, data.size() - position);
        if (count != 0) std::memcpy(output, data.data() + position, count);
        position += count;
        return static_cast<DWORD>(count);
    }
    DWORD Seek(LONG, int) {
        position = 0;
        return 0;
    }
    void Close() {}
};

template <typename Key, typename Value>
class NiTMap {
public:
    bool GetAt(Key key, Value& output) const {
        const auto found = values.find(key);
        if (found == values.end()) return false;
        output = found->second;
        return true;
    }
    std::map<Key, Value> values;
};

template <typename T>
class NiTArray {
public:
    explicit NiTArray(unsigned int = 0, int = 0) {}
    void AddFirstEmpty(const T& value) { values.push_back(value); }
    std::vector<T> values;
};

class StringTableCache {
public:
    bool Find(unsigned int, String*) { return false; }
    void Insert(unsigned int, String*) {}
};

struct TestMutex {
    int m_handle = 0;
    void Lock() {}
};
static TestMutex g_fileMutex;
static void ReleaseMutex(int) {}

struct StringTable {
    bool m_isUtf8Catalogue = false;
    std::unordered_map<unsigned int, std::string> m_translations;
    std::unordered_map<unsigned int, std::string> m_utf8Translations;
    NiTMap<unsigned int, unsigned int>* m_keys = nullptr;
    StringTableCache m_cache;
    NiTArray<String>* m_block = nullptr;
    AssetStream m_file;
    String m_path;
    unsigned int m_dataOffset = 0;
    unsigned int m_blockFirst = 0;

    void Close() {
        m_isUtf8Catalogue = false;
        m_translations.clear();
        m_utf8Translations.clear();
        m_file.Close();
    }
    int Open(const String*, bool, bool);
    int ReadHeader() { return STE_OK; }
    int ReadIndex() { return STE_OK; }
    bool FillBlock(unsigned int) { return true; }
    bool Lookup(unsigned int, String*);
    bool LookupUtf8(unsigned int, Utf8Text*);
    bool ReadEntry(unsigned int, String*) { return false; }
    bool GetFromBlock(unsigned int, String*) { return false; }
};

static NiTArray<StringTable*>* g_openStringTables = nullptr;
static StringTable* g_pStringTable = nullptr;

static bool HexDecode(const std::string& input, std::string& output) {
    if (input == "-") {
        output.clear();
        return true;
    }
    if (input.size() % 2 != 0) return false;
    output.clear();
    const auto digit = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    for (std::size_t i = 0; i < input.size(); i += 2) {
        const int hi = digit(input[i]);
        const int lo = digit(input[i + 1]);
        if (hi < 0 || lo < 0) return false;
        output.push_back(static_cast<char>(hi * 16 + lo));
    }
    return true;
}

static std::string ToHex(std::string_view bytes) {
    static const char digits[] = "0123456789abcdef";
    std::string output;
    output.reserve(bytes.size() * 2);
    for (unsigned char byte : bytes) {
        output.push_back(digits[byte >> 4]);
        output.push_back(digits[byte & 15]);
    }
    return output;
}
"""

DRIVER = r"""
int main(int argc, char** argv) {
    if (argc < 3) return 2;

    std::string staticHex;
    std::string dynamicHex;
    if (!std::getline(std::cin, staticHex) || !std::getline(std::cin, dynamicHex)) return 3;

    std::string staticData;
    std::string dynamicData;
    if (!HexDecode(staticHex, staticData) || !HexDecode(dynamicHex, dynamicData)) return 4;

    std::unordered_map<unsigned int, std::string> legacyTranslations;
    std::unordered_map<unsigned int, std::string> utf8Translations;
    const int staticResult = LoadCatalogue(staticData, &legacyTranslations, &utf8Translations);

    String path(argv[1]);
    int dynamicResult = staticResult;
    if (staticResult == STE_OK) {
        if (dynamicHex != "-") {
            std::string dynamicPath(path.m_chars);
            const std::size_t separator = dynamicPath.find_last_of("/\\");
            const std::size_t filename = separator == std::string::npos ? 0 : separator + 1;
            dynamicPath.replace(filename, std::string::npos, "strings-dynamic.tsv");
            AssetStream::files[dynamicPath] = dynamicData;
        }
        dynamicResult = LoadDynamicCatalogue(&path, &legacyTranslations, &utf8Translations);
    }

    AssetStream::files[path.m_chars] = staticData;
    StringTable table;
    table.m_translations[0xFFFFFFFEu] = "stale-legacy";
    table.m_utf8Translations[0xFFFFFFFEu] = "stale-utf8";
    const int openResult = table.Open(&path, false, false);
    const int expectedOpenResult = staticResult == STE_OK ? dynamicResult : staticResult;
    if (openResult != expectedOpenResult) return 6;
    if (openResult != STE_OK &&
        (!table.m_translations.empty() || !table.m_utf8Translations.empty())) {
        return 7;
    }

    std::printf("%d\t%d\n", staticResult, dynamicResult);
    for (int i = 2; i < argc; ++i) {
        const unsigned int key = static_cast<unsigned int>(std::strtoul(argv[i], nullptr, 16));
        String legacyOutput("legacy-sentinel");
        Utf8Text utf8Output;
        if (!Utf8Text::TryCreate("utf8-sentinel", utf8Output)) return 5;

        const bool legacyFound = table.Lookup(key, &legacyOutput);
        const bool utf8Found = table.LookupUtf8(key, &utf8Output);
        std::printf("%08x\t%d\t%s\t%d\t%s\n",
                    key,
                    legacyFound ? 1 : 0,
                    ToHex(std::string_view(legacyOutput.m_chars,
                                           static_cast<std::size_t>(legacyOutput.Length()))).c_str(),
                    utf8Found ? 1 : 0,
                    ToHex(utf8Output.Bytes()).c_str());
    }
    return 0;
}
"""


class StringTableUtf8LookupTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++")
                         if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        source = (ROOT / "src/core/StringTable.cpp").read_text(encoding="utf-8")
        functions = [
            source[source.find("static bool ParseTsv("):source.find("static int LoadDynamicCatalogue(")],
            extract_cpp_function(source, "static int LoadDynamicCatalogue("),
            extract_cpp_function(source, "int StringTable::Open("),
            extract_cpp_function(source, "bool StringTable::Lookup("),
            extract_cpp_function(source, "bool StringTable::LookupUtf8("),
        ]
        if not functions[0] or any(not function for function in functions[1:]):
            raise AssertionError("failed to extract production StringTable functions")

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        cpp = directory / "string_table_utf8_lookup.cpp"
        cls.executable = directory / "string-table-utf8-lookup"
        cpp.write_text(PREFIX + "\n".join(functions) + "\n" + DRIVER, encoding="utf-8")

        result = subprocess.run(
            [compiler, "-std=c++17", "-DPIRATES_MODERN", "-Wall", "-Wextra", "-Werror", "-O1",
             "-I", str(ROOT / "src"), str(cpp),
             str(ROOT / "src/core/Utf8.cpp"),
             str(ROOT / "src/core/Utf8Text.cpp"),
             "-o", str(cls.executable)],
            capture_output=True, text=True, timeout=180,
        )
        if result.returncode:
            raise AssertionError("StringTable UTF-8 lookup harness compilation failed:\n" + result.stderr)

    def lookup(self, static_data, dynamic_data=None, *keys, path="localization/ru/strings.tsv"):
        if isinstance(static_data, str):
            static_data = static_data.encode("utf-8")
        if isinstance(dynamic_data, str):
            dynamic_data = dynamic_data.encode("utf-8")
        dynamic_hex = "-" if dynamic_data is None else dynamic_data.hex()
        payload = (static_data.hex() + "\n" + dynamic_hex + "\n").encode("ascii")
        command = [str(self.executable), path, *(f"{key:08x}" for key in keys)]
        result = subprocess.run(
            command, input=payload, capture_output=True, timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        lines = result.stdout.decode("ascii").splitlines()
        static_status, dynamic_status = map(int, lines[0].split("\t"))
        records = {}
        for line in lines[1:]:
            key, legacy_found, legacy_hex, utf8_found, utf8_hex = line.split("\t")
            records[int(key, 16)] = {
                "legacy_found": legacy_found == "1",
                "legacy": bytes.fromhex(legacy_hex),
                "utf8_found": utf8_found == "1",
                "utf8": bytes.fromhex(utf8_hex),
            }
        return (static_status, dynamic_status), records

    def test_static_lookup_preserves_russian_yo_and_legacy_cp1251_projection(self):
        static = (
            "hash\ttranslation\n"
            "00000001\tЁж и ёлка – —\n"
        )
        status, records = self.lookup(static, None, 1)
        self.assertEqual(status, (0, 0))
        self.assertTrue(records[1]["utf8_found"])
        self.assertEqual(records[1]["utf8"], "Ёж и ёлка – —".encode("utf-8"))
        self.assertTrue(records[1]["legacy_found"])
        self.assertEqual(records[1]["legacy"], "Ёж и ёлка - -".encode("cp1251"))

    def test_static_lookup_preserves_european_diacritics_and_non_bmp_scalars(self):
        static = (
            "hash\ttranslation\n"
            "00000001\tCafé déjà vu — naïve\n"
            "00000002\tПривет 🌍\n"
            "00000003\té\n"
            "00000004\te\u0301\n"
        )
        status, records = self.lookup(static, None, 1, 2, 3, 4)
        self.assertEqual(status, (0, 0))
        expected = {
            1: "Café déjà vu — naïve",
            2: "Привет 🌍",
            3: "é",
            4: "e\u0301",
        }
        for key, value in expected.items():
            with self.subTest(key=key):
                self.assertTrue(records[key]["utf8_found"])
                self.assertEqual(records[key]["utf8"], value.encode("utf-8"))
        self.assertNotEqual(records[3]["utf8"], records[4]["utf8"])
        self.assertFalse(records[1]["legacy_found"])
        self.assertEqual(records[1]["legacy"], b"legacy-sentinel")
        self.assertFalse(records[2]["legacy_found"])
        self.assertEqual(records[2]["legacy"], b"legacy-sentinel")

    def test_empty_translation_is_a_successful_lookup(self):
        static = "hash\ttranslation\n0000002a\t\n"
        status, records = self.lookup(static, None, 0x2A)
        self.assertEqual(status, (0, 0))
        self.assertTrue(records[0x2A]["utf8_found"])
        self.assertEqual(records[0x2A]["utf8"], b"")
        self.assertTrue(records[0x2A]["legacy_found"])
        self.assertEqual(records[0x2A]["legacy"], b"")

    def test_dynamic_catalogue_entries_are_available_through_both_maps(self):
        static = "hash\ttranslation\n00000001\tСтатика\n"
        dynamic = (
            "hash\ttranslation\n"
            "00000002\tDynamique — Café\n"
            "00000003\tДинамика 🌍\n"
        )
        status, records = self.lookup(static, dynamic, 1, 2, 3)
        self.assertEqual(status, (0, 0))
        self.assertEqual(records[1]["utf8"], "Статика".encode("utf-8"))
        self.assertEqual(records[2]["utf8"], "Dynamique — Café".encode("utf-8"))
        self.assertEqual(records[3]["utf8"], "Динамика 🌍".encode("utf-8"))
        self.assertTrue(records[2]["utf8_found"])
        self.assertFalse(records[2]["legacy_found"])
        self.assertTrue(records[1]["legacy_found"])

    def test_failed_lookups_leave_both_outputs_unchanged(self):
        static = "hash\ttranslation\n00000001\tСохранено\n"
        status, records = self.lookup(static, None, 1, 0xDEADBEEF)
        self.assertEqual(status, (0, 0))
        missing = records[0xDEADBEEF]
        self.assertFalse(missing["legacy_found"])
        self.assertEqual(missing["legacy"], b"legacy-sentinel")
        self.assertFalse(missing["utf8_found"])
        self.assertEqual(missing["utf8"], b"utf8-sentinel")

    def test_malformed_utf8_rejects_catalogue_and_does_not_expose_partial_results(self):
        static = b"hash\ttranslation\n00000001\tValid\n00000002\t\xff\n"
        status, records = self.lookup(static, None, 1, 2)
        self.assertEqual(status, (14, 14))
        for key in (1, 2):
            self.assertFalse(records[key]["utf8_found"])
            self.assertEqual(records[key]["utf8"], b"utf8-sentinel")
            self.assertFalse(records[key]["legacy_found"])
            self.assertEqual(records[key]["legacy"], b"legacy-sentinel")

    def test_embedded_nul_and_leading_translation_bom_are_rejected(self):
        invalid_catalogues = (
            bytes.fromhex("68617368097472616e736c6174696f6e0a3030303030303031096c6566740072696768740a"),
            bytes.fromhex("68617368097472616e736c6174696f6e0a303030303030303109efbbbf746578740a"),
        )
        for data in invalid_catalogues:
            with self.subTest(data=data):
                status, records = self.lookup(data, None, 1)
                self.assertEqual(status, (14, 14))
                self.assertFalse(records[1]["utf8_found"])
                self.assertEqual(records[1]["utf8"], b"utf8-sentinel")
                self.assertFalse(records[1]["legacy_found"])
                self.assertEqual(records[1]["legacy"], b"legacy-sentinel")

    def test_duplicate_hashes_are_rejected_within_and_across_catalogues(self):
        duplicate_static = (
            "hash\ttranslation\n"
            "00000001\tFirst\n"
            "00000001\tSecond\n"
        )
        status, records = self.lookup(duplicate_static, None, 1)
        self.assertEqual(status, (16, 16))
        self.assertFalse(records[1]["utf8_found"])
        self.assertEqual(records[1]["utf8"], b"utf8-sentinel")

        static = "hash\ttranslation\n00000001\tStatic\n"
        dynamic = "hash\ttranslation\n00000001\tDynamic\n"
        status, records = self.lookup(static, dynamic, 1)
        self.assertEqual(status, (0, 16))
        self.assertFalse(records[1]["utf8_found"])
        self.assertEqual(records[1]["utf8"], b"utf8-sentinel")

    def test_utf8_lookup_is_specific_to_tsv_catalogues(self):
        static = "hash\ttranslation\n00000001\tLegacy\n"
        status, records = self.lookup(static, None, 1, path="legacy-stbl")
        self.assertEqual(status, (0, 0))
        self.assertFalse(records[1]["utf8_found"])
        self.assertEqual(records[1]["utf8"], b"utf8-sentinel")


    def test_tsv_parser_handles_bom_reordered_columns_quotes_crlf_and_multiline_fields(self):
        static = (
            "\\ufefftranslation\\textra\\thash\\r\\n"
            '"First line\\twith tab and ""quoted"" text\\r\\nsecond line"'
            "\\tignored\\t0x0000002a\\r\\n"
            "\\r\\n"
        )
        status, records = self.lookup(static, None, 0x2A)
        self.assertEqual(status, (0, 0))
        expected = 'First line\\twith tab and "quoted" text\\r\\nsecond line'
        self.assertTrue(records[0x2A]["utf8_found"])
        self.assertEqual(records[0x2A]["utf8"], expected.encode("utf-8"))
        self.assertTrue(records[0x2A]["legacy_found"])
        self.assertEqual(records[0x2A]["legacy"], expected.encode("cp1251"))

    def test_tsv_parser_rejects_unterminated_quotes_and_discards_partial_catalogue(self):
        static = (
            "hash\\ttranslation\\n"
            "00000001\\tValid prefix\\n"
            '00000002\\t"unterminated\\n'
        )
        status, records = self.lookup(static, None, 1, 2)
        self.assertEqual(status, (13, 13))
        for key in (1, 2):
            with self.subTest(key=key):
                self.assertFalse(records[key]["utf8_found"])
                self.assertEqual(records[key]["utf8"], b"utf8-sentinel")
                self.assertFalse(records[key]["legacy_found"])
                self.assertEqual(records[key]["legacy"], b"legacy-sentinel")

    def test_hash_parser_accepts_full_width_hex_and_explicit_prefix(self):
        static = (
            "hash\\ttranslation\\n"
            "0XFFFFFFFF\\tMaximum\\n"
            "00000000\\tZero\\n"
            "aBcD\\tMixed case\\n"
        )
        status, records = self.lookup(static, None, 0xFFFFFFFF, 0, 0xABCD)
        self.assertEqual(status, (0, 0))
        expected = {
            0xFFFFFFFF: "Maximum",
            0: "Zero",
            0xABCD: "Mixed case",
        }
        for key, value in expected.items():
            with self.subTest(key=key):
                self.assertTrue(records[key]["utf8_found"])
                self.assertEqual(records[key]["utf8"], value.encode("utf-8"))

    def test_hash_parser_rejects_empty_overlong_prefixed_and_non_hex_values(self):
        invalid_hashes = ("", "0x1", "123456789", "0xGGGGGGGG", " 00000001", "-1", "0000000g")
        for value in invalid_hashes:
            with self.subTest(value=value):
                static = "hash\\ttranslation\\n" + value + "\\tInvalid\\n"
                status, records = self.lookup(static, None, 0)
                self.assertEqual(status, (15, 15))
                self.assertFalse(records[0]["utf8_found"])
                self.assertEqual(records[0]["utf8"], b"utf8-sentinel")

    def test_catalogue_rejects_missing_columns_short_rows_and_empty_input(self):
        invalid_catalogues = (
            "",
            "hash\\ttext\\n00000001\\tTranslation\\n",
            "translation\\tother\\nOnly translation\\tignored\\n",
            "hash\\ttranslation\\n00000001\\n",
        )
        for static in invalid_catalogues:
            with self.subTest(static=static):
                status, records = self.lookup(static, None, 1)
                self.assertEqual(status, (13, 13))
                self.assertFalse(records[1]["utf8_found"])
                self.assertEqual(records[1]["utf8"], b"utf8-sentinel")
                self.assertFalse(records[1]["legacy_found"])
                self.assertEqual(records[1]["legacy"], b"legacy-sentinel")

    def test_cp1251_projection_preserves_specials_and_never_replaces_unrepresentable_text(self):
        static = (
            "hash\\ttranslation\\n"
            "00000001\\tЁё № € – —\\n"
            "00000002\\t漢字\\n"
        )
        status, records = self.lookup(static, None, 1, 2)
        self.assertEqual(status, (0, 0))
        self.assertTrue(records[1]["legacy_found"])
        self.assertEqual(records[1]["legacy"], "Ёё № € - -".encode("cp1251"))
        self.assertTrue(records[1]["utf8_found"])
        self.assertEqual(records[1]["utf8"], "Ёё № € – —".encode("utf-8"))
        self.assertFalse(records[2]["legacy_found"])
        self.assertEqual(records[2]["legacy"], b"legacy-sentinel")
        self.assertTrue(records[2]["utf8_found"])
        self.assertEqual(records[2]["utf8"], "漢字".encode("utf-8"))


if __name__ == "__main__":
    unittest.main()
