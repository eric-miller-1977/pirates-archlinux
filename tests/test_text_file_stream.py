"""Production-linked regression tests for TextFileStream raw loading and BOM policy."""

import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

SHIM = r"""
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
static inline int HarnessVswprintf(wchar_t* b, const wchar_t* f, va_list a) {
    return vswprintf(b, 4096, f, a);
}
static inline int HarnessSwprintf(wchar_t* b, const wchar_t* f, ...) {
    va_list a;
    va_start(a, f);
    int n = HarnessVswprintf(b, f, a);
    va_end(a);
    return n;
}
#define vswprintf HarnessVswprintf
#define swprintf HarnessSwprintf
extern "C" char* _strnset(char* text, int c, size_t count);
extern "C" int _wtoi(const wchar_t* text);
"""

ASSET_INDEX_STUB = r"""
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <map>
#include <string>

typedef unsigned int DWORD;
typedef int LONG;

enum eFileMode { FM_Read = 0, FM_Write = 1, FM_ReadWrite = 2 };
enum eFileFlags { FF_None = 0 };
enum { FR_Ok = 0, FR_OpenFailed = 1 };
enum { FILE_BEGIN = 0, FILE_CURRENT = 1, FILE_END = 2 };

struct TestAsset {
    std::string bytes;
    std::size_t maxRead;
    std::size_t failAfter;
};

inline std::map<std::string, TestAsset>& TestAssets() {
    static std::map<std::string, TestAsset> assets;
    return assets;
}
inline unsigned int& TestOpenCount() {
    static unsigned int count = 0;
    return count;
}
inline unsigned int& TestCloseCount() {
    static unsigned int count = 0;
    return count;
}
inline void ResetTestAssets() {
    TestAssets().clear();
    TestOpenCount() = 0;
    TestCloseCount() = 0;
}
inline void AddTestAsset(const std::string& path, const std::string& bytes,
                         std::size_t maxRead, std::size_t failAfter) {
    TestAsset asset;
    asset.bytes = bytes;
    asset.maxRead = maxRead;
    asset.failAfter = failAfter;
    TestAssets()[path] = asset;
}

struct AssetEntry {
    unsigned int size;
    unsigned int position;
    AssetEntry() : size(0), position(0) {}
    DWORD Seek(LONG distance, DWORD method) {
        long long target = (long long)position;
        const long long length = (long long)size;
        if (method == FILE_BEGIN) {
            target = distance;
        } else if (method == FILE_CURRENT) {
            target += distance;
        } else if (method == FILE_END) {
            target = length + distance;
        }
        if (target < 0) target = 0;
        if (target > length) target = length;
        position = (unsigned int)target;
        return position;
    }
};
class FpkArchive {
public:
    DWORD ReadEntry(DWORD, AssetEntry*, void*) { return 0; }
};

class FileStream {
public:
    FileStream() : m_asset(NULL), m_position(0), m_open(false), m_mode(FM_Read) {}
    virtual ~FileStream() {}
    virtual int Open(const char* path, eFileMode mode, eFileFlags flags, int bufferSize) {
        if (path == NULL || mode != FM_Read || flags != FF_None || bufferSize != 0) {
            return FR_OpenFailed;
        }
        std::map<std::string, TestAsset>::const_iterator found = TestAssets().find(path);
        if (found == TestAssets().end()) {
            return FR_OpenFailed;
        }
        m_asset = &found->second;
        m_position = 0;
        m_mode = mode;
        m_open = true;
        ++TestOpenCount();
        return FR_Ok;
    }
    virtual int Close() {
        if (m_open) {
            ++TestCloseCount();
        }
        m_open = false;
        m_asset = NULL;
        m_position = 0;
        return FR_Ok;
    }
    virtual DWORD GetLength() {
        return m_asset != NULL ? (DWORD)m_asset->bytes.size() : 0;
    }
    virtual bool IsOpen() { return m_open; }
    virtual DWORD Seek(LONG distance, DWORD method) {
        long long target = (long long)m_position;
        const long long length = m_asset != NULL ? (long long)m_asset->bytes.size() : 0;
        if (method == FILE_BEGIN) {
            target = distance;
        } else if (method == FILE_CURRENT) {
            target += distance;
        } else if (method == FILE_END) {
            target = length + distance;
        }
        if (target < 0) target = 0;
        if (target > length) target = length;
        m_position = (std::size_t)target;
        return (DWORD)m_position;
    }
    virtual DWORD Read(void* destination, DWORD count) {
        if (!m_open || m_asset == NULL || destination == NULL || count == 0
            || m_position >= m_asset->bytes.size() || m_position >= m_asset->failAfter
            || m_asset->maxRead == 0) {
            return 0;
        }
        std::size_t available = m_asset->bytes.size() - m_position;
        available = std::min<std::size_t>(available, count);
        available = std::min<std::size_t>(available, m_asset->maxRead);
        available = std::min<std::size_t>(available, m_asset->failAfter - m_position);
        if (available == 0) return 0;
        std::memcpy(destination, m_asset->bytes.data() + m_position, available);
        m_position += available;
        return (DWORD)available;
    }
    virtual DWORD Write(const void*, DWORD) { return 0; }
    eFileMode GetMode() const { return m_mode; }

protected:
    const TestAsset* m_asset;
    std::size_t m_position;
    bool m_open;
    eFileMode m_mode;
};

class AssetStream : public FileStream {
public:
    AssetStream() : m_archive(NULL), m_entry(NULL) {}
    virtual int Open(const char* path, eFileMode mode, eFileFlags flags, int bufferSize) {
        return FileStream::Open(path, mode, flags, bufferSize);
    }
    virtual int Close() { return FileStream::Close(); }
    virtual DWORD GetLength() { return FileStream::GetLength(); }
    virtual bool IsOpen() { return FileStream::IsOpen(); }
    virtual DWORD Seek(LONG distance, DWORD method) { return FileStream::Seek(distance, method); }
    virtual DWORD Read(void* dest, DWORD count) { return FileStream::Read(dest, count); }

    FpkArchive* m_archive;
    AssetEntry* m_entry;
};
"""

NI_ARRAY_STUB = r"""
#pragma once
template <class T>
class NiTArray {
public:
    void RemoveAll() {}
    void Add(const T&) {}
};
"""

GAME_TYPES_STUB = r"""
#pragma once
"""

DRIVER = r"""
#include "core/TextFile.h"
#include "core/AssetIndex.h"
#include "core/String.h"
#include <cstdio>
#include <cstdlib>
#include <string>

static int HexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
static bool DecodeHex(const char* hex, std::string* bytes) {
    const std::string input(hex);
    if ((input.size() & 1) != 0) return false;
    bytes->clear();
    for (std::size_t i = 0; i < input.size(); i += 2) {
        const int hi = HexDigit(input[i]);
        const int lo = HexDigit(input[i + 1]);
        if (hi < 0 || lo < 0) return false;
        bytes->push_back((char)(hi * 16 + lo));
    }
    return true;
}
static void PrintHex(const char* data, int length) {
    static const char digits[] = "0123456789abcdef";
    for (int i = 0; i < length; ++i) {
        const unsigned char value = (unsigned char)data[i];
        std::putchar(digits[value >> 4]);
        std::putchar(digits[value & 15]);
    }
}
static void PrintWideHex(const wchar_t* data, int length) {
    static const char digits[] = "0123456789abcdef";
    for (int i = 0; i < length; ++i) {
        const unsigned int value = (unsigned short)data[i];
        std::putchar(digits[(value >> 12) & 15]);
        std::putchar(digits[(value >> 8) & 15]);
        std::putchar(digits[(value >> 4) & 15]);
        std::putchar(digits[value & 15]);
    }
}
int main(int argc, char** argv) {
    if (argc != 5) return 2;
    std::string bytes;
    if (!DecodeHex(argv[1], &bytes)) return 3;
    const unsigned long maxRead = std::strtoul(argv[2], NULL, 10);
    const long failArg = std::strtol(argv[3], NULL, 10);
    const std::size_t failAfter = failArg < 0 ? (std::size_t)-1 : (std::size_t)failArg;
    const bool readLines = std::atoi(argv[4]) != 0;

    ResetTestAssets();
    AddTestAsset("asset", bytes, (std::size_t)maxRead, failAfter);

    TextFileStream file;
    file.m_text = "sentinel";
    file.m_wideText = L"sentinel";
    const int result = file.OpenText("asset", FM_Read, FF_None, 0);

    std::printf("%d|%d|%u|", result, file.m_bWide, (unsigned int)file.GetLength());
    PrintHex(file.m_text.m_chars, file.m_text.Length());
    std::putchar('|');
    PrintWideHex(file.m_wideText.m_chars, file.m_wideText.Length());
    std::putchar('|');
    PrintHex(g_emptyStringBlock.chars, 4);
    std::putchar('|');

    if (result == FR_Ok && readLines && file.m_bWide == 0) {
        String line;
        file.ReadLine(&line);
        PrintHex(line.m_chars, line.Length());
    }
    std::putchar('|');
    if (result == FR_Ok && readLines && file.m_bWide == 0) {
        String line;
        file.ReadLine(&line);
        PrintHex(line.m_chars, line.Length());
    }
    std::printf("|%u|%u\n", TestOpenCount(), TestCloseCount());
    file.Close();
    return 0;
}
"""


class TextFileStreamTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        (directory / "core").mkdir()
        (directory / "game").mkdir()
        (directory / "core/AssetIndex.h").write_text(ASSET_INDEX_STUB, encoding="utf-8")
        (directory / "NiTArray.h").write_text(NI_ARRAY_STUB, encoding="utf-8")
        (directory / "game/GameTypes.h").write_text(GAME_TYPES_STUB, encoding="utf-8")
        (directory / "shim.h").write_text(SHIM, encoding="utf-8")
        (directory / "driver.cpp").write_text(DRIVER, encoding="utf-8")

        crt = (ROOT / "linux/winshim/crt.cpp").read_text(encoding="utf-8")
        strnset = re.search(r'extern "C" char\* _strnset\(.*?\n\}', crt, re.S)
        wtoi = re.search(r'extern "C" int PiratesWtoi\(.*?\n\}', crt, re.S)
        if not strnset or not wtoi:
            raise AssertionError("_strnset/PiratesWtoi not found in crt.cpp")
        (directory / "crt_excerpt.cpp").write_text(
            strnset.group(0) + "\n\n" + wtoi.group(0).replace("PiratesWtoi", "_wtoi") + "\n",
            encoding="utf-8",
        )

        common_build = [
            compiler, "-std=gnu++17", "-fno-rtti", "-fno-exceptions", "-w", "-O0", "-fshort-wchar",
            "-I", str(directory), "-I", str(ROOT / "src"),
            "-include", str(directory / "shim.h"),
            str(directory / "driver.cpp"), str(ROOT / "src/core/TextFile.cpp"),
            str(ROOT / "src/core/String.cpp"), str(directory / "crt_excerpt.cpp"),
        ]
        cls.executable = directory / "textfile_harness_bugfix"
        build = subprocess.run(
            [*common_build, "-DPIRATES_BUGFIX", "-o", str(cls.executable)],
            capture_output=True, text=True, timeout=180,
        )
        if build.returncode:
            raise AssertionError("failed to compile bugfix TextFileStream/String sources:\\n" + build.stderr)

        # Also compile and exercise OpenText in the matching configuration: its inline definition is part of
        # many callers, and must retain the original no-BOM-validation behavior when PIRATES_BUGFIX is absent.
        cls.matching_executable = directory / "textfile_harness_matching"
        matching_build = subprocess.run(
            [*common_build, "-o", str(cls.matching_executable)],
            capture_output=True, text=True, timeout=180,
        )
        if matching_build.returncode:
            raise AssertionError("failed to compile matching TextFileStream/String sources:\\n" + matching_build.stderr)

        # Compile both preprocessor configurations with the C++98 dialect used by the matching toolchain.
        for variant, defines in (("bugfix", ["-DPIRATES_BUGFIX"]), ("matching", [])):
            cxx98 = subprocess.run(
                [compiler, "-std=gnu++98", "-fno-rtti", "-fno-exceptions", "-w", "-fshort-wchar",
                 *defines, "-I", str(directory), "-I", str(ROOT / "src"),
                 "-include", str(directory / "shim.h"), "-fsyntax-only",
                 str(ROOT / "src/core/TextFile.cpp")],
                capture_output=True, text=True, timeout=180,
            )
            if cxx98.returncode:
                raise AssertionError("TextFileStream " + variant + " is not C++98-compatible:\\n" + cxx98.stderr)

    def load(self, raw=b"", max_read=65536, fail_after=-1, read_lines=False, executable=None):
        target = self.executable if executable is None else executable
        result = subprocess.run(
            [str(target), raw.hex(), str(max_read), str(fail_after), "1" if read_lines else "0"],
            capture_output=True, text=True, timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        fields = result.stdout.strip().split("|")
        self.assertEqual(len(fields), 10, result.stdout)
        return {
            "result": int(fields[0]),
            "wide": int(fields[1]),
            "length": int(fields[2]),
            "narrow": bytes.fromhex(fields[3]),
            "wide_hex": fields[4],
            "empty": bytes.fromhex(fields[5]),
            "line1": bytes.fromhex(fields[6]),
            "line2": bytes.fromhex(fields[7]),
            "opened": int(fields[8]),
            "closed": int(fields[9]),
        }

    def assert_rejected(self, raw, **kwargs):
        loaded = self.load(raw, **kwargs)
        self.assertEqual(loaded["result"], 1)
        self.assertEqual(loaded["wide"], -1)
        self.assertEqual(loaded["length"], 0)
        self.assertEqual(loaded["narrow"], b"")
        self.assertEqual(loaded["wide_hex"], "")
        self.assertEqual(loaded["empty"], b"\x00\x00\x00\x00")
        self.assertEqual((loaded["opened"], loaded["closed"]), (1, 1))

    def test_matching_build_keeps_legacy_utf16_be_open_behavior(self):
        loaded = self.load(b"\\xfe\\xff", executable=self.matching_executable)
        self.assertEqual((loaded["result"], loaded["wide"], loaded["length"]), (0, 1, 0))

    def test_empty_file_is_a_valid_empty_narrow_text(self):
        loaded = self.load(b"")
        self.assertEqual((loaded["result"], loaded["wide"], loaded["length"]), (0, 0, 0))
        self.assertEqual((loaded["narrow"], loaded["wide_hex"]), (b"", ""))

    def test_cp1251_without_bom_is_preserved_byte_for_byte(self):
        raw = "Привет, капитан!".encode("cp1251")
        loaded = self.load(raw, max_read=1)
        self.assertEqual(loaded["result"], 0)
        self.assertEqual(loaded["wide"], 0)
        self.assertEqual(loaded["narrow"], raw)

    def test_utf8_without_bom_is_preserved_as_bytes(self):
        raw = "UTF-8: Привет, капитан — море!".encode("utf-8")
        loaded = self.load(raw, max_read=2)
        self.assertEqual(loaded["result"], 0)
        self.assertEqual(loaded["narrow"], raw)

    def test_utf8_bom_is_detected_after_partial_probe_reads(self):
        raw = b"\xef\xbb\xbf" + "Привет".encode("utf-8")
        loaded = self.load(raw, max_read=1)
        self.assertEqual(loaded["result"], 0)
        self.assertEqual(loaded["wide"], 0)
        self.assertEqual(loaded["narrow"], "Привет".encode("utf-8"))

    def test_incomplete_utf8_bom_prefix_is_not_removed(self):
        raw = b"\xef\xbb"
        loaded = self.load(raw, max_read=1)
        self.assertEqual(loaded["result"], 0)
        self.assertEqual(loaded["narrow"], raw)

    def test_utf16_le_valid_payload_and_partial_reads(self):
        raw = b"\xff\xfeA\x00\n\x00B\x00"
        loaded = self.load(raw, max_read=1)
        self.assertEqual(loaded["result"], 0)
        self.assertEqual(loaded["wide"], 1)
        self.assertEqual(loaded["length"], 3)
        self.assertEqual(loaded["wide_hex"], "0041000a0042")

    def test_utf16_le_bom_only_is_a_valid_empty_file(self):
        loaded = self.load(b"\xff\xfe", max_read=1)
        self.assertEqual((loaded["result"], loaded["wide"], loaded["length"]), (0, 1, 0))

    def test_utf16_odd_and_truncated_payloads_are_rejected(self):
        self.assert_rejected(b"\xff\xfeA")
        self.assert_rejected(b"\xff\xfeA\x00B")
        self.assert_rejected(b"\xff\xfeA", max_read=1)

    def test_utf16_be_is_explicitly_rejected(self):
        self.assert_rejected(b"\xfe\xff\x00A")

    def test_utf32_boms_are_rejected_before_utf16_classification(self):
        self.assert_rejected(b"\xff\xfe\x00\x00A\x00\x00\x00")
        self.assert_rejected(b"\x00\x00\xfe\xff\x00\x00\x00A")

    def test_short_reads_are_retried_until_the_complete_file_is_loaded(self):
        raw = b"ordinary text with enough bytes to require multiple reads"
        loaded = self.load(raw, max_read=1)
        self.assertEqual(loaded["result"], 0)
        self.assertEqual(loaded["narrow"], raw)

    def test_failed_bom_probe_is_rejected_atomically(self):
        self.assert_rejected(b"\xef\xbb\xbfprobe", max_read=1, fail_after=2)

    def test_failed_narrow_and_wide_reads_do_not_publish_partial_buffers(self):
        self.assert_rejected(b"ordinary narrow text", max_read=2, fail_after=5)
        self.assert_rejected(b"\xff\xfeA\x00B\x00", max_read=2, fail_after=5)

    def test_one_byte_utf16_payload_never_writes_to_the_shared_empty_buffer(self):
        loaded = self.load(b"\xff\xfeA")
        self.assertEqual(loaded["result"], 1)
        self.assertEqual(loaded["empty"], b"\x00\x00\x00\x00")

    def test_line_ending_contract_for_valid_narrow_files_is_unchanged(self):
        loaded = self.load(b"first\r\nsecond\n", max_read=1, read_lines=True)
        self.assertEqual(loaded["result"], 0)
        self.assertEqual(loaded["line1"], b"first")
        self.assertEqual(loaded["line2"], b"second")


if __name__ == "__main__":
    unittest.main()
