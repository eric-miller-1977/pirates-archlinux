"""Legacy contracts for the Pirates! bitmap-font and text-layout runtime.

The C++ harness extracts the production FFont/FFontText algorithms verbatim. It replaces only
Gamebryo geometry ownership and the glyph-map container; AddQuad, Reserve, BuildFontText,
CountGlyphs, ParseMarkup, MeasureText, WrapText and related production functions are compiled
and executed. Real checked-in Russian .fnt files are also inspected as binary resources.
"""

from __future__ import annotations

import math
import re
import shutil
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
RUSSIAN_FONTS = (
    "localization/ru/capt kidd 30pt.fnt",
    "localization/ru/capt kidd 48pt.fnt",
    "localization/ru/newfontwithbuttons_150.fnt",
    "localization/ru/pirateshand.fnt",
    "localization/ru/signupfont_48pt.fnt",
)


def read_fnt(path: Path) -> dict:
    """Read the fixed legacy .fnt layout: count, UTF-16LE chars, dimensions, line height, n+1 glyphs."""
    data = path.read_bytes()
    if len(data) < 16:
        raise ValueError(f"{path}: truncated .fnt header")
    count = struct.unpack_from("<I", data, 0)[0]
    chars_end = 4 + count * 2
    metrics_offset = chars_end
    glyph_offset = metrics_offset + 12
    expected_size = glyph_offset + (count + 1) * 24
    if len(data) != expected_size:
        raise ValueError(f"{path}: expected {expected_size} bytes for {count} glyphs, got {len(data)}")
    chars = struct.unpack_from(f"<{count}H", data, 4)
    width, height, line_height = struct.unpack_from("<IIf", data, metrics_offset)
    glyphs = list(struct.iter_unpack("<6f", data[glyph_offset:]))
    return {
        "count": count,
        "chars": chars,
        "texture_width": width,
        "texture_height": height,
        "line_height": line_height,
        "glyphs": glyphs,
        "size": len(data),
    }


def _extract_cpp_definition(source: str, marker: str) -> str:
    """Extract one complete C++ definition, respecting braces inside comments and literals."""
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


SHIM = r'''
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
#include <cctype>
#include <cwctype>
#include <cwchar>
#include <cmath>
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
'''

DRIVER_TEMPLATE = r"""
#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <vector>
#include "core/String.h"
#include "core/Utf8.h"

enum { FTF_LEFT = 1, FTF_RIGHT = 2, FTF_CENTRED = 4, FTF_MIDDLE = 8, FTF_ADDITIVE = 0x10 };
enum { PAD_BUTTON_COUNT = 19 };
static const int LANGUAGE_RUSSIAN = 1;

struct TextFormatterStub { int m_language = 0; };
TextFormatterStub g_textFormatter;

struct NiPoint2 {
    float x, y;
    NiPoint2() : x(0), y(0) {}
    NiPoint2(float a, float b) : x(a), y(b) {}
};
struct NiPoint3 {
    float x, y, z;
    NiPoint3() : x(0), y(0), z(0) {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0), g(0), b(0), a(0) {}
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
};
struct FontGlyph {
    float u, v, width, uWidth, baseline, overhang;
};
struct NiGeometryData { enum { NBT_METHOD_NONE = 0 }; };
class NiTriShapeDynamicData {
public:
    NiTriShapeDynamicData(unsigned short, NiPoint3*, void*, NiColorA*, NiPoint2*, int, int,
                          unsigned short, unsigned short*, int, int) {}
};
class MockRoot {
public:
    NiPoint3 translation;
    void SetTranslate(NiPoint3 p) { translation = p; }
};
class FontGlyphMap {
public:
    std::map<unsigned int, FontGlyph*> entries;
    bool GetAt(unsigned int key, FontGlyph*& output) {
        std::map<unsigned int, FontGlyph*>::iterator found = entries.find(key);
        if (found == entries.end()) { output = NULL; return false; }
        output = found->second;
        return true;
    }
    void SetAt(unsigned int key, FontGlyph* value) { entries[key] = value; }
};

class FFont {
public:
    float m_lineHeight = 10.0f;
    unsigned int m_textureWidth = 100;
    unsigned int m_textureHeight = 100;
    float m_spacing = 1.0f;
    NiColorA m_defaultColor = NiColorA(1, 1, 1, 1);
    NiColorA m_textColor;
    NiColorA m_markupColor;
    FontGlyphMap* m_glyphMap = NULL;
    FontGlyph* m_glyphs = NULL;
    bool m_unicodeFont = false;
    bool m_loaded = true;

    bool IsLoaded() const { return m_loaded; }

    bool UsesUtf8Text(const char* text) const;

__GET_GLYPH__

    FontGlyph* GetGlyphCodePoint(unsigned int codePoint) {
        FontGlyph* glyph = NULL;
        m_glyphMap->GetAt(codePoint, glyph);
        return glyph;
    }

    unsigned int ParseMarkup(const char* text, unsigned int pos, bool measureOnly);
    unsigned int CountGlyphs(const char* text);
    String VisibleCharacters(const char* text);
};

int ParsePadButtonTag(const char* text, unsigned int* length);
float GetPadGlyphAdvance(const FFont* font);
float GetPadGlyphSize(const FFont* font);

class FFontText {
public:
    struct PadGlyph { float left; float top; int button; };
    enum { MAX_PAD_GLYPHS = 16 };

    FFontText(FFont* font, int flags, NiColorA colour);
    void Reserve(unsigned int count, bool append);
    void UpdateGeometry();
    void AddQuad(float top, float left, float width, float height, float v, float u, float uWidth,
                 float vHeight, NiColorA colour);
    float AddPadGlyph(int button, float x);

    FFont* m_font;
    int m_flags;
    NiColorA m_color;
    unsigned int m_quadCount = 0;
    unsigned int m_quadsUsed = 0;
    unsigned int m_quadCapacity = 0;
    NiPoint3* m_positions = NULL;
    NiPoint2* m_texCoords = NULL;
    NiColorA* m_colors = NULL;
    unsigned short* m_triangles = NULL;
    MockRoot* m_spRoot = NULL;
    NiTriShapeDynamicData* m_spData = NULL;
    float m_lineTop = 0.0f;
    int m_trailingSpaces = 0;
#ifdef PIRATES_MODERN
    PadGlyph m_padGlyphs[MAX_PAD_GLYPHS];
    unsigned int m_padGlyphCount = 0;
#endif
};

float MeasureText(FFont* font, const char* text, bool firstLineOnly);
float MeasureTextHeight(const char* text, FFont* font);
float WrapText(FFont* font, float width, const char* text, char* out);

#ifdef PIRATES_MODERN
struct UnicodeFontWrapToken {
    size_t begin;
    size_t end;
    float advance;
    bool space;
    bool newline;
};

#endif

__HELPERS__
__PRODUCTION_METHODS__

// Only the Gamebryo object/geometry submission boundary is stubbed. The production arrays are filled by
// FFontText::Reserve and FFontText::AddQuad exactly as in FFont.cpp.
void FFontText::UpdateGeometry() {
    if (m_spRoot == NULL) m_spRoot = new MockRoot();
}

void BuildFontText(FFont* font, NiPoint3 position, const char* text, int flags, FFontText* out,
                   bool append, NiColorA colour);

class FontFixture {
public:
    FFont font;
    FontGlyphMap map;
    std::map<unsigned int, FontGlyph> storage;

    FontFixture() {
        font.m_glyphMap = &map;
        font.m_lineHeight = 10.0f;
        font.m_textureWidth = 100;
        font.m_textureHeight = 100;
        font.m_spacing = 1.0f;
        for (unsigned int c = 0x20; c <= 0xff; ++c) {
            if (c == 0x7f) continue;  // A deliberately absent glyph for the '?' fallback contract.
            AddGlyph(c);
        }
        AddGlyph(0x0e);  // the font's reference pad-button cell
        AddGlyph(0x0416);  // Cyrillic Zhe
        AddGlyph(0x0436);  // lowercase Cyrillic Zhe
        AddGlyph(0x1f600); // supplementary-plane test glyph
    }

    void AddGlyph(unsigned int code) {
        FontGlyph glyph;
        glyph.u = static_cast<float>(code % 100) / 1000.0f;
        glyph.v = static_cast<float>(code % 10) / 100.0f;
        glyph.width = 4.0f;
        if (code == 'A') glyph.width = 5.0f;
        if (code == 'B') glyph.width = 7.0f;
        if (code == 'C') glyph.width = 3.0f;
        if (code == '?') glyph.width = 4.0f;
        if (code == ' ') glyph.width = 3.0f;
        if (code == 0x0e) glyph.width = 5.0f;
        if (code == 0x0416) glyph.width = 12.0f;
        if (code == 0x0436) glyph.width = 9.0f;
        if (code == 0x1f600) glyph.width = 14.0f;
        glyph.uWidth = glyph.width / 100.0f;
        glyph.baseline = code == ' ' ? 0.0f : 2.0f;
        glyph.overhang = code == 'A' ? 1.0f : 0.0f;
        storage[code] = glyph;
        map.SetAt(code, &storage[code]);
    }
};

static std::string ReadAll() {
    std::string data;
    char buffer[4096];
    size_t count;
    while ((count = std::fread(buffer, 1, sizeof(buffer), stdin)) != 0) data.append(buffer, count);
    return data;
}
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
        int high = HexDigit(line[i]), low = HexDigit(line[i + 1]);
        if (high < 0 || low < 0) return false;
        output->push_back(static_cast<char>(high * 16 + low));
    }
    return true;
}
static void PrintHex(const char* text, size_t length) {
    for (size_t i = 0; i < length; ++i) std::printf("%02x", static_cast<unsigned char>(text[i]));
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const std::string operation = argv[1];
    std::string action = operation;
    const bool unicodeMode = operation.rfind("unicode-", 0) == 0;
    if (unicodeMode) {
        action = operation.substr(8);
    }
    const std::string encoded = ReadAll();
    std::string decoded;
    if (!DecodeHex(encoded, &decoded)) return 3;
    // Keep the fixture at its actual input length; malformed-tag memory safety is tested separately under ASan.
    const char* text = decoded.c_str();

    FontFixture fixture;
    FFont& font = fixture.font;
    font.m_unicodeFont = unicodeMode;
    if (action == "metrics") {
        String visible = font.VisibleCharacters(text);
        std::printf("%u\t%.3f\t%.3f\t%.3f\t", font.CountGlyphs(text), MeasureText(&font, text, false),
                    MeasureText(&font, text, true), MeasureTextHeight(text, &font));
        PrintHex(visible.m_chars, static_cast<size_t>(visible.Length()));
        std::printf("\n");
        return 0;
    }
    if (action == "height-null") {
        std::printf("%.3f\n", MeasureTextHeight(NULL, &font));
        return 0;
    }
    if (action == "markup") {
        const bool measureOnly = argc > 2 ? std::atoi(argv[2]) != 0 : false;
        font.m_textColor = NiColorA(0.2f, 0.3f, 0.4f, 0.5f);
        font.m_markupColor = NiColorA(0.1f, 0.2f, 0.3f, 0.4f);
        unsigned int length = font.ParseMarkup(text, 0, measureOnly);
        std::printf("%u\t%.3f\t%.3f\t%.3f\t%.3f\n", length, font.m_markupColor.r, font.m_markupColor.g,
                    font.m_markupColor.b, font.m_markupColor.a);
        return 0;
    }
    if (action == "wrap") {
        const float width = argc > 2 ? static_cast<float>(std::atof(argv[2])) : 13.0f;
        char output[4096] = {};
        float height = WrapText(&font, width, text, output);
        std::printf("%.3f\t", height);
        PrintHex(output, std::strlen(output));
        std::printf("\n");
        return 0;
    }
    if (action == "lookup") {
        const unsigned int value = argc > 2 ? static_cast<unsigned int>(std::strtoul(argv[2], NULL, 0)) : 0;
        FontGlyph* glyph = font.GetGlyph(static_cast<char>(value));
        FontGlyph* lowByte = font.GetGlyph(static_cast<char>(value & 0xff));
        std::printf("%d\t%.3f\t%d\t%.3f\n", glyph != NULL, glyph != NULL ? glyph->width : -1.0f,
                    glyph == lowByte, lowByte != NULL ? lowByte->width : -1.0f);
        return 0;
    }
    if (action == "build") {
        const int flags = argc > 2 ? std::atoi(argv[2]) : FTF_LEFT;
        const int language = argc > 3 ? std::atoi(argv[3]) : 0;
        g_textFormatter.m_language = language;
        const NiColorA baseColour(0.2f, 0.3f, 0.4f, 0.5f);
        FFontText out(&font, flags, baseColour);
        BuildFontText(&font, NiPoint3(100.0f, 0.0f, 50.0f), text, flags, &out, false, baseColour);
        std::printf("H|%u|%u|%u|%.3f|%d|%.3f|%.3f|%.3f\n", out.m_quadCount, out.m_quadsUsed,
#ifdef PIRATES_MODERN
                    out.m_padGlyphCount,
#else
                    0,
#endif
                    out.m_lineTop, out.m_trailingSpaces, out.m_spRoot->translation.x,
                    out.m_spRoot->translation.y, out.m_spRoot->translation.z);
        for (unsigned int q = 0; q < out.m_quadsUsed; ++q) {
            std::printf("Q");
            for (int p = 0; p < 4; ++p) {
                const NiPoint3& v = out.m_positions[q * 4 + p];
                std::printf("|%.3f|%.3f|%.3f", v.x, v.y, v.z);
            }
            for (int p = 0; p < 4; ++p) {
                const NiPoint2& uv = out.m_texCoords[q * 4 + p];
                std::printf("|%.4f|%.4f", uv.x, uv.y);
            }
            for (int p = 0; p < 4; ++p) {
                const NiColorA& c = out.m_colors[q * 4 + p];
                std::printf("|%.3f|%.3f|%.3f|%.3f", c.r, c.g, c.b, c.a);
            }
            for (int p = 0; p < 6; ++p) std::printf("|%u", out.m_triangles[q * 6 + p]);
            std::printf("\n");
        }
#ifdef PIRATES_MODERN
        if (out.m_padGlyphCount != 0) {
            const FFontText::PadGlyph& glyph = out.m_padGlyphs[0];
            std::printf("P|%u|%d|%.3f|%.3f\n", out.m_padGlyphCount, glyph.button, glyph.left, glyph.top);
        } else {
            std::printf("P|0\n");
        }
#else
        std::printf("P|0\n");
#endif
        return 0;
    }
    return 2;
}
"""


class BitmapFontResourceTests(unittest.TestCase):
    def test_checked_in_russian_fnt_resources_follow_legacy_binary_layout(self):
        for relative in RUSSIAN_FONTS:
            with self.subTest(font=relative):
                parsed = read_fnt(ROOT / relative)
                self.assertEqual(parsed["count"], 188)
                self.assertEqual(len(parsed["glyphs"]), parsed["count"] + 1)
                self.assertGreater(parsed["texture_width"], 0)
                self.assertGreater(parsed["texture_height"], 0)
                self.assertGreater(parsed["line_height"], 0)
                self.assertEqual(parsed["size"], 4 + parsed["count"] * 2 + 12 + (parsed["count"] + 1) * 24)
                # The UTF-16 table stores the legacy one-byte glyph repertoire, not general Unicode code points.
                self.assertTrue(all(code <= 0xff for code in parsed["chars"]))
                self.assertNotIn(0x20, parsed["chars"])  # space is the extra final FontGlyph record
                self.assertIn(0xc0, parsed["chars"])
                self.assertIn(0xff, parsed["chars"])
                for glyph in parsed["glyphs"][:-1]:
                    u, v, width, u_width, baseline, overhang = glyph
                    self.assertTrue(all(math.isfinite(value) for value in glyph))
                    self.assertGreater(width, 0.0)
                    self.assertGreaterEqual(u, 0.0)
                    self.assertLessEqual(u, 1.0)
                    self.assertGreaterEqual(v, 0.0)
                    self.assertLessEqual(v, 1.0)
                    self.assertGreater(u_width, 0.0)
                    self.assertGreaterEqual(baseline, 0.0)
                    self.assertGreaterEqual(overhang, 0.0)
                # Only width/u/overhang are initialized for the synthetic space entry in these old files.
                space = parsed["glyphs"][-1]
                self.assertEqual(space[0], 0.0)
                self.assertGreater(space[2], 0.0)
                self.assertEqual(space[5], 0.0)

    def test_russian_yo_glyphs_use_cyrillic_e_metrics_and_distinct_cells(self):
        for relative in RUSSIAN_FONTS:
            with self.subTest(font=relative):
                parsed = read_fnt(ROOT / relative)
                chars = parsed["chars"]
                self.assertEqual(chars[-2:], (0xA8, 0xB8))
                for yo_code, source_code in ((0xA8, 0xC5), (0xB8, 0xE5)):
                    yo_index = chars.index(yo_code)
                    source_index = chars.index(source_code)
                    yo = parsed["glyphs"][yo_index]
                    source = parsed["glyphs"][source_index]
                    self.assertEqual(yo[2:], source[2:])
                    x = round(yo[0] * parsed["texture_width"])
                    y = round(yo[1] * parsed["texture_height"])
                    width = round(yo[2])
                    height = parsed["line_height"]
                    self.assertGreater(width, 0)
                    self.assertGreaterEqual(x, 0)
                    self.assertGreaterEqual(y, 0)
                    self.assertLessEqual(x + width, parsed["texture_width"])
                    self.assertLessEqual(y + height, parsed["texture_height"])
                    for other_index, other in enumerate(parsed["glyphs"][:-1]):
                        if other_index == yo_index or other[2] <= 0:
                            continue
                        other_x = round(other[0] * parsed["texture_width"])
                        other_y = round(other[1] * parsed["texture_height"])
                        other_width = round(other[2])
                        overlaps = (
                            x < other_x + other_width
                            and x + width > other_x
                            and y < other_y + height
                            and y + height > other_y
                        )
                        self.assertFalse(overlaps, f"{relative}: U+{yo_code:04X} overlaps glyph {other_index}")

    def test_russian_font_glyph_order_and_duplicate_entry_are_preserved(self):
        parsed = read_fnt(ROOT / RUSSIAN_FONTS[0])
        chars = parsed["chars"]
        self.assertEqual(chars[:10], tuple(range(ord("!"), ord("*") + 1)))
        duplicates = sorted({code for code in chars if chars.count(code) > 1})
        # The checked-in atlases currently contain one repeated CP1251 code (0x8c).
        # FFont::Load inserts entries in file order; this test records, rather than repairs, that resource fact.
        self.assertEqual(duplicates, [0x8c])


class FFontRuntimeContractTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        font_source = (ROOT / "src/ui/FFont.cpp").read_text(encoding="utf-8")
        font_header = (ROOT / "src/ui/FFont.h").read_text(encoding="utf-8")
        pad_source = (ROOT / "src/ui/PadGlyphs.cpp").read_text(encoding="utf-8")
        math_header = (ROOT / "src/core/MathUtil.h").read_text(encoding="utf-8")
        crt_source = (ROOT / "linux/winshim/crt.cpp").read_text(encoding="utf-8")
        strnset = re.search(r'extern "C" char\* _strnset\(.*?\n\}', crt_source, re.S)
        wtoi = re.search(r'extern "C" int PiratesWtoi\(.*?\n\}', crt_source, re.S)
        if strnset is None or wtoi is None:
            raise AssertionError("String.cpp CRT dependencies were not found in linux/winshim/crt.cpp")

        get_glyph = _extract_cpp_definition(font_header, "FontGlyph* GetGlyph(char c) {")
        if "m_glyphMap->GetAt((unsigned char)c, glyph)" not in get_glyph:
            raise AssertionError("FFont::GetGlyph implementation changed; review this harness extraction")

        helper_markers = (
            "static inline bool IsCharacterIn(int c) {",
            "static inline bool IsPrintableTextCharacter(char c) {",
            "static bool DecodeNextFontCodePoint(",
            "static unsigned int UnicodeToLegacyFontSlot(unsigned int codePoint) {",
            "static FontGlyph* GetUnicodeGlyph(",
            "bool FFont::UsesUtf8Text(const char* text) const {",
            "static unsigned int CountUnicodeGlyphs(",
            "static String VisibleUnicodeCharacters(",
            "static float MeasureUnicodeText(",
            "static void BuildUnicodeFontText(",
            "static float WrapUnicodeText(",
        )
        method_markers = (
            "unsigned int FFont::ParseMarkup(const char* text, unsigned int pos, bool measureOnly) {",
            "unsigned int FFont::CountGlyphs(const char* text) {",
            "String FFont::VisibleCharacters(const char* text) {",
            "FFontText::FFontText(FFont* font, int flags, NiColorA colour) {",
            "void FFontText::Reserve(unsigned int count, bool append) {",
            "void FFontText::AddQuad(float top, float left, float width, float height, float v, float u, float uWidth,",
            "float FFontText::AddPadGlyph(int button, float x) {",
            "void BuildFontText(FFont* font, NiPoint3 position, const char* text, int flags, FFontText* out, bool append,",
            "float MeasureText(FFont* font, const char* text, bool firstLineOnly) {",
            "float MeasureTextHeight(const char* text, FFont* font) {",
            "float WrapText(FFont* font, float width, const char* text, char* out) {",
        )
        helpers = "\n\n".join(_extract_cpp_definition(font_source, marker) for marker in helper_markers)
        production_methods = "\n\n".join(_extract_cpp_definition(font_source, marker) for marker in method_markers)

        pad_table = re.search(r"static const char\* const s_padButtonTags\[PAD_BUTTON_COUNT\]\s*=\s*\{.*?\};",
                              pad_source, re.S)
        if pad_table is None:
            raise AssertionError("s_padButtonTags table not found in PadGlyphs.cpp")
        pad_metrics = []
        for name in ("s_padGlyphLines", "s_padGlyphAdvanceLines"):
            match = re.search(r"static const float " + name + r"\s*=\s*[^;]+;", pad_source)
            if match is None:
                raise AssertionError(name + " not found in PadGlyphs.cpp")
            pad_metrics.append(match.group(0))
        pad_helpers = "\n\n".join((
            *pad_metrics,
            pad_table.group(0),
            _extract_cpp_definition(pad_source, "int ParsePadButtonTag(const char* text, unsigned int* length)"),
            _extract_cpp_definition(pad_source, "float GetPadGlyphAdvance(const FFont* font)"),
            _extract_cpp_definition(pad_source, "float GetPadGlyphSize(const FFont* font)"),
        ))
        math_helpers = "\n\n".join((
            _extract_cpp_definition(math_header, "__forceinline int IntPower(int base, int exponent) {"),
            _extract_cpp_definition(math_header, "__forceinline float TruncateToPlaces(double value, int places) {"),
        ))

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        (directory / "shim.h").write_text(SHIM, encoding="utf-8")
        (directory / "driver.cpp").write_text(
            DRIVER_TEMPLATE.replace("__GET_GLYPH__", get_glyph)
            .replace("__HELPERS__", math_helpers + "\n\n" + pad_helpers + "\n\n" + helpers)
            .replace("__PRODUCTION_METHODS__", production_methods),
            encoding="utf-8",
        )
        (directory / "crt_excerpt.cpp").write_text(
            strnset.group(0) + "\n\n" + wtoi.group(0).replace("PiratesWtoi", "_wtoi") + "\n",
            encoding="utf-8",
        )
        cls.executable = directory / "font-text-harness"
        result = subprocess.run(
            [
                compiler, "-std=gnu++17", "-fno-rtti", "-fno-exceptions", "-w", "-O0",
                "-DPIRATES_BUGFIX", "-DPIRATES_MODERN", "-I", str(ROOT / "src"),
                "-include", str(directory / "shim.h"),
                str(directory / "driver.cpp"), str(ROOT / "src/core/String.cpp"),
                str(ROOT / "src/core/Utf8.cpp"), str(directory / "crt_excerpt.cpp"), "-o", str(cls.executable),
            ],
            capture_output=True, text=True, timeout=180,
        )
        if result.returncode != 0:
            raise AssertionError("failed to compile the FFont runtime harness:\n" + result.stderr)

    def run_harness(self, operation, raw=b"", *args):
        result = subprocess.run(
            [str(self.executable), operation, *(str(arg) for arg in args)],
            input=raw.hex().encode("ascii"),
            capture_output=True,
            timeout=60,
        )
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        return result.stdout.decode("ascii").splitlines()


    def test_unicode_font_counts_and_measures_utf8_by_scalar(self):
        raw = "Ж😀A\nё".encode("utf-8")
        count, width, first_line, height, visible = self.run_harness("unicode-metrics", raw)[0].split("\t")
        self.assertEqual(int(count), 4)
        self.assertAlmostEqual(float(first_line), 33.0)
        self.assertAlmostEqual(float(width), 33.0)
        self.assertAlmostEqual(float(height), 20.0)
        self.assertEqual(bytes.fromhex(visible), "Ж😀Aё".encode("utf-8"))

    def test_unicode_font_replaces_each_malformed_byte_without_losing_iteration(self):
        raw = bytes.fromhex("c0af80e282")
        count, _width, _first, _height, visible = self.run_harness("unicode-metrics", raw)[0].split("\t")
        self.assertEqual(int(count), len(raw))
        self.assertEqual(bytes.fromhex(visible), b"?????")

    def test_unicode_font_wraps_only_at_codepoint_boundaries(self):
        raw = "Ж😀 😀Ж".encode("utf-8")
        height, wrapped = self.run_harness("unicode-wrap", raw, 24)[0].split("\t")
        self.assertAlmostEqual(float(height), 10.0)
        self.assertEqual(bytes.fromhex(wrapped), "Ж😀\n😀Ж".encode("utf-8"))

    def test_unicode_font_builds_one_quad_for_each_unicode_scalar(self):
        lines = self.run_harness("unicode-build", "Ж😀".encode("utf-8"), 1, 0)
        header = lines[0].split("|")
        self.assertEqual(header[1:3], ["2", "2"])
        self.assertAlmostEqual(float(lines[1].split("|")[13]), 0.046)
        self.assertAlmostEqual(float(lines[2].split("|")[13]), 0.012)

    def test_getglyph_uses_unsigned_byte_keys_and_cannot_accept_a_codepoint(self):
        self.assertEqual(self.run_harness("lookup", b"", 0xdf)[0].split("\t")[0], "1")
        self.assertEqual(self.run_harness("lookup", b"", 0xff)[0].split("\t")[0], "1")
        found, width, same_as_low, low_width = self.run_harness("lookup", b"", 0x4e2d)[0].split("\t")
        self.assertEqual((found, same_as_low), ("1", "1"))
        self.assertAlmostEqual(float(width), float(low_width))
        self.assertAlmostEqual(float(width), 4.0)  # U+4E2D is truncated to byte 0x2d ('-') by the char API.

    def test_countglyphs_and_visiblecharacters_count_utf8_scalars_in_legacy_fonts(self):
        samples = (
            "Hello World",
            "café",
            "Привет, мир",
            "€ £ ñ ø",
            "中文",
            "🦜",
            "e\u0301",
            "Hello, мир! 中文",
        )
        for sample in samples:
            raw = sample.encode("utf-8")
            expected = len(sample) - sample.count(" ") - sample.count("\n")
            expected_visible = sample.replace(" ", "").replace("\n", "").encode("utf-8")
            with self.subTest(sample=sample):
                count, _width, _first, _height, visible = self.run_harness("metrics", raw)[0].split("\t")
                self.assertEqual(int(count), expected)
                self.assertEqual(bytes.fromhex(visible), expected_visible)

    def test_invalid_utf8_is_counted_as_opaque_bytes_without_decoding(self):
        raw = bytes.fromhex("c0af80e282")
        count, _width, _first, _height, visible = self.run_harness("metrics", raw)[0].split("\t")
        self.assertEqual(int(count), len(raw))
        self.assertEqual(bytes.fromhex(visible), raw)

    def test_measuretext_and_height_use_glyph_advances_and_newline_count(self):
        count, width, first_line, height, _visible = self.run_harness("metrics", b"AB\nC")[0].split("\t")
        self.assertEqual(int(count), 3)
        self.assertAlmostEqual(float(width), 13.0)
        self.assertAlmostEqual(float(first_line), 13.0)
        self.assertAlmostEqual(float(height), 20.0)
        self.assertAlmostEqual(float(self.run_harness("height-null")[0]), 10.0)
        self.assertAlmostEqual(float(self.run_harness("metrics", b"")[0].split("\t")[3]), 10.0)

    def test_missing_glyph_falls_back_to_question_mark_for_measurement_and_geometry(self):
        count, width, _first, _height, visible = self.run_harness("metrics", b"\x7f")[0].split("\t")
        self.assertEqual((int(count), bytes.fromhex(visible)), (1, b"\x7f"))
        self.assertAlmostEqual(float(width), 5.0)
        lines = self.run_harness("build", b"\x7f", 1, 0)
        header = lines[0].split("|")
        quad = lines[1].split("|")
        self.assertEqual(header[1:3], ["1", "1"])
        # The '?' fixture has u=0.063 and width=4; BuildFontText uses it for the missing 0x7f byte.
        self.assertAlmostEqual(float(quad[13]), 0.063)
        self.assertAlmostEqual(float(quad[17]) - float(quad[13]), 0.04)

    def test_wraptext_wraps_at_spaces_but_leaves_an_unbroken_word_intact(self):
        height, wrapped = self.run_harness("wrap", b"AB CD", 13)[0].split("\t")
        self.assertAlmostEqual(float(height), 10.0)
        self.assertEqual(bytes.fromhex(wrapped), b"AB\nCD")
        height, wrapped = self.run_harness("wrap", b"ABCD", 13)[0].split("\t")
        self.assertAlmostEqual(float(height), 0.0)
        self.assertEqual(bytes.fromhex(wrapped), b"ABCD")

    def test_color_tags_have_zero_width_and_visiblecharacters_omit_tags(self):
        raw = b"<COLOR:255,0,0,255>A<REVERTCOLOR>B"
        count, width, _first, _height, visible = self.run_harness("metrics", raw)[0].split("\t")
        self.assertEqual((int(count), bytes.fromhex(visible)), (2, b"AB"))
        self.assertAlmostEqual(float(width), 13.0)
        self.assertEqual(bytes.fromhex(self.run_harness("wrap", b"<COLOR:255,0,0,255>AB", 13)[0].split("\t")[1]),
                         b"<COLOR:255,0,0,255>AB")

    def test_parsemarkup_sets_and_reverts_colour_but_measure_only_does_not_mutate(self):
        parsed = self.run_harness("markup", b"<COLOR:255,0,128,255>", 0)[0].split("\t")
        self.assertEqual(int(parsed[0]), len(b"<COLOR:255,0,128,255>"))
        for actual, expected in zip(map(float, parsed[1:]), (1.0, 0.0, 128.0 / 255.0, 1.0)):
            self.assertAlmostEqual(actual, expected, places=3)
        measure_only = self.run_harness("markup", b"<COLOR:255,0,128,255>", 1)[0].split("\t")
        self.assertEqual(tuple(map(float, measure_only[1:])), (0.1, 0.2, 0.3, 0.4))
        reverted = self.run_harness("markup", b"<REVERTCOLOR>", 0)[0].split("\t")
        self.assertEqual(int(reverted[0]), 13)
        self.assertEqual(tuple(map(float, reverted[1:])), (0.2, 0.3, 0.4, 0.5))

    def test_unknown_markup_is_ignored(self):
        malformed = self.run_harness("markup", b"<BOGUS>", 0)[0].split("\t")
        self.assertEqual(int(malformed[0]), 0)

    def test_incomplete_color_tags_are_not_consumed_or_allowed_to_change_color(self):
        malformed_tags = (
            b"<", b"<C", b"<COLOR", b"<COLOR:", b"<COLOR:1", b"<COLOR:1,2",
            b"<COLOR:1,2,3", b"<COLOR:1,2,3,4", b"<COLOR:1,2,3,4x>",
            b"<COLOR:,0,0,0>",
        )
        for tag in malformed_tags:
            with self.subTest(tag=tag):
                parsed = self.run_harness("markup", tag, 0)[0].split("\t")
                self.assertEqual(int(parsed[0]), 0)
                self.assertEqual(tuple(map(float, parsed[1:])), (0.1, 0.2, 0.3, 0.4))

    def test_utf8_scalars_are_measured_and_wrapped_around_markup_in_legacy_fonts(self):
        tag = b"<COLOR:255,0,0,255>"
        russian_pair = "Я Я".encode("utf-8")
        count, width, _first, _height, visible = self.run_harness("metrics", tag + russian_pair)[0].split("\t")
        self.assertEqual(int(count), 2)  # one Unicode scalar per Cyrillic letter
        self.assertEqual(bytes.fromhex(visible), "ЯЯ".encode("utf-8"))  # spaces are omitted
        self.assertAlmostEqual(float(width), 14.0)  # CP1251 slot width + spacing, with the space advance

        height, wrapped_hex = self.run_harness("wrap", tag + russian_pair, 12)[0].split("\t")
        wrapped = bytes.fromhex(wrapped_hex)
        self.assertAlmostEqual(float(height), 10.0)
        self.assertTrue(wrapped.startswith(tag))
        self.assertEqual(wrapped.count(b"\n"), 1)
        self.assertEqual(wrapped.replace(b"\n", b"").replace(b" ", b""), tag + "ЯЯ".encode("utf-8"))

    def test_wrap_empty_text_returns_zero_height_and_empty_output(self):
        height, wrapped = self.run_harness("wrap", b"", 13)[0].split("\t")
        self.assertAlmostEqual(float(height), 0.0)
        self.assertEqual(bytes.fromhex(wrapped), b"")

    def test_buildfonttext_emits_one_quad_per_utf8_scalar_for_legacy_fonts(self):
        lines = self.run_harness("build", "ЯЖ".encode("utf-8"), 1, 0)
        header = lines[0].split("|")
        self.assertEqual(header[0], "H")
        self.assertEqual(int(header[1]), 2)
        quads = [line for line in lines if line.startswith("Q|")]
        self.assertEqual(len(quads), 2)

    def test_buildfonttext_emits_production_quad_positions_uvs_and_triangle_order(self):
        lines = self.run_harness("build", b"AB\nC", 1, 0)
        header = lines[0].split("|")
        self.assertEqual(header[0], "H")
        self.assertEqual((int(header[1]), int(header[2]), int(header[3])), (3, 3, 0))
        self.assertAlmostEqual(float(header[4]), -9.5)
        self.assertEqual(tuple(map(float, header[6:9])), (100.0, 0.0, 50.0))
        quads = [line.split("|") for line in lines if line.startswith("Q|")]
        self.assertEqual(len(quads), 3)
        first = quads[0]
        positions = [tuple(map(float, first[1 + i * 3:4 + i * 3])) for i in range(4)]
        self.assertEqual(positions, [
            (0.5, 0.0, -1.5), (0.5, 0.0, -11.5), (5.5, 0.0, -11.5), (5.5, 0.0, -1.5)
        ])
        uv0 = tuple(map(float, first[13:15]))
        uv2 = tuple(map(float, first[17:19]))
        self.assertEqual(uv0, (0.065, 0.05))
        self.assertEqual(uv2, (0.115, 0.15))
        triangles = list(map(int, first[37:43]))
        self.assertEqual(triangles, [0, 1, 2, 2, 3, 0])
        second = quads[1]
        second_positions = [tuple(map(float, second[1 + i * 3:4 + i * 3])) for i in range(4)]
        self.assertEqual(second_positions[0], (5.5, 0.0, -1.5))
        third = quads[2]
        third_positions = [tuple(map(float, third[1 + i * 3:4 + i * 3])) for i in range(4)]
        self.assertEqual(third_positions[0], (0.5, 0.0, -11.5))
        self.assertEqual(list(map(int, second[37:43])), [4, 5, 6, 6, 7, 4])
        self.assertEqual(list(map(int, third[37:43])), [8, 9, 10, 10, 11, 8])

    def test_buildfonttext_applies_colour_tags_to_glyph_quads_and_reverts(self):
        lines = self.run_harness("build", b"<COLOR:255,0,0,255>A<REVERTCOLOR>B", 1, 0)
        quads = [line.split("|") for line in lines if line.startswith("Q|")]
        self.assertEqual(len(quads), 2)
        first_colour = tuple(map(float, quads[0][21:25]))
        second_colour = tuple(map(float, quads[1][21:25]))
        self.assertEqual(first_colour, (1.0, 0.0, 0.0, 1.0))
        self.assertEqual(second_colour, (0.2, 0.3, 0.4, 0.5))

    def test_russian_cp1251_byte_uses_text_colour_only_in_russian_language(self):
        raw = bytes([0xdf])
        russian_lines = self.run_harness("build", raw, 1, 1)
        english_lines = self.run_harness("build", raw, 1, 0)
        russian_colour = tuple(map(float, next(line for line in russian_lines if line.startswith("Q|")).split("|")[21:25]))
        english_colour = tuple(map(float, next(line for line in english_lines if line.startswith("Q|")).split("|")[21:25]))
        self.assertEqual(russian_colour, (0.2, 0.3, 0.4, 0.5))
        self.assertEqual(english_colour, (1.0, 1.0, 1.0, 1.0))

    def test_pad_button_tags_are_one_external_glyph_not_text_quads(self):
        raw = b"<A>X"
        count, width, _first, _height, visible = self.run_harness("metrics", raw)[0].split("\t")
        self.assertEqual((int(count), bytes.fromhex(visible)), (1, b"X"))
        self.assertAlmostEqual(float(width), 16.5)
        lines = self.run_harness("build", raw, 1, 0)
        header = lines[0].split("|")
        self.assertEqual((int(header[2]), int(header[3])), (1, 1))
        pad = next(line for line in lines if line.startswith("P|")).split("|")
        self.assertEqual((int(pad[1]), int(pad[2])), (1, 0))
        self.assertAlmostEqual(float(pad[3]), -0.25)
        self.assertAlmostEqual(float(pad[4]), -0.5)
        quad = next(line for line in lines if line.startswith("Q|")).split("|")
        self.assertAlmostEqual(float(quad[1]), 12.0)

    def test_empty_and_space_only_text_reserve_no_visible_glyphs(self):
        for raw in (b"", b"   "):
            with self.subTest(raw=raw):
                lines = self.run_harness("build", raw, 1, 0)
                header = lines[0].split("|")
                self.assertEqual((int(header[1]), int(header[2])), (1, 1))
                quad = next(line for line in lines if line.startswith("Q|")).split("|")
                self.assertEqual([float(value) for value in quad[1:13]], [0.0] * 12)
                if raw:
                    self.assertEqual(int(header[5]), 3)
                else:
                    self.assertEqual(int(header[5]), 0)

    def test_buildfonttext_right_and_centred_alignment_use_measured_width(self):
        right = self.run_harness("build", b"AB", 2, 0)
        centred = self.run_harness("build", b"AB", 4, 0)
        right_first = next(line for line in right if line.startswith("Q|")).split("|")
        centred_first = next(line for line in centred if line.startswith("Q|")).split("|")
        self.assertAlmostEqual(float(right_first[1]), -12.5)
        self.assertAlmostEqual(float(centred_first[1]), -5.5)



class ParseMarkupAddressSanitizerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        environment = __import__("os").environ.copy()
        environment["ASAN_OPTIONS"] = "detect_leaks=0:abort_on_error=1"

        # Prove both ASan compilation and runtime before testing the production parser.
        probe = directory / "asan_probe.cpp"
        probe_exe = directory / "asan-probe"
        probe.write_text("int main() { volatile int value = 1; return value != 1; }\n", encoding="utf-8")
        probe_build = subprocess.run(
            [compiler, "-std=gnu++17", "-fsanitize=address", "-fno-omit-frame-pointer", "-O1",
             str(probe), "-o", str(probe_exe)],
            capture_output=True, text=True, timeout=180,
        )
        if probe_build.returncode:
            raise unittest.SkipTest("compiler does not support AddressSanitizer")
        probe_run = subprocess.run(
            [str(probe_exe)], capture_output=True, text=True, timeout=30, env=environment,
        )
        if probe_run.returncode:
            raise unittest.SkipTest("AddressSanitizer runtime is unavailable in this runner")

        source = (ROOT / "src/ui/FFont.cpp").read_text(encoding="utf-8")
        helper = _extract_cpp_definition(source, "static inline bool IsCharacterIn(int c) {")
        parser = _extract_cpp_definition(
            source, "unsigned int FFont::ParseMarkup(const char* text, unsigned int pos, bool measureOnly) {"
        )
        driver = r"""
#include <cctype>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
struct NiColorA { float r, g, b, a; };
class FFont {
public:
    NiColorA m_markupColor, m_textColor;
    unsigned int ParseMarkup(const char* text, unsigned int pos, bool measureOnly);
};
__HELPER__
__PARSER__
int main() {
    const char* inputs[] = {
        "<", "<C", "<COLOR", "<COLOR:", "<COLOR:1", "<COLOR:1,2",
        "<COLOR:1,2,3", "<COLOR:1,2,3,4", "<COLOR:1,2,3,4x>",
        "<COLOR:255,0,128,255>", "<REVERTCOLOR>", "<BOGUS>", "plain"
    };
    for (size_t i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i) {
        const size_t length = std::strlen(inputs[i]);
        char* text = static_cast<char*>(std::malloc(length + 1));
        if (text == NULL) return 2;
        std::memcpy(text, inputs[i], length + 1);
        FFont font;
        (void)font.ParseMarkup(text, 0, true);
        std::free(text);
    }
    return 0;
}
"""
        driver = driver.replace("__HELPER__", helper).replace("__PARSER__", parser)
        cpp = directory / "parse_markup_asan.cpp"
        cls.executable = directory / "parse-markup-asan"
        cpp.write_text(driver, encoding="utf-8")
        build = subprocess.run(
            [compiler, "-std=gnu++17", "-fsanitize=address", "-fno-omit-frame-pointer", "-O1",
             str(cpp), "-o", str(cls.executable)],
            capture_output=True, text=True, timeout=180,
        )
        # ASan support has already been confirmed. A broken extraction or production harness is a test error,
        # not a reason to report the check as skipped.
        if build.returncode:
            raise AssertionError("failed to compile the production ParseMarkup ASan harness:\n" + build.stderr)

    def test_short_and_malformed_tags_are_safe_under_address_sanitizer(self):
        import os
        environment = os.environ.copy()
        environment["ASAN_OPTIONS"] = "detect_leaks=0:abort_on_error=1"
        result = subprocess.run(
            [str(self.executable)], capture_output=True, text=True, timeout=30, env=environment,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertNotIn("ERROR: AddressSanitizer", result.stderr)


if __name__ == "__main__":
    unittest.main()
