#include "audio/AudioControl.h"
#include "audio/GameAudio.h"
#include "audio/TownSounds.h"
#include "duel/Duel.h"
#include "duel/DuelSetup.h"
#include "game/Challenge.h"
#include "game/CityEconomy.h"
#include "game/CityQueries.h"
#include "game/CrewAllocation.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "game/ShipSpawn.h"
#include "input/Input.h"
#include "quest/TreasureMaps.h"
#include "quest/VillainQuests.h"
#include "render/SceneLighting.h"
#include "render/TimedEffects.h"
#include "scene/MaroonAndPrison.h"
#include "scene/PirateCaptainEncounter.h"
#include "scene/TownInterior.h"
#include "terrain/LandscapeConfig.h"
#include "town/TownGossip.h"
#include "town/TownMenu.h"
#include "town/TownScene.h"
#include "ui/MapScreen.h"
#include "ui/MessageBox.h"

#include <cstddef>
#include <cstring>
#include <string>
#include <vector>

int g_tavernSceneBeginCalls = 0;
int g_tavernSceneEndCalls = 0;
int g_tavernSceneStartAudioCalls = 0;
int g_tavernSceneStopAudioCalls = 0;
int g_tavernSceneFadeCalls = 0;
int g_tavernSceneChooseCalls = 0;
std::string g_tavernSceneIntro;
int g_tavernSceneMessageBoxCalls = 0;
std::vector<std::string> g_tavernSceneMessageBoxes;
int g_tavernSceneRouteCalls = 0;
std::string g_tavernSceneRouteTitle;
int g_tavernSceneRouteShip = -1;
int g_tavernSceneRouteKind = -1;
int g_tavernSceneInputFlushCalls = 0;
int g_tavernSceneQuestSummaryCalls = 0;
int g_tavernSceneDuelCalls = 0;
int g_tavernSceneDuelStage = -1;
int g_tavernSceneDuelOpponentLevel = -1;
int g_tavernSceneDuelOpponent = -1;
DuelOptions g_tavernSceneLastDuelOptions;
std::string g_tavernSceneDuelOpponentLabel;
int g_tavernSceneFoundPersonCalls = 0;
int g_tavernSceneFoundPersonKind = -1;
int g_tavernSceneFoundPersonCity = -1;
std::string g_tavernSceneFoundPersonText;
int g_tavernScenePrisonCalls = 0;
int g_tavernScenePrisonCity = -1;
std::string g_tavernScenePrisonText;
int g_tavernSceneMapPieceCalls = 0;
int g_tavernSceneMapPieceQuest = -1;
int g_tavernSceneMapPieceKind = 0;
int g_tavernSceneShowMapCalls = 0;
int g_tavernSceneShowMapCity = -1;
int g_tavernSceneShowMapCityFlags = -1;
int g_tavernSceneShowMapZoom = -1;
int g_tavernSceneShowMapMode = -1;
int g_tavernScenePictureCalls = 0;
int g_tavernScenePictureId = -1;
int g_tavernScenePopScreenCalls = 0;
int g_tavernSceneCreateVillainShipCalls = 0;
int g_tavernSceneAddVillainQuestCalls = 0;
int g_tavernSceneVillainUpdateCalls = 0;
int g_tavernSceneVillainUpdateQuest = -1;
int g_tavernSceneGossipHelperCalls = 0;
int g_tavernSceneGossipHelperResults[2] = {0, 0};
std::string g_tavernSceneGossipHelperOutput;

namespace {
std::vector<int> s_tavernSceneCommands;
std::size_t s_tavernSceneCommandIndex = 0;
std::vector<int> s_tavernSceneMessageBoxResults;
std::size_t s_tavernSceneMessageBoxResultIndex = 0;
}

int g_talkedToInTavern = 0;
int g_curSpecialItemOffered = 0;
int g_curUpgradeOffered = 0;
int g_curRecruitableMen = 0;
int g_avgMajorCityPopulationLevel = 0;
char g_bOutOfPrison = 0;
int g_townMusicVariant = 0;
int g_townSceneModelChoice = TOWN_SCENE_TAVERN;
SceneModel* g_townSceneModel0 = NULL;
SceneModel* g_townSceneModel1 = NULL;
SceneModel* g_townSceneModels[TSC_COUNT] = {};
int g_tavernMenuCursorX = -1;
int g_tavernMenuCursorY = -1;
int g_tavernHighlightMask = 0;
int g_tavernRecruitResult = TAVERN_RECRUITS_ABSENT;
char g_townSceneDialogText[1024] = {};
int g_townSceneTextPending = 0;
int g_townSceneAnimation = TOWN_ANIM_NONE;
int g_sceneEndsBoxWait = SCENE_BOX_WAIT_NONE;
Sound2D* g_tavernRecruitsSpeech = NULL;
Sound2D* g_sceneSpeech = NULL;
float g_pendingScreenFlash = 0.0f;
LandscapeManager* g_pLandscapeManager = NULL;
bool g_bPirateHavenRelations = false;
const char g_textPirateHunter[] = "Pirate hunters are not welcome here.";
int g_screenId = 0;
int g_screenDepth = 0;
int g_screenStack[100] = {};

void ResetTavernSceneCapture() {
    g_tavernSceneBeginCalls = 0;
    g_tavernSceneEndCalls = 0;
    g_tavernSceneStartAudioCalls = 0;
    g_tavernSceneStopAudioCalls = 0;
    g_tavernSceneFadeCalls = 0;
    g_tavernSceneChooseCalls = 0;
    g_tavernSceneIntro.clear();
    g_tavernSceneMessageBoxCalls = 0;
    g_tavernSceneMessageBoxes.clear();
    g_tavernSceneRouteCalls = 0;
    g_tavernSceneRouteTitle.clear();
    g_tavernSceneRouteShip = -1;
    g_tavernSceneRouteKind = -1;
    g_tavernSceneInputFlushCalls = 0;
    g_tavernSceneQuestSummaryCalls = 0;
    g_tavernSceneDuelCalls = 0;
    g_tavernSceneDuelStage = -1;
    g_tavernSceneDuelOpponentLevel = -1;
    g_tavernSceneDuelOpponent = -1;
    g_tavernSceneLastDuelOptions = DuelOptions{};
    g_tavernSceneDuelOpponentLabel.clear();
    g_tavernSceneFoundPersonCalls = 0;
    g_tavernSceneFoundPersonKind = -1;
    g_tavernSceneFoundPersonCity = -1;
    g_tavernSceneFoundPersonText.clear();
    g_tavernScenePrisonCalls = 0;
    g_tavernScenePrisonCity = -1;
    g_tavernScenePrisonText.clear();
    g_tavernSceneMapPieceCalls = 0;
    g_tavernSceneMapPieceQuest = -1;
    g_tavernSceneMapPieceKind = 0;
    g_tavernSceneShowMapCalls = 0;
    g_tavernSceneShowMapCity = -1;
    g_tavernSceneShowMapCityFlags = -1;
    g_tavernSceneShowMapZoom = -1;
    g_tavernSceneShowMapMode = -1;
    g_tavernScenePictureCalls = 0;
    g_tavernScenePictureId = -1;
    g_tavernScenePopScreenCalls = 0;
    g_tavernSceneCreateVillainShipCalls = 0;
    g_tavernSceneAddVillainQuestCalls = 0;
    g_tavernSceneVillainUpdateCalls = 0;
    g_tavernSceneVillainUpdateQuest = -1;
    g_tavernSceneGossipHelperCalls = 0;
    g_tavernSceneGossipHelperResults[0] = 0;
    g_tavernSceneGossipHelperResults[1] = 0;
    g_tavernSceneGossipHelperOutput.clear();
    s_tavernSceneCommands.clear();
    s_tavernSceneCommandIndex = 0;
    s_tavernSceneMessageBoxResults.clear();
    s_tavernSceneMessageBoxResultIndex = 0;
}

void SetTavernSceneCommandSequence(const int* commands, std::size_t count) {
    s_tavernSceneCommands.assign(commands, commands + count);
    s_tavernSceneCommandIndex = 0;
}

void SetTavernSceneMessageBoxResults(const int* results, std::size_t count) {
    s_tavernSceneMessageBoxResults.assign(results, results + count);
    s_tavernSceneMessageBoxResultIndex = 0;
}

int TavernSceneBartenderCommand() { return TC_Person + TS_Bartender; }
int TavernSceneBarmaidCommand() { return TC_Person + TS_Barmaid; }
int TavernSceneRecruitCommand() { return TC_Person + TS_Recruits; }
int TavernSceneTravelerCommand() { return TC_Person + TS_MysteriousTraveler; }
int TavernSceneLeaveCommand() { return TC_Leave; }

void BeginTownScene(int, int) {
    ++g_tavernSceneBeginCalls;
}

void EndTownScene() {
    ++g_tavernSceneEndCalls;
}

void PlayTownSceneAnimation(int animation) {
    g_townSceneAnimation = animation;
}

void SetTavernLighting(int) {}
unsigned int DrawTownScene() { return 0; }

int ChooseTavernPerson(int) {
    ++g_tavernSceneChooseCalls;
    g_tavernSceneIntro = g_strBuffer;
    if (s_tavernSceneCommandIndex < s_tavernSceneCommands.size()) {
        return s_tavernSceneCommands[s_tavernSceneCommandIndex++];
    }
    return TC_Leave;
}

void TavernSceneCaptureMessageBox() {
    ++g_tavernSceneMessageBoxCalls;
    g_tavernSceneMessageBoxes.push_back(g_strBuffer);
}

int TavernSceneNextMessageBoxResult() {
    if (s_tavernSceneMessageBoxResultIndex < s_tavernSceneMessageBoxResults.size()) {
        return s_tavernSceneMessageBoxResults[s_tavernSceneMessageBoxResultIndex++];
    }
    return MBR_TIMED_OUT;
}

int GetRoomForMoreCrew() { return 1; }
int CommentAboutDaughterOrUpgradeOrGoods(int) {
    const int call = g_tavernSceneGossipHelperCalls++;
    if (call < 2 && g_tavernSceneGossipHelperResults[call] != 0) {
        std::strcpy(g_strBuffer, g_tavernSceneGossipHelperOutput.c_str());
        return 1;
    }
    return 0;
}
int CommentAboutNearbyVillainQuests(int) { return 0; }
int GetRoughDistanceToCity(int, int) { return 0; }
int GetRoughDistanceBetweenShips(int, int) { return 0; }
void SortTopPirates() {}
void AddCityFavorAndUpdateLog(int, int) {}
int GetCityProsperity(int) { return 100; }
void PushTownScreenState() {}
void SetMessagePicture(int picture, int) {
    ++g_tavernScenePictureCalls;
    g_tavernScenePictureId = picture;
}
void ShowMap(int, int, int zoom, int mode, MapOverlayFn, bool, int city) {
    ++g_tavernSceneShowMapCalls;
    g_tavernSceneShowMapCity = city;
    g_tavernSceneShowMapCityFlags = city >= 0 && city < CITY_COUNT ? g_cityStats[city].flags : -1;
    g_tavernSceneShowMapZoom = zoom;
    g_tavernSceneShowMapMode = mode;
}
void ShowShipRouteOnMap(const char* title, int shipIndex, int routeKind) {
    ++g_tavernSceneRouteCalls;
    g_tavernSceneRouteTitle = title != NULL ? title : "";
    g_tavernSceneRouteShip = shipIndex;
    g_tavernSceneRouteKind = routeKind;
}
void PushCamera(NiCameraPtr) {}
void PopCamera() {}
void PushModelCamera(SceneModel*, const char*) {}
void ShowSnapPicture() {}
void CaptureSceneFade() { ++g_tavernSceneFadeCalls; }
void StartTavernSounds(int, int, bool, bool) { ++g_tavernSceneStartAudioCalls; }
void StopTavernSounds(bool, bool) { ++g_tavernSceneStopAudioCalls; }
void StartTownSounds(bool) {}
void StopTownSounds(bool) {}
void PlayTownAmbience(int) {}
void StopTownAmbience(float) {}
void QueueStopAllMusic(float) {}
void ReleaseSound2D(Sound2D** sound) {
    if (sound != NULL) *sound = NULL;
}
void ForgetSound2D(Sound2D** sound) {
    if (sound != NULL) *sound = NULL;
}

void SetInputFlushing(bool) {}
void TavernSceneFlushInput() { ++g_tavernSceneInputFlushCalls; }
void TavernScenePopScreen() { ++g_tavernScenePopScreenCalls; }
eDuelingSkill GetRandomDuelingSkill(bool) { return static_cast<eDuelingSkill>(0); }
eDuelingSkill g_enemySpecialMove = static_cast<eDuelingSkill>(0);
void StopSailingSounds() {}
void ReturnToSailingScreen(bool) {}
void StartLandSounds(bool) {}
void MaroonOnDesertIsland(int) {}
void StartSeaSounds(bool) {}
void RemoveShipFromFleet(int) {}
void SetGoodPrices(int) {}
void EndShipGroupMission(int, int) {}
void SpendTimeInPrison(int city) {
    ++g_tavernScenePrisonCalls;
    g_tavernScenePrisonCity = city;
    g_tavernScenePrisonText = g_strBuffer;
}
void PlayFoundPersonAnimationAndUpdateState(int kind, int city, bool) {
    ++g_tavernSceneFoundPersonCalls;
    g_tavernSceneFoundPersonKind = kind;
    g_tavernSceneFoundPersonCity = city;
    g_tavernSceneFoundPersonText = g_strBuffer;
}
void UpdateCrewAndCargoAllocation(int, int) {}
void UpdateVillainQuestInfo(int quest) {
    ++g_tavernSceneVillainUpdateCalls;
    g_tavernSceneVillainUpdateQuest = quest;
}
int GetClosestVillainQuestInfo(int, int) { return 0; }
int GetVillainQuestInfo(int, int) { return 0; }
void ShowVillainQuestSummary(int) { ++g_tavernSceneQuestSummaryCalls; }
int AddVillainQuest(eVillainQuestType type, int shipIndex, int missionIndex, eVillain villain) {
    ++g_tavernSceneAddVillainQuestCalls;
    const int questIndex = 1;
    VillainQuest& quest = g_villainQuests[questIndex];
    std::memset(&quest, 0xff, sizeof(quest));
    quest.type = static_cast<short>(type);
    quest.targetShip = static_cast<short>(shipIndex);
    quest.missionIndex = static_cast<short>(missionIndex);
    quest.villain = villain;
    quest.flags = VQF_Active;
    return questIndex;
}
int CreateVillainShip(int, int) {
    ++g_tavernSceneCreateVillainShipCalls;
    return 30;
}
int GiveMapPiece(eMapQuestType quest, int x, int, int piece, bool) {
    ++g_tavernSceneMapPieceCalls;
    g_tavernSceneMapPieceQuest = quest;
    g_tavernSceneMapPieceKind = piece;
    // This seam owns only deterministic map-site setup; the real VisitTavern caller and choice handling remain live.
    if (quest == MQ_BuriedTreasure && piece == MAP_PIECE_START && g_mapQuests[quest].xPosLo == 0) {
        g_mapQuests[quest].xPosLo = x + 1;
    }
    return 0;
}
static int s_tavernSceneDuelOutcome = DO_Lost;
void SetTavernSceneDuelOutcome(int outcome) { s_tavernSceneDuelOutcome = outcome; }
DuelOutcome* Duel(int stage, DuelOutcome* result, int, int, int, int opponentLevel,
                  int, eVillain opponent, int, SceneModel*, DuelOptions* options) {
    ++g_tavernSceneDuelCalls;
    g_tavernSceneDuelStage = stage;
    g_tavernSceneDuelOpponentLevel = opponentLevel;
    g_tavernSceneDuelOpponent = opponent;
    g_tavernSceneDuelOpponentLabel = g_strBuffer;
    if (options != NULL) g_tavernSceneLastDuelOptions = *options;
    result->wonLost = static_cast<eDuelOutcome>(s_tavernSceneDuelOutcome);
    result->playerCrew = g_player.crew;
    result->enemyCrew = 0;
    return result;
}
