#include <cstdarg>

#include "core/Remarks.h"
#include "game/CityQueries.h"
#include "game/GameGlobals.h"
#include "game/ShipSpawn.h"
#include "utf8_name_lifecycle_support.h"

// The focused helper target links real Missions.cpp/EventLog.cpp. The simple
// MedicineMan fixture uses no ship producer; the immigrant fallback fixture
// records the producer calls and creates one deterministic mission/ship.
int g_tavernChainSpawnCalls = 0;
int g_tavernChainGetShipNameCalls = 0;
bool g_tavernChainUseInvalidShipName = false;

int GetClosestCityEx(int, int, int, int, int, int) {
    return 2;
}

void GetShipName(int shipIndex) {
    ++g_tavernChainGetShipNameCalls;
    if (shipIndex != 30) return;
    std::string shipName("Vessel");
    if (g_tavernChainUseInvalidShipName) {
        shipName.push_back(static_cast<char>(0x98)); // CP1251 undefined byte forces typed fallback.
    }
    LifecycleTest::SetRecord(g_sTmpShipName, shipName, NG_MALE, 0);
}

int SpawnDeliveryMission(int, int targetCity, eShipType shipType, eNation, eMissionType missionType) {
    ++g_tavernChainSpawnCalls;
    const int missionIndex = 1;
    const int shipIndex = 30;
    g_missions[missionIndex] = Mission{};
    g_missions[missionIndex].ship = shipIndex;
    g_missions[missionIndex].basicType = BMT_Delivery;
    g_missions[missionIndex].detailedType = missionType;
    g_missions[missionIndex].city = targetCity;
    g_ships[shipIndex] = Ship{};
    g_ships[shipIndex].type = shipType;
    return missionIndex;
}

void OutputRemarkStringF(const char*, ...) {
    // Diagnostics are asserted through output/state rather than a debugger sink.
}
