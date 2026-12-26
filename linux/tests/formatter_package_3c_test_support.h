#pragma once

#include <string>
#include <vector>

#include "ui/MessageBox.h"

namespace Package3C {
struct MessageBoxEvent {
    std::string text;
    unsigned int timeoutMs = 0;
    int x = 0;
    int y = 0;
    bool pirateModelPresent = false;
};

void Reset();
void SetChoices(const std::vector<int>& choices);
void SetRandomSequence(const std::vector<int>& values);
void SetClosestCityResult(int nation, int city);
void SetClosestCityMask(int nationMask, int city);
void SetClosestCityMissionResult(int result);

const std::vector<MessageBoxEvent>& Messages();
int LeaderSceneBegins();
int LeaderSceneEnds();
int PirateSceneBegins();
int PirateSceneEnds();
int PirateModelPresentAtMessage();
int SpawnedDeliveryMissions();
int LastSpawnedMissionType();
int AddedLogEvents();
int LastLogEventType();
int LastLogEventArg1();
int LastLogEventArg2();
int LastLogEventArg3();
int UpdatedVillainQuests();
int RandomCalls();
int LastPirateSceneCaptain();
} // namespace Package3C

int Package3CUtf8FallbackLogCount();
const char* Package3CLastUtf8FallbackLog();

int Package3CCaptureMessageBox(int x, int y, const char* image, unsigned int disabledOptions,
                               unsigned int timeoutMs, MessageBoxSceneFn drawScene,
                               MessageBoxFrameFn onFrame, int defaultOption, bool playMusic, bool noEscape);
int Package3CGetClosestCity(int xPosLo, int yPosLo, int nationMask, int maxDistance, int unwantedFlags);
