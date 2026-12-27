#ifndef QUEST_MISSIONS_H
#define QUEST_MISSIONS_H

#include "game/GameTypes.h"

class TavernUtf8Chain;

// The missions (g_missions) and the delivery missions the gossip tells of (g_deliveryMissions). Slot 0 of either is
// never used: an index of 0 means none. A free mission slot has basicType BMT_Invalid. MISSION_COUNT and
// DELIVERY_MISSION_COUNT are in game/GameTypes.h.

// Drops the ship's goods, then food, then cannon, one at a time, until they fit its type's cargo room.
void RemoveExcessLuxuriesFoodAndCannon(int shipIndex);
// The governor of cityIndex asks the player to rescue his daughter from Mendoza: the quest starts now unless one
// for this city is on already. The plea is in g_strBuffer; returns Mendoza's ship.
int CreateMendozaQuest(int cityIndex);
// The quest for Raymondo, who knows where a lost relative is: starts it unless it is on already. The news is in
// g_strBuffer; returns Raymondo's ship, or -1 when every relative is found.
int CreateRaymondoQuest();
int CreateRaymondoQuest(TavernUtf8Chain* textChain);
// The quest for Montalban: starts it unless it is on already. The news is in g_strBuffer ("our family" when a
// relative tells it); returns Montalban's ship, or -1 when he is beaten or his hideout's map is whole.
int GiveMontalbanMission(int bGivenByFamilyMember);
// Appends news of the delivery mission bound for the city nearest to cityIndex, closer than maxDistance, of
// missionTypeFilter's type (-1: any), sending out its ship when it has none yet. Returns the delivery mission's
// index, or 0 when there is none.
int DescribeNearbyDeliveryMission(int cityIndex, int maxDistance, int missionTypeFilter);
int DescribeNearbyDeliveryMission(int cityIndex, int maxDistance, int missionTypeFilter,
                                  TavernUtf8Chain* textChain);
// Appends what the mission's ship is doing ("Delivering ultimatum", the villain's name, ...).
void AppendShipMissionDescription(int missionIndex);
// Takes a free slot for a new mission and gives it to the ship (shipIndex > 0); returns its index, or -1 when all
// are taken.
int AddMission(int shipIndex, eBasicMissionType basicType, int startTown, eMissionType detailedType);
// The mission of the type (missionTypeFilter -1: any detailed type) whose city or ship is nearest to cityIndex; with
// cityIndex -1, the first of the type. Returns -1 when there is none.
int GetClosestCityMission(int cityIndex, eBasicMissionType basicType, eMissionType missionTypeFilter);
// What happens when the mission's ship arrives, is sunk or captured (the news in g_strBuffer, shown when the player
// is near), or the mission is cancelled; for a villain's ship captured, the duel with him. Frees the mission.
void HandleMissionOutcome(int missionIndex, eMissionStatus missionStatus);

#endif
