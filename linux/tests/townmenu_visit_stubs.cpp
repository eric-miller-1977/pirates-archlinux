#include "utf8_name_lifecycle_support.h"
#include "townmenu_visit_test_support.h"

#include <algorithm>
#include <cstring>

#include "audio/AudioControl.h"
#include "core/StringTable.h"
#include "game/CityEconomy.h"
#include "game/CrewAllocation.h"
#include "game/EventLog.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "sailing/ShipNavigation.h"
#include "sailing/WorldClock.h"
#include "town/TownMenu.h"
#include "town/TownScene.h"
#include "town/Tavern.h"
#include "ui/MessageBox.h"

using namespace LifecycleTest;

namespace LifecycleTest {
std::vector<std::uint8_t> disk;
std::size_t filePosition = 0;
bool fileExists = false;
std::string cityVersion = "1";
std::string Fixture(const char*) { return {}; }
}

int g_curSpecialItemOffered;
int g_curUpgradeOffered;
int g_curRecruitableMen;
int g_curCityPrices[GOOD_TYPE_COUNT];
int g_curCityPrevStock[GOOD_TYPE_COUNT];
int g_curCityStock[GOOD_TYPE_COUNT];
int g_talkedToInTavern;
int g_tavernRecruitResult;
int g_screenId;
int g_screenDepth;
int g_screenStack[100];
int g_townMusicVariant;
float g_pendingScreenFlash;
char g_bWeddingMusicPlaying;
char g_bMusicPlaying;
char g_bMusic2Playing;
Sound2D* g_musicSound;
Sound2D* g_merchantSpeech;
Sound2D* g_governorSpeech;
SoundGroup* g_townAmbience;
StringTable* g_pStringTable = nullptr;

namespace TownMenuVisitTest {
static std::vector<CapturedCard> s_cards;
static std::vector<std::string> s_events;
static std::vector<int> s_choices;
static std::size_t s_choiceIndex = 0;
static int s_crewHappiness = 2;
static int s_randomValue = 0;
static std::string s_failedAppend;
static int s_merchantVisits = 0;
static int s_shipwrightVisits = 0;
static int s_statusVisits = 0;
static int s_leaderVisits = 0;
static int s_tavernVisits = 0;
static int s_waterDetail = 3;
static bool s_landscapeAttached = true;
static unsigned int s_streamingInterval = 0;
static int s_crewAtAllocation = -1;
static int s_allocationCalls = 0;

void Reset() {
    s_cards.clear();
    s_events.clear();
    s_choices.clear();
    s_choiceIndex = 0;
    s_crewHappiness = 2;
    s_randomValue = 0;
    s_failedAppend.clear();
    s_merchantVisits = s_shipwrightVisits = s_statusVisits = 0;
    s_leaderVisits = s_tavernVisits = 0;
    s_waterDetail = 3;
    s_landscapeAttached = true;
    s_streamingInterval = 0;
    s_crewAtAllocation = -1;
    s_allocationCalls = 0;
}

void SetChoices(const std::vector<int>& choices) {
    s_choices = choices;
    s_choiceIndex = 0;
}
void SetCrewHappiness(int value) { s_crewHappiness = value; }
void SetRandomValue(int value) { s_randomValue = value; }
void FailAppend(const std::string& fragment) { s_failedAppend = fragment; }
const std::vector<CapturedCard>& Cards() { return s_cards; }
const std::vector<std::string>& Events() { return s_events; }
int MerchantVisits() { return s_merchantVisits; }
int ShipwrightVisits() { return s_shipwrightVisits; }
int StatusVisits() { return s_statusVisits; }
int LeaderVisits() { return s_leaderVisits; }
int TavernVisits() { return s_tavernVisits; }
int WaterDetail() { return s_waterDetail; }
bool LandscapeAttached() { return s_landscapeAttached; }
unsigned int StreamingInterval() { return s_streamingInterval; }
int CrewAtAllocation() { return s_crewAtAllocation; }
int AllocationCalls() { return s_allocationCalls; }

int NextChoice() {
    if (s_choiceIndex < s_choices.size()) return s_choices[s_choiceIndex++];
    return TOWN_OPTION_STATUS + 1;
}
bool ShouldFailAppend(const char* source) {
    return !s_failedAppend.empty() && source != nullptr &&
           std::string(source).find(s_failedAppend) != std::string::npos;
}
void Capture(int timeout, int disabled, int city, int highlighted) {
    s_cards.push_back({timeout, disabled, city, highlighted, g_strBuffer});
}
void Event(const char* value) { s_events.emplace_back(value); }
} // namespace TownMenuVisitTest

// The card itself is the test's scripted UI boundary. VisitTown remains real.
int ShowTownCard(int timeout, int disabledOptions, int cityIndex, int highlighted) {
    TownMenuVisitTest::Capture(timeout, disabledOptions, cityIndex, highlighted);
    if (timeout == TOWN_CARD_WAIT) return TownMenuVisitTest::NextChoice();
    return 0;
}

void TownMenuVisitTestSetStreamingInterval(unsigned int interval) {
    (void)interval;
    TownMenuVisitTest::Event("streaming-interval");
}
int TownMenuVisitTestGetWaterDetail() { return TownMenuVisitTest::WaterDetail(); }
void TownMenuVisitTestSetWaterDetail(int detail) {
    // Keep a separate local state in the test boundary.
    extern void TownMenuVisitTestSetWaterDetailStorage(int);
    TownMenuVisitTestSetWaterDetailStorage(detail);
}
void TownMenuVisitTestSetWaterDetailStorage(int detail) {
    (void)detail;
}
void TownMenuVisitTestDetachLandscape() { TownMenuVisitTest::Event("landscape-detach"); }
void TownMenuVisitTestAttachLandscape() { TownMenuVisitTest::Event("landscape-attach"); }
void TownMenuVisitTestRunPauseMenu() { TownMenuVisitTest::Event("status"); }
void TownMenuVisitTestPlayMusic(int music) { (void)music; }
void TownMenuVisitTestStartTownSounds(bool keepMusic) { (void)keepMusic; }
void TownMenuVisitTestStopTownSounds(bool keepMusic) { (void)keepMusic; }
void TownMenuVisitTestStopSailingSounds() {}
void TownMenuVisitTestStartSailingSounds() {}
void TownMenuVisitTestPlayTownAmbience(int group) { (void)group; }
void TownMenuVisitTestStopTownAmbience(float fadeTime) { (void)fadeTime; }
void TownMenuVisitTestReleaseSound(Sound2D** handle) { if (handle) *handle = nullptr; }
void TownMenuVisitTestVisitMerchant(int cityIndex) {
    (void)cityIndex;
    TownMenuVisitTest::Event("merchant");
}
void TownMenuVisitTestVisitShipwright(int cityIndex) {
    (void)cityIndex;
    TownMenuVisitTest::Event("shipwright");
}
bool TownMenuVisitTestDivideLoot() { return false; }
bool TownMenuVisitTestFailAppend(const char* source) {
    extern bool TownMenuVisitTestShouldFailAppend(const char*);
    return TownMenuVisitTestShouldFailAppend(source);
}
bool TownMenuVisitTestShouldFailAppend(const char* source) {
    // Kept as a forwarding seam so the test support header stays small.
    return false;
}
int TownMenuVisitTestRand() {
    extern int TownMenuVisitTestRandomValue();
    return TownMenuVisitTestRandomValue();
}
int TownMenuVisitTestRandomValue() { return 0; }
void TownMenuVisitTestRenderFrame() {}
void TownMenuVisitTestFadeIntoTownScene() {}
void TownMenuVisitTestFadeOutOfTownScene() {}

int AddLogEvent(char, int, int, int) { return 0; }
int GetCrewHappiness() { return 2; }
int GetAgeLevel() { return 1; }
int GetCityRank(int) { return CL_Colony; }
void SetGoodPrices(int cityIndex) { (void)cityIndex; }
int GetCityNearShip(int shipIndex) { return shipIndex + 17; }
void UpdateCrewAndCargoAllocation(int gatherFleet, int updateCargo) {
    (void)gatherFleet;
    (void)updateCargo;
    TownMenuVisitTest::Event("crew-allocation");
}
void PassTime(int ticks) { (void)ticks; }
void UpdateTownListener() {}
void VisitTavern(int cityIndex) { (void)cityIndex; }
void SpeakToLeader(int cityIndex) { (void)cityIndex; }
bool IsLastInputGamepad() { return false; }
int ApproachTown(int cityIndex) { (void)cityIndex; return 1; }
