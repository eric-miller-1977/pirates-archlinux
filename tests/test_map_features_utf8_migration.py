#!/usr/bin/env python3
"""Production-linked UTF-8 migration tests for quest/MapFeatures.cpp.

The harness compiles the exact production DescribeMapFeature/helper definitions,
the production TextFormatter UTF-8 APIs, StringTable::LookupUtf8 and Utf8FormatName.
Only the engine globals, map lookup and legacy SetText boundary are stubbed.
"""

from __future__ import annotations

import csv
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MAP_FEATURES = ROOT / "src/quest/MapFeatures.cpp"
TEXT_FORMAT = ROOT / "src/core/TextFormat.cpp"
STRING_TABLE = ROOT / "src/core/StringTable.cpp"
TEXT_INI = ROOT / "localization/ru/text.ini"
STRINGS_TSV = ROOT / "localization/ru/strings.tsv"

TOKEN_NAMES = ("CITYNAME", "TOP10", "TREASURE", "ROCK", "RELATIVE", "LOSTCITY", "TEMPLE")
LITERAL_SOURCES = (
    "Montalban's Hideout",
    "Inca Temple",
    "Deserted Cabin",
    "Geyser",
    "Dead Tree",
    "2 Dead Trees",
    "3 Dead Trees",
    "Arch rock",
    "Horseshoe rock",
    "Stone Head",
    "Deserted cabin",
    "Palm Tree",
    "2 Palm Trees",
    "3 Palm Trees",
    "Indian Totem",
)


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def extract_cpp_definition(source: str, marker: str) -> str:
    start = source.find(marker)
    if start < 0:
        raise AssertionError(f"production definition not found: {marker}")
    opening = source.find("{", start)
    if opening < 0:
        raise AssertionError(f"opening brace not found: {marker}")

    depth = 0
    state = "code"
    escaped = False
    index = opening
    while index < len(source):
        char = source[index]
        following = source[index + 1] if index + 1 < len(source) else ""
        if state == "line_comment":
            if char == "\n":
                state = "code"
        elif state == "block_comment":
            if char == "*" and following == "/":
                state = "code"
                index += 1
        elif state in ("string", "character"):
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif (state == "string" and char == '"') or (
                state == "character" and char == "'"
            ):
                state = "code"
        else:
            if char == "/" and following == "/":
                state = "line_comment"
                index += 1
            elif char == "/" and following == "*":
                state = "block_comment"
                index += 1
            elif char == '"':
                state = "string"
            elif char == "'":
                state = "character"
            elif char == "{":
                depth += 1
            elif char == "}":
                depth -= 1
                if depth == 0:
                    return source[start:index + 1]
        index += 1
    raise AssertionError(f"unterminated production definition: {marker}")


def extract_ini_sections() -> dict[str, dict[str, list[str]]]:
    decoded = TEXT_INI.read_bytes().decode("cp1251")
    sections: dict[str, dict[str, list[str]]] = {}
    current: str | None = None
    for line in decoded.splitlines():
        stripped = line.strip()
        if stripped.startswith("[") and stripped.endswith("]"):
            current = stripped[1:-1].upper()
            sections[current] = {}
            continue
        if current is None or not stripped or stripped.startswith(";"):
            continue
        key, separator, value = line.partition("=")
        if not separator:
            continue
        sections[current].setdefault(key.strip().lower(), []).append(value.strip())
    return sections


def load_catalogue() -> dict[str, str]:
    translations: dict[str, str] = {}
    with STRINGS_TSV.open("r", encoding="utf-8-sig", newline="") as stream:
        reader = csv.DictReader(stream, delimiter="\t", quotechar='"')
        required = {"hash", "translation"}
        if not reader.fieldnames or not required.issubset(reader.fieldnames):
            raise AssertionError("Russian strings.tsv must contain hash and translation columns")
        for row in reader:
            key = (row.get("hash") or "").strip().upper()
            if re.fullmatch(r"[0-9A-F]{1,8}", key):
                translations[key.zfill(8)] = row.get("translation") or ""
    return translations


def hash33(data: bytes) -> str:
    value = 0
    for byte in data:
        value = (value * 33 + byte) & 0xFFFFFFFF
    return f"{value:08X}"


def cpp_bytes(value: str | bytes, encoding: str = "utf-8") -> str:
    data = value.encode(encoding) if isinstance(value, str) else value
    return '"' + "".join(f"\\x{byte:02X}" for byte in data) + '"'


def cpp_map_rows(entries: dict[str, str]) -> str:
    return "\n".join(
        f"    g_catalogue.m_utf8Translations.emplace(0x{key}u, {cpp_bytes(value)});"
        for key, value in sorted(entries.items())
    )


HARNESS_TEMPLATE = r"""
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "core/TextFormat.h"
#include "core/Cp1251.h"
#include "core/Cp1252.h"
#include "quest/MapFeatures.h"
#include "core/StringTable.h"
#include "core/Utf8FormatName.h"
#include "core/Utf8FormatBuffer.h"

extern TextFormatter g_textFormatter;
extern char g_strBuffer[4096];
extern bool g_bTalkLikeAPirateDay;
extern char g_featureMap[MAP_HEIGHT * MAP_HEIGHT];
extern NameRecord g_cityNames[4];
extern NameRecord g_topPirateNames[4];
extern PlayerData g_player;
extern MapQuest g_mapQuests[4];
int GetCityAtPosition(int xPosLo, int yPosLo);

__STRINGTABLE_LOOKUP__

TextFormatter::TextFormatter()
    : m_language(LANGUAGE_ENGLISH_US),
      m_stringTable(nullptr),
      m_outputSize(0),
      m_output(nullptr),
      m_tokenPrefix('@') {}
TextFormatter::~TextFormatter() = default;
String TextFormatter::GetLanguageCode() { return String(); }
void TextFormatter::GetStringTableName(int, String*) {}
void TextFormatter::SelectDefaultLanguage(bool) {}

static int g_legacyCalls = 0;
static std::string g_lastLegacyFormat;
static const NameRecord* g_lastLegacyName = nullptr;
static int g_lastLegacyInts[2] = {-1, -1};

char* TextFormatter::SetTextArgs(const char* format, ...) {
    ++g_legacyCalls;
    g_lastLegacyFormat = format == nullptr ? "" : format;
    g_lastLegacyName = nullptr;
    g_lastLegacyInts[0] = -1;
    g_lastLegacyInts[1] = -1;

    va_list arguments;
    va_start(arguments, format);
    if (format != nullptr &&
        (std::strcmp(format, "@CITYNAME") == 0 ||
         std::strcmp(format, "@TOP10's Treasure!") == 0)) {
        g_lastLegacyName = va_arg(arguments, const NameRecord*);
    } else if (format != nullptr && std::strcmp(format, "@TREASURE @ROCK") == 0) {
        g_lastLegacyInts[0] = va_arg(arguments, int);
        g_lastLegacyInts[1] = va_arg(arguments, int);
    } else if (format != nullptr &&
               (std::strcmp(format, "Lost @RELATIVE!") == 0 ||
                std::strcmp(format, "Lost City of the @LOSTCITY!") == 0)) {
        g_lastLegacyInts[0] = va_arg(arguments, int);
    }
    va_end(arguments);

    if (m_output != nullptr && m_outputSize > 0) {
        std::snprintf(m_output, static_cast<std::size_t>(m_outputSize),
                      "LEGACY:%s", format == nullptr ? "" : format);
    }
    return m_output;
}

__FORMAT_UTF8_LITERAL__
__FORMAT_UTF8_TOKENS__

static const int s_mapTreasureWords = 20;
static const int s_mapRockWords = 7;

__ROCK_VARIANT_ENUM__
__MAP_FEATURE_UTF8_HELPERS__
__DESCRIBE_MAP_FEATURE__

TextFormatter g_textFormatter;
char g_strBuffer[4096] = {};
bool g_bTalkLikeAPirateDay = false;
char g_featureMap[MAP_HEIGHT * MAP_HEIGHT] = {};
NameRecord g_cityNames[4];
NameRecord g_topPirateNames[4];
PlayerData g_player = {};
MapQuest g_mapQuests[4] = {};
static StringTable g_catalogue;
static int g_cityIndex = 0;
static int g_cityLookupCalls = 0;
static int g_lastCityX = -1;
static int g_lastCityY = -1;

int GetCityAtPosition(int xPosLo, int yPosLo) {
    ++g_cityLookupCalls;
    g_lastCityX = xPosLo;
    g_lastCityY = yPosLo;
    return g_cityIndex;
}

static int g_failures = 0;
static void Check(bool condition, const char* message) {
    std::printf("%s: %s\n", condition ? "ok" : "FAIL", message);
    if (!condition) ++g_failures;
}

static void ResetLegacy() {
    g_legacyCalls = 0;
    g_lastLegacyFormat.clear();
    g_lastLegacyName = nullptr;
    g_lastLegacyInts[0] = -1;
    g_lastLegacyInts[1] = -1;
}

static void PrepareFeatureCell(int x, int y, int storedFeature) {
    std::memset(g_featureMap, 0, sizeof(g_featureMap));
    g_featureMap[x * MAP_HEIGHT + y] = static_cast<char>(storedFeature);
    std::strcpy(g_strBuffer, "stale output");
    ResetLegacy();
}

static int InvokeFeature(eMapFeature feature, int x, int y,
                         eMapQuestType questType, int storedFeature = 0) {
    PrepareFeatureCell(x, y, storedFeature);
    char beforeMap[sizeof(g_featureMap)];
    std::memcpy(beforeMap, g_featureMap, sizeof(beforeMap));
    const PlayerData beforePlayer = g_player;
    MapQuest beforeQuests[4];
    std::memcpy(beforeQuests, g_mapQuests, sizeof(beforeQuests));

    const int icon = DescribeMapFeature(feature, x, y, questType);
    Check(std::memcmp(beforeMap, g_featureMap, sizeof(beforeMap)) == 0,
          "DescribeMapFeature does not mutate g_featureMap");
    Check(std::memcmp(&beforePlayer, &g_player, sizeof(beforePlayer)) == 0,
          "DescribeMapFeature does not mutate player quest counters");
    Check(std::memcmp(beforeQuests, g_mapQuests, sizeof(beforeQuests)) == 0,
          "DescribeMapFeature does not mutate treasure-map quest records");
    Check(std::memchr(g_strBuffer, '\0', sizeof(g_strBuffer)) != nullptr,
          "output remains NUL terminated within g_strBuffer");
    return icon;
}

static void CheckRussianFeature(
    eMapFeature feature, int x, int y, eMapQuestType questType, int storedFeature,
    int expectedIcon, const std::string& expectedText, const char* name) {
    const int icon = InvokeFeature(feature, x, y, questType, storedFeature);
    Check(icon == expectedIcon, name);
    Check(std::string(g_strBuffer) == expectedText, name);
    Check(g_legacyCalls == 0, "eligible Russian UTF-8 feature does not use legacy SetText");
}

static void ConfigureName(NameRecord& record, int gender, int plural, const char* bytes) {
    record.gender = gender;
    record.plural = plural;
    record.text = String(bytes);
}

static void TestRussianTokenChains() {
    ConfigureName(g_cityNames[0], NG_MALE, 0, __CITY_NAME_CP1251__);
    ConfigureName(g_topPirateNames[1], NG_MALE, 0, __TOP_PIRATE_CP1251__);
    g_cityIndex = 0;
    g_mapQuests[MQ_BuriedTreasure].topPirate = 1;
    g_player.nRelativesFound = __RELATIVE_INDEX__;
    g_player.nLostCitiesFound = __LOSTCITY_INDEX__;

    int icon = InvokeFeature(MFE_City, 1, 2, MQ_BuriedTreasure);
    Check(icon == MFI_Building, "CITYNAME preserves MFI_Building");
    Check(std::string(g_strBuffer) == __CITY_NAME_UTF8__,
          "CITYNAME uses a validated typed NameRecord and resolves Russian UTF-8");
    Check(g_cityLookupCalls == 1 && g_lastCityX == 1 && g_lastCityY == 2,
          "CITYNAME performs exactly one original city lookup");
    Check(g_legacyCalls == 0, "CITYNAME success does not replay legacy SetText");

    const int landmarkIcon = InvokeFeature(MFE_NamedLandmark, 1, 1, MQ_BuriedTreasure);
    Check(landmarkIcon == MFI_NamedLandmark, "TREASURE/ROCK preserve MFI_NamedLandmark");
    Check(std::string(g_strBuffer) == __TREASURE_ROCK_UTF8__,
          "TREASURE and ROCK use their original computed typed list indices");
    Check(g_legacyCalls == 0, "TREASURE/ROCK success does not replay legacy SetText");

    const int relativeIcon = InvokeFeature(MFE_TreasureX, 2, 3, MQ_LostRelative);
    Check(relativeIcon == MFI_Treasure, "Lost Relative preserves MFI_Treasure");
    Check(std::string(g_strBuffer) == __LOST_RELATIVE_UTF8__,
          "RELATIVE uses the player's original list index, not a numeric argument");
    Check(g_legacyCalls == 0, "RELATIVE success does not replay legacy SetText");

    const int lostCityIcon = InvokeFeature(MFE_TreasureX, 2, 3, MQ_LostCity);
    Check(lostCityIcon == MFI_Treasure, "Lost City preserves MFI_Treasure");
    Check(std::string(g_strBuffer) == __LOST_CITY_UTF8__,
          "LOSTCITY uses the player's original list index");
    Check(g_legacyCalls == 0, "LOSTCITY success does not replay legacy SetText");

    const int hideoutIcon = InvokeFeature(MFE_TreasureX, 2, 3, MQ_MontalbansHideout);
    Check(hideoutIcon == MFI_Treasure, "Montalban hideout preserves MFI_Treasure");
    Check(std::string(g_strBuffer) == __MONTALBAN_UTF8__,
          "Montalban hideout uses the literal UTF-8 translation");
    Check(g_legacyCalls == 0, "hideout success does not replay legacy SetText");

    const int treasureIcon = InvokeFeature(MFE_TreasureX, 2, 3, MQ_BuriedTreasure);
    Check(treasureIcon == MFI_Treasure, "TOP10 treasure preserves MFI_Treasure");
    if (std::string(g_strBuffer) != __TOP_PIRATE_UTF8__) {
        std::printf("TOP10 diagnostic actual=[%s] expected=[%s]\\n",
                    g_strBuffer, __TOP_PIRATE_UTF8__);
    }
    Check(std::string(g_strBuffer) == __TOP_PIRATE_UTF8__,
          "TOP10 uses a validated typed NameRecord");
    Check(g_legacyCalls == 0, "TOP10 success does not replay legacy SetText");

    const int templeIcon = InvokeFeature(MFE_TreasureTemple, 1, 1, MQ_BuriedTreasure);
    Check(templeIcon == MFI_Temple, "TREASURE/TEMPLE preserve MFI_Temple");
    Check(std::string(g_strBuffer) == __TREASURE_TEMPLE_UTF8__,
          "TREASURE and TEMPLE use their original computed list indices");
    Check(g_legacyCalls == 0, "TREASURE/TEMPLE success does not replay legacy SetText");
}

static void TestRussianLiteralFeatures() {
    CheckRussianFeature(MFE_IncaTemple, 1, 1, MQ_BuriedTreasure, 0,
                        MFI_Temple, __INCA_TEMPLE_UTF8__, "Inca Temple literal");
    CheckRussianFeature(MFE_DesertedCabin1, 1, 1, MQ_BuriedTreasure, 0,
                        MFI_Building, __DESERTED_CABIN_UTF8__, "Deserted Cabin literal");
    CheckRussianFeature(MFE_DesertedCabin2, 1, 1, MQ_BuriedTreasure, 0,
                        MFI_Building, __DESERTED_CABIN_UTF8__, "Deserted Cabin2 literal");
    CheckRussianFeature(MFE_Geyser, 1, 1, MQ_BuriedTreasure, 0,
                        MFI_Geyser, __GEYSER_UTF8__, "Geyser literal");

    CheckRussianFeature(MFE_DeadTrees, 1, 0, MQ_BuriedTreasure, 0,
                        MFI_Trees, __DEAD_TREE_UTF8__, "yPosLo % 3 selects Dead Tree");
    CheckRussianFeature(MFE_DeadTrees, 1, 1, MQ_BuriedTreasure, 0,
                        MFI_Trees, __TWO_DEAD_TREES_UTF8__, "yPosLo % 3 selects 2 Dead Trees");
    CheckRussianFeature(MFE_DeadTrees, 1, 2, MQ_BuriedTreasure, 0,
                        MFI_Trees, __THREE_DEAD_TREES_UTF8__, "yPosLo % 3 selects 3 Dead Trees");

    CheckRussianFeature(MFE_ArchRock, 1, 1, MQ_BuriedTreasure, 24,
                        MFI_Rock, __ARCH_ROCK_UTF8__, "RV_ArchRock preserves the arch-rock label");
    CheckRussianFeature(MFE_PalmTrees, 1, 0, MQ_BuriedTreasure, 0,
                        MFI_Trees, __PALM_TREE_UTF8__, "yPosLo % 3 selects Palm Tree");
    CheckRussianFeature(MFE_PalmTrees, 1, 1, MQ_BuriedTreasure, 0,
                        MFI_Trees, __TWO_PALM_TREES_UTF8__, "yPosLo % 3 selects 2 Palm Trees");
    CheckRussianFeature(MFE_PalmTrees, 1, 2, MQ_BuriedTreasure, 0,
                        MFI_Trees, __THREE_PALM_TREES_UTF8__, "yPosLo % 3 selects 3 Palm Trees");
    CheckRussianFeature(MFE_StoneHead, 1, 1, MQ_BuriedTreasure, 0,
                        MFI_StoneHead, __STONE_HEAD_UTF8__, "Stone Head preserves MFI_StoneHead");
    CheckRussianFeature(MFE_TotemPole, 1, 1, MQ_BuriedTreasure, 0,
                        MFI_TotemPole, __TOTEM_UTF8__, "Indian Totem preserves MFI_TotemPole");

    // Existing dispatch promotes any positive cell to the outer feature value.
    // Values 25..27 collide with other outer feature ids; 28 falls through to default.
    // The nested rock labels remain unchanged, but only value 24 reaches that switch.
    int misplacedRockIcon = InvokeFeature(MFE_ArchRock, 1, 1, MQ_BuriedTreasure, 25);
    Check(misplacedRockIcon == MFI_Trees &&
          std::string(g_strBuffer) == __TWO_PALM_TREES_UTF8__,
          "cell value 25 follows the pre-existing MFE_PalmTrees outer dispatch");
    misplacedRockIcon = InvokeFeature(MFE_ArchRock, 1, 1, MQ_BuriedTreasure, 26);
    Check(misplacedRockIcon == MFI_StoneHead &&
          std::string(g_strBuffer) == __STONE_HEAD_UTF8__,
          "cell value 26 follows the pre-existing MFE_StoneHead outer dispatch");
    misplacedRockIcon = InvokeFeature(MFE_ArchRock, 1, 1, MQ_BuriedTreasure, 27);
    Check(misplacedRockIcon == MFI_TotemPole &&
          std::string(g_strBuffer) == __TOTEM_UTF8__,
          "cell value 27 follows the pre-existing MFE_TotemPole outer dispatch");
    misplacedRockIcon = InvokeFeature(MFE_ArchRock, 1, 1, MQ_BuriedTreasure, 28);
    Check(misplacedRockIcon == MFI_Tree && g_strBuffer[0] == '\0',
          "cell value 28 follows the pre-existing default feature dispatch");

    const int defaultIcon = InvokeFeature(MFE_None, 1, 1, MQ_BuriedTreasure);
    Check(defaultIcon == MFI_Tree, "default feature preserves MFI_Tree");
    Check(g_strBuffer[0] == '\0', "default feature keeps the original empty caption");
    Check(g_legacyCalls == 0, "default feature does not invoke a formatter");
}

static void TestLegacyGatesAndAtomicFallback() {
    g_textFormatter.m_language = LANGUAGE_FRENCH;
    int icon = InvokeFeature(MFE_City, 1, 2, MQ_BuriedTreasure);
    Check(icon == MFI_Building && g_legacyCalls == 1,
          "non-Russian locale retains one legacy CITYNAME operation");
    Check(g_lastLegacyFormat == "@CITYNAME" && g_lastLegacyName == &g_cityNames[0],
          "non-Russian CITYNAME retains its original NameRecord argument");

    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_bTalkLikeAPirateDay = true;
    icon = InvokeFeature(MFE_IncaTemple, 1, 1, MQ_BuriedTreasure);
    Check(icon == MFI_Temple && g_legacyCalls == 1 &&
          g_lastLegacyFormat == "Inca Temple",
          "Russian Pirate Day retains one original literal SetText");
    g_bTalkLikeAPirateDay = false;

    g_catalogue.m_isUtf8Catalogue = false;
    icon = InvokeFeature(MFE_Geyser, 1, 1, MQ_BuriedTreasure);
    Check(icon == MFI_Geyser && g_legacyCalls == 1 &&
          g_lastLegacyFormat == "Geyser",
          "Russian locale without a valid UTF-8 catalogue uses legacy SetText");
    g_catalogue.m_isUtf8Catalogue = true;

    const int oldGender = g_cityNames[0].gender;
    g_cityNames[0].gender = 99;
    icon = InvokeFeature(MFE_City, 1, 2, MQ_BuriedTreasure);
    Check(icon == MFI_Building && g_legacyCalls == 1,
          "invalid NameRecord metadata triggers whole-operation fallback");
    Check(g_lastLegacyFormat == "@CITYNAME" && g_lastLegacyName == &g_cityNames[0],
          "CITYNAME fallback passes the exact original NameRecord");
    g_cityNames[0].gender = oldGender;

    const eTextTokenKind oldTopKind = g_token_TOP10.kind;
    g_token_TOP10.kind = TTK_NUMBER;
    icon = InvokeFeature(MFE_TreasureX, 2, 3, MQ_BuriedTreasure);
    Check(icon == MFI_Treasure && g_legacyCalls == 1,
          "typed token-kind failure falls back exactly once");
    Check(g_lastLegacyFormat == "@TOP10's Treasure!" &&
          g_lastLegacyName == &g_topPirateNames[1],
          "TOP10 fallback preserves the original selected pirate record");
    g_token_TOP10.kind = oldTopKind;

    const eTextTokenKind oldTreasureKind = g_token_TREASURE.kind;
    const eTextTokenKind oldRockKind = g_token_ROCK.kind;
    g_token_TREASURE.kind = TTK_NUMBER;
    icon = InvokeFeature(MFE_NamedLandmark, 1, 1, MQ_BuriedTreasure);
    Check(icon == MFI_NamedLandmark && g_legacyCalls == 1 &&
          g_lastLegacyFormat == "@TREASURE @ROCK" &&
          g_lastLegacyInts[0] == 0 && g_lastLegacyInts[1] == 4,
          "first-token failure replays the complete original two-index landmark operation once");
    g_token_TREASURE.kind = oldTreasureKind;

    g_token_ROCK.kind = TTK_NUMBER;
    icon = InvokeFeature(MFE_NamedLandmark, 1, 1, MQ_BuriedTreasure);
    Check(icon == MFI_NamedLandmark && g_legacyCalls == 1 &&
          g_lastLegacyFormat == "@TREASURE @ROCK" &&
          g_lastLegacyInts[0] == 0 && g_lastLegacyInts[1] == 4,
          "second-token failure discards the staged first token and replays the complete operation once");
    g_token_ROCK.kind = oldRockKind;

    const int oldRelativeIndex = g_player.nRelativesFound;
    g_player.nRelativesFound = 999;
    icon = InvokeFeature(MFE_TreasureX, 2, 3, MQ_LostRelative);
    Check(icon == MFI_Treasure && g_legacyCalls == 1 &&
          g_lastLegacyFormat == "Lost @RELATIVE!" &&
          g_lastLegacyInts[0] == 999,
          "out-of-range RELATIVE list index replays the original operation once");
    g_player.nRelativesFound = oldRelativeIndex;

    const unsigned int hideoutHash = __MONTALBAN_HASH__u;
    g_catalogue.m_utf8Translations[hideoutHash] = std::string(sizeof(g_strBuffer), 'X');
    icon = InvokeFeature(MFE_TreasureX, 2, 3, MQ_MontalbansHideout);
    Check(icon == MFI_Treasure && g_legacyCalls == 1 &&
          g_lastLegacyFormat == "Montalban's Hideout",
          "output-capacity failure falls back to the original literal operation");
    Check(std::string(g_strBuffer) == "LEGACY:Montalban's Hideout",
          "capacity fallback publishes no partial UTF-8 prefix");
}

int main() {
    g_catalogue.m_isUtf8Catalogue = true;
    __CATALOGUE_ROWS__
    __TOKEN_SETUP__

    ConfigureName(g_cityNames[0], NG_MALE, 0, __CITY_NAME_CP1251__);
    ConfigureName(g_topPirateNames[1], NG_MALE, 0, __TOP_PIRATE_CP1251__);
    g_mapQuests[MQ_BuriedTreasure].topPirate = 1;
    g_player.nRelativesFound = __RELATIVE_INDEX__;
    g_player.nLostCitiesFound = __LOSTCITY_INDEX__;

    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_textFormatter.m_stringTable = &g_catalogue;
    g_textFormatter.m_output = g_strBuffer;
    g_textFormatter.m_outputSize = static_cast<int>(sizeof(g_strBuffer));
    g_textFormatter.m_tokenPrefix = '@';

    TestRussianTokenChains();
    TestRussianLiteralFeatures();
    TestLegacyGatesAndAtomicFallback();

    return g_failures == 0 ? 0 : 1;
}
"""


def token_setup_cpp(sections: dict[str, dict[str, list[str]]]) -> tuple[str, str]:
    expected_types = {
        "CITYNAME": "__PER",
        "TOP10": "__MALE",
        "TREASURE": "__VAR",
        "ROCK": "__VAR",
        "RELATIVE": "__VAR",
        "LOSTCITY": "__VAR",
        "TEMPLE": "__VAR",
    }
    declarations: list[str] = []
    setup: list[str] = []
    for token in TOKEN_NAMES:
        section = sections.get(token)
        if not section:
            raise AssertionError(f"text.ini is missing [{token}]")
        values = section.get("value", [])
        kind = (section.get("type") or [""])[0].strip()
        if kind != expected_types[token]:
            raise AssertionError(
                f"[{token}] type changed: expected {expected_types[token]}, got {kind!r}"
            )

        declarations.append(f"static TextVariable g_token_{token};")
        if kind == "__VAR":
            if not values:
                raise AssertionError(f"[{token}] has no list values")
            declarations.append(f"static NiTArray<String> g_values_{token};")
            setup.extend(
                f"    g_values_{token}.Add(String({cpp_bytes(value, 'cp1251')}));"
                for value in values
            )
            setup.extend(
                [
                    f"    g_token_{token}.kind = TTK_LIST;",
                    f'    g_token_{token}.name = String("{token}");',
                    f"    g_token_{token}.values = &g_values_{token};",
                    f"    g_token_{token}.valuesAreUtf8 = false;",
                ]
            )
        else:
            cpp_kind = {"__PER": "TTK_PERSON", "__MALE": "TTK_MALE"}[kind]
            setup.extend(
                [
                    f"    g_token_{token}.kind = {cpp_kind};",
                    f'    g_token_{token}.name = String("{token}");',
                ]
            )
        setup.append(f"    g_textFormatter.m_variables.Add(&g_token_{token});")
    return "\n".join(declarations), "\n".join(setup)


def build_harness() -> tuple[str, dict[str, str]]:
    sections = extract_ini_sections()
    catalogue = load_catalogue()
    expected_types = {
        "CITYNAME": "__PER",
        "TOP10": "__MALE",
        "TREASURE": "__VAR",
        "ROCK": "__VAR",
        "RELATIVE": "__VAR",
        "LOSTCITY": "__VAR",
        "TEMPLE": "__VAR",
    }
    for token, expected in expected_types.items():
        actual = (sections.get(token, {}).get("type") or [""])[0].strip()
        require(actual == expected, f"[{token}] in text.ini must be {expected}, not {actual}")

    def token_values(token: str) -> list[str]:
        values = sections[token].get("value", [])
        return values

    relative_index = 1
    lost_city_index = 2
    variant = (1 * 33 + 1 * 47) % 1000
    treasure_index = variant % 20
    secondary_index = variant // 20 % 7
    treasure = token_values("TREASURE")
    rock = token_values("ROCK")
    relative = token_values("RELATIVE")
    lost_city = token_values("LOSTCITY")
    temple = token_values("TEMPLE")

    dynamic_sources = (
        "Lost " + relative[relative_index] + "!",
        "Lost City of the " + lost_city[lost_city_index] + "!",
        treasure[treasure_index] + " " + rock[secondary_index],
        treasure[treasure_index] + " " + temple[secondary_index],
    )
    for source in dynamic_sources:
        key = hash33(source.encode("cp1251"))
        require(key not in catalogue or not catalogue[key],
                f"test fixture expects the untranslated list expansion for {source!r}")

    literal_hashes = {source: hash33(source.encode("cp1251")) for source in LITERAL_SOURCES}
    top_pirate_source = "@TOP10__MALE0's Treasure!"
    top_pirate_source_hash = hash33(top_pirate_source.encode("cp1251"))
    required_catalogue_keys = {
        **{key: source for source, key in literal_hashes.items()},
        hash33(b"@CITYNAME__MALE0"): "@CITYNAME__MALE0",
        hash33(b"@TOP10__MALE0"): "@TOP10__MALE0",
        top_pirate_source_hash: top_pirate_source,
    }
    translations: dict[str, str] = {}
    for key, source in required_catalogue_keys.items():
        value = catalogue.get(key, "")
        if not value:
            raise AssertionError(
                f"Russian catalogue lacks required MapFeatures translation for {source!r} ({key})"
            )
        translations[key] = value

    for source in LITERAL_SOURCES:
        key = literal_hashes[source]
        translations[key] = catalogue[key]

    text_format_source = TEXT_FORMAT.read_text(encoding="utf-8")
    string_table_source = STRING_TABLE.read_text(encoding="utf-8")
    map_source = MAP_FEATURES.read_text(encoding="utf-8")

    declarations, token_setup = token_setup_cpp(sections)
    literal_impl = extract_cpp_definition(
        text_format_source, "bool TextFormatter::FormatUtf8Literal("
    )
    token_impl = extract_cpp_definition(
        text_format_source, "bool TextFormatter::FormatUtf8("
    )
    lookup_impl = extract_cpp_definition(
        string_table_source, "bool StringTable::LookupUtf8("
    )
    rock_enum = extract_cpp_definition(map_source, "enum eRockVariant") + ";"
    map_helpers = "\n".join(
        extract_cpp_definition(map_source, marker)
        for marker in (
            "static bool CanUseMapFeatureUtf8(",
            "static bool TrySetMapFeatureUtf8Literal(",
            "static bool TrySetMapFeatureUtf8Tokens(",
        )
    )
    describe = extract_cpp_definition(
        map_source,
        "int DescribeMapFeature(eMapFeature defaultFeature, int xPosLo, int yPosLo, eMapQuestType mapQuestType)",
    )

    translation_rows = cpp_map_rows(translations)
    values_utf8 = {
        token: [value.encode("cp1251").decode("cp1251") for value in token_values(token)]
        for token in ("TREASURE", "ROCK", "RELATIVE", "LOSTCITY", "TEMPLE")
    }
    cpp_expected = {
        "__CITY_NAME_UTF8__": "Сан-Хуан",
        "__TOP_PIRATE_UTF8__": translations[top_pirate_source_hash].replace(
            "@TOP10__MALE0", "Морган"),
        "__CITY_NAME_CP1251__": cpp_bytes("Сан-Хуан", "cp1251"),
        "__TOP_PIRATE_CP1251__": cpp_bytes("Морган", "cp1251"),
        "__TREASURE_ROCK_UTF8__": values_utf8["TREASURE"][treasure_index] + " " +
                                    values_utf8["ROCK"][secondary_index],
        "__LOST_RELATIVE_UTF8__": "Lost " + values_utf8["RELATIVE"][relative_index] + "!",
        "__LOST_CITY_UTF8__": "Lost City of the " +
                              values_utf8["LOSTCITY"][lost_city_index] + "!",
        "__TREASURE_TEMPLE_UTF8__": values_utf8["TREASURE"][treasure_index] + " " +
                                     values_utf8["TEMPLE"][secondary_index],
        "__MONTALBAN_UTF8__": translations[literal_hashes["Montalban's Hideout"]],
        "__INCA_TEMPLE_UTF8__": translations[literal_hashes["Inca Temple"]],
        "__DESERTED_CABIN_UTF8__": translations[literal_hashes["Deserted Cabin"]],
        "__GEYSER_UTF8__": translations[literal_hashes["Geyser"]],
        "__DEAD_TREE_UTF8__": translations[literal_hashes["Dead Tree"]],
        "__TWO_DEAD_TREES_UTF8__": translations[literal_hashes["2 Dead Trees"]],
        "__THREE_DEAD_TREES_UTF8__": translations[literal_hashes["3 Dead Trees"]],
        "__ARCH_ROCK_UTF8__": translations[literal_hashes["Arch rock"]],
        "__PALM_TREE_UTF8__": translations[literal_hashes["Palm Tree"]],
        "__TWO_PALM_TREES_UTF8__": translations[literal_hashes["2 Palm Trees"]],
        "__THREE_PALM_TREES_UTF8__": translations[literal_hashes["3 Palm Trees"]],
        "__STONE_HEAD_UTF8__": translations[literal_hashes["Stone Head"]],
        "__TOTEM_UTF8__": translations[literal_hashes["Indian Totem"]],
        "__RELATIVE_INDEX__": str(relative_index),
        "__LOSTCITY_INDEX__": str(lost_city_index),
        "__MONTALBAN_HASH__": "0x" + literal_hashes["Montalban's Hideout"],
    }
    for key, value in list(cpp_expected.items()):
        if key.endswith("_CP1251__"):
            continue
        if key.endswith("_UTF8__") or key == "__TREASURE_ROCK_UTF8__":
            cpp_expected[key] = cpp_bytes(value)

    harness = HARNESS_TEMPLATE
    replacements = {
        "__STRINGTABLE_LOOKUP__": lookup_impl,
        "__FORMAT_UTF8_LITERAL__": literal_impl,
        "__FORMAT_UTF8_TOKENS__": token_impl,
        "__ROCK_VARIANT_ENUM__": rock_enum,
        "__MAP_FEATURE_UTF8_HELPERS__": declarations + "\n" + map_helpers,
        "__DESCRIBE_MAP_FEATURE__": describe,
        "__TOKEN_SETUP__": token_setup,
        "__CATALOGUE_ROWS__": translation_rows,
        **cpp_expected,
    }
    for marker, value in replacements.items():
        harness = harness.replace(marker, value)
    if re.search(r"__[A-Z][A-Z0-9_]*__", harness):
        raise AssertionError("unreplaced MapFeatures test harness placeholder")
    return harness, translations


def source_contract() -> None:
    source = MAP_FEATURES.read_text(encoding="utf-8")
    body = extract_cpp_definition(
        source,
        "int DescribeMapFeature(eMapFeature defaultFeature, int xPosLo, int yPosLo, eMapQuestType mapQuestType)",
    )
    require(body.count("g_textFormatter.SetText(") == 22,
            "all 22 exact legacy SetText operations must remain as fallback operations")
    require(body.count("TrySetMapFeatureUtf8Literal(") == 16,
            "all 16 token-free source operations must use literal UTF-8 formatting")
    require(body.count("TrySetMapFeatureUtf8Tokens(") == 6,
            "all six tokenized source operations must use typed UTF-8 formatting")
    require("variant = (xPosLo * 33 + yPosLo * 47) % 1000" in body,
            "the original coordinate-derived variant formula changed")
    require("yPosLo % 3" in body and body.count("yPosLo % 3") == 2,
            "tree variant selection must remain based on yPosLo % 3")
    require("GetCityAtPosition(xPosLo, yPosLo)" in body,
            "city selection must retain the original coordinate lookup")
    require(re.search(
                r"Utf8FormatArgument::ListIndex\s*\(\s*static_cast<std::size_t>\s*"
                r"\(\s*g_player\.nRelativesFound\s*\)\s*\)", body) is not None,
            "RELATIVE must use the original player list index as a typed list argument")
    require(re.search(
                r"Utf8FormatArgument::ListIndex\s*\(\s*static_cast<std::size_t>\s*"
                r"\(\s*g_player\.nLostCitiesFound\s*\)\s*\)", body) is not None,
            "LOSTCITY must use the original player list index as a typed list argument")
    require("Utf8FormatName::TryCreate(cityName)" in body and
            "Utf8FormatName::TryCreate(topPirateName)" in body,
            "CITYNAME and TOP10 must use validated NameRecord conversion")
    require("Utf8FormatArgument::Number(g_player.nRelativesFound)" not in body and
            "Utf8FormatArgument::Number(g_player.nLostCitiesFound)" not in body,
            "the list-index arguments must not be mistyped as numbers")
    literal_calls = re.findall(r'TrySetMapFeatureUtf8Literal\("([^"]+)"\)', body)
    require(len(literal_calls) == 16 and all("@" not in value for value in literal_calls),
            "FormatUtf8Literal must only receive token-free ASCII literals")
    for variant, label in (
        ("RV_ArchRock", "Arch rock"),
        ("RV_ArchRock2", "Arch rock"),
        ("RV_HorseshoeRock", "Horseshoe rock"),
        ("RV_StoneHead", "Stone Head"),
        ("RV_DesertedCabin", "Deserted cabin"),
    ):
        require(f"case {variant}:" in body and f'TrySetMapFeatureUtf8Literal("{label}")' in body,
                f"the existing {variant} label mapping changed")
    require("return MFI_Tree;" in body and "return MFI_Rock;" in body,
            "fallback and rock icon mappings changed")


class MapFeaturesUtf8MigrationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        source_contract()
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            raise unittest.SkipTest("a C++23 compiler is required")

        harness, _ = build_harness()
        cls.temp = tempfile.TemporaryDirectory(prefix="map-features-utf8-")
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        stub_root = directory / "stubs"
        stubs = {
            "NiTArray.h": r"""
#pragma once
#include <vector>
template <class T>
class NiTArray {
public:
    unsigned int GetSize() const { return static_cast<unsigned int>(values.size()); }
    const T& GetAt(unsigned int index) const { return values.at(index); }
    T& GetAt(unsigned int index) { return values.at(index); }
    unsigned int Add(const T& value) {
        values.push_back(value);
        return static_cast<unsigned int>(values.size() - 1);
    }
private:
    std::vector<T> values;
};
""",
            "core/String.h": r"""
#pragma once
#include <string>
#include <utility>
class String {
public:
    String() : storage(), m_chars(storage.c_str()) {}
    String(const char* value) : storage(value == nullptr ? "" : value), m_chars(storage.c_str()) {}
    String(const std::string& value) : storage(value), m_chars(storage.c_str()) {}
    String(const String& other) : storage(other.storage), m_chars(storage.c_str()) {}
    String(String&& other) noexcept : storage(std::move(other.storage)), m_chars(storage.c_str()) {
        other.Refresh();
    }
    String& operator=(const String& other) {
        if (this != &other) { storage = other.storage; Refresh(); }
        return *this;
    }
    String& operator=(String&& other) noexcept {
        if (this != &other) { storage = std::move(other.storage); Refresh(); other.Refresh(); }
        return *this;
    }
    int Length() const { return static_cast<int>(storage.size()); }
    std::string storage;
    const char* m_chars;
private:
    void Refresh() { m_chars = storage.c_str(); }
};
""",
            "game/GameTypes.h": r"""
#pragma once
#include "core/String.h"
enum { MAP_HEIGHT = 16 };
enum eMapQuestType {
    MQ_BuriedTreasure = 0,
    MQ_LostRelative = 1,
    MQ_LostCity = 2,
    MQ_MontalbansHideout = 3,
};
enum eMapFeature {
    MFE_None = 0,
    MFE_City = 12,
    MFE_NamedLandmark = 16,
    MFE_TreasureX = 17,
    MFE_TreasureTemple = 18,
    MFE_IncaTemple = 19,
    MFE_DesertedCabin1 = 20,
    MFE_DesertedCabin2 = 21,
    MFE_Geyser = 22,
    MFE_DeadTrees = 23,
    MFE_ArchRock = 24,
    MFE_PalmTrees = 25,
    MFE_StoneHead = 26,
    MFE_TotemPole = 27,
};
struct NameRecord {
    int gender = 0;
    int plural = 0;
    String text;
};
struct PlayerData {
    int nRelativesFound = 0;
    int nLostCitiesFound = 0;
};
struct MapQuest {
    int topPirate = 0;
};
""",
            "core/StringTable.h": r"""
#pragma once
#include <string>
#include <unordered_map>
#include "core/Utf8Text.h"
class StringTable {
public:
    bool m_isUtf8Catalogue = true;
    std::unordered_map<unsigned int, std::string> m_utf8Translations;
    bool IsUtf8Catalogue() const { return m_isUtf8Catalogue; }
    bool LookupUtf8(unsigned int keyHash, Utf8Text* output);
};
""",
        }
        for relative, content in stubs.items():
            path = stub_root / relative
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding="utf-8")

        driver = directory / "map_features_utf8.cpp"
        cls.executable = directory / "map-features-utf8"
        driver.write_text(harness, encoding="utf-8")
        command = [
            compiler,
            "-std=c++23",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-Wno-unused-parameter",
            "-Wno-unused-variable",
            "-DPIRATES_MODERN",
            "-DPIRATES_LINUX",
            "-DPIRATES_LEGACY_CODEPAGE=1251",
            "-D__cdecl=",
            "-I", str(stub_root),
            "-I", str(ROOT / "src"),
            str(driver),
            str(ROOT / "src/core/Utf8.cpp"),
            str(ROOT / "src/core/Utf8Text.cpp"),
            str(ROOT / "src/core/Utf8FormatName.cpp"),
            "-o", str(cls.executable),
        ]
        build = subprocess.run(command, capture_output=True, text=True, timeout=180)
        if build.returncode:
            raise AssertionError("production MapFeatures/formatter harness failed to compile:\n" + build.stderr)

    def test_production_describe_map_feature_and_formatter(self):
        run = subprocess.run([str(self.executable)], capture_output=True, text=True, timeout=60)
        if run.returncode:
            raise AssertionError("production MapFeatures UTF-8 scenarios failed:\n" + run.stdout + run.stderr)
        self.assertIn("ok:", run.stdout)

    def test_source_scope_and_all_twenty_two_operation_fallbacks(self):
        source_contract()


if __name__ == "__main__":
    unittest.main()
