#!/usr/bin/env python3
"""Execute the production credits line reader with UTF-8 and legacy byte fixtures."""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER = r"""
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

#include "core/Utf8Text.h"
#include "ui/CreditsText.h"

static int failures = 0;
static int utf8ReadCalls = 0;
static int legacyReadCalls = 0;
static int unescapeCalls = 0;
static bool legacyUnescape = false;
static std::string legacyPath;
static std::string sourceBytes;

static void Check(bool condition, const char* label) {
    std::printf("%s: %s\n", condition ? "ok" : "FAIL", label);
    failures += !condition;
}

class TestString {
public:
    TestString(const char* bytes, int length) : value(bytes, static_cast<std::size_t>(length)) {}
    void Unescape() { ++unescapeCalls; }
    int Length() const { return static_cast<int>(value.size()); }
    const std::string& Value() const { return value; }

private:
    std::string value;
};

class TestLines {
public:
    void RemoveAll() { values.clear(); }
    void Add(const TestString& line) { values.push_back(line); }
    std::size_t GetSize() const { return values.size(); }
    const TestString& operator[](std::size_t index) const { return values[index]; }

private:
    std::vector<TestString> values;
};

static bool ReadTestUtf8(const char*, Utf8Text& output) {
    ++utf8ReadCalls;
    return Utf8Text::TryCreate(sourceBytes, output);
}

// Model TextFileStream's line splitting/CRLF trimming for the fallback reader.
// The important contract under test is that the production helper invokes this
// legacy callback with unescape=true and leaves its CP1252 bytes untouched.
static unsigned int ReadTestLegacy(TestLines* lines, const char* path, bool unescape) {
    ++legacyReadCalls;
    legacyPath = path;
    legacyUnescape = unescape;
    lines->RemoveAll();

    std::size_t lineStart = 0;
    while (lineStart < sourceBytes.size()) {
        const std::size_t newline = sourceBytes.find('\n', lineStart);
        const bool hasNewline = newline != std::string::npos;
        const std::size_t lineEnd = hasNewline ? newline : sourceBytes.size();
        std::size_t textStart = lineStart;
        std::size_t textEnd = lineEnd;
        while (textStart < textEnd &&
               (sourceBytes[textStart] == '\r' || sourceBytes[textStart] == '\n')) {
            ++textStart;
        }
        while (textEnd > textStart &&
               (sourceBytes[textEnd - 1] == '\r' || sourceBytes[textEnd - 1] == '\n')) {
            --textEnd;
        }
        TestString line(sourceBytes.data() + textStart, static_cast<int>(textEnd - textStart));
        if (unescape) {
            line.Unescape();
        }
        lines->Add(line);
        if (!hasNewline) {
            break;
        }
        lineStart = newline + 1;
    }
    return 0;
}

static void ResetCalls() {
    utf8ReadCalls = 0;
    legacyReadCalls = 0;
    unescapeCalls = 0;
    legacyUnescape = false;
    legacyPath.clear();
}

int main() {
    TestLines lines;

    // Real Utf8Text validation plus the production credits line reader:
    // CRLF is stripped, blank lines are retained, and no phantom trailing
    // empty line is added after the final CRLF.
    sourceBytes = "Credits\r\n\r\n\r\n";
    sourceBytes += "Ёж\r\nFinal";
    const bool utf8Loaded = ReadCreditsTextLines<TestLines, TestString>(
        &lines, "Credits_ENU.txt", ReadTestUtf8, ReadTestLegacy);
    Check(utf8Loaded, "valid UTF-8 selects the modern credits reader");
    Check(utf8ReadCalls == 1 && legacyReadCalls == 0,
          "valid UTF-8 does not invoke the legacy fallback");
    Check(lines.GetSize() == 5, "CRLF input keeps both interior empty lines");
    Check(lines[0].Value() == "Credits", "first UTF-8 line is preserved");
    Check(lines[1].Value().empty() && lines[2].Value().empty(),
          "consecutive blank UTF-8 lines are preserved");
    Check(lines[3].Value() == "Ёж" && lines[4].Value() == "Final",
          "Cyrillic and following UTF-8 lines are preserved");
    Check(unescapeCalls == 5, "each UTF-8 line keeps the existing Unescape step");

    // An empty UTF-8 document is valid and must not be mistaken for a read failure.
    ResetCalls();
    sourceBytes.clear();
    const bool emptyLoaded = ReadCreditsTextLines<TestLines, TestString>(
        &lines, "Credits_ENU.txt", ReadTestUtf8, ReadTestLegacy);
    Check(emptyLoaded && lines.GetSize() == 0,
          "an empty valid UTF-8 resource does not fall back");
    Check(utf8ReadCalls == 1 && legacyReadCalls == 0,
          "empty UTF-8 input uses only the modern reader");

    // A CP1252 é byte is not valid UTF-8. The actual production helper must
    // call the legacy reader and preserve its original one-byte text.
    ResetCalls();
    sourceBytes = "Andre";
    sourceBytes.push_back(static_cast<char>(0xe9));
    sourceBytes += "\r\nSecond";
    const bool cp1252Loaded = ReadCreditsTextLines<TestLines, TestString>(
        &lines, "CreditsENU.txt", ReadTestUtf8, ReadTestLegacy);
    Check(!cp1252Loaded, "invalid UTF-8 reports that the legacy path was used");
    Check(utf8ReadCalls == 1 && legacyReadCalls == 1,
          "CP1252 input invokes the legacy fallback exactly once");
    Check(legacyPath == "CreditsENU.txt" && legacyUnescape,
          "fallback receives the original path and unescape=true");
    Check(lines.GetSize() == 2, "legacy fallback retains its line boundaries");
    std::string expectedCp1252 = "Andre";
    expectedCp1252.push_back(static_cast<char>(0xe9));
    Check(lines[0].Value() == expectedCp1252 && lines[1].Value() == "Second",
          "CP1252 bytes, including é, survive the legacy fallback unchanged");
    Check(unescapeCalls == 2, "fallback lines retain the existing Unescape step");

    return failures == 0 ? 0 : 1;
}
"""

class CreditsTextReaderTests(unittest.TestCase):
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
        directory = Path(cls.temp.name)
        driver = directory / "credits-reader.cpp"
        driver.write_text(DRIVER, encoding="utf-8")
        cls.executable = directory / "credits-reader"
        build = subprocess.run(
            [
                compiler,
                "-std=gnu++17",
                "-DPIRATES_MODERN",
                "-O0",
                "-w",
                "-I",
                str(ROOT / "src"),
                str(driver),
                str(ROOT / "src/core/Utf8.cpp"),
                str(ROOT / "src/core/Utf8Text.cpp"),
                "-o",
                str(cls.executable),
            ],
            capture_output=True,
            text=True,
            timeout=180,
        )
        if build.returncode != 0:
            raise AssertionError("failed to compile credits reader harness:\n" + build.stderr)

    def test_production_reader_handles_utf8_crlf_blank_lines_and_cp1252_fallback(self):
        result = subprocess.run([str(self.executable)], capture_output=True, text=True, timeout=30)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == "__main__":
    unittest.main()
