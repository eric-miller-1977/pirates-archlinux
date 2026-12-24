// Production-linked UTF-8 name lifecycle harness.
// Real lifecycle/game/save/name-table implementations are linked from src/.
// Only file/asset, formatter UI, renderer/audio and SDL boundaries are stubbed.
#include "core/FileStream.h"
#include "core/Remarks.h"
#include "core/TextFile.h"
#include "core/TextFormat.h"
#include "core/Utf8NamesCodec.h"
#include "core/Utf8TextFile.h"
#include "game/Challenge.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "game/NameTables.h"
#include "game/P64XSaveExtension.h"
#include "game/SaveGame.h"
#include "game/ShipSpawn.h"
#include "game/Utf8Names.h"
#include "platform/CrashHandler.h"
#include "platform/SdlHost.h"
#include "render/Wake.h"
#include "ui/MessageBox.h"

#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
std::vector<std::uint8_t> disk;
std::size_t filePosition = 0;
bool fileExists = false;
std::string cityVersion = "1";

void Require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

std::string CityFixture() {
    std::string out = "#CITY_NAMES\n";
    for (int i = 0; i < 47; ++i)
        out += "City_" + cityVersion + "_" + std::to_string(i) + ", MS\n";
    return out;
}

std::string ShipFixture() {
    static const char* headers[] = {
        "#SPANISH MERCHANT SHIPS", "#SPANISH WARSHIPS", "#SPANISH PIRATES",
        "#ENGLISH MERCHANT SHIPS", "#ENGLISH WARSHIPS", "#ENGLISH PIRATES",
        "#FRENCH MERCHANT SHIPS", "#FRENCH WARSHIPS", "#FRENCH PIRATES",
        "#DUTCH MERCHANT SHIPS", "#DUTCH WARSHIPS", "#DUTCH PIRATES",
        "#PIRATE MERCHANT SHIPS", "#PIRATE WARSHIPS", "#PIRATE PIRATES",
        "#END ENGLISH SHIP NAMES"
    };
    static const int counts[] = {40,40,40,43,43,43,40,40,40,40,40,40,43,43,43,0};
    std::string out;
    for (int section = 0; section < 16; ++section) {
        out += headers[section];
        out += '\n';
        for (int i = 0; i < counts[section]; ++i)
            out += "ShipName_" + std::to_string(section) + "_" + std::to_string(i) + ", MS\n";
    }
    return out;
}

std::string LocationFixture() {
    static const char* headers[] = {
        "#SPANISH VILLAGE NAMES", "#ENGLISH VILLAGE NAMES", "#FRENCH VILLAGE NAMES",
        "#DUTCH VILLAGE NAMES", "#PIRATE HAVEN NAMES", "#INDIAN VILLAGE NAMES",
        "#MISSION NAMES", "#END INDIAN VILLAGE NAMES"
    };
    std::string out;
    for (int section = 0; section < 8; ++section) {
        out += headers[section];
        out += '\n';
        for (int i = 0; i < (section == 7 ? 0 : 20); ++i)
            out += "Location_" + std::to_string(section) + "_" + std::to_string(i) + ", FS\n";
    }
    return out;
}

std::string PirateFixture() {
    static const char* headers[] = {
        "#TOP10", "#SPANISH_PIRATES", "#ENGLISH_PIRATES", "#FRENCH_PIRATES",
        "#DUTCH_PIRATES", "#EVILNAME", "#NPCNAME"
    };
    static const int counts[] = {10,16,16,16,16,3,5};
    std::string out;
    for (int section = 0; section < 7; ++section) {
        out += headers[section];
        out += '\n';
        for (int i = 0; i < counts[section]; ++i)
            out += "Pirate_" + std::to_string(section) + "_" + std::to_string(i) + '\n';
    }
    return out;
}

std::string Fixture(const char* path) {
    if (!path) return {};
    if (std::strcmp(path, "CityNames_UTF8_ENU.txt") == 0) return CityFixture();
    if (std::strcmp(path, "ShipNames_UTF8_ENU.txt") == 0) return ShipFixture();
    if (std::strcmp(path, "Location_Names_UTF8_ENU.txt") == 0) return LocationFixture();
    if (std::strcmp(path, "PirateNames_UTF8_ENU.txt") == 0) return PirateFixture();
    return {};
}

using Names = Utf8NamesCodec::Names;

Names MakeNames(const std::string& prefix) {
    Names out;
    out.playerName = prefix + " captain Ё 🌊";
    for (std::size_t i = 0; i < out.cityNames.size(); ++i)
        out.cityNames[i] = prefix + " город " + std::to_string(i) + " 🏝️";
    for (std::size_t i = 0; i < out.playerShipNames.size(); ++i)
        out.playerShipNames[i] = prefix + " корабль " + std::to_string(i) + " ⛵";
    return out;
}

bool EqualNames(const Names& a, const Names& b) {
    return a.playerName == b.playerName &&
           a.cityNames == b.cityNames &&
           a.playerShipNames == b.playerShipNames;
}

std::uint32_t ReadU32(const std::vector<std::uint8_t>& bytes, std::size_t at) {
    Require(at <= bytes.size() && bytes.size() - at >= 4, "truncated saved-file integer");
    return static_cast<std::uint32_t>(bytes[at]) |
           (static_cast<std::uint32_t>(bytes[at + 1]) << 8) |
           (static_cast<std::uint32_t>(bytes[at + 2]) << 16) |
           (static_cast<std::uint32_t>(bytes[at + 3]) << 24);
}

struct Tag4 {
    std::size_t extension = 0;
    std::size_t payload = 0;
    std::size_t size = 0;
};

Tag4 FindTag4(const std::vector<std::uint8_t>& bytes) {
    std::size_t magic = bytes.size();
    for (std::size_t i = 0; i + 4 <= bytes.size(); ++i) {
        if (ReadU32(bytes, i) == P64XSaveExtension::MAGIC) { magic = i; break; }
    }
    Require(magic != bytes.size(), "P64X extension missing from production save");
    std::size_t cursor = magic + 4;
    while (cursor + 8 <= bytes.size()) {
        const std::uint32_t tag = ReadU32(bytes, cursor);
        const std::uint32_t size = ReadU32(bytes, cursor + 4);
        cursor += 8;
        Require(size <= bytes.size() - cursor, "P64X chunk exceeds saved file");
        if (tag == P64XSaveExtension::TAG_UTF8_NAMES) return {magic, cursor, size};
        if (tag == P64XSaveExtension::TAG_END) break;
        cursor += size;
    }
    throw std::runtime_error("tag 4 missing from production save");
}

std::vector<std::uint8_t> Tag4Payload(const std::vector<std::uint8_t>& bytes) {
    const Tag4 tag = FindTag4(bytes);
    return {bytes.begin() + static_cast<std::ptrdiff_t>(tag.payload),
            bytes.begin() + static_cast<std::ptrdiff_t>(tag.payload + tag.size)};
}

void SetRecord(NameRecord& record, const std::string& text, int gender, int plural) {
    record.text = text.c_str();
    record.gender = gender;
    record.plural = plural;
}

void SetLegacyMirrors() {
    SetRecord(g_playerName, "Captain legacy", NG_MALE, 0);
    for (std::size_t i = 0; i < CITY_COUNT; ++i)
        SetRecord(g_cityNames[i], "LegacyCity" + std::to_string(i), static_cast<int>(i % 3), i % 2);
    for (std::size_t i = 0; i < FLEET_SIZE; ++i)
        SetRecord(g_playerShipNames[i], "LegacyShip" + std::to_string(i),
                  static_cast<int>((i + 1) % 3), i % 2);
}

void InstallNames(const Names& names) {
    SetLegacyMirrors();
    Require(SetUtf8Names(names), "production SetUtf8Names rejected valid 137-name data");
}

void PrepareFleet() {
    for (int i = 0; i < FLEET_SIZE; ++i) {
        g_ships[i] = Ship{};
        g_ships[i].type = ST_None;
        SetRecord(g_playerShipNames[i], "FleetLegacy" + std::to_string(i), i % 3, i % 2);
    }
    g_player.nShips = 0;
}

void TestQuickStartInitializationOrder() {
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    cityVersion = "quick";
    Require(LoadShipNames(), "production LoadShipNames failed");
    Require(LoadCityNames(), "production LoadCityNames failed");
    Require(LoadLocationNames(), "production LoadLocationNames failed");
    Require(LoadPirateNames(), "production LoadPirateNames failed");

    // QuickStart reaches lazy Ensure through this real final step of InitializeGameData.
    NamePlayerShipsRevenge();
    Require(EnsureUtf8NamesInitialized(), "QuickStart did not initialize UTF-8 names");
    for (std::size_t i = 0; i < CITY_COUNT; ++i) {
        const std::string expected = i < 47 ? "City_quick_" + std::to_string(i) : "";
        Require(GetUtf8Names().cityNames[i] == expected,
                "QuickStart UTF-8 city table differs from the published legacy table");
    }
    for (const auto& name : GetUtf8Names().playerShipNames)
        Require(name == "Revenge", "QuickStart failed to synchronize the default ship names");
}

void TestSignupResetAndReconciliation() {
    SetRecord(g_playerName, "Signup captain", NG_FEMALE, 0);
    Require(ResetUtf8NamesFromLegacy(), "production signup reset failed");
    const std::string before = GetUtf8Names().cityNames[0];

    cityVersion = "signup";
    Require(LoadCityNames(), "production signup city-table load failed");
    Require(std::strcmp(g_cityNames[0].text.m_chars, "City_signup_0") == 0,
            "production city publisher did not publish the new career");
    Require(GetUtf8Names().cityNames[0] == before,
            "signup timing characterization changed: reset did not precede the city load");

    // This is the real repair path invoked before persistence; do not change R3 behavior here.
    Require(ReconcileUtf8NamesWithLegacy(), "production signup reconciliation failed");
    if (GetUtf8Names().cityNames[0] != "City_signup_0") {
        throw std::runtime_error(
            "signup reconcile mismatch: before='" + before +
            "' legacy='" + std::string(g_cityNames[0].text.m_chars) +
            "' utf8='" + GetUtf8Names().cityNames[0] + "'");
    }
}

void TestCaptureRemoveAndSnapshots() {
    PrepareFleet();
    g_player.nShips = 2;
    g_ships[0].type = ST_Sloop;
    g_ships[1].type = ST_Brig;
    g_ships[20] = Ship{};
    g_ships[20].type = ST_Sloop;
    g_ships[20].nation = NAT_Dutch;
    g_ships[20].nameIndex = 5;

    Names names = GetUtf8Names();
    for (std::size_t i = 0; i < FLEET_SIZE; ++i)
        names.playerShipNames[i] = "Fleet UTF-8 " + std::to_string(i) + " 🌊";
    Require(SetUtf8Names(names), "could not seed UTF-8 fleet names");

    const int resourceIndex = (g_shipTypes[ST_Sloop].type + NAT_Dutch * 3) * 64 + 5;
    g_shipNames[resourceIndex].gender = NG_FEMALE;
    g_shipNames[resourceIndex].plural = 1;

    Require(CaptureShip(20), "production CaptureShip rejected an available fleet slot");
    Require(g_player.nShips == 3, "CaptureShip did not increment fleet count");
    const std::string captured = g_playerShipNames[2].text.m_chars;
    Require(captured == "ShipName_9_5", "CaptureShip did not use production GetShipName");
    Require(g_playerShipNames[2].gender == NG_FEMALE && g_playerShipNames[2].plural == 1,
            "CaptureShip lost resource gender/plural metadata");
    Require(GetUtf8Names().playerShipNames[2] == captured,
            "CaptureShip did not synchronize the UTF-8 store");

    RemoveShipFromFleet(1);
    Require(g_player.nShips == 2, "RemoveShipFromFleet did not decrement fleet count");
    Require(std::strcmp(g_playerShipNames[1].text.m_chars, captured.c_str()) == 0,
            "RemoveShipFromFleet did not move the captured legacy record");
    Require(g_playerShipNames[1].gender == NG_FEMALE && g_playerShipNames[1].plural == 1,
            "RemoveShipFromFleet lost legacy metadata");
    Require(GetUtf8Names().playerShipNames[1] == captured,
            "RemoveShipFromFleet did not move the UTF-8 name with the legacy record");
    Require(ReconcileUtf8NamesWithLegacy(), "snapshot reconciliation failed after fleet compaction");

    const std::string expectedLegacy[FLEET_SIZE] = {
        "FleetLegacy0", captured, "FleetLegacy3", "FleetLegacy4",
        "FleetLegacy5", "FleetLegacy6", "FleetLegacy7", "FleetLegacy7"
    };
    const std::string expectedUtf8[FLEET_SIZE] = {
        "Fleet UTF-8 0 🌊", captured, "Fleet UTF-8 3 🌊", "Fleet UTF-8 4 🌊",
        "Fleet UTF-8 5 🌊", "Fleet UTF-8 6 🌊", "Fleet UTF-8 7 🌊", "Fleet UTF-8 7 🌊"
    };
    const int expectedGender[FLEET_SIZE] = {
        NG_MALE, NG_FEMALE, NG_MALE, NG_FEMALE, NG_NEUTER, NG_MALE, NG_FEMALE, NG_FEMALE
    };
    const int expectedPlural[FLEET_SIZE] = {0, 1, 1, 0, 1, 0, 1, 1};
    for (int i = 0; i < FLEET_SIZE; ++i) {
        Require(std::strcmp(g_playerShipNames[i].text.m_chars, expectedLegacy[i].c_str()) == 0,
                "legacy ship-name slot differs after compaction and reconciliation");
        Require(GetUtf8Names().playerShipNames[static_cast<std::size_t>(i)] == expectedUtf8[i],
                "UTF-8 ship-name slot differs after compaction and reconciliation");
        Require(g_playerShipNames[i].gender == expectedGender[i] &&
                g_playerShipNames[i].plural == expectedPlural[i],
                "legacy gender/plural metadata differs after compaction and reconciliation");
    }
}

void TestMakeFlagshipPreservesUtf8AndLegacyMetadata() {
    PrepareFleet();
    g_player.nShips = 3;
    g_ships[0].type = ST_Sloop;
    g_ships[1].type = ST_Brig;
    g_ships[2].type = ST_Frigate;
    SetRecord(g_playerShipNames[0], "Old flagship legacy", NG_FEMALE, 1);
    SetRecord(g_playerShipNames[1], "Middle ship legacy", NG_MALE, 0);
    SetRecord(g_playerShipNames[2], "Promoted legacy", NG_NEUTER, 1);

    Names names = GetUtf8Names();
    names.playerShipNames[0] = "Old flagship UTF-8 🏴‍☠️";
    names.playerShipNames[1] = "Middle ship UTF-8";
    names.playerShipNames[2] = "Promoted UTF-8 🚢";
    Require(SetUtf8Names(names), "could not seed flagship UTF-8 names");

    MakeFlagship(2);
    Require(g_player.nShips == 3, "MakeFlagship changed fleet size");
    Require(GetUtf8PlayerShipName(0) == "Promoted UTF-8 🚢",
            "MakeFlagship lost the promoted ship's UTF-8 name");
    Require(std::strcmp(g_playerShipNames[0].text.m_chars, "Promoted legacy") == 0 &&
            g_playerShipNames[0].gender == NG_NEUTER && g_playerShipNames[0].plural == 1,
            "MakeFlagship did not preserve promoted legacy metadata");
    Require(GetUtf8PlayerShipName(1) == "Middle ship UTF-8" &&
            std::strcmp(g_playerShipNames[1].text.m_chars, "Middle ship legacy") == 0 &&
            g_playerShipNames[1].gender == NG_MALE && g_playerShipNames[1].plural == 0,
            "MakeFlagship changed the untouched middle-ship name or metadata");
    Require(GetUtf8PlayerShipName(2) == "Old flagship UTF-8 🏴‍☠️",
            "MakeFlagship lost the old flagship's UTF-8 name");
    Require(std::strcmp(g_playerShipNames[2].text.m_chars, "Old flagship legacy") == 0 &&
            g_playerShipNames[2].gender == NG_FEMALE && g_playerShipNames[2].plural == 1,
            "MakeFlagship did not preserve old-flagship legacy metadata");
    Require(ReconcileUtf8NamesWithLegacy(), "flagship snapshot reconciliation failed");
    Require(GetUtf8PlayerShipName(0) == "Promoted UTF-8 🚢" &&
            GetUtf8PlayerShipName(2) == "Old flagship UTF-8 🏴‍☠️",
            "reconciliation changed flagship UTF-8 names");
}

void TestSaveLoadSaveLoadAll137Names() {
    const Names expected = MakeNames("roundtrip");
    InstallNames(expected);
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_playerXPosLo = 1;
    g_playerYPosLo = 2;
    g_cityStats[0].xPosLo = 10;
    g_cityStats[0].yPosLo = 20;
    g_eraStartYear = 1660;
    g_distFromLandMap[200 * MAP_HEIGHT + 200] = 1;

    char saveName[] = "utf8-name-lifecycle.pirates_savegame";
    Require(SaveGame(saveName, nullptr, false), "first production SaveGame failed");
    const auto firstFile = disk;
    const auto firstPayload = Tag4Payload(firstFile);
    Names decoded;
    Require(Utf8NamesCodec::Decode(firstPayload, decoded) == Utf8NamesCodec::Result::Success,
            "tag-4 payload in first production save is invalid");
    Require(EqualNames(decoded, expected), "first production save changed one or more of 137 names");

    Require(SetUtf8Names(MakeNames("different session")), "could not seed different names before load");
    int x = 0, y = 0;
    Require(LoadSavedGame(&x, saveName, 0, false, &y), "first production LoadSavedGame failed");
    Require(EqualNames(GetUtf8Names(), expected), "first load did not restore all 137 names");

    Require(SaveGame(saveName, nullptr, false), "second production SaveGame failed");
    const auto secondPayload = Tag4Payload(disk);
    Require(secondPayload == firstPayload, "Save → Load → Save changed tag-4 payload bytes");
    Require(LoadSavedGame(&x, saveName, 0, false, &y), "second production LoadSavedGame failed");
    Require(EqualNames(GetUtf8Names(), expected), "second load did not restore all 137 names");
}

void TestFailedPreparationDoesNotTruncateFile() {
    const auto before = disk;
    const std::string oversized(1025, 'A');
    g_cityNames[0].text = oversized.c_str();
    char saveName[] = "utf8-name-lifecycle.pirates_savegame";
    Require(!SaveGame(saveName, nullptr, false),
            "SaveGame accepted a legacy name not representable in CP1251");
    Require(disk == before, "failed preparation truncated or modified the existing save");
    SetRecord(g_cityNames[0], "LegacyCity0", NG_MALE, 0);
    Require(ReconcileUtf8NamesWithLegacy(), "could not restore legacy city test data");
}

void TestFailedResetDoesNotLeakPreviousCareerNames() {
    InstallNames(MakeNames("previous-career"));
    char saveName[] = "utf8-name-lifecycle.pirates_savegame";
    Require(SaveGame(saveName, nullptr, false), "could not create previous-career save");

    // Make the legacy captain field exceed the production 1024-byte name limit,
    // preserving the rest of the save header and all legacy core bytes.
    const std::uint32_t oldDescriptionLength = ReadU32(disk, 0);
    Require(4u + oldDescriptionLength <= disk.size(), "invalid saved description length");
    const std::string oldDescription(
        disk.begin() + 4, disk.begin() + 4 + oldDescriptionLength);
    const std::size_t separator = oldDescription.find('|');
    Require(separator != std::string::npos, "saved description has no captain separator");
    const std::string oversizedCaptain(1025, 'X');
    const std::string newDescription = oversizedCaptain + oldDescription.substr(separator);
    std::vector<std::uint8_t> rebuilt;
    const std::uint32_t newDescriptionLength = static_cast<std::uint32_t>(newDescription.size());
    for (int i = 0; i < 4; ++i)
        rebuilt.push_back(static_cast<std::uint8_t>((newDescriptionLength >> (i * 8)) & 0xFFu));
    rebuilt.insert(rebuilt.end(), newDescription.begin(), newDescription.end());
    rebuilt.insert(rebuilt.end(), disk.begin() + 4 + oldDescriptionLength, disk.end());
    disk.swap(rebuilt);
    const Tag4 extension = FindTag4(disk);
    disk.resize(extension.extension); // legacy core only: no tag 4
    const auto failedLoadFile = disk;

    Require(SetUtf8Names(MakeNames("stale-in-memory-career")),
            "could not seed stale in-memory names before failed reset");
    int x = 0, y = 0;
    Require(LoadSavedGame(&x, saveName, 0, false, &y),
            "legacy-only load did not follow LoadSavedGame's existing contract");
    Require(!EnsureUtf8NamesInitialized(),
            "failed legacy reset unexpectedly left the UTF-8 store initialized");
    const Names& after = GetUtf8Names();
    Require(after.playerName.empty() &&
            std::all_of(after.cityNames.begin(), after.cityNames.end(),
                        [](const std::string& value) { return value.empty(); }) &&
            std::all_of(after.playerShipNames.begin(), after.playerShipNames.end(),
                        [](const std::string& value) { return value.empty(); }),
            "failed reset retained UTF-8 names from the previous career");

    Require(!SaveGame(saveName, nullptr, false),
            "save after failed reset unexpectedly serialized previous-career names");
    Require(disk == failedLoadFile, "refused post-reset save modified the legacy-only save file");
}
} // namespace

// Minimal globals needed by the retained production function sections.
FileStream g_stream;
NameRecord g_playerName, g_sTmpShipName;
NameRecord g_topPirateNames[TOP_PIRATE_COUNT], g_evilNames[3], g_criminalNames[5];
NameRecord g_shipNames[960], g_playerShipNames[FLEET_SIZE], g_cityNames[CITY_COUNT];
NameRecord g_locationNames[7 * 20], g_nationalPirateNames[16][4];
PiratesTextFormatter g_textFormatter;
Ship g_ships[SHIP_COUNT];
ShipType g_shipTypes[SHIP_TYPE_COUNT];
PlayerData g_player;
CityStats g_cityStats[CITY_COUNT];
City g_cities[CITY_COUNT];
LogEntry g_eventLog[EVENT_LOG_CAPACITY];
int g_cityLastShipTicks[CITY_COUNT];
eWarPeace g_warPeace[NATION_SLOTS * NATION_SLOTS];
Mission g_missions[MISSION_COUNT];
DeliveryMission g_deliveryMissions[DELIVERY_MISSION_COUNT];
int g_logEventCount;
short g_heightMap[MAP_CELL_COUNT];
char g_featureMap[MAP_CELL_COUNT];
MapQuest g_mapQuests[MQ_MontalbansHideout + 1];
unsigned char g_mapFlags[MAP_CELL_COUNT];
LandmarkRecord g_oldEventLog[OLD_EVENT_LOG_SIZE];
int g_treasureShipCity, g_treasureShipCityIndex;
TopPirate g_topPirates[TOP_PIRATE_COUNT];
VillainQuest g_villainQuests[VILLAIN_QUEST_COUNT];
int g_hintFlags, g_unusedSavedValue, g_eraStartYear = 1660;
CityLocation g_cityLocations[CITY_COUNT];
signed char g_landCountMap[MAP_CELL_COUNT];
LandingParty g_landingParty;
double g_currentScaledInputLogTimeSecs;
int g_inputLogTimerCounter;
ePlayerSkill g_playerSkill;
OldPlayerData g_oldPlayer;
int g_bLoadingSave, g_difficulty, g_lastCityVisited, g_sailingFrameCount, g_elapsedGameTicks;
unsigned int g_gameFlags;
int g_playerXPosLo, g_playerYPosLo, g_hudWidth = 1280, g_hudHeight = 800;
short g_clickRegionCount;
signed char g_distFromLandMap[MAP_CELL_COUNT];
char g_bQuitting;
unsigned short g_shipWakeAges[SHIP_COUNT];
ShipWake* g_shipWakes[SHIP_WAKE_COUNT];
HCURSOR g_hWaitCursor;
char g_strBuffer[4096];
bool g_bIronManCareer, g_bIronManResolving;
char g_ironManSaveName[IRON_MAN_SAVE_NAME_SIZE];
IronManFight g_ironManFight;
String g_emptyString, g_numberText;
int g_daysPerMonth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
int g_elapsedYears;
int g_locationNamesUsed[7];
int g_bOutputRemarks;
unsigned __int64 g_remarkLevels;
const char* g_mainRemarkGroup = "MAIN";

// In-memory file boundary; real SaveGame and P64X code drive this stream.
int FileStream::OpenWide(const wchar_t*, eFileMode, eFileFlags, int) { return FR_OpenFailed; }
int FileStream::Open(const char* path, eFileMode mode, eFileFlags, int) {
    if (path == nullptr) return FR_OpenFailed;
    if (mode == FM_Write) { disk.clear(); fileExists = true; }
    else if (mode == FM_Read && !fileExists) return FR_OpenFailed;
    filePosition = 0;
    m_mode = mode;
    m_handle = reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(1));
    m_length = static_cast<DWORD>(disk.size());
    m_path = path;
    return FR_Ok;
}
int FileStream::Close() {
    m_handle = nullptr;
    m_length = static_cast<DWORD>(disk.size());
    return FR_Ok;
}
void FileStream::SetLength(DWORD length) {
    disk.resize(length);
    m_length = length;
    if (filePosition > length) filePosition = length;
}
DWORD FileStream::Seek(LONG distance, DWORD method) {
    long long next = static_cast<long long>(filePosition);
    if (method == FILE_BEGIN) next = distance;
    else if (method == FILE_CURRENT) next += distance;
    else if (method == FILE_END) next = static_cast<long long>(disk.size()) + distance;
    if (next < 0) next = 0;
    if (next > static_cast<long long>(disk.size())) next = static_cast<long long>(disk.size());
    filePosition = static_cast<std::size_t>(next);
    return static_cast<DWORD>(filePosition);
}
DWORD FileStream::Read(void* destination, DWORD count) {
    if (destination == nullptr || filePosition > disk.size()) return 0;
    const std::size_t amount = std::min<std::size_t>(count, disk.size() - filePosition);
    if (amount) std::memcpy(destination, disk.data() + filePosition, amount);
    filePosition += amount;
    return static_cast<DWORD>(amount);
}
DWORD FileStream::Write(const void* source, DWORD count) {
    if (source == nullptr || (m_mode & FM_Write) == 0) return 0;
    if (filePosition + count > disk.size()) disk.resize(filePosition + count);
    if (count) std::memcpy(disk.data() + filePosition, source, count);
    filePosition += count;
    m_length = static_cast<DWORD>(disk.size());
    return count;
}

// Asset/text streams are external byte-source boundaries; the Modern Russian reader uses the fixture callback.
int AssetStream::OpenWide(const wchar_t*, eFileMode, eFileFlags, int) { return FR_OpenFailed; }
int AssetStream::Open(const char*, eFileMode, eFileFlags, int) { return FR_OpenFailed; }
int AssetStream::Close() { return FileStream::Close(); }
DWORD AssetStream::GetLength() { return m_length; }
bool AssetStream::IsOpen() { return FileStream::IsOpen(); }
DWORD AssetStream::Seek(LONG d, DWORD m) { return FileStream::Seek(d, m); }
DWORD AssetStream::Read(void* p, DWORD n) { return FileStream::Read(p, n); }
TextFileStream::~TextFileStream() {}
int TextFileStream::Close() { return AssetStream::Close(); }
DWORD TextFileStream::GetLength() { return 0; }
DWORD TextFileStream::Seek(LONG, DWORD) { return 0; }
DWORD TextFileStream::Read(void*, DWORD) { return 0; }
DWORD TextFileStream::Write(const void*, DWORD) { return 0; }
void TextFileStream::DetectEncoding() {}
void TextFileStream::LoadText() {}
int TextFileStream::ReadLineNarrow(String*) { return 0; }
int TextFileStream::ReadLine(String*) { return 0; }
int TextFileStream::ReadLineWide(WideString*) { return 0; }
int TextFileStream::WriteLine(String*) { return 0; }
int TextFileStream::WriteNarrowLine(String*) { return 0; }
int TextFileStream::WriteWideLine(WideString*) { return 0; }
bool TextFileStream::ReadCharNarrow(char*) { return false; }
bool TextFileStream::ReadChar(char*) { return false; }
bool TextFileStream::ReadWideChar(wchar_t*) { return false; }
void TextFileStream::UnreadChar(char) {}

// The asset reader's disk/archive boundary; production UTF-8 validation and table parsing remain active.
bool ReadUtf8TextAssetWithDiagnostics(const char* path, Utf8Text& output, const char** failureStage) {
    if (failureStage) *failureStage = "UTF-8 validation";
    const std::string bytes = Fixture(path);
    if (bytes.empty()) return false;
    const bool ok = Utf8Text::TryCreate(bytes, output);
    if (ok && failureStage) *failureStage = "";
    return ok;
}
bool ReadUtf8TextAsset(const char* path, Utf8Text& output) {
    return ReadUtf8TextAssetWithDiagnostics(path, output, nullptr);
}

// Only formatter/UI presentation is stubbed. Lifecycle wrappers and game/save code are production-linked.
TextFormatter::TextFormatter() {
    m_language = LANGUAGE_ENGLISH_US;
    m_stringTable = nullptr;
    m_outputSize = 0;
    m_output = nullptr;
    m_tokenPrefix = '@';
}
TextFormatter::~TextFormatter() {}
String TextFormatter::GetLanguageCode() { return String("_ENU"); }
void TextFormatter::GetStringTableName(int, String* name) { if (name) name->Clear(); }
void TextFormatter::SelectDefaultLanguage(bool) {}
String PiratesTextFormatter::GetLanguageCode() { return String("_ENU"); }
void PiratesTextFormatter::GetStringTableName(int language, String* name) {
    if (name) { if (language == LANGUAGE_ENGLISH_US) name->Clear(); else *name = "_ENU"; }
}
void PiratesTextFormatter::SelectDefaultLanguage(bool) {}
void PiratesTextFormatter::OnTextFormatted(String*) {}
char* TextFormatter::SetTextArgs(const char* format, ...) {
    g_strBuffer[0] = '\0';
    va_list args;
    va_start(args, format);
    if (format && std::strcmp(format, "@PCNAME|") == 0) {
        const NameRecord* name = va_arg(args, const NameRecord*);
        if (name) {
            const std::size_t n = std::min<std::size_t>(
                static_cast<std::size_t>(std::max(0, name->text.Length())), sizeof(g_strBuffer) - 2);
            std::memcpy(g_strBuffer, name->text.m_chars, n);
            g_strBuffer[n] = '|';
            g_strBuffer[n + 1] = '\0';
        }
    } else if (format) {
        const std::size_t n = std::min<std::size_t>(std::strlen(format), sizeof(g_strBuffer) - 1);
        std::memcpy(g_strBuffer, format, n);
        g_strBuffer[n] = '\0';
    }
    va_end(args);
    return g_strBuffer;
}
char* TextFormatter::AppendTextArgs(const char* format, ...) {
    if (format) {
        const std::size_t used = std::strlen(g_strBuffer);
        if (used < sizeof(g_strBuffer) - 1) {
            const std::size_t n = std::min<std::size_t>(
                std::strlen(format), sizeof(g_strBuffer) - used - 1);
            std::memcpy(g_strBuffer + used, format, n);
            g_strBuffer[used + n] = '\0';
        }
    }
    return g_strBuffer;
}
void ParseNameRecord(const String* line, NameRecord* name) {
    if (line && name) name->text = line->m_chars;
}

// Non-name UI/world queries are stub boundaries for the production save calls.
bool DoesPathExist(const char*) { return fileExists; }
String GetUserGameDirectory() { return String(); }
int GetClosestCity(int, int, int, int, int) { return 0; }
void ResetInputLogTime(double) {}
void ShowTransientPopupMessage() {}
int ShowMessageBox(int, int, const char*, unsigned int, unsigned int, MessageBoxSceneFn,
                   MessageBoxFrameFn, int, bool, bool) { return 0; }
int WordWrap(int, int) { return 0; }
void InitializeMinDistFromCoastMap() {}
void QueuePlaySound2D(int, int, int, int, Sound2D**, float, int) {}
ShipWake::~ShipWake() {}
HCURSOR SdlLoadCursor(LPCSTR) { return nullptr; }
HCURSOR SdlSetCursor(HCURSOR cursor) { return cursor; }
HCURSOR SdlGetCursor() { return nullptr; }
void NoteBusyForHangWatchdog(int) {}
void OutputRemarkToDebugger(const char*, int) {}
void OutputDebugStringF(const char*, ...) {}

int main() {
    try {
        for (int i = 0; i < SHIP_TYPE_COUNT; ++i) g_shipTypes[i].type = SR_Merchant;
        TestQuickStartInitializationOrder();
        TestSignupResetAndReconciliation();
        TestCaptureRemoveAndSnapshots();
        TestMakeFlagshipPreservesUtf8AndLegacyMetadata();
        TestSaveLoadSaveLoadAll137Names();
        TestFailedPreparationDoesNotTruncateFile();
        TestFailedResetDoesNotLeakPreviousCareerNames();
        std::puts("production-linked UTF-8 name lifecycle tests passed");
        return 0;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "production-linked UTF-8 name lifecycle failure: %s\n", e.what());
        return 1;
    }
}
