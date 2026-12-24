"""Regression tests for the production UTF-8 font glyph lookup and text metrics."""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER = r"""
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include "core/Utf8.h"

static const int LANGUAGE_RUSSIAN = 1;
struct TextFormatterState { int m_language; };
static TextFormatterState g_textFormatter = { LANGUAGE_RUSSIAN };

struct FontGlyph {
    float u, v, width, uWidth, baseline, overhang;
};

class String {
public:
    String() : m_chars(NULL) { Refresh(); }
    String(const String& other) : m_value(other.m_value), m_chars(NULL) { Refresh(); }
    String(String&& other) noexcept : m_value(std::move(other.m_value)), m_chars(NULL) { Refresh(); }
    String& operator=(const String& other) { m_value = other.m_value; Refresh(); return *this; }
    String& operator=(String&& other) noexcept { m_value = std::move(other.m_value); Refresh(); return *this; }
    void SetLength(int length) { m_value.resize(static_cast<size_t>(length)); Refresh(); }
    int Length() const { return static_cast<int>(m_value.size()); }
    char* m_chars;
private:
    void Refresh() { m_chars = m_value.data(); }
    std::string m_value;
};

class FFont {
public:
    bool m_unicodeFont = false;
    float m_spacing = 0.0f;
    std::map<unsigned int, FontGlyph> glyphs;
    FontGlyph* GetGlyphCodePoint(unsigned int codePoint) {
        std::map<unsigned int, FontGlyph>::iterator found = glyphs.find(codePoint);
        return found == glyphs.end() ? NULL : &found->second;
    }
    unsigned int ParseMarkup(const char*, unsigned int, bool) { return 0; }
};

static int ParsePadButtonTag(const char*, unsigned int*) { return -1; }
static float GetPadGlyphAdvance(FFont*) { return 0.0f; }

__HELPERS__

static int failures = 0;
static void Check(bool condition, const char* label) {
    std::printf("%s: %s\n", condition ? "ok" : "FAIL", label);
    failures += !condition;
}
static void AddGlyph(FFont& font, unsigned int codePoint, float width) {
    FontGlyph glyph = {0.0f, 0.0f, width, width, 0.0f, 0.0f};
    font.glyphs[codePoint] = glyph;
}

int main() {
    FFont legacy;
    legacy.m_unicodeFont = false;
    legacy.m_spacing = 0.0f;
    AddGlyph(legacy, '?', 1.0f);
    AddGlyph(legacy, ' ', 1.0f);
    AddGlyph(legacy, 'A', 20.0f);
    AddGlyph(legacy, 0xc6, 11.0f);
    AddGlyph(legacy, 0xb8, 7.0f);
    AddGlyph(legacy, 0xa8, 8.0f);
    AddGlyph(legacy, 0x92, 6.0f);

    FontGlyph* direct = GetUnicodeGlyph(&legacy, 0x0416);
    Check(direct != NULL && direct->width == 11.0f,
          "legacy .fnt resolves Unicode Cyrillic through its CP1251 slot");
    AddGlyph(legacy, 0x0416, 13.0f);
    Check(GetUnicodeGlyph(&legacy, 0x0416)->width == 11.0f,
          "legacy CP1251 slot takes priority over a numerically colliding Unicode map key");
    legacy.glyphs.erase(0x0416);
    Check(UnicodeToLegacyFontSlot(0x0401) == 0xa8 &&
              GetUnicodeGlyph(&legacy, 0x0401)->width == 8.0f,
          "the CP1251 extension slot resolves capital Ё");
    Check(UnicodeToLegacyFontSlot(0x0451) == 0xb8 &&
              GetUnicodeGlyph(&legacy, 0x0451)->width == 7.0f,
          "the CP1251 extension slot resolves lowercase ё");
    Check(UnicodeToLegacyFontSlot(0x2019) == 0x92 &&
              GetUnicodeGlyph(&legacy, 0x2019)->width == 6.0f,
          "supported Latin-name punctuation resolves through its CP1251 slot");
    AddGlyph(legacy, 0x00a3, 99.0f);
    Check(GetUnicodeGlyph(&legacy, 0x00a3)->width == 1.0f,
          "a non-CP1251 Unicode character never uses an unrelated byte slot in Russian");

    g_textFormatter.m_language = 0; // a Western-European game language uses the original one-byte font slots
    AddGlyph(legacy, 0x00e9, 17.0f);
    AddGlyph(legacy, 0x00fc, 19.0f);
    AddGlyph(legacy, 0x00df, 23.0f);
    Check(GetUnicodeGlyph(&legacy, 0x00e9)->width == 17.0f &&
              GetUnicodeGlyph(&legacy, 0x00fc)->width == 19.0f &&
              GetUnicodeGlyph(&legacy, 0x00df)->width == 23.0f,
          "Western legacy .fnt resolves é, ü and ß through their original byte slots");

    FFont unicode;
    unicode.m_unicodeFont = true;
    AddGlyph(unicode, '?', 1.0f);
    AddGlyph(unicode, 0xc6, 11.0f);
    Check(GetUnicodeGlyph(&unicode, 0x0416)->width == 1.0f,
          ".ufnt does not reinterpret missing Unicode glyphs as CP1251 bytes");

    const char* russian = "Привет мир\nA";
    Check(CountUnicodeGlyphs(&legacy, russian) == 10,
          "glyph count counts Unicode code points, excluding spaces and newlines");
    String visible = VisibleUnicodeCharacters(&legacy, russian);
    Check(std::strcmp(visible.m_chars, "ПриветмирA") == 0,
          "visible characters preserve complete UTF-8 sequences");
    Check(MeasureUnicodeText(&legacy, russian, false) == 20.0f &&
              MeasureUnicodeText(&legacy, russian, true) == 10.0f,
          "text measurement counts code points, not UTF-8 bytes");

    const char* creditsLine = "ЁёA’";
    Check(CountUnicodeGlyphs(&legacy, creditsLine) == 4,
          "credits glyph counting treats Ё, ё, Latin letters and curly apostrophes as code points");
    Check(MeasureUnicodeText(&legacy, creditsLine, false) == 41.0f,
          "credits line width uses Unicode glyph advances, not UTF-8 byte length");
    visible = VisibleUnicodeCharacters(&legacy, creditsLine);
    Check(std::strcmp(visible.m_chars, creditsLine) == 0,
          "credits visible-character extraction preserves the complete mixed-script UTF-8 line");
    Check(MeasureUnicodeText(&legacy, "ЁA\nёA", false) == 28.0f &&
              MeasureUnicodeText(&legacy, "ЁA\nёA", true) == 28.0f,
          "credits line layout measures each Unicode line independently");

    const char malformed[] = {'A', static_cast<char>(0xd0), 0};
    Check(CountUnicodeGlyphs(&legacy, malformed) == 2,
          "malformed UTF-8 bytes become deterministic replacement glyphs");
    visible = VisibleUnicodeCharacters(&legacy, malformed);
    Check(std::strcmp(visible.m_chars, "A?") == 0,
          "visible-character extraction never emits a partial UTF-8 sequence");

    return failures == 0 ? 0 : 1;
}
"""


def extract_definition(source: str, marker: str) -> str:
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
        char = source[i]
        following = source[i + 1] if i + 1 < len(source) else ""
        if state == "line_comment":
            if char == "\n":
                state = "code"
        elif state == "block_comment":
            if char == "*" and following == "/":
                state = "code"
                i += 1
        elif state == "string":
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif char == '"':
                state = "code"
        elif state == "character":
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif char == "'":
                state = "code"
        else:
            if char == "/" and following == "/":
                state = "line_comment"
                i += 1
            elif char == "/" and following == "*":
                state = "block_comment"
                i += 1
            elif char == '"':
                state = "string"
            elif char == "'":
                state = "character"
            elif char == "{":
                depth += 1
            elif char == "}":
                depth -= 1
                if depth == 0:
                    return source[start:i + 1]
        i += 1
    raise AssertionError(f"closing brace not found: {marker}")


class FFontUtf8GlyphTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")
        source = (ROOT / "src/ui/FFont.cpp").read_text(encoding="utf-8")
        markers = (
            "static bool DecodeNextFontCodePoint(",
            "static unsigned int UnicodeToLegacyFontSlot(unsigned int codePoint) {",
            "static FontGlyph* GetUnicodeGlyph(FFont* font, unsigned int codePoint) {",
            "static unsigned int CountUnicodeGlyphs(FFont* font, const char* text) {",
            "static String VisibleUnicodeCharacters(FFont* font, const char* text) {",
            "static float MeasureUnicodeText(FFont* font, const char* text, bool firstLineOnly) {",
        )
        helpers = "\n\n".join(extract_definition(source, marker) for marker in markers)
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        (directory / "driver.cpp").write_text(DRIVER.replace("__HELPERS__", helpers), encoding="utf-8")
        cls.executable = directory / "ffont-utf8"
        build = subprocess.run(
            [compiler, "-std=gnu++17", "-O0", "-w", "-I", str(ROOT / "src"),
             str(directory / "driver.cpp"), str(ROOT / "src/core/Utf8.cpp"), "-o", str(cls.executable)],
            capture_output=True, text=True, timeout=180,
        )
        if build.returncode != 0:
            raise AssertionError("failed to compile FFont UTF-8 harness:\n" + build.stderr)

    def test_production_font_helpers(self):
        result = subprocess.run([str(self.executable)], capture_output=True, text=True, timeout=30)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == "__main__":
    unittest.main()
