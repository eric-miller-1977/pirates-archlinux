"""Behavioural tests for TextFileStream::DetectEncoding (src/core/TextFile.cpp).

The BOM detector decides whether a text asset is read as 8-bit or UTF-16. The Vim map ships as UTF-8 with a BOM
and the WASD map as UTF-16 LE. The test compiles the verbatim production function against an in-memory stream
fixture in two variants: PIRATES_BUGFIX (the modern build) and the original behaviour. UTF-32 LE shares the
UTF-16 LE prefix and is therefore intentionally characterized as UTF-16 with a two-byte offset.
Skipped without a C++ compiler.
"""

import re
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
    int m_textStart;
    TextFileStream() : m_bWide(0), m_textStart(0) {}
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
        std::printf("%d %zu\n", file.m_bWide, file.pos);
        std::fflush(stdout);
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

    def test_utf8_bom_is_narrow_only_under_bugfix(self):
        for sample in ("efbbbf", "efbbbf616263"):
            self.assertEqual(self.detect("bugfix", [sample]), [(0, 3)])
            self.assertEqual(self.detect("original", [sample]), [(1, 3)])

    def test_utf16_little_and_big_endian_boms_are_wide(self):
        for sample in ("fffe", "fffe61006200", "feff", "feff00610062"):
            self.assertEqual(self.detect("bugfix", [sample]), [(1, 2)])
            self.assertEqual(self.detect("original", [sample]), [(1, 2)])

    def test_utf32_big_endian_bom_is_wide_and_skips_four_bytes(self):
        sample = "0000feff00000061"
        self.assertEqual(self.detect("bugfix", [sample]), [(1, 4)])
        self.assertEqual(self.detect("original", [sample]), [(1, 4)])

    def test_utf32_little_endian_prefix_is_characterized_as_utf16(self):
        # FF FE 00 00 matches the UTF-16 LE branch first in the current production function.
        sample = "fffe000061000000"
        self.assertEqual(self.detect("bugfix", [sample]), [(1, 2)])
        self.assertEqual(self.detect("original", [sample]), [(1, 2)])

    def test_no_bom_is_narrow(self):
        for sample in ("616263", "00", "0061"):
            self.assertEqual(self.detect("bugfix", [sample]), [(0, 0)])
            self.assertEqual(self.detect("original", [sample]), [(0, 0)])

    def test_empty_and_partial_boms_fall_through_to_narrow(self):
        for sample in ("", "efbb", "ef", "ff", "fe"):
            self.assertEqual(self.detect("bugfix", [sample]), [(0, 0)])
            self.assertEqual(self.detect("original", [sample]), [(0, 0)])


STREAM_SHIM = r'''
#pragma once
#define __forceinline inline __attribute__((always_inline))
#define __declspec(x)
#define _alloca __builtin_alloca
typedef long long __int64;
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <cstdarg>
#include <cwctype>
#include <cwchar>
static inline int HarnessVswprintf(wchar_t* b, const wchar_t* f, va_list a) { return vswprintf(b, 4096, f, a); }
static inline int HarnessSwprintf(wchar_t* b, const wchar_t* f, ...) {
    va_list a; va_start(a, f); int n = HarnessVswprintf(b, f, a); va_end(a); return n;
}
#define vswprintf HarnessVswprintf
#define swprintf HarnessSwprintf
extern "C" char* _strnset(char* text, int c, size_t count);
extern "C" int _wtoi(const wchar_t* text);
'''

STREAM_DRIVER_TEMPLATE = r"""
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include "core/String.h"

typedef unsigned int DWORD;
typedef int LONG;
#define FILE_BEGIN 0
#define FILE_CURRENT 1
#define FILE_END 2
#define FM_Read 0
#define FM_Write 1

struct AssetEntry {
    unsigned int size = 0;
    int position = 0;
    DWORD Seek(LONG distance, DWORD origin) {
        long long base = origin == FILE_CURRENT ? position : (origin == FILE_END ? size : 0);
        long long next = base + distance;
        if (next < 0) next = 0;
        if (next > size) next = size;
        position = static_cast<int>(next);
        return static_cast<DWORD>(position);
    }
};

struct AssetArchive {
    DWORD ReadEntry(DWORD, AssetEntry*, void*) { return 0; }
};

class FileStream {
public:
    std::string raw;
    size_t position = 0;
    int mode = FM_Read;

    DWORD GetLength() const { return static_cast<DWORD>(raw.size()); }
    DWORD Seek(LONG distance, DWORD origin) {
        long long base = 0;
        if (origin == FILE_CURRENT) base = static_cast<long long>(position);
        else if (origin == FILE_END) base = static_cast<long long>(raw.size());
        long long next = base + distance;
        if (next < 0) next = 0;
        if (next > static_cast<long long>(raw.size())) next = static_cast<long long>(raw.size());
        position = static_cast<size_t>(next);
        return static_cast<DWORD>(position);
    }
    DWORD Read(void* destination, DWORD count) {
        size_t available = position <= raw.size() ? raw.size() - position : 0;
        size_t copied = count < available ? count : available;
        if (copied != 0) std::memcpy(destination, raw.data() + position, copied);
        position += copied;
        return static_cast<DWORD>(copied);
    }
    DWORD Write(const void* source, DWORD count) {
        if (position + count > raw.size()) raw.resize(position + count);
        if (count != 0) std::memcpy(&raw[position], source, count);
        position += count;
        return count;
    }
    int GetMode() const { return mode; }
};

class AssetStream : public FileStream {
public:
    AssetEntry* m_entry = NULL;
    AssetArchive* m_archive = NULL;
    DWORD Seek(LONG distance, DWORD origin) { return FileStream::Seek(distance, origin); }
    DWORD GetLength() { return FileStream::GetLength(); }
};

class TextFileStream : public AssetStream {
public:
    TextFileStream() : m_bWide(0), m_readPos(0), m_textStart(0) {}
    int m_bWide;
    String m_text;
    WideString m_wideText;
    int m_readPos;
    int m_textStart;

    DWORD GetLength();
    void DetectEncoding();
    void LoadText();
    DWORD Seek(LONG distance, DWORD method);
    DWORD Read(void* dest, DWORD count);
    DWORD Write(const void* data, DWORD count);
    int ReadLineNarrow(String* line);
    int ReadLine(String* line);
    int ReadLineWide(WideString* line);
    int WriteLine(String* line);
    int WriteNarrowLine(String* line);
    int WriteWideLine(WideString* line);
    bool ReadCharNarrow(char* c);
    bool ReadChar(char* c);
    bool ReadWideChar(wchar_t* c);
    void UnreadChar(char c);
};

__HELPERS__
__METHODS__

static std::string ReadAll() {
    std::string data;
    char buffer[4096];
    size_t count;
    while ((count = std::fread(buffer, 1, sizeof(buffer), stdin)) != 0) data.append(buffer, count);
    return data;
}

static void PrintHex(const char* data, size_t length) {
    for (size_t i = 0; i < length; ++i) std::printf("%02x", static_cast<unsigned char>(data[i]));
}
static void PrintNarrow(const String& value) {
    PrintHex(value.m_chars, static_cast<size_t>(value.Length()));
}
static void PrintWide(const WideString& value) {
    for (int i = 0; i < value.Length(); ++i) std::printf("%04x", static_cast<unsigned int>(value.m_chars[i]));
}
static void Load(TextFileStream* file) {
    file->DetectEncoding();
    file->m_textStart = static_cast<int>(file->FileStream::Seek(0, FILE_CURRENT));
    file->LoadText();
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const std::string operation = argv[1];
    const std::string input = ReadAll();
    TextFileStream file;
    file.raw = input;

    if (operation == "load") {
        Load(&file);
        std::printf("%d %d %u %d\t", file.m_bWide, file.m_textStart, file.GetLength(), file.m_text.Length());
        PrintNarrow(file.m_text);
        std::printf("\n");
        return 0;
    }
    if (operation == "lines" || operation == "lines-narrow" || operation == "chars" || operation == "chars-narrow" || operation == "seek") {
        Load(&file);
        if (operation == "lines" || operation == "lines-narrow") {
            int count = argc > 2 ? std::atoi(argv[2]) : 0;
            for (int i = 0; i < count; ++i) {
                String line;
                int length = operation == "lines-narrow" ? file.ReadLineNarrow(&line) : file.ReadLine(&line);
                std::printf("%d %d\t", length, file.m_readPos);
                PrintNarrow(line);
                std::printf("\n");
            }
        } else if (operation == "chars" || operation == "chars-narrow") {
            int count = argc > 2 ? std::atoi(argv[2]) : 0;
            for (int i = 0; i < count; ++i) {
                char c = 0;
                bool ok = operation == "chars-narrow" ? file.ReadCharNarrow(&c) : file.ReadChar(&c);
                std::printf("%d %02x\n", ok ? 1 : 0, static_cast<unsigned char>(c));
            }
        } else {
            LONG distance = argc > 2 ? std::atoi(argv[2]) : 0;
            DWORD origin = argc > 3 ? static_cast<DWORD>(std::atoi(argv[3])) : FILE_BEGIN;
            DWORD count = argc > 4 ? static_cast<DWORD>(std::atoi(argv[4])) : 0;
            DWORD position = file.Seek(distance, origin);
            char buffer[256] = {};
            DWORD read = file.Read(buffer, count > sizeof(buffer) ? sizeof(buffer) : count);
            std::printf("%u %u\t", position, read);
            PrintHex(buffer, read);
            std::printf("\n");
        }
        return 0;
    }
    if (operation == "unread") {
        Load(&file);
        char first = 0, repeated = 0, second = 0, third = 0;
        bool a = file.ReadChar(&first);
        file.UnreadChar(first);
        bool b = file.ReadChar(&repeated);
        bool c = file.ReadChar(&second);
        file.UnreadChar('\0');
        bool d = file.ReadChar(&third);
        std::printf("%d %02x %d %02x %d %02x %d %02x\n",
                    a ? 1 : 0, static_cast<unsigned char>(first),
                    b ? 1 : 0, static_cast<unsigned char>(repeated),
                    c ? 1 : 0, static_cast<unsigned char>(second),
                    d ? 1 : 0, static_cast<unsigned char>(third));
        return 0;
    }
    if (operation == "write-line" || operation == "write-narrow-line" || operation == "write") {
        file.mode = FM_Write;
        String line(input.c_str(), static_cast<int>(input.size()));
        int written = operation == "write-line" ? file.WriteLine(&line)
                      : operation == "write-narrow-line" ? file.WriteNarrowLine(&line)
                      : static_cast<int>(file.Write(input.data(), static_cast<DWORD>(input.size())));
        std::printf("%d %u\t", written, file.GetLength());
        PrintHex(file.raw.data(), file.raw.size());
        std::printf("\n");
        return 0;
    }
    if (operation == "wide-lines" || operation == "wide-narrow" || operation == "wide-char-empty" ||
        operation == "wide-char-backed" || operation == "wide-char-narrow") {
        file.mode = FM_Read;
        file.m_bWide = 1;
        file.m_wideText = WideString(L"alpha\r\n\r\nbeta");
        file.m_readPos = 0;
        if (operation == "wide-lines") {
            int count = argc > 2 ? std::atoi(argv[2]) : 0;
            for (int i = 0; i < count; ++i) {
                WideString line;
                int length = file.ReadLineWide(&line);
                std::printf("%d %d\t", length, file.m_readPos);
                PrintWide(line);
                std::printf("\n");
            }
        } else if (operation == "wide-narrow") {
            String line;
            int length = file.ReadLineNarrow(&line);
            std::printf("%d %d\t", length, file.m_readPos);
            PrintNarrow(line);
            std::printf("\n");
        } else {
            if (operation == "wide-char-backed" || operation == "wide-char-narrow") {
                file.m_text = "xx";
                file.m_wideText = WideString(L"AB");
            }
            if (operation == "wide-char-narrow") {
                char value = 0;
                bool ok = file.ReadCharNarrow(&value);
                std::printf("%d %02x %d\n", ok ? 1 : 0, static_cast<unsigned char>(value), file.m_readPos);
            } else {
                wchar_t value = 0;
                bool ok = file.ReadWideChar(&value);
                std::printf("%d %04x %d\\n", ok ? 1 : 0, static_cast<unsigned int>(value), file.m_readPos);
            }
        }
        return 0;
    }
    return 2;
}
"""


def _extract_cpp_definition(source: str, marker: str) -> str:
    """Extract one complete production C++ definition, respecting quoted strings and comments."""
    start = source.find(marker)
    if start < 0:
        raise AssertionError(f"production definition not found: {marker}")
    opening = source.find("{", start)
    if opening < 0:
        raise AssertionError(f"opening brace not found: {marker}")

    depth = 0
    state = "code"
    escaped = False
    i = opening
    while i < len(source):
        current = source[i]
        following = source[i + 1] if i + 1 < len(source) else ""
        if state == "line-comment":
            if current == "\n":
                state = "code"
        elif state == "block-comment":
            if current == "*" and following == "/":
                state = "code"
                i += 1
        elif state in ("string", "char"):
            if escaped:
                escaped = False
            elif current == "\\":
                escaped = True
            elif (state == "string" and current == '"') or (state == "char" and current == "'"):
                state = "code"
        else:
            if current == "/" and following == "/":
                state = "line-comment"
                i += 1
            elif current == "/" and following == "*":
                state = "block-comment"
                i += 1
            elif current == '"':
                state = "string"
            elif current == "'":
                state = "char"
            elif current == "{":
                depth += 1
            elif current == "}":
                depth -= 1
                if depth == 0:
                    return source[start:i + 1]
        i += 1
    raise AssertionError(f"unterminated production definition: {marker}")


class TextFileStreamRuntimeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        text_source = (ROOT / "src/core/TextFile.cpp").read_text(encoding="utf-8")
        string_source = (ROOT / "src/core/String.cpp").read_text(encoding="utf-8")
        crt_source = (ROOT / "linux/winshim/crt.cpp").read_text(encoding="utf-8")
        strnset = re.search(r'extern "C" char\* _strnset\(.*?\n\}', crt_source, re.S)
        wtoi = re.search(r'extern "C" int PiratesWtoi\(.*?\n\}', crt_source, re.S)
        if strnset is None or wtoi is None:
            raise AssertionError("String.cpp CRT dependencies were not found in linux/winshim/crt.cpp")

        helper_markers = (
            "static void SeekRawText(TextFileStream* file, int offset) {",
            "static DWORD ReadRawText(TextFileStream* file, void* dest, DWORD count) {",
            "static void StepBackText(TextFileStream* file) {",
        )
        method_markers = (
            "DWORD TextFileStream::GetLength() {",
            "void TextFileStream::DetectEncoding() {",
            "void TextFileStream::LoadText() {",
            "DWORD TextFileStream::Seek(LONG distance, DWORD method) {",
            "int TextFileStream::ReadLineNarrow(String* line) {",
            "int TextFileStream::ReadLine(String* line) {",
            "int TextFileStream::ReadLineWide(WideString* line) {",
            "DWORD TextFileStream::Read(void* dest, DWORD count) {",
            "int TextFileStream::WriteLine(String* line) {",
            "int TextFileStream::WriteNarrowLine(String* line) {",
            "int TextFileStream::WriteWideLine(WideString* line) {",
            "DWORD TextFileStream::Write(const void* data, DWORD count) {",
            "bool TextFileStream::ReadCharNarrow(char* c) {",
            "bool TextFileStream::ReadChar(char* c) {",
            "bool TextFileStream::ReadWideChar(wchar_t* c) {",
            "void TextFileStream::UnreadChar(char c) {",
        )
        helpers = "\n\n".join(_extract_cpp_definition(text_source, marker) for marker in helper_markers)
        methods = "\n\n".join(_extract_cpp_definition(text_source, marker) for marker in method_markers)

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        (directory / "shim.h").write_text(STREAM_SHIM, encoding="utf-8")
        (directory / "driver.cpp").write_text(
            STREAM_DRIVER_TEMPLATE.replace("__HELPERS__", helpers).replace("__METHODS__", methods),
            encoding="utf-8",
        )
        (directory / "crt_excerpt.cpp").write_text(
            strnset.group(0) + "\n\n" + wtoi.group(0).replace("PiratesWtoi", "_wtoi") + "\n",
            encoding="utf-8",
        )
        cls.executable = directory / "text-stream-harness"
        result = subprocess.run(
            [
                compiler, "-std=gnu++17", "-fno-rtti", "-fno-exceptions", "-w", "-O0",
                "-DPIRATES_BUGFIX", "-DPIRATES_MODERN", "-I", str(ROOT / "src"),
                "-include", str(directory / "shim.h"), str(directory / "driver.cpp"),
                str(ROOT / "src/core/String.cpp"), str(directory / "crt_excerpt.cpp"),
                "-o", str(cls.executable),
            ],
            capture_output=True, text=True, timeout=180,
        )
        if result.returncode != 0:
            raise AssertionError("failed to compile the TextFileStream runtime harness:\n" + result.stderr)

    def run_stream(self, operation, data=b"", *args):
        result = subprocess.run(
            [str(self.executable), operation, *(str(arg) for arg in args)],
            input=data, capture_output=True, timeout=60,
        )
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        return result.stdout.decode("ascii").splitlines()

    def test_load_text_strips_only_bom_and_preserves_utf8_bytes(self):
        for raw, expected_start in (
            (b"\xef\xbb\xbf" + "café € 🦜".encode("utf-8"), 3),
            ("Привет, мир".encode("utf-8"), 0),
            (b"ASCII\x00tail", 0),
            (b"", 0),
        ):
            with self.subTest(raw=raw):
                line = self.run_stream("load", raw)[0]
                header, payload = line.split("\t")
                wide, start, length, string_length = (int(value) for value in header.split())
                expected = raw[expected_start:]
                self.assertEqual((wide, start, length, string_length), (0, expected_start, len(expected), len(expected)))
                self.assertEqual(bytes.fromhex(payload), expected)

    def test_readline_lf_crlf_cr_and_missing_final_newline(self):
        cases = (
            (b"first\n\nthird\n", 4, [(5, b"first"), (0, b""), (5, b"third"), (0, b"")]),
            (b"one\r\ntwo\r\n", 3, [(3, b"one"), (3, b"two"), (0, b"")]),
            (b"one\rtwo\r", 1, [(7, b"one\rtwo")]),
            (b"last", 2, [(4, b"last"), (0, b"")]),
            (b"\n\n", 3, [(0, b""), (0, b""), (0, b"")]),
        )
        for raw, count, expected in cases:
            with self.subTest(raw=raw):
                lines = self.run_stream("lines", raw, count)
                actual = []
                for line in lines:
                    length_pos, payload = line.split("\t")
                    length, _position = (int(value) for value in length_pos.split())
                    actual.append((length, bytes.fromhex(payload)))
                self.assertEqual(actual, expected)

    def test_readchar_returns_utf8_as_individual_bytes_and_stops_at_eof(self):
        raw = "Aé".encode("utf-8")
        rows = self.run_stream("chars", raw, 5)
        self.assertEqual(rows, ["1 41", "1 c3", "1 a9", "0 00", "0 00"])

    def test_unreadchar_steps_back_one_byte_but_nul_does_not(self):
        self.assertEqual(self.run_stream("unread", b"ABC")[0], "1 41 1 41 1 42 1 43")

    def test_seek_positions_and_reads_are_byte_based_and_clamped(self):
        raw = "AéB".encode("utf-8")
        cases = (
            (1, 0, 2, (1, 2, bytes.fromhex("c3a9"))),
            (2, 1, 1, (2, 1, b"\xa9")),
            (-1, 2, 1, (3, 1, b"B")),
            (99, 0, 4, (4, 0, b"")),
            (-99, 1, 2, (0, 2, b"A\xc3")),
        )
        for distance, origin, count, expected in cases:
            with self.subTest(distance=distance, origin=origin):
                line = self.run_stream("seek", raw, distance, origin, count)[0]
                header, payload = line.split("\t")
                position, read = (int(value) for value in header.split())
                self.assertEqual((position, read, bytes.fromhex(payload)), expected)

    def test_write_and_write_line_report_content_count_and_append_crlf(self):
        for raw in (b"hello", "café".encode("utf-8"), b""):
            with self.subTest(raw=raw):
                header, payload = self.run_stream("write-line", raw)[0].split("\t")
                count, length = (int(value) for value in header.split())
                expected = raw + b"\r\n"
                self.assertEqual((count, length, bytes.fromhex(payload)), (len(raw), len(expected), expected))
        header, payload = self.run_stream("write", b"\x00\x80\xff")[0].split("\t")
        count, length = (int(value) for value in header.split())
        self.assertEqual((count, length, bytes.fromhex(payload)), (3, 3, b"\x00\x80\xff"))

    def test_wide_line_reader_uses_wide_positions_and_strips_line_endings(self):
        rows = self.run_stream("wide-lines", b"", 4)
        actual = []
        for row in rows:
            header, payload = row.split("\t")
            length, position = (int(value) for value in header.split())
            text = "".join(chr(int(payload[i:i + 4], 16)) for i in range(0, len(payload), 4))
            actual.append((length, position, text))
        self.assertEqual(actual, [(5, 7, "alpha"), (0, 9, ""), (4, 13, "beta"), (0, 13, "")])


    def test_narrow_line_and_character_wrappers_delegate_to_narrow_readers(self):
        rows = self.run_stream("lines-narrow", b"first\nsecond", 2)
        self.assertEqual([bytes.fromhex(row.split("\t")[1]) for row in rows], [b"first", b"second"])
        self.assertEqual(self.run_stream("chars-narrow", b"XY", 3), ["1 58", "1 59", "0 00"])

    def test_wide_line_and_character_narrowing_wrappers(self):
        row = self.run_stream("wide-narrow", b"")[0]
        header, payload = row.split("\t")
        length, position = (int(value) for value in header.split())
        self.assertEqual((length, position, bytes.fromhex(payload)), (5, 7, b"alpha"))
        self.assertEqual(self.run_stream("wide-char-narrow", b"")[0], "1 41 1")

    def test_write_narrow_line_directly_matches_write_line_wrapper(self):
        raw = "Текст".encode("utf-8")
        header, payload = self.run_stream("write-narrow-line", raw)[0].split("\t")
        count, length = (int(value) for value in header.split())
        self.assertEqual((count, length, bytes.fromhex(payload)),
                         (len(raw), len(raw) + 2, raw + b"\r\n"))


    def test_readwidechar_current_bound_uses_narrow_buffer_length(self):
        self.assertEqual(self.run_stream("wide-char-empty", b"")[0], "0 0000 0")
        # A non-empty narrow buffer permits wide reads, even though the wide buffer is the data source.
        self.assertEqual(self.run_stream("wide-char-backed", b"")[0], "1 0041 1")

    def test_utf8_is_not_decoded_by_load_or_readchar(self):
        raw = b"\xef\xbb\xbf" + "Я€🦜".encode("utf-8")
        load = self.run_stream("load", raw)[0].split("\t")[1]
        self.assertEqual(bytes.fromhex(load), "Я€🦜".encode("utf-8"))
        self.assertEqual(self.run_stream("chars", "é".encode("utf-8"), 2), ["1 c3", "1 a9"])




if __name__ == "__main__":
    unittest.main()
