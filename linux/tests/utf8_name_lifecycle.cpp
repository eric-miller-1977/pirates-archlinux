#include "utf8_name_lifecycle_support.h"

namespace LifecycleTest {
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
    for (std::size_t i = 0; i < CITY_COUNT; ++i) {
        const std::string expected = i < 47 ? "City_signup_" + std::to_string(i) : "";
        const std::string actual = GetUtf8Names().cityNames[i];
        if (actual != expected) {
            throw std::runtime_error(
                "signup reconcile mismatch at city " + std::to_string(i) +
                ": before='" + before +
                "' legacy='" + std::string(g_cityNames[i].text.m_chars) +
                "' utf8='" + actual + "'");
        }
    }
}

void TestCaptureRemoveAndSnapshots() {
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    Require(LoadShipNames(), "production LoadShipNames failed before fleet capture");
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
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    Require(LoadShipNames(), "production LoadShipNames failed before flagship promotion");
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
    InstallNames(MakeNames("preexisting-file"));
    char saveName[] = "utf8-name-lifecycle.pirates_savegame";
    Require(SaveGame(saveName, nullptr, false),
            "could not create the existing save before rejected preparation");
    const auto before = disk;
    const std::string oversized(1025, 'A');
    g_cityNames[0].text = oversized.c_str();
    Require(!SaveGame(saveName, nullptr, false),
            "SaveGame accepted a legacy name longer than the 1024-byte name limit");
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
} // namespace LifecycleTest

int main(int argc, char** argv) {
    using TestFunction = void (*)();
    struct TestCase {
        const char* name;
        TestFunction run;
    };
    static const TestCase tests[] = {
        {"quick_start", LifecycleTest::TestQuickStartInitializationOrder},
        {"signup_reconciliation", LifecycleTest::TestSignupResetAndReconciliation},
        {"fleet_capture_remove", LifecycleTest::TestCaptureRemoveAndSnapshots},
        {"flagship_promotion", LifecycleTest::TestMakeFlagshipPreservesUtf8AndLegacyMetadata},
        {"save_load_roundtrip", LifecycleTest::TestSaveLoadSaveLoadAll137Names},
        {"failed_save_preparation", LifecycleTest::TestFailedPreparationDoesNotTruncateFile},
        {"failed_reset", LifecycleTest::TestFailedResetDoesNotLeakPreviousCareerNames},
    };

    if (argc != 2) {
        std::fprintf(stderr,
            "usage: utf8_name_lifecycle_check <case>\n"
            "cases: quick_start signup_reconciliation fleet_capture_remove "
            "flagship_promotion save_load_roundtrip failed_save_preparation failed_reset\n");
        return 2;
    }

    for (const TestCase& test : tests) {
        if (std::strcmp(argv[1], test.name) != 0) continue;
        for (int i = 0; i < SHIP_TYPE_COUNT; ++i) g_shipTypes[i].type = SR_Merchant;
        try {
            test.run();
            std::printf("PASS %s\n", test.name);
            return 0;
        } catch (const std::exception& e) {
            std::fprintf(stderr, "FAIL %s: %s\n", test.name, e.what());
            return 1;
        }
    }

    std::fprintf(stderr, "unknown lifecycle test case: %s\n", argv[1]);
    return 2;
}
