#pragma once

#include <string>
#include <vector>

namespace TownMenuVisitTest {
struct CapturedCard {
    int timeout = 0;
    int disabledOptions = 0;
    int cityIndex = -1;
    int highlighted = -1;
    std::string text;
};

void Reset();
void SetChoices(const std::vector<int>& choices);
void SetCrewHappiness(int value);
void SetRandomValue(int value);
void FailAppend(const std::string& fragment);
const std::vector<CapturedCard>& Cards();
const std::vector<std::string>& Events();
int MerchantVisits();
int ShipwrightVisits();
int StatusVisits();
int LeaderVisits();
int TavernVisits();
int WaterDetail();
bool LandscapeAttached();
unsigned int StreamingInterval();
int CrewAtAllocation();
int AllocationCalls();
} // namespace TownMenuVisitTest
