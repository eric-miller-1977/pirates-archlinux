#include "formatter_package_3a_test_support.h"
#include "utf8_name_lifecycle_support.h"

#include <cctype>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "core/TextFormat.h"
#include "core/TextWrap.h"
#include "core/Utf8Text.h"
#include "core/Utf8NamesCodec.h"
#include "duel/Duel.h"
#include "game/Challenge.h"
#include "game/EventLog.h"
#include "game/GameGlobals.h"
#include "game/Utf8Names.h"
#include "quest/Missions.h"
#include "quest/TreasureMaps.h"
#include "scene/TownInterior.h"
#include "town/TavernUtf8Chain.h"
#include "town/Tavern.h"
#include "ui/MapScreen.h"

extern int g_tavernChainSpawnCalls;
extern int g_tavernChainGetShipNameCalls;
extern bool g_tavernChainUseInvalidShipName;
extern int g_tavernSceneBeginCalls;
extern int g_tavernSceneEndCalls;
extern int g_tavernSceneStartAudioCalls;
extern int g_tavernSceneStopAudioCalls;
extern int g_tavernSceneFadeCalls;
extern int g_tavernSceneChooseCalls;
extern std::string g_tavernSceneIntro;
extern int g_tavernSceneMessageBoxCalls;
extern std::vector<std::string> g_tavernSceneMessageBoxes;
extern int g_tavernSceneRouteCalls;
extern std::string g_tavernSceneRouteTitle;
extern int g_tavernSceneRouteShip;
extern int g_tavernSceneRouteKind;
extern int g_tavernSceneInputFlushCalls;
extern int g_tavernSceneQuestSummaryCalls;
extern int g_tavernSceneDuelCalls;
extern int g_tavernSceneDuelStage;
extern int g_tavernSceneDuelOpponentLevel;
extern int g_tavernSceneDuelOpponent;
extern DuelOptions g_tavernSceneLastDuelOptions;
extern std::string g_tavernSceneDuelOpponentLabel;
extern int g_tavernSceneFoundPersonCalls;
extern int g_tavernSceneFoundPersonKind;
extern int g_tavernSceneFoundPersonCity;
extern std::string g_tavernSceneFoundPersonText;
extern int g_tavernScenePrisonCalls;
extern int g_tavernScenePrisonCity;
extern std::string g_tavernScenePrisonText;
extern int g_tavernSceneMapPieceCalls;
extern int g_tavernSceneMapPieceQuest;
extern int g_tavernSceneMapPieceKind;
extern int g_tavernSceneShowMapCalls;
extern int g_tavernSceneShowMapCity;
extern int g_tavernSceneShowMapCityFlags;
extern int g_tavernSceneShowMapZoom;
extern int g_tavernSceneShowMapMode;
extern int g_tavernScenePictureCalls;
extern int g_tavernScenePictureId;
extern int g_tavernScenePopScreenCalls;
extern int g_tavernSceneCreateVillainShipCalls;
extern int g_tavernSceneAddVillainQuestCalls;
extern int g_tavernSceneVillainUpdateCalls;
extern int g_tavernSceneVillainUpdateQuest;
extern int g_tavernSceneGossipHelperCalls;
extern int g_tavernSceneGossipHelperResults[2];
extern std::string g_tavernSceneGossipHelperOutput;
void SetTavernSceneDuelOutcome(int outcome);
void ResetTavernSceneCapture();
void SetTavernSceneCommandSequence(const int* commands, std::size_t count);
void SetTavernSceneMessageBoxResults(const int* results, std::size_t count);
int TavernSceneBartenderCommand();
int TavernSceneBarmaidCommand();
int TavernSceneTravelerCommand();
int TavernSceneRecruitCommand();
int TavernSceneLeaveCommand();

namespace {
void Require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

// VisitTavern wraps the intro at 56 columns. Normalize layout whitespace when
// checking semantic text so a line break between UTF-8 name words is not
// mistaken for a missing or stale name.
std::string NormalizeWhitespace(const std::string& value) {
    std::string normalized;
    bool pendingSpace = false;
    for (unsigned char byte : value) {
        if (std::isspace(byte)) {
            pendingSpace = !normalized.empty();
            continue;
        }
        if (pendingSpace) normalized.push_back(' ');
        normalized.push_back(static_cast<char>(byte));
        pendingSpace = false;
    }
    return normalized;
}

void SetName(NameRecord& record, const std::string& value, int gender, int plural = 0) {
    LifecycleTest::SetRecord(record, value, gender, plural);
}

void Initialize() {
    Package3AReset();
    Package3AResetGameState();
    Package3AInitializeFormatter();
    Package3ASetPlayerNames();

    for (int city = 0; city < CITY_COUNT; ++city) {
        SetName(g_cityNames[city], "LegacyCity" + std::to_string(city),
                city % 2 == 0 ? NG_MALE : NG_FEMALE);
        g_cityStats[city].xPosLo = city * 10;
        g_cityStats[city].yPosLo = city * 10;
        g_cityStats[city].nation = NAT_Spanish;
    }
    SetName(g_playerShipNames[0], "LegacyShip", NG_FEMALE);

    Require(EnsureUtf8NamesInitialized(), "legacy names must initialize the real UTF-8 name store");
    Utf8NamesCodec::Names names = GetUtf8Names();
    names.playerName = "Капитан";
    names.cityNames[3] = "Город Ё";
    names.cityNames[4] = "Медицинский город";
    names.playerShipNames[0] = "Альбатрос";
    Require(SetUtf8Names(names), "test must install validated authoritative UTF-8 names");
    std::memset(g_eventLog, 0, sizeof(g_eventLog));
    std::memset(g_deliveryMissions, 0, sizeof(g_deliveryMissions));
    g_logEventCount = 0;
    g_tavernChainSpawnCalls = 0;
    g_tavernChainGetShipNameCalls = 0;
    g_tavernChainUseInvalidShipName = false;
}

void TestTypedNamesAndRawSeparators() {
    TavernUtf8Chain chain;
    chain.SetText("Captain @PCNAME visits @CITYNAME.", g_playerName, g_cityNames[3]);
    chain.AppendText(" The ship '@SHIPNAME' sails under @NATIONALITY.", g_playerShipNames[0], NAT_Spanish);
    chain.AppendRawLiteral(" -- ");
    chain.AppendText("Cargo @NUM.", 125);
    chain.Wrap(180, 0);

    const std::string output(g_strBuffer);
    Require(output.find("Капитан") != std::string::npos,
            "typed player-name token must use the authoritative UTF-8 name");
    Require(output.find("Город Ё") != std::string::npos,
            "typed city-name token must use the authoritative UTF-8 name");
    Require(output.find("Альбатрос") != std::string::npos,
            "typed ship-name token must use the authoritative UTF-8 name");
    Require(output.find(" -- ") != std::string::npos,
            "raw literal separators must remain in the staged UTF-8 output");
    Require(output.find("125") != std::string::npos,
            "typed numeric token must be formatted");
}

void TestEventLogSink() {
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;

    TavernUtf8Chain chain;
    chain.SetText("Event: ");
    DescribeLogEvent(0, &chain);
    chain.Wrap(180, 0);

    const std::string output(g_strBuffer);
    Require(output.find("Event:") != std::string::npos,
            "EventLog must append to the caller's existing text chain");
    Require(output.find("Город Ё") != std::string::npos,
            "EventLog NameRecord fragments must use authoritative UTF-8 names");
    Require(output.find("Event: - ") == 0,
            "Russian EventLog entries must retain the raw dashed prefix");

    // English log lines are not dashed by the existing EventLog policy. Exercise
    // the same production helper through the legacy-language formatter path.
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    TavernUtf8Chain englishChain;
    englishChain.SetText("English event: ");
    DescribeLogEvent(0, &englishChain);
    englishChain.Wrap(180, 0);
    const std::string englishOutput(g_strBuffer);
    Require(englishOutput.find("English event: ") == 0,
            "English EventLog must append to the caller's existing prefix");
    Require(englishOutput.find("English event: - ") == std::string::npos,
            "English EventLog entries must not gain the Russian raw dashed prefix");
}

void TestDeliveryMissionSink() {
    g_deliveryMissions[1].type = MT_DeliverMedicineMan;
    g_deliveryMissions[1].targetCity = 4;
    g_deliveryMissions[1].ship = 0;

    TavernUtf8Chain chain;
    chain.SetText("Bartender: ");
    const int delivery = DescribeNearbyDeliveryMission(1, 1000, -1, &chain);
    Require(delivery == 1, "delivery helper must choose the nearest valid delivery record");
    chain.Wrap(220, 0);

    const std::string output(g_strBuffer);
    Require(output.find("Bartender:") != std::string::npos,
            "delivery helper must append without replacing the caller's chain");
    Require(output.find("Медицинский город") != std::string::npos,
            "delivery helper must format the target with the authoritative UTF-8 name");
}

void RunDeliveryCase(eMissionType type, short ship, int expectedSpawns, int expectedNames,
                      bool expectedRumoured, const char* caseName) {
    std::memset(g_deliveryMissions, 0, sizeof(g_deliveryMissions));
    std::memset(&g_ships[30], 0, sizeof(g_ships[30]));
    std::memset(g_missions, 0, sizeof(g_missions));
    g_tavernChainSpawnCalls = 0;
    g_tavernChainGetShipNameCalls = 0;
    g_tavernChainUseInvalidShipName = false;

    g_deliveryMissions[1].type = type;
    g_deliveryMissions[1].targetCity = 4;
    g_deliveryMissions[1].ship = ship;

    TavernUtf8Chain chain;
    chain.SetText("Bartender: ");
    const int selected = DescribeNearbyDeliveryMission(1, 1000, -1, &chain);
    Require(selected == 1, caseName);
    Require(g_tavernChainSpawnCalls == expectedSpawns,
            "delivery branch must spawn only the expected number of ships");
    Require(g_tavernChainGetShipNameCalls == expectedNames,
            "delivery branch must request a ship name only when its source branch does");
    if (ship == -1 && expectedSpawns == 1) {
        Require(g_deliveryMissions[1].ship == 30,
                "ship-spawn branch must assign the spawned ship to the delivery record");
        Require(g_ships[30].nation == NAT_Spanish,
                "spawned delivery ship must inherit the target city's nation");
    }
    const short expectedShip = ship == -1 && expectedSpawns == 1 ? 30 : ship;
    if (expectedRumoured && expectedShip > 0) {
        Require((g_ships[expectedShip].flags & SF_Rumoured) != 0,
                "a referenced delivery ship must retain the rumoured flag postlude");
    }

    chain.Wrap(220, 0);
    const std::string output(g_strBuffer);
    Require(output.find("Bartender:") != std::string::npos,
            "delivery branch must append to the caller's existing message prefix");
    Require(output.find("Медицинский город") != std::string::npos,
            "delivery branch must format the authoritative target-city name");
    Require(output.size() > std::strlen("Bartender: "),
            "delivery branch must append a non-empty dialogue fragment");
    Require(Utf8Text::IsValid(output), "delivery branch must publish valid UTF-8");
}

void TestDeliveryTypeMatrix() {
    // All stock-reachable cases in DescribeNearbyDeliveryMission are exercised.
    // MT_NationAttacksTown is intentionally excluded: provenance review found no
    // stock-game producer for an active DeliveryMission of that type, so inventing
    // a fixture would assert an unverified external/modded record contract.
    RunDeliveryCase(MT_DeliverMedicineMan, 0, 0, 0, false, "medicine delivery must be selected");
    RunDeliveryCase(MT_DeliverSeedlings, 0, 0, 0, false, "seedlings delivery must be selected");
    RunDeliveryCase(MT_DeliverImmigrants, -1, 1, 1, true, "immigrant ship-spawn branch must be selected");
    RunDeliveryCase(MT_DeliverAmnestyProposal, -1, 1, 1, true, "amnesty ship-spawn branch must be selected");
    RunDeliveryCase(MT_DeliverTroops, -1, 1, 1, true, "troop ship-spawn branch must be selected");
    RunDeliveryCase(MT_DeliverNewGovernor, -1, 1, 0, true, "new-governor ship-spawn branch must be selected");
    RunDeliveryCase(MT_PiratesAttackTown, 30, 0, 0, true, "pirate-attack rumour branch must be selected");
    RunDeliveryCase(MT_IndiansAttackTown, 30, 0, 0, true, "Indian-attack rumour branch must be selected");
    RunDeliveryCase(MT_DeliverImmigrants, 30, 0, 1, true,
                    "existing immigrant ship branch must not respawn the ship");
    RunDeliveryCase(MT_DeliverAmnestyProposal, 30, 0, 1, true,
                    "existing amnesty ship branch must not respawn the ship");
    RunDeliveryCase(MT_DeliverTroops, 30, 0, 1, true,
                    "existing troop ship branch must not respawn the ship");
    RunDeliveryCase(MT_DeliverNewGovernor, 30, 0, 0, true,
                    "existing new-governor ship branch must not respawn the ship");
}

void TestRawTokenLikeLiteralIsNotExpanded() {
    TavernUtf8Chain chain;
    chain.SetText("Literal:");
    chain.AppendRawLiteral(" @CITYNAME @NUM");
    chain.Wrap(100, 0);
    Require(std::string(g_strBuffer) == "Literal: @CITYNAME @NUM",
            "raw token-like literal text must bypass a second formatter expansion");
}

void TestThreeLineWrapPublication() {
    TavernUtf8Chain chain;
    chain.SetText("A long tavern dialogue line that must be fitted into no more than three wrapped lines without losing the ending.");
    chain.WrapToThreeLines(42);
    const std::string output(g_strBuffer);
    Require(!output.empty(), "three-line wrapper must publish the staged message");
    int lines = 1;
    for (char byte : output) if (byte == '\n') ++lines;
    Require(lines <= 3, "three-line wrapper must not publish more than three lines");
    Require(output.find("ending.") != std::string::npos,
            "three-line wrapper must preserve the end of the dialogue");
}

void TestDeliverySideEffectsNotReplayed() {
    g_deliveryMissions[1].type = MT_DeliverImmigrants;
    g_deliveryMissions[1].targetCity = 4;
    g_deliveryMissions[1].ship = -1;
    g_tavernChainUseInvalidShipName = true;

    TavernUtf8Chain chain;
    chain.SetText("Bartender: ");
    const int delivery = DescribeNearbyDeliveryMission(1, 1000, -1, &chain);
    Require(delivery == 1, "immigrant delivery helper must select its mission");
    Require(g_tavernChainSpawnCalls == 1,
            "delivery ship producer must run once before formatter publication");
    Require(g_tavernChainGetShipNameCalls == 1,
            "ship-name producer must run once before formatter publication");
    Require(g_strBuffer[0] == '\0',
            "failed UTF-8 chain must not publish a partial prefix before whole-chain fallback");
    Require(g_deliveryMissions[1].ship == 30 && g_ships[30].nation == NAT_Spanish,
            "delivery mission and launched ship must be assigned once");
    Require((g_ships[30].flags & SF_Rumoured) != 0,
            "the delivery postlude must still mark the ship rumoured");

    // The deliberately undefined CP1251 byte in the scratch ship name makes
    // typed argument conversion fail. Publish must replay text-only callbacks,
    // not re-run SpawnDeliveryMission/GetShipName or other gameplay producers.
    chain.Wrap(220, 0);
    Require(g_tavernChainSpawnCalls == 1 && g_tavernChainGetShipNameCalls == 1,
            "whole-chain legacy fallback must not replay delivery/ship side effects");
    const std::string fallbackOutput(g_strBuffer);
    Require(fallbackOutput.find("Bartender:") == 0,
            "legacy fallback must preserve the complete existing bartender prefix");
    Require(fallbackOutput.find(static_cast<char>(0x98)) != std::string::npos,
            "legacy fallback must preserve the original CP1251 scratch-name byte");
}

void TestLegacyLanguageReplay() {
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    TavernUtf8Chain chain;
    chain.SetText("Legacy ");
    chain.AppendText("formatter ");
    chain.AppendRawLiteral("path");
    chain.Wrap(100, 0);
    Require(std::string(g_strBuffer) == "Legacy formatter path",
            "non-Russian language must replay the complete legacy formatter/raw-buffer chain");
}

void TestVisitTavernLeave() {
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].flags = static_cast<eCityFlags>(0);
    g_cityStats[4].xPosLo = 40;
    g_cityStats[4].yPosLo = 40;
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;
    g_logEventCount = 1;
    g_talkedToInTavern = 0;
    g_curRecruitableMen = 0;
    g_tavernRecruitResult = -1;
    g_bPirateHavenRelations = false;
    g_gameFlags = 0;
    g_strBuffer[0] = '\0';
    ResetTavernSceneCapture();

    // This calls the real VisitTavern production function. Only scene rendering,
    // input selection and audio are headless stubs; the text, EventLog and
    // formatter/wrap path are production code.
    VisitTavern(4);

    Require(g_tavernSceneBeginCalls == 1, "VisitTavern must enter the real tavern scene once");
    Require(g_tavernSceneChooseCalls == 1, "VisitTavern must show one intro choice surface");
    Require(g_tavernSceneEndCalls == 1, "leaving the tavern must tear down the scene exactly once");
    Require(g_tavernSceneStartAudioCalls == 1 && g_tavernSceneStopAudioCalls == 1,
            "leaving the tavern must start and stop tavern audio exactly once");
    Require(g_tavernSceneFadeCalls == 1, "Modern Leave path must capture the outgoing scene fade");
    Require(g_tavernSceneMessageBoxCalls == 1 && g_tavernSceneMessageBoxes.size() == 1,
            "Leave path must display its farewell box exactly once through the Tavern UI capture seam");
    const std::string normalizedIntro = NormalizeWhitespace(g_tavernSceneIntro);
    Require(normalizedIntro.find("Медицинский город") != std::string::npos,
            "real VisitTavern intro must format the visited city's authoritative UTF-8 name across WordWrap boundaries");
    Require(normalizedIntro.find("LegacyCity4") == std::string::npos,
            "real VisitTavern intro must not fall back to the stale legacy city-name record");
    Require(normalizedIntro.find("Город Ё") != std::string::npos,
            "real VisitTavern intro must append the EventLog city's authoritative UTF-8 name");
    Require(g_strBuffer[0] != '\0', "farewell message must be published before the exit returns");
    Require(std::string(g_townSceneDialogText).empty(),
            "leaving the tavern must clear the pending town-scene dialog");
    Require(g_clickRegionCount == 0, "leaving the tavern must clear its click regions");
}

void TestHostilePirateHavenRefusal() {
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Pirate;
    g_bPirateHavenRelations = true;
    g_player.favorWithNations[NAT_Pirate] = HAVEN_HOSTILE_FAVOR_BELOW - 1;
    g_talkedToInTavern = 0;
    g_strBuffer[0] = '\0';
    ResetTavernSceneCapture();

    // The hostile-haven branch exits before the regular tavern menu/input loop.
    VisitTavern(4);

    Require(g_tavernSceneBeginCalls == 1 && g_tavernSceneEndCalls == 1,
            "hostile pirate-haven refusal must enter and close the scene exactly once");
    Require(g_tavernSceneStartAudioCalls == 1 && g_tavernSceneStopAudioCalls == 1,
            "hostile pirate-haven refusal must pair tavern audio start/stop");
    Require(g_tavernSceneChooseCalls == 0,
            "hostile pirate-haven refusal must exit before the person-selection loop");
    Require(std::string(g_strBuffer) == g_textPirateHunter,
            "hostile pirate-haven refusal must publish the exact refusal text");
    Require(g_clickRegionCount == 0,
            "hostile pirate-haven refusal must not leave interactive scene regions");
    Require(g_talkedToInTavern == 0,
            "hostile pirate-haven refusal must not mark any tavern person as visited");
    Require(g_tavernSceneFadeCalls == 0,
            "hostile pirate-haven refusal must not run the ordinary leave fade");
}

void RunTavernIntroVariant(int language, int eventType, const char* expectedHeader) {
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].flags = static_cast<eCityFlags>(0);
    g_textFormatter.m_language = language;
    g_logEventCount = 1;
    g_eventLog[0].type = static_cast<char>(eventType);
    g_eventLog[0].arg1 = eventType == LE_HealthySugarCrop
        ? 3
        : ((NAT_Spanish << 4) | 2); // a valid player-promotion event: Spanish rank index 2
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;
    g_talkedToInTavern = 0;
    g_tavernRecruitResult = -1;
    g_bPirateHavenRelations = false;
    g_strBuffer[0] = '\0';
    ResetTavernSceneCapture();

    VisitTavern(4);

    const std::string intro = NormalizeWhitespace(g_tavernSceneIntro);
    Require(intro.find(expectedHeader) != std::string::npos,
            "VisitTavern must select the correct language/player-event intro template");
    if (language == LANGUAGE_RUSSIAN) {
        Require(intro.find("Медицинский город") != std::string::npos,
                "Russian intro variants must use the authoritative UTF-8 city name");
        Require(intro.find("LegacyCity4") == std::string::npos,
                "Russian intro variants must not fall back to the stale legacy city-name record");
    } else {
        // English intentionally remains on the legacy formatter path; the UTF-8
        // migration must not silently change its source/name-table behavior.
        Require(intro.find("LegacyCity4") != std::string::npos,
                "English intro variants must preserve the legacy city-name path");
    }
    Require(g_tavernSceneChooseCalls == 1 && g_tavernSceneEndCalls == 1,
            "each intro variant must reach person selection and leave normally");
}

void TestVisitTavernIntroMatrix() {
    // All four independent template selections: English/Russian × world/player event.
    RunTavernIntroVariant(LANGUAGE_ENGLISH_US, LE_HealthySugarCrop,
                          "apparently");
    RunTavernIntroVariant(LANGUAGE_ENGLISH_US, LE_PlayerGotPromoted,
                          "including the fact that");
    RunTavernIntroVariant(LANGUAGE_RUSSIAN, LE_HealthySugarCrop,
                          "а особенно то, что");
    RunTavernIntroVariant(LANGUAGE_RUSSIAN, LE_PlayerGotPromoted,
                          "включая то, что");
}

void RunBartenderCityRemarkCase(int nation, int wealth, int population, int averagePopulation,
                                  const char* expectedText) {
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = static_cast<char>(nation);
    g_cityStats[4].type = nation == NAT_Pirate ? CT_PirateHaven : CT_SpanishCity;
    g_cityStats[4].flags = static_cast<eCityFlags>(0);
    g_cityStats[4].wealthLevel = wealth;
    g_cityStats[4].populationLevel = static_cast<decltype(g_cityStats[4].populationLevel)>(population);
    g_avgMajorCityPopulationLevel = averagePopulation;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_logEventCount = 1;
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;
    g_talkedToInTavern = 0;
    g_curRecruitableMen = 0;
    g_tavernRecruitResult = -1;
    g_bPirateHavenRelations = false;
    g_strBuffer[0] = '\0';
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneBartenderCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
    PiratesSrand(1);

    VisitTavern(4);

    Require(g_tavernSceneMessageBoxCalls >= 1 && !g_tavernSceneMessageBoxes.empty(),
            "bartender city remark must be shown through the message-box UI boundary");
    if (NormalizeWhitespace(g_tavernSceneMessageBoxes[0]).find(expectedText) == std::string::npos) {
        std::cerr << "Bartender captured message: [" << g_tavernSceneMessageBoxes[0] << "]\\n";
        std::cerr << "Expected phrase: [" << expectedText << "]\\n";
        std::cerr << "City nation/type/wealth/population: "
                  << static_cast<int>(g_cityStats[4].nation) << "/"
                  << static_cast<int>(g_cityStats[4].type) << "/"
                  << g_cityStats[4].wealthLevel << "/"
                  << static_cast<int>(g_cityStats[4].populationLevel) << "\\n";
        throw std::runtime_error("bartender must select the correct city-state remark");
    }
    Require((g_talkedToInTavern & TP_Bartender) != 0,
            "a normal bartender conversation must mark the bartender as visited");
    Require(g_tavernSceneChooseCalls == 2 && g_tavernSceneEndCalls == 1,
            "bartender remark must return to the menu and then leave normally");
}

void TestBartenderCityRemarkMatrix() {
    // All five deterministic city-state remarks. The fixed seed keeps the initial
    // delivery roll on the no-delivery path; the rich case is above every possible
    // threshold (140..189), so it is deterministic too.
    RunBartenderCityRemarkCase(NAT_Pirate, 100, 100, 100, "Where's your parrot?");
    RunBartenderCityRemarkCase(NAT_Spanish, 59, 100, 100, "economy here stinks");
    RunBartenderCityRemarkCase(NAT_Spanish, 199, 100, 100, "stinkin' rich folks");
    RunBartenderCityRemarkCase(NAT_Spanish, 100, 0, 100, "European immigrants");
    RunBartenderCityRemarkCase(NAT_Spanish, 100, 200, 100, "indian attack");
}


unsigned FindBartenderFallbackSeed() {
    for (unsigned seed = 1; seed < 10000; ++seed) {
        PiratesSrand(seed);
        if (rand() % 3 != 0) {
            return seed; // Skip delivery lookup and enter the gossip fallback deterministically.
        }
    }
    throw std::runtime_error("could not find a bartender test seed");
}

void RunBartenderGossipHelperCase(int firstResult, int secondResult, int expectedCalls) {
    Initialize();
    g_lastCityVisited = 4;
    g_talkedToInTavern = 0; // Each matrix row starts a fresh bartender visit.
    g_cityStats[4].nation = NAT_Pirate;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_logEventCount = 1;
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;

    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneBartenderCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
    g_tavernSceneGossipHelperResults[0] = firstResult;
    g_tavernSceneGossipHelperResults[1] = secondResult;
    g_tavernSceneGossipHelperOutput = "The helper-owned replacement text.";

    PiratesSrand(FindBartenderFallbackSeed());
    VisitTavern(4);

    if (g_tavernSceneGossipHelperCalls != expectedCalls) {
        throw std::runtime_error("bartender gossip helper call count mismatch: expected " +
                                 std::to_string(expectedCalls) + ", got " +
                                 std::to_string(g_tavernSceneGossipHelperCalls) +
                                 " (firstResult=" + std::to_string(firstResult) +
                                 ", secondResult=" + std::to_string(secondResult) + ")");
    }
    Require(!g_tavernSceneMessageBoxes.empty(),
            "the bartender must publish the helper/fallback message through the real UI consumer");
    const std::string message = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    if (firstResult || secondResult) {
        Require(message.find("The helper-owned replacement text.") != std::string::npos,
                "a successful gossip helper must replace the bartender prefix with its independently owned output");
        Require(message.find("The bartender motions you over") == std::string::npos &&
                message.find("Where's your parrot?") == std::string::npos,
                "a successful gossip helper must not retain the bartender prefix or append the fallback remark");
    } else {
        Require(message.find("The bartender motions you over") != std::string::npos &&
                message.find("Where's your parrot?") != std::string::npos,
                "when both gossip helpers decline, the original bartender prefix and city remark must remain");
        Require(message.find("The helper-owned replacement text.") == std::string::npos,
                "a failed gossip helper must not leak its replacement buffer into the fallback message");
    }
}

void TestBartenderGossipHelperShortCircuitMatrix() {
    RunBartenderGossipHelperCase(1, 0, 1); // first helper succeeds; second must not run.
    RunBartenderGossipHelperCase(0, 1, 2); // first fails; second helper replaces the prefix.
    RunBartenderGossipHelperCase(0, 0, 2); // both fail; append the city remark to the prefix.
}

void TestBartenderAnnoyingCaptainRefusal() {
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_cityStats[4].flags = CF_HasAnnoyingCaptainInTavern;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_logEventCount = 1;
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_talkedToInTavern = 0;
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneBartenderCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));

    VisitTavern(4);

    if (g_tavernSceneMessageBoxes.empty() ||
        NormalizeWhitespace(g_tavernSceneMessageBoxes[0]).find("captain of the guard") == std::string::npos) {
        std::cerr << "Bartender refusal captured " << g_tavernSceneMessageBoxes.size() << " boxes\\n";
        for (std::size_t i = 0; i < g_tavernSceneMessageBoxes.size(); ++i)
            std::cerr << "  [" << i << "] [" << g_tavernSceneMessageBoxes[i] << "]\\n";
        throw std::runtime_error("bartender must show the annoying-captain refusal line");
    }
    Require((g_talkedToInTavern & TP_Bartender) == 0,
            "the bartender must remain unvisited after refusing to talk");
    Require(g_tavernSceneChooseCalls == 2 && g_tavernSceneEndCalls == 1,
            "bartender refusal must return to the person menu and leave normally");
}


void ConfigureVillainDuelFixture() {
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_cityStats[4].flags = static_cast<eCityFlags>(0);
    g_player.morale = 10;
    g_player.promotions[NAT_Spanish] = R_Captain;
    g_cities[4].romanceProgress = RP_None;
    SetName(g_evilNames[0], "Colonel Mendoza", NG_MALE);
    std::memset(g_missions, 0, sizeof(g_missions));
    std::memset(g_villainQuests, 0, sizeof(g_villainQuests));
    g_missions[1].basicType = BMT_HuntPerson;
    g_missions[1].city = 4;
    g_missions[1].ship = -1;
    g_missions[1].detailedType = MT_DefeatMendoza;
    g_missions[1].villainQuestIndex = 1;
    g_villainQuests[1].villain = V_Mendoza;
    g_talkedToInTavern = 0;
    g_curRecruitableMen = 0;
    g_tavernRecruitResult = -1;
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;
    g_logEventCount = 1;
    g_strBuffer[0] = '\0';
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneBartenderCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
    const int results[] = {0}; // TAVERN_CHOICE_CONFRONT_VILLAIN
    SetTavernSceneMessageBoxResults(results, sizeof(results) / sizeof(results[0]));
}

void TestVillainDuelDaughterRescue() {
    ConfigureVillainDuelFixture();
    SetTavernSceneDuelOutcome(DO_Won);
    VisitTavern(4);

    Require(g_tavernSceneDuelCalls == 1 && g_tavernSceneDuelStage == DST_Tavern,
            "accepting the Mendoza lead must run the production tavern duel exactly once");
    Require(g_tavernScenePopScreenCalls == 1,
            "winning the Mendoza duel must pop the tavern screen once before entering the duel");
    Require(g_tavernSceneDuelOpponent == V_Mendoza,
            "the tavern duel must receive the quest's actual Mendoza opponent");
    Require(std::string(g_tavernSceneLastDuelOptions.text0.m_chars).find("Капитан") != std::string::npos,
            "DuelOptions.text0 must own the formatted UTF-8 player name");
    Require(std::string(g_tavernSceneLastDuelOptions.text1.m_chars).empty(),
            "Mendoza uses the separate daughter scene after victory, not DuelOptions.text1");
    Require(std::string(g_tavernSceneLastDuelOptions.text2.m_chars).find("тюрьму") != std::string::npos,
            "DuelOptions.text2 must retain the loss/prison dialogue");
    Require(g_tavernSceneFoundPersonCalls == 1 && g_tavernSceneFoundPersonCity == 4,
            "winning against Mendoza must run the daughter-rescue scene update once in the quest city");
    Require(g_tavernSceneFoundPersonText.find("Капитан") != std::string::npos &&
            g_tavernSceneFoundPersonText.find("Медицинский город") != std::string::npos,
            "the daughter-result publication must format the authoritative player and city names");
    Require(g_cities[4].romanceProgress == RP_None + 1,
            "rescuing the daughter must advance the city's romance progress exactly once");
    Require(g_tavernScenePrisonCalls == 0 && g_player.morale == 10,
            "a winning villain duel must not enter prison or reduce morale");
    Require(std::string(g_tavernSceneLastDuelOptions.text0.m_chars).find("Капитан") != std::string::npos,
            "the captured DuelOptions text must survive the later daughter-buffer publication");
}

void TestVillainDuelPrisonLoss() {
    ConfigureVillainDuelFixture();
    SetTavernSceneDuelOutcome(DO_Lost);
    VisitTavern(4);

    Require(g_tavernSceneDuelCalls == 1,
            "declining no: the accepted Mendoza lead must enter one duel before its loss result");
    Require(g_tavernScenePopScreenCalls == 2,
            "losing the Mendoza duel must pop the tavern screen before the duel and again for the prison transition");
    Require(g_tavernScenePrisonCalls == 1 && g_tavernScenePrisonCity == 4,
            "losing the villain duel must enter the prison scene in the visited city exactly once");
    Require(g_tavernScenePrisonText.find("Медицинский город") != std::string::npos,
            "the prison notice must format the authoritative UTF-8 city name");
    Require(g_player.morale == 9 && g_bOutOfPrison == 0,
            "the prison outcome must reduce morale and clear the out-of-prison state");
    Require(g_tavernSceneFoundPersonCalls == 0 && g_cities[4].romanceProgress == RP_None,
            "a lost villain duel must not publish the daughter rescue or advance romance");
    Require(std::string(g_tavernSceneLastDuelOptions.text0.m_chars).find("Капитан") != std::string::npos,
            "DuelOptions' owned introduction must survive the later prison-buffer publication");
}

void TestBarmaidGuardChallengeWinLoss() {
    const auto run = [](int duelOutcome, bool expectWin) {
        Initialize();
        g_lastCityVisited = 4;
        g_cityStats[4].nation = NAT_Spanish;
        g_cityStats[4].type = CT_SpanishCity;
        g_cityStats[4].flags = CF_HasAnnoyingCaptainInTavern;
        g_player.crew = 10;
        g_cities[4].baseRecruitableMen = 0;
        g_curRecruitableMen = 0;
        g_tavernRecruitResult = TAVERN_RECRUITS_ABSENT;
        g_textFormatter.m_language = LANGUAGE_RUSSIAN;
        g_logEventCount = 1;
        g_eventLog[0].type = LE_HealthySugarCrop;
        g_eventLog[0].arg1 = 3;
        ResetTavernSceneCapture();
        const int commands[] = {TavernSceneBarmaidCommand(), TavernSceneLeaveCommand()};
        SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
        const int results[] = {1, MBR_TIMED_OUT}; // challenge captain, then let its wait-box time out
        SetTavernSceneMessageBoxResults(results, sizeof(results) / sizeof(results[0]));
        SetTavernSceneDuelOutcome(duelOutcome);
        VisitTavern(4);

        Require(g_tavernSceneDuelCalls == 1 && g_tavernSceneDuelStage == DST_Tavern,
                "challenging the captain must invoke exactly one production tavern duel");
        Require(g_tavernScenePopScreenCalls == 1,
                "the guard challenge must pop the tavern screen and request streaming once");
        Require(g_tavernSceneDuelOpponentLabel == "Назойливый капитан",
                "the guard duel must use the authoritative Russian catalogue translation for its opponent label");
        if (expectWin) {
            Require((g_cityStats[4].flags & CF_HasAnnoyingCaptainInTavern) == 0,
                    "winning the captain duel must clear the annoying-captain city flag");
            Require(g_cities[4].baseRecruitableMen > 0 && g_curRecruitableMen > 0 &&
                    g_tavernRecruitResult == TAVERN_RECRUITS_WAITING,
                    "winning the captain duel must add the promised recruits after victory");
            Require(g_tavernSceneMessageBoxes.size() >= 2,
                    "the victory path must publish the barmaid's admiration message");
        } else {
            Require((g_cityStats[4].flags & CF_HasAnnoyingCaptainInTavern) != 0,
                    "losing the captain duel must preserve the annoying-captain flag");
            Require(g_cities[4].baseRecruitableMen == 0 && g_curRecruitableMen == 0,
                    "losing the captain duel must not grant the victory recruit bonus");
            Require(g_tavernRecruitResult != TAVERN_RECRUITS_WAITING,
                    "losing the captain duel must not queue waiting recruits");
        }
    };
    run(DO_Won, true);
    run(DO_Lost, false);
}


void ConfigureTravelerFixture() {
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_cityStats[4].flags = static_cast<eCityFlags>(0);
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_player.stock[GT_Gold] = 100000;
    g_player.nRelativesFound = 0;
    for (int mission = 0; mission < MISSION_COUNT; ++mission) {
        g_missions[mission] = Mission{};
        g_missions[mission].basicType = BMT_Invalid;
        g_missions[mission].ship = -1;
    }
    std::memset(g_mapQuests, 0, sizeof(g_mapQuests));
    // Keep the treasure-map offer disabled unless a scenario explicitly enables it.
    g_mapQuests[MQ_BuriedTreasure].xPosLo = 1;
    g_mapQuests[MQ_BuriedTreasure].flags = 0;
    g_mapQuests[MQ_LostRelative].xPosLo = 0;
    g_mapQuests[MQ_LostRelative].flags = 0;
    g_talkedToInTavern = 0;
    g_curSpecialItemOffered = IT_Swords;
    g_strBuffer[0] = '\0';
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;
    g_logEventCount = 1;
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneTravelerCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
}

struct TravelerSeed {
    unsigned seed;
    int city;
    int nextRandom;
};

TravelerSeed FindTravelerNewsSeed() {
    for (unsigned seed = 1; seed < 100000; ++seed) {
        PiratesSrand(seed);
        if (rand() % 3 != 0) continue;
        const int city = rand() % MAJOR_CITY_COUNT;
        const int next = rand();
        return TravelerSeed{seed, city, next};
    }
    throw std::runtime_error("could not find a deterministic traveler news seed");
}

TravelerSeed FindTravelerFamilySeed() {
    for (unsigned seed = 1; seed < 100000; ++seed) {
        PiratesSrand(seed);
        if (rand() % 3 == 0) continue;
        if (rand() % 3 != 0) continue;
        const int next = rand();
        return TravelerSeed{seed, -1, next};
    }
    throw std::runtime_error("could not find a deterministic traveler family-news seed");
}

TravelerSeed FindTravelerItemSeed() {
    for (unsigned seed = 1; seed < 100000; ++seed) {
        PiratesSrand(seed);
        if (rand() % 3 == 0) continue;
        if (rand() % 3 == 0) continue;
        const int next = rand();
        return TravelerSeed{seed, -1, next};
    }
    throw std::runtime_error("could not find a deterministic traveler item-offer seed");
}

void RunTravelerMapCase(bool initialMap, int topPirate, bool buy) {
    ConfigureTravelerFixture();
    SetName(g_topPirateNames[topPirate], "Henry Morgan", NG_MALE);
    MapQuest& map = g_mapQuests[MQ_BuriedTreasure];
    map.xPosLo = initialMap ? 0 : 1;
    map.topPirate = topPirate;
    map.flags = initialMap ? 0 : MAP_QUEST_MISSING_PIECES;
    const int goldBefore = g_player.stock[GT_Gold];
    const int mapPrice = (g_difficulty + 2) * 100 / (topPirate > 5 ? 2 : 1);
    const int results[] = {buy ? 0 : 1}; // TAVERN_CHOICE_BUY, otherwise decline.
    SetTavernSceneMessageBoxResults(results, 1);
    PiratesSrand(1); // The first MAP offer roll is deterministic for this seed.

    VisitTavern(4);

    Require(!g_tavernSceneMessageBoxes.empty(),
            "a qualifying traveler map must be published through the real Tavern message-box boundary");
    const std::string offer = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    Require(offer.find("Henry Morgan") != std::string::npos && offer.find("@TOP10") == std::string::npos &&
            offer.find("@NUM") == std::string::npos,
            "map offer must expand the top-pirate name and map price before publication");
    Require(offer.find('\x01') != std::string::npos,
            "map offer must preserve the currency control marker");
    if (buy || initialMap) {
        Require(g_tavernSceneMapPieceQuest == MQ_BuriedTreasure,
                "map offer must act on the buried-treasure quest");
    } else {
        Require(g_tavernSceneMapPieceCalls == 0,
                "declining an additional piece must not invoke the map-piece producer");
    }
    if (buy) {
        Require(g_player.stock[GT_Gold] == goldBefore - mapPrice,
                "buying a map piece must debit its exact difficulty/rank-adjusted price");
        Require((g_cityStats[4].flags & CF_TravelerSoldMap) != 0,
                "buying a map piece must mark the current city as having sold it");
        Require(g_tavernSceneMapPieceKind == MAP_PIECE_GIVE &&
                g_tavernSceneMapPieceCalls == (initialMap ? 2 : 1),
                "buying an initial/additional map must start the quest when needed and give one piece");
    } else {
        Require(g_player.stock[GT_Gold] == goldBefore,
                "declining a map offer must not debit gold");
        Require((g_cityStats[4].flags & CF_TravelerSoldMap) == 0,
                "declining a map offer must not mark the city as having sold it");
        if (!initialMap) {
            Require(map.xPosLo == 0,
                    "declining an additional piece when only missing pieces remain must roll back the map quest");
        } else {
            Require(map.xPosLo != 0,
                    "declining the initial map offer must leave the newly discovered map site active");
        }
        Require(g_tavernSceneMapPieceKind == (initialMap ? MAP_PIECE_START : 0),
                "declining a map must not issue MAP_PIECE_GIVE");
    }
    Require((g_talkedToInTavern & TP_MysteriousTraveler) != 0,
            "visiting the traveler must mark the conversation complete after the map decision");
}

void TestTravelerMapOfferMatrix() {
    // Additional map, decline/rollback; additional map buy at ordinary and discounted pirate ranks;
    // initial map discovery and purchase.
    RunTravelerMapCase(false, 1, false);
    RunTravelerMapCase(false, 1, true);
    RunTravelerMapCase(false, 6, true);
    RunTravelerMapCase(true, 2, true);
}


void TestTravelerMapInsufficientGold() {
    ConfigureTravelerFixture();
    MapQuest& map = g_mapQuests[MQ_BuriedTreasure];
    map.xPosLo = 1;
    map.topPirate = 1;
    map.flags = MAP_QUEST_MISSING_PIECES;
    g_player.stock[GT_Gold] = 0;

    const TravelerSeed seed = FindTravelerItemSeed();
    PiratesSrand(seed.seed);
    VisitTavern(4);

    const int mapPrice = (g_difficulty + 2) * 100;
    Require(g_player.stock[GT_Gold] < mapPrice,
            "fixture must keep the player below the buried-map offer threshold");
    Require(!g_tavernSceneMessageBoxes.empty(),
            "a traveler with an unaffordable map must continue into the ordinary offer path");
    const std::string offer = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    Require(offer.find("secret map") == std::string::npos &&
            offer.find("buried treasure") == std::string::npos,
            "an unaffordable map must not be shown as a purchasable offer");
    Require(offer.find("Unfortunately you only have") != std::string::npos &&
            offer.find("0 gold pieces") != std::string::npos,
            "the fallback item offer must explicitly report the player's insufficient gold");
    Require(offer.find("I'll take it") == std::string::npos &&
            offer.find("That's too much for me") == std::string::npos,
            "an unaffordable fallback item must not expose purchase choices");
    Require(g_player.stock[GT_Gold] == 0 && g_tavernSceneMapPieceCalls == 0 &&
            map.xPosLo == 1 && map.flags == MAP_QUEST_MISSING_PIECES,
            "insufficient gold must not debit currency, start, roll back or give any map piece");
}

void RunTravelerItemCase(int item, int existingLevel, bool buy, bool enoughGold) {
    ConfigureTravelerFixture();
    g_curSpecialItemOffered = item;
    g_player.specialItems[item] = existingLevel;
    g_player.specialItems[IT_Jewelry] = item == IT_Jewelry ? existingLevel : IL_Advanced;
    g_cities[4].romanceProgress = RP_None;
    const int basePrice = (100 / 10 + 5) * (g_difficulty + 2) * 50;
    const int cost = existingLevel == IL_None ? basePrice : basePrice * 3;
    const int goldBefore = enoughGold ? cost + 2000 : cost - 1;
    g_player.stock[GT_Gold] = goldBefore;
    const TravelerSeed seed = FindTravelerItemSeed();
    int expectedNextRandom = seed.nextRandom;
    if (item == IT_Jewelry && existingLevel == IL_None) {
        PiratesSrand(seed.seed);
        (void)rand(); (void)rand(); (void)rand();
        expectedNextRandom = rand();
    }
    const int results[] = {buy ? 0 : 1}; // the timeout result is used when the price is unaffordable
    SetTavernSceneMessageBoxResults(results, 1);
    PiratesSrand(seed.seed);

    VisitTavern(4);
    const int nextRandom = rand();

    Require(!g_tavernSceneMessageBoxes.empty(),
            "a traveler item offer must be shown through the production message-box boundary");
    const std::string offer = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    Require(offer.find("@APROP1") == std::string::npos && offer.find("@APROP2") == std::string::npos &&
            offer.find("@PCNAME") == std::string::npos && offer.find("@PROP3") == std::string::npos &&
            offer.find("@NUM") == std::string::npos,
            "item offer must expand both linked item/property names, captain name and price tokens");
    Require(g_tavernScenePictureCalls == 1,
            "the traveler item offer must select one matching item picture");
    Require(nextRandom == expectedNextRandom,
            "traveler item selection must consume only the expected branch and Jewelry-preference RNG draws");
    if (!enoughGold) {
        Require(offer.find("Unfortunately you only") != std::string::npos,
                "an unaffordable item offer must publish the insufficient-gold continuation");
        Require(offer.find("I'll take it") == std::string::npos &&
                offer.find("That's too much for me") == std::string::npos,
                "an unaffordable item offer must not expose buy/decline choices");
        Require(g_player.stock[GT_Gold] == goldBefore && g_player.specialItems[item] == existingLevel,
                "an unaffordable item must not mutate gold or inventory");
        Require(g_logEventCount == 1 && g_topPirates[0].uniqueItems == 0,
                "an unaffordable item offer must not add its acquisition event or unique-item count");
        return;
    }
    if (buy) {
        Require(g_player.stock[GT_Gold] == goldBefore - cost &&
                g_player.specialItems[item] == existingLevel + 1,
                "buying a traveler item must debit its exact price and increment the selected item level");
        Require(g_topPirates[0].uniqueItems == 1,
                "buying a traveler item must increment the unique-item count exactly once");
        Require(g_logEventCount == 2 && g_eventLog[1].type == LE_PlayerGotItem &&
                g_eventLog[1].arg1 == item && g_eventLog[1].arg2 == existingLevel,
                "buying a traveler item must publish one acquisition event with the prior item level");
    } else {
        Require(g_player.stock[GT_Gold] == goldBefore && g_player.specialItems[item] == existingLevel,
                "declining a traveler item must preserve gold and inventory");
        Require(g_topPirates[0].uniqueItems == 0 && g_logEventCount == 1,
                "declining a traveler item must not publish the purchase event or unique-item increment");
    }
    Require((g_talkedToInTavern & TP_MysteriousTraveler) != 0,
            "the item offer must retain the traveler conversation gate");
}

void TestTravelerItemOfferMatrix() {
    // All 17 APROP1 item ListIndex values; APROP2 existing-item decline and purchase;
    // plus the insufficient-gold no-choice branch.
    for (int item = 0; item < SPECIAL_ITEM_COUNT; ++item) {
        RunTravelerItemCase(item, IL_None, true, true);
    }
    RunTravelerItemCase(IT_Swords, IL_Basic, false, true);
    RunTravelerItemCase(IT_Swords, IL_Basic, true, true);
    RunTravelerItemCase(IT_Swords, IL_None, false, false);
}

void RunTravelerNewsCase(bool accept) {
    ConfigureTravelerFixture();
    const TravelerSeed seed = FindTravelerNewsSeed();
    const int results[] = {accept ? 0 : 1}; // TAVERN_CHOICE_HEAR_NEWS, otherwise decline.
    SetTavernSceneMessageBoxResults(results, 1);
    PiratesSrand(seed.seed);

    VisitTavern(4);
    const int nextRandom = rand();

    Require(!g_tavernSceneMessageBoxes.empty(),
            "a traveler city-news offer must publish before its choice is processed");
    const std::string offer = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    const std::string cityName = "LegacyCity" + std::to_string(seed.city);
    Require(offer.find(cityName) != std::string::npos && offer.find("@CITYNAME") == std::string::npos,
            "city-news offer must format the exact randomly selected eligible city");
    Require(nextRandom == seed.nextRandom,
            "city-news selection must consume exactly one branch roll and one city-selection draw");
    if (accept) {
        Require(g_tavernSceneShowMapCalls == 1 && g_tavernSceneShowMapCity == seed.city,
                "accepting city news must open the map on the city whose information was offered");
        Require((g_tavernSceneShowMapCityFlags & CF_DetailsKnown) != 0 &&
                (g_cityStats[seed.city].flags & CF_DetailsKnown) != 0,
                "accepting city news must mark details known before invoking the map consumer");
    } else {
        Require(g_tavernSceneShowMapCalls == 0 &&
                (g_cityStats[seed.city].flags & CF_DetailsKnown) == 0,
                "declining city news must not open the map or reveal city details");
    }
    Require((g_talkedToInTavern & TP_MysteriousTraveler) != 0,
            "accepting or declining city news must complete the traveler conversation");
}

void TestTravelerNewsOfferMatrix() {
    RunTravelerNewsCase(true);
    RunTravelerNewsCase(false);
}

void TestTravelerFamilyOfferDecline() {
    ConfigureTravelerFixture();
    const TravelerSeed seed = FindTravelerFamilySeed();
    const int goldBefore = g_player.stock[GT_Gold];
    const int results[] = {1}; // decline "Tell me more".
    SetTavernSceneMessageBoxResults(results, 1);
    PiratesSrand(seed.seed);

    VisitTavern(4);
    const int nextRandom = rand();

    Require(!g_tavernSceneMessageBoxes.empty(),
            "the family-news path must publish its offer before the player declines");
    const std::string offer = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    Require(offer.find("1000") != std::string::npos && offer.find('\x01') != std::string::npos,
            "family-news offer must preserve its fixed currency marker and price");
    Require(offer.find("Tell me more") != std::string::npos &&
            offer.find("I'm not interested") != std::string::npos,
            "family-news offer must preserve its ordered accept/decline options");
    Require(nextRandom == seed.nextRandom,
            "family-news selection must consume exactly the item/news and family-offer rolls");
    Require(g_player.stock[GT_Gold] == goldBefore && g_player.nRelativesFound == 0 &&
            g_talkedToInTavern & TP_MysteriousTraveler,
            "declining family news must preserve gold and relative progress and complete the conversation");
    Require(g_tavernSceneCreateVillainShipCalls == 0 &&
            g_tavernSceneAddVillainQuestCalls == 0 &&
            g_tavernSceneQuestSummaryCalls == 0,
            "declining family news must not create a Raymondo ship/quest or open its summary");
}


void RunTravelerFamilyAcceptCase(int relativesFound) {
    ConfigureTravelerFixture();
    g_player.nRelativesFound = relativesFound;

    // Make the real production PickVillainHomePort() deterministic: every major
    // city is a visible Spanish port, so a new Raymondo quest needs one home-port draw.
    for (int city = 0; city < MAJOR_CITY_COUNT; ++city) {
        g_cityStats[city].nation = NAT_Spanish;
        g_cityStats[city].flags = CF_HasPort;
    }

    g_ships[30] = Ship{};
    g_ships[30].type = ST_WarGalleon;
    g_ships[30].destinationCity = 2;
    g_ships[30].flags = static_cast<eShipFlags>(0);

    const TravelerSeed seed = FindTravelerFamilySeed();
    PiratesSrand(seed.seed);
    (void)rand();
    (void)rand();
    (void)rand(); // PickVillainHomePort(): one draw because every major city is eligible.
    const int expectedNextRandom = rand();

    const int results[] = {0}; // TAVERN_CHOICE_HEAR_NEWS.
    SetTavernSceneMessageBoxResults(results, 1);
    PiratesSrand(seed.seed);
    const int goldBefore = g_player.stock[GT_Gold];

    VisitTavern(4);
    const int nextRandom = rand();

    Require(g_tavernSceneMessageBoxes.size() >= 2,
            "accepting family news must show both the offer and the generated Raymondo report");
    const std::string offer = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    const std::string report = NormalizeWhitespace(g_tavernSceneMessageBoxes[1]);
    Require(offer.find("1000") != std::string::npos &&
            offer.find(static_cast<char>(1)) != std::string::npos,
            "family-news offer must preserve its fixed currency marker and price");
    Require(offer.find("Tell me more") != std::string::npos &&
            offer.find("I'm not interested") != std::string::npos,
            "family-news offer must preserve its ordered accept/decline options");
    Require(report.find("@ARELATIVE") == std::string::npos &&
            report.find("@CITYNAME") == std::string::npos &&
            report.find("@SHIPNAME") == std::string::npos,
            "the Raymondo helper must publish a fully formatted family/route report");
    Require(report.find("Baron Raymondo") != std::string::npos,
            "the accepted family offer must publish the Raymondo quest information");
    Require(report.find("traveling to LegacyCity2") != std::string::npos &&
            report.find("Vessel") != std::string::npos,
            "a newly created en-route Raymondo must publish the destination and ship name");

    Require(g_player.stock[GT_Gold] == goldBefore - 1000,
            "accepting family news must debit the fixed 1000-gold price exactly once");
    Require(g_player.nRelativesFound == relativesFound,
            "accepting family news must not change the number of relatives already found");
    Require((g_talkedToInTavern & TP_MysteriousTraveler) != 0,
            "accepting family news must complete the traveler conversation");
    Require(g_tavernSceneVillainUpdateCalls == 2 &&
            g_tavernSceneVillainUpdateQuest == 1 &&
            g_tavernSceneQuestSummaryCalls == 1,
            "family-news acceptance must preserve the helper update and caller refresh before one quest summary");
    Require(g_logEventCount == 2 && g_eventLog[1].type == LE_VillainSeenInCity &&
            g_eventLog[1].arg1 == 2 && g_eventLog[1].arg2 == V_Raymondo &&
            g_eventLog[1].arg3 == 0,
            "accepting family news must add exactly one Raymondo sighting with the ship destination");

    int raymondoMissions = 0;
    int raymondoMissionIndex = -1;
    for (int mission = 0; mission < MISSION_COUNT; ++mission) {
        if (g_missions[mission].basicType == BMT_VillainRoaming &&
            g_missions[mission].detailedType == MT_DefeatRaymondo) {
            ++raymondoMissions;
            raymondoMissionIndex = mission;
        }
    }
    if (g_tavernSceneCreateVillainShipCalls != 1 ||
        g_tavernSceneAddVillainQuestCalls != 1 ||
        raymondoMissions != 1 ||
        raymondoMissionIndex < 0 ||
        g_missions[raymondoMissionIndex].ship != 30 ||
        g_missions[raymondoMissionIndex].villainQuestIndex <= 0 ||
        g_villainQuests[g_missions[raymondoMissionIndex].villainQuestIndex].villain != V_Raymondo) {
        throw std::runtime_error("new Raymondo quest mismatch: createShip=" +
                                 std::to_string(g_tavernSceneCreateVillainShipCalls) +
                                 ", addQuest=" + std::to_string(g_tavernSceneAddVillainQuestCalls) +
                                 ", missions=" + std::to_string(raymondoMissions) +
                                 ", missionIndex=" + std::to_string(raymondoMissionIndex));
    }
    Require(nextRandom == expectedNextRandom,
            "family-news acceptance must preserve the expected quest-selection/home-port RNG consumption");
}

void TestTravelerFamilyOfferAccept() {
    for (int relativesFound = 0; relativesFound < RELATIVE_LIST_COUNT; ++relativesFound) {
        RunTravelerFamilyAcceptCase(relativesFound);
    }
}

// An already-active Raymondo mission makes the family-news offer ineligible.
// Exercise that guard explicitly instead of incorrectly expecting the branch to
// accept the offer and reuse a mission that the caller has already filtered out.
void TestTravelerFamilyActiveMissionSuppressesOffer() {
    ConfigureTravelerFixture();
    g_ships[30] = Ship{};
    g_ships[30].type = ST_WarGalleon;
    g_ships[30].destinationCity = 2;
    g_ships[30].flags = static_cast<eShipFlags>(0);
    g_ships[30].missionIndex = 1;
    g_missions[1] = Mission{};
    g_missions[1].basicType = BMT_VillainRoaming;
    g_missions[1].detailedType = MT_DefeatRaymondo;
    g_missions[1].city = -1;
    g_missions[1].ship = 30;
    g_missions[1].villainQuestIndex = 1;
    g_villainQuests[1].villain = V_Raymondo;

    const TravelerSeed seed = FindTravelerFamilySeed();
    const int results[] = {1}; // Decline the ordinary item offer reached after the guard.
    SetTavernSceneMessageBoxResults(results, 1);
    PiratesSrand(seed.seed);
    const int goldBefore = g_player.stock[GT_Gold];
    const int swordsBefore = g_player.specialItems[IT_Swords];

    VisitTavern(4);

    Require(!g_tavernSceneMessageBoxes.empty(),
            "an active Raymondo mission must fall through to the ordinary traveler offer");
    const std::string offer = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    Require(offer.find("gold pieces") != std::string::npos &&
            offer.find("I'll take it") != std::string::npos &&
            offer.find("That's too much for me") != std::string::npos,
            "the active-mission fallback must show the ordinary item offer and its choices");
    Require(offer.find("I have heard amazing news of your family") == std::string::npos &&
            offer.find("Tell me more") == std::string::npos,
            "an active Raymondo mission must suppress the family-news offer");
    Require(g_player.stock[GT_Gold] == goldBefore &&
            g_player.specialItems[IT_Swords] == swordsBefore,
            "declining the fallback item offer must preserve gold and inventory");
    Require((g_talkedToInTavern & TP_MysteriousTraveler) != 0,
            "the suppressed family-news path must still complete the traveler conversation");
    Require(g_tavernSceneCreateVillainShipCalls == 0 &&
            g_tavernSceneAddVillainQuestCalls == 0 &&
            g_tavernSceneVillainUpdateCalls == 0 &&
            g_tavernSceneQuestSummaryCalls == 0,
            "suppressing family news must not create/update a second Raymondo quest");
    Require(g_missions[1].basicType == BMT_VillainRoaming &&
            g_missions[1].detailedType == MT_DefeatRaymondo &&
            g_missions[1].ship == 30 &&
            g_missions[1].villainQuestIndex == 1 &&
            g_villainQuests[1].villain == V_Raymondo,
            "the existing Raymondo mission and quest must remain unchanged");
}

void TestBarmaidGuardApology() {
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_cityStats[4].flags = CF_HasAnnoyingCaptainInTavern;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_logEventCount = 1;
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_talkedToInTavern = 0;
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneBarmaidCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
    const int results[] = {0}; // TAVERN_CHOICE_APOLOGISE
    SetTavernSceneMessageBoxResults(results, sizeof(results) / sizeof(results[0]));

    VisitTavern(4);

    if (g_tavernSceneMessageBoxes.empty() ||
        NormalizeWhitespace(g_tavernSceneMessageBoxes[0]).find("pushy captain of the guard") == std::string::npos) {
        std::cerr << "Barmaid guard captured " << g_tavernSceneMessageBoxes.size() << " boxes\\n";
        for (std::size_t i = 0; i < g_tavernSceneMessageBoxes.size(); ++i)
            std::cerr << "  [" << i << "] [" << g_tavernSceneMessageBoxes[i] << "]\\n";
        throw std::runtime_error("barmaid must show the captain's challenge and the player's two choices");
    }
    Require((g_talkedToInTavern & TP_Barmaid) == 0,
            "apologising to the captain must not mark the barmaid rumour conversation as completed");
    Require(g_tavernSceneChooseCalls == 2 && g_tavernSceneEndCalls == 1,
            "barmaid apology must return to the person menu and leave normally");
}


void RunBarmaidPromotionCase(int promotion, unsigned seed, const char* expectedPhrase,
                             bool expectLetterOfMarque = false) {
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_cityStats[4].flags = CF_PromotedThisVisit;
    g_player.promotions[NAT_Spanish] = static_cast<unsigned char>(promotion);
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_logEventCount = 1;
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;
    g_talkedToInTavern = 0;
    g_curRecruitableMen = 0;
    g_tavernRecruitResult = -1;
    g_strBuffer[0] = '\0';
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneBarmaidCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));

    // Seed 11 selects PROMOTION directly after the outer 1-in-3 gate.
    // Seed 18 selects QUIET first, fails its 1-in-5 text roll, then retries
    // and selects PROMOTION. No other production RNG consumer runs first here.
    PiratesSrand(seed);
    VisitTavern(4);

    Require(!g_tavernSceneMessageBoxes.empty(),
            "barmaid promotion rumour must be published through the real message-box boundary");
    const std::string rumour = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    if (rumour.find("Congratulations") == std::string::npos ||
        rumour.find(expectedPhrase) == std::string::npos) {
        std::cerr << "Barmaid promotion seed=" << seed << " rank=" << promotion
                  << " expected=[" << expectedPhrase << "] captured=[" << rumour << "]\\n";
        for (std::size_t i = 0; i < g_tavernSceneMessageBoxes.size(); ++i) {
            std::cerr << "  box[" << i << "]=[" << NormalizeWhitespace(g_tavernSceneMessageBoxes[i])
                      << "]\\n";
        }
        throw std::runtime_error("barmaid must publish the correct promotion / Letter-of-Marque dialogue");
    }
    if (expectLetterOfMarque) {
        Require(rumour.find("dripping in gold") != std::string::npos,
                "Letter-of-Marque rumour must retain its distinct gold suffix");
    }
    Require((g_cityStats[4].flags & CF_PromotedThisVisit) == 0,
            "a delivered promotion rumour must consume CF_PromotedThisVisit");
    int promotionBoxes = 0;
    for (const std::string& box : g_tavernSceneMessageBoxes) {
        if (NormalizeWhitespace(box).find("Congratulations") != std::string::npos) {
            ++promotionBoxes;
        }
    }
    Require(promotionBoxes == 1,
            "a silent first rumour roll must retry without duplicating the promotion message");
    Require(g_tavernSceneChooseCalls == 2 && g_tavernSceneEndCalls == 1,
            "barmaid promotion dialogue must return to the menu and leave normally");
}

void TestBarmaidPromotionAndEmptyRumourRetry() {
    // The rank-promotion and Letter-of-Marque branches have distinct text.
    RunBarmaidPromotionCase(R_Captain, 11, "promoted to");
    RunBarmaidPromotionCase(R_LetterOfMarque, 11, "Letter of Marque", true);

    // Empty QUIET result (seed 18) must retry and then publish the promotion.
    RunBarmaidPromotionCase(R_Captain, 18, "promoted to");
}


void RunBarmaidRumourCase(int rumourKind, unsigned seed) {
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_cityStats[4].flags = static_cast<eCityFlags>(0);
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_logEventCount = 1;
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;
    g_talkedToInTavern = 0;
    g_curRecruitableMen = 0;
    g_tavernRecruitResult = -1;
    g_treasureShipCity = -1;
    g_ships[30].type = ST_None;
    g_ships[30].flags = static_cast<eShipFlags>(0);
    g_ships[30].speed = 40;

    // The first two RNG draws are the barmaid's 1-in-3 quest gate and 1-in-8 rumour choice.
    // The bounty and quiet cases consume one additional draw inside their selected branch.
    switch (rumourKind) {
        case 1: // Specialist smuggler, seed 6: draws 58, 6673 => 1, 1.
            g_ships[30].type = ST_Sloop;
            g_ships[30].career = CAR_Smuggler;
            g_ships[30].nation = NAT_French;
            g_ships[30].destinationCity = 3;
            break;
        case 2: // Notoriety, seed 8: draws 64, 28170 => 1, 2.
            g_topPirates[0].ordinal = 2;
            g_player.topPirateOrdinalNoticed = 3;
            break;
        case 3: // Treasure fleet, seed 1: draws 41, 18467 => 2, 3.
            g_treasureShipCity = 5;
            g_ships[30].type = ST_Sloop;
            g_ships[30].flags = SF_TreasureFleet;
            break;
        case 4: // Top pirate, seed 12: draws 77, 5628 => 2, 4.
            g_topPirates[1].goldPlundered = 1000;
            g_topPirates[1].baseCity = 5;
            g_topPirates[1].shipType = ST_Sloop;
            g_topPirates[1].shipIndex = 30; // use an existing ship; avoid a synthetic spawn fixture
            g_topPirates[1].ordinal = 2;
            g_ships[30].type = ST_Sloop;
            g_ships[30].nation = NAT_Pirate;
            SetName(g_topPirateNames[1], "Henry Morgan", NG_MALE);
            break;
        case 5: // Bounty, seed 290: 985, 11797, 24504 => 1, 5, 0.
            g_player.favorWithNations[NAT_Spanish] = -20;
            break;
        case 6: // Quiet, seed 7: 61, 17422, 15215 => 1, 6, 0.
            break;
        case 7: // Rich ship, seed 9: draws 68, 6151 => 2, 7.
            g_ships[30].type = ST_Sloop;
            g_ships[30].career = CAR_NothingSpecial;
            g_ships[30].nation = NAT_French;
            g_ships[30].destinationCity = 3;
            g_ships[30].stock.normal.gold = 5000;
            break;
        default:
            throw std::runtime_error("unknown barmaid rumour kind");
    }

    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneBarmaidCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
    PiratesSrand(seed);
    VisitTavern(4);

    const bool opensFollowupUi = rumourKind == 1 || rumourKind == 4 || rumourKind == 7;
    Require(g_tavernSceneInputFlushCalls == (opensFollowupUi ? 1 : 0),
            "barmaid route/quest follow-up must flush input exactly once at its UI boundary");
    Require(g_tavernSceneQuestSummaryCalls == (rumourKind == 4 ? 1 : 0),
            "only the top-pirate rumour must open the villain quest summary");

    Require(!g_tavernSceneMessageBoxes.empty(),
            "a valid barmaid rumour must publish through the production message-box boundary");
    const std::string rumour = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);

    switch (rumourKind) {
        case 1:
            Require(g_tavernSceneRouteCalls == 1 && g_tavernSceneRouteShip == 30 &&
                    g_tavernSceneRouteKind == SRK_ShipName,
                    "specialist rumour must publish the selected ship route exactly once");
            Require(rumour.find("skilled") != std::string::npos &&
                    rumour.find("bound for") != std::string::npos,
                    "specialist rumour must retain both ship/specialist and destination clauses");
            Require((g_ships[30].flags & (SF_HasSpecialist | SF_Rumoured | SF_TippedOff)) ==
                        (SF_HasSpecialist | SF_Rumoured | SF_TippedOff),
                    "specialist rumour must mark the smuggler as specialist, rumoured and tipped off");
            Require(g_ships[30].speed == 0,
                    "specialist rumour must stop the smuggler ship as the legacy path does");
            Require(g_logEventCount == 2 && g_eventLog[1].type == LE_SmugglerGoingToCity &&
                    g_eventLog[1].arg1 == NAT_French && g_eventLog[1].arg2 == 3,
                    "specialist rumour must append the matching smuggler event exactly once");
            Require((g_talkedToInTavern & TP_Barmaid) != 0,
                    "specialist rumour must mark the barmaid conversation complete");
            break;
        case 2:
            Require(rumour.find("most notorious pirate") != std::string::npos,
                    "notoriety rumour must publish the notoriety dialogue");
            Require(g_player.topPirateOrdinalNoticed == 2,
                    "notoriety rumour must advance the remembered top-pirate ordinal");
            break;
        case 3:
            Require(rumour.find("Spanish Treasure Fleet") != std::string::npos &&
                    rumour.find("fortune in gold bullion") != std::string::npos,
                    "treasure-fleet rumour must retain the fleet and gold-bullion message");
            Require(g_logEventCount == 2 &&
                    g_eventLog[1].type == LE_SpanishTreasureFleetGoingToCity &&
                    g_eventLog[1].arg1 == 5,
                    "treasure-fleet rumour must append one event for the destination city");
            Require((g_ships[30].flags & (SF_TreasureFleet | SF_Rumoured)) ==
                        (SF_TreasureFleet | SF_Rumoured),
                    "treasure-fleet rumour must mark every fleet ship rumoured");
            Require((g_talkedToInTavern & TP_Barmaid) != 0,
                    "treasure-fleet rumour must mark the barmaid conversation complete");
            break;
        case 4:
            Require(g_tavernSceneQuestSummaryCalls == 1,
                    "top-pirate rumour must present its created quest through the summary UI");
            Require(rumour.find("sails out of the pirate haven") != std::string::npos &&
                    rumour.find("near the city of") != std::string::npos,
                    "top-pirate rumour must publish the haven and nearby-city details");
            Require((g_topPirates[1].flags & TPF_HasVillainQuest) != 0 &&
                    g_topPirates[1].villainQuestIndex == 1,
                    "top-pirate rumour must create and attach the villain quest");
            Require(g_villainQuests[1].baseCity == 5,
                    "top-pirate rumour must set the quest's base city");
            Require((g_cityStats[5].flags & (CF_DetailsKnown | CF_LocationKnown)) ==
                        (CF_DetailsKnown | CF_LocationKnown),
                    "top-pirate rumour must reveal the pirate haven and its location");
            Require((g_talkedToInTavern & TP_Barmaid) != 0,
                    "top-pirate rumour must mark the barmaid conversation complete");
            break;
        case 5:
            Require(rumour.find("put a price on your head") != std::string::npos,
                    "bounty rumour must publish the price-on-player dialogue");
            Require((g_talkedToInTavern & TP_Barmaid) != 0,
                    "bounty rumour must mark the barmaid conversation complete");
            break;
        case 6:
            Require(rumour.find("pretty quiet around here") != std::string::npos,
                    "quiet rumour must publish its one-in-five dialogue");
            Require((g_talkedToInTavern & TP_Barmaid) != 0,
                    "quiet rumour must mark the barmaid conversation complete");
            break;
        case 7:
            Require(rumour.find("rumored") != std::string::npos &&
                    rumour.find("carrying over") != std::string::npos,
                    "rich-ship rumour must publish the gold and destination report");
            Require((g_ships[30].flags & (SF_Rumoured | SF_TippedOff)) ==
                        (SF_Rumoured | SF_TippedOff),
                    "rich-ship rumour must mark the vessel rumoured and tipped off");
            Require(g_ships[30].speed == 0 && g_ships[30].stock.normal.gold >= 5000,
                    "rich-ship rumour must stop the ship and preserve its reported gold");
            const std::string routeTitle = NormalizeWhitespace(g_tavernSceneRouteTitle);
            Require(g_tavernSceneRouteCalls == 1,
                    "rich-ship rumour must publish its route title through ShowShipRouteOnMap exactly once");
            Require(g_tavernSceneRouteShip == 30 && g_tavernSceneRouteKind == SRK_ShipName,
                    "rich-ship route publication must identify the selected ship and ship-name route kind");
            // The scene fixture loads the Russian text.ini catalogue but sets
            // LANGUAGE_ENGLISH_US, so this route title intentionally exercises
            // the legacy CP1251 token path rather than the Modern UTF-8 catalogue.
            const std::string frenchNationality("\xF4\xF0\xE0\xED\xF6\xF3\xE7\xF1\xEA\xE8\xE9", 11);
            const std::string sloopType("\xD8\xEB\xFE\xEF", 4);
            Require(routeTitle.find(frenchNationality) != std::string::npos &&
                    routeTitle.find(sloopType) != std::string::npos &&
                    routeTitle.find("LegacyCity3") != std::string::npos,
                    "rich-ship route title must format legacy nationality, ship type and destination tokens");
            Require(routeTitle.find("@NATIONALITY") == std::string::npos &&
                    routeTitle.find("@SHIPTYPE") == std::string::npos &&
                    routeTitle.find("@CITYNAME") == std::string::npos,
                    "rich-ship route title must not retain unexpanded token placeholders");
            Require((g_talkedToInTavern & TP_Barmaid) != 0,
                    "rich-ship rumour must mark the barmaid conversation complete");
            break;
    }
    Require(g_tavernSceneChooseCalls == 2 && g_tavernSceneEndCalls == 1,
            "barmaid rumour must return to the menu and finish the tavern visit normally");
}

void TestBarmaidRumourMatrix() {
    RunBarmaidRumourCase(1, 6);
    RunBarmaidRumourCase(2, 8);
    RunBarmaidRumourCase(3, 1);
    RunBarmaidRumourCase(4, 12);
    RunBarmaidRumourCase(5, 290);
    RunBarmaidRumourCase(6, 7);
    RunBarmaidRumourCase(7, 9);
}

void RunRecruitBandCase(int wealthLevel, const char* expectedPhrase, bool accept) {
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_cityStats[4].flags = static_cast<eCityFlags>(0);
    g_cityStats[4].wealthLevel = wealthLevel;
    g_curRecruitableMen = TAVERN_MIN_RECRUITS;
    g_cities[4].baseRecruitableMen = TAVERN_MIN_RECRUITS;
    g_player.crew = 10;
    g_tavernRecruitResult = -1;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_strBuffer[0] = '\0';
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneRecruitCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
    const int results[] = {accept ? 0 : 1}; // first option hires; second declines
    SetTavernSceneMessageBoxResults(results, sizeof(results) / sizeof(results[0]));

    VisitTavern(4);

    Require(!g_tavernSceneMessageBoxes.empty(),
            "a recruit offer must be shown at the message-box UI boundary");
    const std::string offer = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    Require(offer.find(expectedPhrase) != std::string::npos,
            "recruit offer must choose the correct wealth-band template");
    Require(offer.find("3 men") != std::string::npos &&
            offer.find("current crew of 10") != std::string::npos,
            "recruit offer must preserve the recruit count and current crew arguments");
    if (accept) {
        Require(g_player.crew == 13,
                "accepting a recruit offer must add the offered men to the player's crew");
        Require(g_cities[4].baseRecruitableMen == 0 && g_curRecruitableMen == 0,
                "accepting a recruit offer must consume the city's and tavern's recruit pools");
    } else {
        Require(g_player.crew == 10,
                "declining a recruit offer must not change the player's crew");
        Require(g_cities[4].baseRecruitableMen == TAVERN_MIN_RECRUITS &&
                g_curRecruitableMen == TAVERN_MIN_RECRUITS,
                "declining a recruit offer must preserve the recruit pools");
    }
    Require(g_tavernSceneChooseCalls == 2 && g_tavernSceneEndCalls == 1,
            "recruit offer response must return to the menu and then leave normally");
}

void TestRecruitOfferMatrix() {
    // All four wealth bands: 0, 1, 2 and the default (3+).
    RunRecruitBandCase(25, "Times are tough in LegacyCity4", true);
    RunRecruitBandCase(75, "Jobs are scarce in LegacyCity4", true);
    RunRecruitBandCase(125, "The locals are mostly content", true);
    RunRecruitBandCase(175, "Despite the booming economy", true);

    // Declining has no gameplay-state effect.
    RunRecruitBandCase(75, "Jobs are scarce in LegacyCity4", false);

    // Below the minimum three recruits, the hiring offer is not shown.
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_curRecruitableMen = TAVERN_MIN_RECRUITS - 1;
    g_cities[4].baseRecruitableMen = TAVERN_MIN_RECRUITS - 1;
    g_player.crew = 10;
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneRecruitCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
    VisitTavern(4);
    Require(!g_tavernSceneMessageBoxes.empty(),
            "leaving below the recruit threshold must still show the ordinary farewell box");
    Require(NormalizeWhitespace(g_tavernSceneMessageBoxes[0]).find("men offers to join") == std::string::npos,
            "fewer than three available recruits must skip the recruit offer");
    Require(g_player.crew == 10 && g_curRecruitableMen == TAVERN_MIN_RECRUITS - 1,
            "below-threshold recruit availability must leave gameplay state unchanged");
}

void RunBartenderVillainNameCase(int missionIndex, int villain, const char* expectedName,
                                     char expectedLetter = '\0') {
    // Reuse the production scene and formatter, but provide only the mission
    // and quest records needed to route the real bartender branch.
    std::memset(g_missions, 0, sizeof(g_missions));
    std::memset(g_villainQuests, 0, sizeof(g_villainQuests));
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_cityStats[4].flags = static_cast<eCityFlags>(0);
    g_missions[missionIndex].basicType = BMT_HuntPerson;
    g_missions[missionIndex].city = 4;
    g_missions[missionIndex].ship = -1;
    g_missions[missionIndex].villainQuestIndex = 1;
    g_villainQuests[1].villain = villain;
    g_talkedToInTavern = 0;
    g_curRecruitableMen = 0;
    g_tavernRecruitResult = -1;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;
    g_logEventCount = 1;
    g_strBuffer[0] = '\0';
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneBartenderCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
    PiratesSrand(1);

    VisitTavern(4);

    Require(!g_tavernSceneMessageBoxes.empty(),
            "bartender must publish the villain's hideout lead to the message-box UI");
    const std::string lead = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    Require(lead.find(expectedName) != std::string::npos,
            "bartender lead must format the selected villain name");
    if (expectedLetter != '\0') {
        std::string letterMarker;
        letterMarker.push_back(expectedLetter);
        letterMarker += ". Chatterly";
        Require(lead.find(letterMarker) != std::string::npos,
                "criminal lead must preserve the mission-derived A-Z initial");
    }
    Require((g_talkedToInTavern & TP_Bartender) != 0,
            "showing a villain lead must mark the bartender as visited");
    Require(g_tavernSceneChooseCalls == 2 && g_tavernSceneEndCalls == 1,
            "declining a villain lead must return to the menu without starting a duel");
}


enum eTestVillainKind {
    TEST_VILLAIN_KIND_TOP_PIRATE = 0,
    TEST_VILLAIN_KIND_CRIMINAL = 1,
    TEST_VILLAIN_KIND_EVIL = 2,
};
static const int TEST_CRIMINAL_LETTER_COUNT = 'Z' - 'A' + 1;

enum eBartenderTravelState {
    BTS_OnTheWayHere = 0,
    BTS_LeftThisCity = 1,
    BTS_NearbyUndocked = 2,
    BTS_NearbyDocked = 3,
};

void ConfigureBartenderTravelFixture(int villain, int travelState) {
    Initialize();
    g_lastCityVisited = 4;
    g_cityStats[4].nation = NAT_Spanish;
    g_cityStats[4].type = CT_SpanishCity;
    g_cityStats[4].flags = static_cast<eCityFlags>(0);
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_talkedToInTavern = 0;
    g_curRecruitableMen = 0;
    g_tavernRecruitResult = TAVERN_RECRUITS_ABSENT;
    SetName(g_evilNames[0], "Colonel Mendoza", NG_MALE);
    SetName(g_criminalNames[0], "Chatterly", NG_MALE);
    SetName(g_topPirateNames[V_HenryMorgan], "Henry Morgan", NG_MALE);

    std::memset(g_missions, 0, sizeof(g_missions));
    std::memset(g_villainQuests, 0, sizeof(g_villainQuests));
    g_missions[1].basicType = BMT_VillainRoaming;
    g_missions[1].city = 4;
    g_missions[1].issuingCity = 4;
    g_missions[1].ship = 30;
    g_missions[1].startTime = 0;
    g_missions[1].detailedType = MT_DefeatRaymondo;
    g_missions[1].villainQuestIndex = 1;
    g_villainQuests[1].villain = villain;

    g_ships[30] = Ship{};
    g_ships[30].type = ST_Sloop;
    g_ships[30].nation = NAT_Pirate;
    g_ships[30].startingCity = 2;
    g_ships[30].destinationCity = 5;
    g_ships[30].xPosHi = g_cityStats[4].xPosLo * HI_PER_LO;
    g_ships[30].yPosHi = g_cityStats[4].yPosLo * HI_PER_LO;
    g_ships[30].createdTime = TICKS_PER_MONTH;
    g_ships[30].flags = travelState == BTS_NearbyDocked ? SF_Docked : SF_None;
    g_elapsedGameTicks = 2 * TICKS_PER_MONTH;

    if (travelState == BTS_OnTheWayHere) {
        g_ships[30].startingCity = 2;
        g_ships[30].destinationCity = 4;
    } else if (travelState == BTS_LeftThisCity) {
        g_ships[30].startingCity = 4;
        g_ships[30].destinationCity = 5;
    } else {
        g_ships[30].startingCity = 2;
        g_ships[30].destinationCity = 5;
    }

    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;
    g_eventLog[0].arg2 = 0;
    g_eventLog[0].arg3 = 0;
    g_logEventCount = 1;
    ResetTavernSceneCapture();
    const int commands[] = {TavernSceneBartenderCommand(), TavernSceneLeaveCommand()};
    SetTavernSceneCommandSequence(commands, sizeof(commands) / sizeof(commands[0]));
}

void RunBartenderVillainTravelCase(int villainKind, int travelState) {
    int villain = V_Mendoza;
    const char* expectedName = "Colonel Mendoza";
    const char* expectedKind = "evil";
    if (villainKind == TEST_VILLAIN_KIND_CRIMINAL) {
        villain = V_Chatterly;
        expectedName = "Chatterly";
        expectedKind = "criminal";
    } else if (villainKind == TEST_VILLAIN_KIND_TOP_PIRATE) {
        villain = V_HenryMorgan;
        expectedName = "Henry Morgan";
        expectedKind = "top pirate";
    }

    ConfigureBartenderTravelFixture(villain, travelState);
    VisitTavern(4);

    Require(!g_tavernSceneMessageBoxes.empty(),
            "a bartender villain travel report must publish through the production message-box boundary");
    const std::string report = NormalizeWhitespace(g_tavernSceneMessageBoxes[0]);
    Require(report.find(expectedName) != std::string::npos,
            "the travel report must format the selected villain kind and authoritative name");
    Require(report.find("@EVILNAME") == std::string::npos &&
            report.find("@NPCADJECTIVE") == std::string::npos &&
            report.find("@CHAR") == std::string::npos &&
            report.find("@NPCNAME") == std::string::npos &&
            report.find("@TOP10") == std::string::npos &&
            report.find("@CITYNAME") == std::string::npos &&
            report.find("@NUM") == std::string::npos,
            "the travel report must expand all villain, city and day-count tokens");

    const bool enRoute = travelState == BTS_OnTheWayHere;
    const bool departed = travelState == BTS_LeftThisCity;
    const bool docked = travelState == BTS_NearbyDocked;
    if (enRoute) {
        if (report.find("LegacyCity2") == std::string::npos || report.find("32") == std::string::npos) {
            throw std::runtime_error("en-route report must identify its origin city and 32-day interval; actual=[" +
                                     report + "]");
        }
    } else if (departed) {
        Require(report.find("LegacyCity5") != std::string::npos &&
                report.find("32") != std::string::npos,
                "departed report must identify its destination city and 32-day interval");
    } else if (docked) {
        const char* hidingPhrase = villainKind == TEST_VILLAIN_KIND_CRIMINAL
                                       ? "скрывается"
                                       : villainKind == TEST_VILLAIN_KIND_EVIL ? "прячется" : "удерживают";
        if (report.find("LegacyCity5") == std::string::npos ||
            report.find(hidingPhrase) == std::string::npos) {
            throw std::runtime_error("nearby docked report mismatch for villain kind " +
                                     std::to_string(villainKind) + "; expected [" + hidingPhrase +
                                     "] and LegacyCity5, actual=[" + report + "]");
        }
    } else {
        Require(report.find("LegacyCity2") != std::string::npos &&
                report.find("LegacyCity5") != std::string::npos,
                "nearby undocked report must identify both the departure and destination cities");
    }
    Require(g_tavernScenePictureCalls == 1,
            "each bartender villain travel report must select its villain portrait exactly once");
    Require(g_tavernScenePictureId == villain + PIC_VILLAIN,
            "the bartender must select the portrait matching the reported villain");
    Require(g_tavernSceneQuestSummaryCalls == 1 &&
            g_tavernSceneVillainUpdateCalls == 1 &&
            g_tavernSceneVillainUpdateQuest == 1,
            "each villain travel report must update and show the actual quest summary once");
    Require(g_tavernSceneRouteCalls == 0,
            "a live villain quest travel report must open its quest summary, not the index-zero route fallback");
    Require(g_tavernSceneMessageBoxCalls >= 1,
            "the bartender must actually show the travel report to the player");
    Require(g_logEventCount == 2 && g_eventLog[1].type == LE_VillainSeenInCity,
            "each travel report must record one LE_VillainSeenInCity event");

    const int expectedArg1 = enRoute ? 2 : 5;
    const int expectedArg2 = villain;
    const int expectedArg3 = enRoute ? (30 % TEST_CRIMINAL_LETTER_COUNT + 'A') : 0;
    Require(g_eventLog[1].arg1 == expectedArg1 &&
            g_eventLog[1].arg2 == expectedArg2 &&
            g_eventLog[1].arg3 == expectedArg3,
            "LE_VillainSeenInCity must preserve the original state-specific event arguments");
    Require((g_talkedToInTavern & TP_Bartender) != 0,
            "the completed travel report must keep the bartender visit state");
    Require(g_tavernSceneEndCalls == 1,
            "the bartender travel report must return to the menu and finish the scene normally");
}

void TestBartenderVillainTravelMatrix() {
    for (int kind : {TEST_VILLAIN_KIND_EVIL, TEST_VILLAIN_KIND_CRIMINAL, TEST_VILLAIN_KIND_TOP_PIRATE}) {
        for (int state = BTS_OnTheWayHere; state <= BTS_NearbyDocked; ++state) {
            RunBartenderVillainTravelCase(kind, state);
        }
    }
}

void TestBartenderVillainNameMatrix() {
    SetName(g_topPirateNames[V_HenryMorgan], "Henry Morgan", NG_MALE);
    SetName(g_criminalNames[0], "Chatterly", NG_MALE);
    SetName(g_evilNames[0], "Colonel Mendoza", NG_MALE);

    // All three VillainKind branches: named top pirate, criminal and evil captain.
    RunBartenderVillainNameCase(1, V_HenryMorgan, "Henry Morgan");
    RunBartenderVillainNameCase(1, V_Chatterly, "Chatterly", 'B');
    RunBartenderVillainNameCase(1, V_Mendoza, "Colonel Mendoza");

    // mission % 26 + 'A': mission 1 => B, mission 25 => Z, mission 26 => A.
    // Exercise every initial, including the wraparound boundary.
    for (int mission = 1; mission <= 26; ++mission) {
        const char letter = static_cast<char>(mission % 26 + 'A');
        RunBartenderVillainNameCase(mission, V_Chatterly, "Chatterly", letter);
    }
}

void Run(const std::string& scenario) {
    Initialize();
    if (scenario == "typed_names_and_raw_separators") return TestTypedNamesAndRawSeparators();
    if (scenario == "event_log_sink") return TestEventLogSink();
    if (scenario == "delivery_mission_sink") return TestDeliveryMissionSink();
    if (scenario == "delivery_type_matrix") return TestDeliveryTypeMatrix();
    if (scenario == "raw_token_like_literal") return TestRawTokenLikeLiteralIsNotExpanded();
    if (scenario == "three_line_wrap_publication") return TestThreeLineWrapPublication();
    if (scenario == "delivery_side_effects_not_replayed") return TestDeliverySideEffectsNotReplayed();
    if (scenario == "legacy_language_replay") return TestLegacyLanguageReplay();
    if (scenario == "visit_tavern_leave") return TestVisitTavernLeave();
    if (scenario == "hostile_pirate_haven_refusal") return TestHostilePirateHavenRefusal();
    if (scenario == "visit_tavern_intro_matrix") return TestVisitTavernIntroMatrix();
    if (scenario == "bartender_city_remark_matrix") return TestBartenderCityRemarkMatrix();
    if (scenario == "bartender_annoying_captain_refusal") return TestBartenderAnnoyingCaptainRefusal();
    if (scenario == "bartender_gossip_helper_short_circuit_matrix") return TestBartenderGossipHelperShortCircuitMatrix();
    if (scenario == "barmaid_guard_apology") return TestBarmaidGuardApology();
    if (scenario == "villain_duel_daughter_rescue") return TestVillainDuelDaughterRescue();
    if (scenario == "villain_duel_prison_loss") return TestVillainDuelPrisonLoss();
    if (scenario == "barmaid_guard_challenge_win_loss") return TestBarmaidGuardChallengeWinLoss();
    if (scenario == "traveler_map_offer_matrix") return TestTravelerMapOfferMatrix();
    if (scenario == "traveler_map_insufficient_gold") return TestTravelerMapInsufficientGold();
    if (scenario == "traveler_item_offer_matrix") return TestTravelerItemOfferMatrix();
    if (scenario == "traveler_news_offer_matrix") return TestTravelerNewsOfferMatrix();
    if (scenario == "traveler_family_offer_decline") return TestTravelerFamilyOfferDecline();
    if (scenario == "traveler_family_offer_accept") return TestTravelerFamilyOfferAccept();
    if (scenario == "traveler_family_active_quest_suppresses_offer") return TestTravelerFamilyActiveMissionSuppressesOffer();
    if (scenario == "barmaid_promotion_and_empty_rumour_retry") return TestBarmaidPromotionAndEmptyRumourRetry();
    if (scenario == "barmaid_rumour_specialist") return RunBarmaidRumourCase(1, 6);
    if (scenario == "barmaid_rumour_notoriety") return RunBarmaidRumourCase(2, 8);
    if (scenario == "barmaid_rumour_treasure_fleet") return RunBarmaidRumourCase(3, 1);
    if (scenario == "barmaid_rumour_top_pirate") return RunBarmaidRumourCase(4, 12);
    if (scenario == "barmaid_rumour_bounty") return RunBarmaidRumourCase(5, 290);
    if (scenario == "barmaid_rumour_quiet") return RunBarmaidRumourCase(6, 7);
    if (scenario == "barmaid_rumour_rich_ship") return RunBarmaidRumourCase(7, 9);
    if (scenario == "recruit_offer_matrix") return TestRecruitOfferMatrix();
    if (scenario == "bartender_villain_name_matrix") return TestBartenderVillainNameMatrix();
    if (scenario == "bartender_villain_travel_matrix") return TestBartenderVillainTravelMatrix();
    throw std::runtime_error("unknown Package 3D chain scenario: " + scenario);
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::runtime_error("expected exactly one Package 3D chain scenario");
        Run(argv[1]);
        std::cout << "Package 3D chain scenario passed: " << argv[1] << "\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Package 3D chain scenario failed: " << error.what() << "\n";
        return 1;
    }
}
