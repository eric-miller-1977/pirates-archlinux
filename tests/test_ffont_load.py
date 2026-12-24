"""Exercise the production FFont::Load against legacy and Unicode font descriptors."""

import shutil
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FONT_FILES = (
    "localization/ru/capt kidd 30pt.fnt",
    "localization/ru/capt kidd 48pt.fnt",
    "localization/ru/newfontwithbuttons_150.fnt",
    "localization/ru/pirateshand.fnt",
    "localization/ru/signupfont_48pt.fnt",
)

DRIVER = r"""
#define PIRATES_MODERN 1
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <string>
#include <strings.h>
#include <vector>
#include "ui/UnicodeFontFormat.h"

#define _stricmp strcasecmp

using DWORD = unsigned int;
static const int FM_Read = 0;
static const int FF_None = 0;
static const int FR_Ok = 0;
static const int FR_OpenFailed = 1;
static const unsigned int FONT_GLYPH_HASH_SIZE = 257;
static const int LANGUAGE_RUSSIAN = 1;
static bool g_allowUnicodeHd = false;
static bool g_badUnicodeHd = false;
static bool g_failBaseTexture = false;
static std::string g_texturePath;

struct TextFormatterState { int m_language = 0; };
static TextFormatterState g_textFormatter;

struct FontGlyph {
    float u, v, width, uWidth, baseline, overhang;
};
class FontGlyphMap {
public:
    std::map<unsigned int, FontGlyph*> values;
    explicit FontGlyphMap(unsigned int) {}
    void SetAt(unsigned int key, FontGlyph* value) { values[key] = value; }
    bool GetAt(unsigned int key, FontGlyph*& value) const {
        auto found = values.find(key);
        if (found == values.end()) { value = NULL; return false; }
        value = found->second;
        return true;
    }
    size_t Size() const { return values.size(); }
};

class AssetStream {
public:
    std::vector<char> bytes;
    size_t position = 0;
    int Open(const char* path, int, int, int) {
        std::ifstream input(path, std::ios::binary);
        if (!input) {
            std::fprintf(stderr, "AssetStream::Open failed: %s\\n", path);
            return FR_OpenFailed;
        }
        bytes.assign(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
        position = 0;
        return FR_Ok;
    }
    DWORD Read(void* destination, DWORD count) {
        size_t available = position <= bytes.size() ? bytes.size() - position : 0;
        size_t copied = std::min<size_t>(available, count);
        if (copied != 0) std::memcpy(destination, bytes.data() + position, copied);
        position += copied;
        return static_cast<DWORD>(copied);
    }
    DWORD GetLength() const { return static_cast<DWORD>(bytes.size()); }
    void Close() {}
};

class NiTexture {
public:
    struct FormatPrefs {
        enum { TRUE_COLOR_32 = 1, YES = 1, SMOOTH = 1 };
        int m_ePixelLayout = 0;
        int m_eMipMapped = 0;
        int m_eAlphaFmt = 0;
    };
};

struct NiSourceTexture {
    unsigned int width;
    unsigned int height;
    NiSourceTexture(unsigned int w = 64, unsigned int h = 64) : width(w), height(h) {}
    unsigned int GetWidth() const { return width; }
    unsigned int GetHeight() const { return height; }
};
struct NiTexturingProperty {
    enum { FILTER_TRILERP = 1, FILTER_TRILERP_ALWAYS = 2 };
    void SetBaseTexture(NiSourceTexture*) {}
    void SetBaseFilterMode(int) {}
};
struct NiVertexColorProperty {
    enum { SOURCE_EMISSIVE = 1, LIGHTING_E = 2 };
    void SetSourceMode(int) {}
    void SetLightingMode(int) {}
};
struct NiAlphaProperty {
    enum AlphaFunction { ALPHA_INVSRCALPHA = 1, ALPHA_ONE = 2 };
};
using NiAlphaPropertyPtr = NiAlphaProperty*;

static unsigned int g_assetSearchDirCount = 0;
static const char** g_assetSearchDirs = NULL;
static bool AssetExists(const char* path) {
    return g_allowUnicodeHd && std::strstr(path, "_ufnt_hd.dds") != NULL;
}
static bool DoesPathExist(const char*) { return true; }
static void* LoadTexture(const char* path, void*) {
    g_texturePath = path;
    if (g_failBaseTexture && std::strstr(path, "_ufnt.") != NULL) return NULL;
    if (std::strstr(path, "_ufnt_hd.dds") != NULL) {
        return new NiSourceTexture(256, g_badUnicodeHd ? 128 : 256);
    }
    return new NiSourceTexture(64, 64);
}
static void SetFontBlend(NiAlphaPropertyPtr&, NiAlphaProperty::AlphaFunction) {}

class String {
public:
    char m_chars[512] = {};
    void InitFormat(const char* format, const char* value) {
        std::snprintf(m_chars, sizeof(m_chars), format, value);
    }
};
static void NiMessageBox(const char* message, const char*, void*) {
    std::fprintf(stderr, "NiMessageBox: %s\\n", message != NULL ? message : "");
}

class FFont {
public:
    char* m_path = NULL;
    FontGlyph* m_glyphs = NULL;
    FontGlyphMap* m_glyphMap = NULL;
    float m_lineHeight = 0.0f;
    unsigned int m_textureWidth = 0;
    unsigned int m_textureHeight = 0;
    float m_spacing = 0.0f;
    NiSourceTexture* m_spTexture = NULL;
    NiTexturingProperty* m_spTexturing = NULL;
    NiVertexColorProperty* m_spVertexColor = NULL;
    NiAlphaPropertyPtr m_spAlpha[2] = {NULL, NULL};
    bool m_unicodeFont = false;
    bool m_loaded = false;
    bool Load(const char* path);
};

__SKIP_DIRECTORY__
__LOAD_SHARPER__
__LOAD_METHOD__

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    g_allowUnicodeHd = argc > 2 &&
        (std::strcmp(argv[2], "hd") == 0 || std::strcmp(argv[2], "bad-hd") == 0);
    g_badUnicodeHd = argc > 2 && std::strcmp(argv[2], "bad-hd") == 0;
    g_failBaseTexture = argc > 2 && std::strcmp(argv[2], "missing-texture") == 0;
    FFont font;
    const bool loaded = font.Load(argv[1]);
    if (!loaded || font.m_glyphMap == NULL) {
        std::printf("0\t0\t0\t0\t0\t-1\t0\t0\t-1\t%s\t%s\n",
                    font.m_path != NULL ? font.m_path : "",
                    g_texturePath.c_str());
        return 0;
    }
    FontGlyph* ascii = NULL;
    FontGlyph* space = NULL;
    FontGlyph* cyrillic = NULL;
    FontGlyph* yoUpper = NULL;
    FontGlyph* yoLower = NULL;
    const bool hasAscii = font.m_glyphMap->GetAt('A', ascii);
    const bool hasSpace = font.m_glyphMap->GetAt(' ', space);
    const bool hasCyrillic = font.m_glyphMap->GetAt(0x0416, cyrillic);
    const bool hasYoUpper = font.m_glyphMap->GetAt(0xA8, yoUpper);
    const bool hasYoLower = font.m_glyphMap->GetAt(0xB8, yoLower);
    std::printf("%d\\t%zu\\t%.3f\\t%d\\t%d\\t%.3f\\t%d\\t%d\\t%.3f\\t%d\\t%.3f\\t%d\\t%.3f\\t%s\\t%s\\n",
                font.m_loaded ? 1 : 0, font.m_glyphMap->Size(),
                font.m_lineHeight, hasAscii ? 1 : 0, hasSpace ? 1 : 0,
                hasSpace && space != NULL ? space->width : -1.0f,
                font.m_unicodeFont ? 1 : 0, hasCyrillic ? 1 : 0,
                hasCyrillic && cyrillic != NULL ? cyrillic->width : -1.0f,
                hasYoUpper ? 1 : 0, hasYoUpper && yoUpper != NULL ? yoUpper->width : -1.0f,
                hasYoLower ? 1 : 0, hasYoLower && yoLower != NULL ? yoLower->width : -1.0f,
                font.m_path != NULL ? font.m_path : "",
                g_texturePath.c_str());
    return 0;
}
"""


def make_legacy_font(path: Path) -> None:
    chars = [ord("?"), ord("A")]
    glyphs = [
        (0.1, 0.0, 8.0, 0.125, 8.0, 0.0),
        (0.2, 0.0, 10.0, 0.15625, 8.0, 0.0),
        (0.0, 0.0, 4.0, 0.0, 0.0, 0.0),
    ]
    data = bytearray(struct.pack("<I", len(chars)))
    data += struct.pack("<2H", *chars)
    data += struct.pack("<IIf", 64, 64, 16.0)
    for glyph in glyphs:
        data += struct.pack("<6f", *glyph)
    path.write_bytes(data)


def make_unicode_font(path: Path) -> None:
    glyphs = [
        (0x20, 0.0, 0.0, 4.0, 0.0, 0.0, 0.0),
        (0x3f, 0.1, 0.0, 8.0, 0.125, 8.0, 0.0),
        (0x0416, 0.2, 0.0, 12.0, 0.1875, 8.0, 0.0),
    ]
    data = bytearray(struct.pack("<4sHHIIIf", b"UFNT", 1, 24, len(glyphs), 64, 64, 16.0))
    for glyph in glyphs:
        data += struct.pack("<I6f", glyph[0], *glyph[1:])
    path.write_bytes(data)


class FFontLoadTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")
        source = (ROOT / "src/ui/FFont.cpp").read_text(encoding="utf-8")
        skip_directory = cls.extract_definition(source, "static inline const char* SkipDirectory(const char* path) {")
        sharper = cls.extract_definition(
            source,
            "static NiSourceTexture* LoadSharperFontTexture(const char* fontName, unsigned int madeWidth,",
        )
        load = cls.extract_definition(source, "bool FFont::Load(const char* path) {")
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        driver = (DRIVER.replace("__SKIP_DIRECTORY__", skip_directory)
                  .replace("__LOAD_SHARPER__", sharper)
                  .replace("__LOAD_METHOD__", load))
        (directory / "driver.cpp").write_text(driver, encoding="utf-8")
        cls.executable = directory / "ffont-load"
        build = subprocess.run(
            [compiler, "-std=gnu++17", "-fshort-wchar", "-O0", "-w", "-I", str(ROOT / "src"),
             str(directory / "driver.cpp"), "-o", str(cls.executable)],
            capture_output=True, text=True, timeout=180,
        )
        if build.returncode != 0:
            raise AssertionError("failed to compile the FFont::Load harness:\n" + build.stderr)

    @staticmethod
    def extract_definition(source, marker):
        start = source.find(marker)
        if start < 0:
            raise AssertionError(f"production definition not found: {marker}")
        opening = source.find("{", start)
        depth = 0
        state = "code"
        escaped = False
        for position in range(opening, len(source)):
            char = source[position]
            following = source[position + 1] if position + 1 < len(source) else ""
            if state == "line":
                if char == "\n":
                    state = "code"
            elif state == "block":
                if char == "*" and following == "/":
                    state = "code"
            elif state in ("string", "char"):
                if escaped:
                    escaped = False
                elif char == "\\":
                    escaped = True
                elif (state == "string" and char == '"') or (state == "char" and char == "'"):
                    state = "code"
            else:
                if char == "/" and following == "/":
                    state = "line"
                elif char == "/" and following == "*":
                    state = "block"
                elif char == '"':
                    state = "string"
                elif char == "'":
                    state = "char"
                elif char == "{":
                    depth += 1
                elif char == "}":
                    depth -= 1
                    if depth == 0:
                        return source[start:position + 1]
        raise AssertionError(f"unterminated production definition: {marker}")

    def run_loader(self, path: Path, mode: str | None = None):
        args = [str(self.executable), str(path)]
        if mode:
            args.append(mode)
        result = subprocess.run(args, capture_output=True, text=True, timeout=30)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.last_loader_stderr = result.stderr
        return result.stdout.strip().split("\t")

    def test_unicode_font_loader_builds_full_scalar_glyph_map_and_uses_dedicated_texture_name(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "unicode_unicode.ufnt"
            make_unicode_font(path)
            fields = self.run_loader(path)
            (loaded, map_size, line_height, has_ascii, has_space, space_width,
             unicode_mode, has_cyrillic, cyrillic_width, has_yo_upper, yo_upper_width,
             has_yo_lower, yo_lower_width, font_path, texture_path) = fields
            self.assertEqual((loaded, map_size), ("1", "3"))
            self.assertAlmostEqual(float(line_height), 16.0)
            self.assertEqual((has_ascii, has_space), ("0", "1"))
            self.assertAlmostEqual(float(space_width), 4.0)
            self.assertEqual((unicode_mode, has_cyrillic), ("1", "1"))
            self.assertAlmostEqual(float(cyrillic_width), 12.0)
            self.assertEqual(font_path, "unicode_unicode.ufnt")
            self.assertEqual(texture_path, "unicode_unicode_ufnt.tga")

    def test_unicode_hd_texture_uses_the_ufnt_specific_suffix(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "unicode_unicode.ufnt"
            make_unicode_font(path)
            fields = self.run_loader(path, "hd")
            self.assertEqual(fields[0], "1")
            self.assertEqual(fields[-1], "pirates64_assets\\fonts\\unicode_unicode_ufnt_hd.dds")

    def test_wrongly_scaled_unicode_hd_atlas_is_ignored(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "unicode_unicode.ufnt"
            make_unicode_font(path)
            fields = self.run_loader(path, "bad-hd")
            self.assertEqual(fields[0], "1")
            self.assertEqual(fields[6], "1")
            self.assertEqual(fields[-1], "unicode_unicode_ufnt.tga")

    def test_invalid_unicode_font_falls_back_to_its_paired_legacy_font(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            path = directory / "fallback_unicode.ufnt"
            path.write_bytes(b"UFNTbroken")
            make_legacy_font(directory / "fallback.fnt")
            fields = self.run_loader(path)
            loaded, map_size, _line_height, has_ascii, has_space, space_width, unicode_mode, *_rest = fields
            self.assertEqual((loaded, has_ascii, has_space, unicode_mode), ("1", "1", "1", "0"), self.last_loader_stderr)
            self.assertEqual(fields[-2], "fallback_unicode.ufnt")
            self.assertEqual(fields[-1], "fallback.tga")
            self.assertEqual(int(map_size), 3)
            self.assertAlmostEqual(float(space_width), 4.0)

    def test_unicode_texture_failure_falls_back_to_the_paired_legacy_font(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            path = directory / "fallback_unicode.ufnt"
            make_unicode_font(path)
            make_legacy_font(directory / "fallback.fnt")
            fields = self.run_loader(path, "missing-texture")
            self.assertEqual(fields[0], "1", self.last_loader_stderr)
            self.assertEqual(fields[6], "0")
            self.assertEqual(fields[-1], "fallback.tga")

    def test_missing_unicode_font_without_fallback_returns_false_and_leaves_no_glyph_map(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "missing_unicode.ufnt"
            fields = self.run_loader(path)
            self.assertEqual(fields[:2], ["0", "0"])
            self.assertEqual(len(fields), 9)


    def test_real_font_loader_reads_each_russian_fnt_and_builds_glyph_map(self):
        for relative in FONT_FILES:
            with self.subTest(font=relative):
                path = ROOT / relative
                raw = path.read_bytes()
                count = struct.unpack_from("<I", raw, 0)[0]
                line_height = struct.unpack_from("<f", raw, 4 + count * 2 + 8)[0]
                fields = self.run_loader(path)
                (loaded, map_size, actual_line_height, has_ascii, has_space, space_width, unicode_mode,
                 has_cyrillic, cyrillic_width, has_yo_upper, yo_upper_width, has_yo_lower, yo_lower_width,
                 _font_path, texture_path) = fields
                self.assertEqual(loaded, "1")
                self.assertGreaterEqual(int(map_size), count)
                self.assertAlmostEqual(float(actual_line_height), line_height, places=3)
                self.assertEqual((int(has_ascii), int(has_space)), (1, 1))
                self.assertGreater(float(space_width), 0.0)
                self.assertEqual((int(unicode_mode), int(has_cyrillic)), (0, 0))
                self.assertAlmostEqual(float(cyrillic_width), -1.0)
                self.assertEqual((int(has_yo_upper), int(has_yo_lower)), (1, 1))
                self.assertGreater(float(yo_upper_width), 0.0)
                self.assertGreater(float(yo_lower_width), 0.0)
                self.assertEqual(texture_path, relative.split("/")[-1].replace(".fnt", ".tga"))


if __name__ == "__main__":
    unittest.main()
