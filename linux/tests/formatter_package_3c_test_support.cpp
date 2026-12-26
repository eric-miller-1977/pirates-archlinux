#include "formatter_package_3c_test_support.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <map>
#include <utility>

#include "audio/AudioControl.h"
#include "game/Challenge.h"
#include "game/CityQueries.h"
#include "game/EventLog.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "quest/DeliveryMissions.h"
#include "quest/Missions.h"
#include "quest/TreasureMaps.h"
#include "quest/VillainQuests.h"
#include "render/SceneModel.h"
#include "scene/PirateCaptainEncounter.h"
#include "scene/TownInterior.h"
#include "town/TownScene.h"
#include "ui/MapScreen.h"

// The headless harness does not link Gamebryo's NiMain library. SceneModel's
// inline NiRefObject reference counting still needs its shared object counter.
unsigned int NiRefObject::ms_uiObjects = 0;

namespace {
int s_utf8FallbackLogCount = 0;
std::string s_lastUtf8FallbackLog;
std::vector<Package3C::MessageBoxEvent> s_messages;
std::deque<int> s_choices;
std::deque<int> s_randomValues;
std::map<int, int> s_closestCityByNation;
int s_leaderBegins = 0;
int s_leaderEnds = 0;
int s_pirateBegins = 0;
int s_pirateEnds = 0;
int s_pirateModelAtMessage = 0;
int s_spawnedMissions = 0;
int s_lastMissionType = -1;
int s_logEvents = 0;
int s_lastLogType = 0;
int s_lastLogArg1 = 0;
int s_lastLogArg2 = 0;
int s_lastLogArg3 = 0;
int s_updatedQuests = 0;
int s_randomCalls = 0;
int s_lastPirateSceneCaptain = -99;
int s_closestCityMission = 0;
int s_nextMission = 1;
}

// Town / leader state used by the real TownLeaders.cpp.
int g_leaderSceneAnimation = LEADER_ANIM_NONE;
float g_pendingScreenFlash = 0.0f;
int g_sceneEndsBoxWait = 0;
int g_curUpgradeOffered = -1;

// Audio handles and flags used by the leader / daughter callers.
char g_bMusicPlaying = 0;
Sound2D* g_musicSound = nullptr;
char g_bMusic2Playing = 0;
Sound2D* g_music2Sound = nullptr;
Sound2D* g_governorSpeech = nullptr;
Sound2D* g_daughterSpeech = nullptr;
Sound2D* g_sceneSpeech = nullptr;

// Challenge Pack state and the exact existing refusal literals. The task
// intentionally keeps these source strings English; no new RU rows are added.
bool g_bIndianRelations = false;
bool g_bJesuitRelations = false;
bool g_bPirateHavenRelations = false;
const char g_textIndianNoHelp[] =
    "'Your people have shown no understanding of ours, only cruelty. Why should I help you?'";
const char g_textIndianNoRisk[] =
    "'You may have a little understanding of our ways, but I will not risk my warriors' lives for you.'";
const char g_textIndianCruel[] =
    "'You may understand our ways, but you are no less cruel to us than your ignorant countrymen.'";
const char g_textAbbotNoHelp[] =
    "'Hello, friend. I'm sorry we can't be of more service. Our scarce resources must be spent helping our brothers in the faith.'";
const char g_textPirateHunter[] = "'You're a filthy pirate-hunter! Get out of here!'";
const char g_textHavenPlunder[] = "'How goes the plunder? Perhaps in the future we can work together.'";

// Pirate-captain scene globals. BeginPirateCaptainScene creates a lightweight
// SceneModel because production PirateCaptainSays reads GetAnimationDuration()
// before it reaches the MessageBox boundary.
int g_pirateCaptainNextAnimation = PIRATE_CAPTAIN_ANIM_NONE;
#ifdef PIRATES_MODERN
double g_pirateCaptainAnimationMs = 0.0;
#else
int g_pirateCaptainAnimationMs = 0;
#endif
int g_pirateCaptainAnimation = PIRATE_CAPTAIN_ANIM_IDLE;
SceneModelPtr g_spPirateCaptain;

namespace Package3C {
void Reset() {
    s_utf8FallbackLogCount = 0;
    s_lastUtf8FallbackLog.clear();
    s_messages.clear();
    s_choices.clear();
    s_randomValues.clear();
    s_closestCityByNation.clear();
    s_leaderBegins = 0;
    s_leaderEnds = 0;
    s_pirateBegins = 0;
    s_pirateEnds = 0;
    s_pirateModelAtMessage = 0;
    s_spawnedMissions = 0;
    s_lastMissionType = -1;
    s_logEvents = 0;
    s_lastLogType = s_lastLogArg1 = s_lastLogArg2 = s_lastLogArg3 = 0;
    s_updatedQuests = 0;
    s_randomCalls = 0;
    s_lastPirateSceneCaptain = -99;
    s_closestCityMission = 0;
    s_nextMission = 1;

    g_leaderSceneAnimation = LEADER_ANIM_NONE;
    g_pendingScreenFlash = 0.0f;
    g_sceneEndsBoxWait = 0;
    g_curUpgradeOffered = -1;

    g_bMusicPlaying = 0;
    g_bMusic2Playing = 0;
    g_musicSound = nullptr;
    g_music2Sound = nullptr;
    g_governorSpeech = nullptr;
    g_daughterSpeech = nullptr;
    g_sceneSpeech = nullptr;

    g_bIndianRelations = false;
    g_bJesuitRelations = false;
    g_bPirateHavenRelations = false;

    g_pirateCaptainNextAnimation = PIRATE_CAPTAIN_ANIM_NONE;
    g_pirateCaptainAnimation = PIRATE_CAPTAIN_ANIM_IDLE;
    g_pirateCaptainAnimationMs = 0.0;
    g_spPirateCaptain = nullptr;
}

void SetChoices(const std::vector<int>& choices) {
    s_choices.assign(choices.begin(), choices.end());
}
void SetRandomSequence(const std::vector<int>& values) {
    s_randomValues.assign(values.begin(), values.end());
    s_randomCalls = 0;
}
void SetClosestCityResult(int nation, int city) {
    s_closestCityByNation[1 << nation] = city;
}
void SetClosestCityMask(int nationMask, int city) {
    s_closestCityByNation[nationMask] = city;
}
void SetClosestCityMissionResult(int result) {
    s_closestCityMission = result;
}

const std::vector<MessageBoxEvent>& Messages() { return s_messages; }
int LeaderSceneBegins() { return s_leaderBegins; }
int LeaderSceneEnds() { return s_leaderEnds; }
int PirateSceneBegins() { return s_pirateBegins; }
int PirateSceneEnds() { return s_pirateEnds; }
int PirateModelPresentAtMessage() { return s_pirateModelAtMessage; }
int SpawnedDeliveryMissions() { return s_spawnedMissions; }
int LastSpawnedMissionType() { return s_lastMissionType; }
int AddedLogEvents() { return s_logEvents; }
int LastLogEventType() { return s_lastLogType; }
int LastLogEventArg1() { return s_lastLogArg1; }
int LastLogEventArg2() { return s_lastLogArg2; }
int LastLogEventArg3() { return s_lastLogArg3; }
int UpdatedVillainQuests() { return s_updatedQuests; }
int RandomCalls() { return s_randomCalls; }
int LastPirateSceneCaptain() { return s_lastPirateSceneCaptain; }
} // namespace Package3C

int Package3CCaptureMessageBox(int x, int y, const char*, unsigned int, unsigned int timeoutMs,
                               MessageBoxSceneFn, MessageBoxFrameFn, int, bool, bool) {
    Package3C::MessageBoxEvent event;
    event.text = g_strBuffer;
    event.timeoutMs = timeoutMs;
    event.x = x;
    event.y = y;
    event.pirateModelPresent = g_spPirateCaptain != nullptr;
    if (event.pirateModelPresent) {
        ++s_pirateModelAtMessage;
    }
    s_messages.push_back(event);

    if (s_choices.empty()) {
        return MBR_CANCELLED;
    }
    const int choice = s_choices.front();
    s_choices.pop_front();
    return choice;
}

int Package3CGetClosestCity(int, int, int nationMask, int, int) {
    const auto found = s_closestCityByNation.find(nationMask);
    return found == s_closestCityByNation.end() ? -1 : found->second;
}

// The actual TownScene and PirateCaptainEncounter translation units are
// intentionally excluded. These stubs report entry/exit only.
void BeginLeaderScene(int, bool) { ++s_leaderBegins; }
void UpdateLeaderScene(int) {}
void EndLeaderScene() { ++s_leaderEnds; }

void BeginPirateCaptainScene(int, int captain) {
    ++s_pirateBegins;
    s_lastPirateSceneCaptain = captain;
    g_pirateCaptainNextAnimation = PIRATE_CAPTAIN_ANIM_NONE;
    g_pirateCaptainAnimation = PIRATE_CAPTAIN_ANIM_IDLE;
    g_pirateCaptainAnimationMs = 0.0;
    if (g_spPirateCaptain == nullptr) {
        g_spPirateCaptain = new SceneModel();
    }
}
void DrawPirateCaptainScene() {}
void EndPirateCaptainScene() {
    ++s_pirateEnds;
    g_spPirateCaptain = nullptr;
}

// SceneModel::GetAnimation is non-virtual and GetAnimationDuration() calls it
// inline. Returning null makes the pre-MessageBox duration read deterministic.
SceneModelAnimation* SceneModel::GetAnimation(int) { return nullptr; }

unsigned int DrawTownScene() { return 0; }
void PlayTownSceneAnimation(int) {}

void PrepareMusic(int, int, int, int) { g_bMusicPlaying = 1; }
void StartPreparedMusic() { g_bMusicPlaying = 1; }
void ReleaseSound2D(Sound2D** sound) {
    if (sound != nullptr) {
        *sound = nullptr;
    }
}
void ForgetSound2D(Sound2D** sound) {
    if (sound != nullptr) {
        *sound = nullptr;
    }
}

int GetClosestCityMission(int, eBasicMissionType, eMissionType) {
    return s_closestCityMission;
}

// The delivery and mission tables are real test globals from
// utf8_name_lifecycle_stubs.cpp; only the creation behavior is stubbed.
int SpawnDeliveryMission(int, int city, eShipType, eNation, eMissionType type) {
    ++s_spawnedMissions;
    s_lastMissionType = static_cast<int>(type);
    const int missionIndex = s_nextMission++;
    const int shipIndex = 20 + missionIndex;
    g_missions[missionIndex] = Mission{};
    g_missions[missionIndex].city = city;
    g_missions[missionIndex].ship = shipIndex;
    g_missions[missionIndex].basicType = BMT_Delivery;
    g_missions[missionIndex].detailedType = type;
    g_ships[shipIndex] = Ship{};
    g_ships[shipIndex].type = ST_Sloop;
    g_ships[shipIndex].missionIndex = static_cast<short>(missionIndex);
    return missionIndex;
}
int AddMission(int shipIndex, eBasicMissionType basicType, int startTown, eMissionType detailedType) {
    const int missionIndex = s_nextMission++;
    g_missions[missionIndex] = Mission{};
    g_missions[missionIndex].ship = shipIndex;
    g_missions[missionIndex].basicType = basicType;
    g_missions[missionIndex].city = startTown;
    g_missions[missionIndex].detailedType = detailedType;
    return missionIndex;
}
int AddVillainQuest(eVillainQuestType type, int targetShip, int missionIndex, eVillain villain) {
    const int questIndex = s_nextMission++;
    g_villainQuests[questIndex] = VillainQuest{};
    g_villainQuests[questIndex].type = type;
    g_villainQuests[questIndex].targetShip = static_cast<short>(targetShip);
    g_villainQuests[questIndex].missionIndex = static_cast<short>(missionIndex);
    g_villainQuests[questIndex].villain = villain;
    return questIndex;
}
int CreateRaymondoQuest() { return -1; }
int GiveMontalbanMission(int) { return -1; }
int DescribeNearbyDeliveryMission(int, int, int) { return 0; }
void UpdateVillainQuestInfo(int) { ++s_updatedQuests; }
int GetVillainQuestInfo(int, int) { return 0; }
void ShowVillainQuestSummary(int) {}
void ShowShipRouteOnMap(const char*, int, int) {}
int GiveMapPiece(eMapQuestType, int, int, int, bool) { return 0; }
void SetMessagePicture(int, int) {}
int AddLogEvent(char eventType, int arg1, int arg2, int arg3) {
    ++s_logEvents;
    s_lastLogType = static_cast<unsigned char>(eventType);
    s_lastLogArg1 = arg1;
    s_lastLogArg2 = arg2;
    s_lastLogArg3 = arg3;
    return s_logEvents;
}
eNation PickNationAtWarWith(int) { return NAT_Spanish; }

void OutputRemarkStringF(const char* format, ...) {
    ++s_utf8FallbackLogCount;
    char buffer[1024] = {};
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(buffer, sizeof(buffer), format, arguments);
    va_end(arguments);
    s_lastUtf8FallbackLog = buffer;
}

int Package3CUtf8FallbackLogCount() {
    return s_utf8FallbackLogCount;
}

const char* Package3CLastUtf8FallbackLog() {
    return s_lastUtf8FallbackLog.c_str();
}

extern "C" int __wrap_PiratesRand(void) {
    ++s_randomCalls;
    if (s_randomValues.empty()) {
        return 0;
    }
    const int value = s_randomValues.front();
    s_randomValues.pop_front();
    return value;
}
