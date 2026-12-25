#pragma once

class Sound2D;

// Test-only boundaries for the production VisitTown consumer. The game,
/// formatter, token handling, name bridge and WordWrap remain production code.
void TownMenuVisitTestSetStreamingInterval(unsigned int interval);
int TownMenuVisitTestRand();
void TownMenuVisitTestRenderFrame();
void TownMenuVisitTestFadeIntoTownScene();
void TownMenuVisitTestFadeOutOfTownScene();
int TownMenuVisitTestGetWaterDetail();
void TownMenuVisitTestSetWaterDetail(int detail);
void TownMenuVisitTestDetachLandscape();
void TownMenuVisitTestAttachLandscape();
void TownMenuVisitTestRunPauseMenu();
void TownMenuVisitTestPlayMusic(int music);
void TownMenuVisitTestStartTownSounds(bool keepMusic);
void TownMenuVisitTestStopTownSounds(bool keepMusic);
void TownMenuVisitTestStopSailingSounds();
void TownMenuVisitTestStartSailingSounds();
void TownMenuVisitTestPlayTownAmbience(int group);
void TownMenuVisitTestStopTownAmbience(float fadeTime);
void TownMenuVisitTestReleaseSound(Sound2D** handle);
void TownMenuVisitTestVisitMerchant(int cityIndex);
void TownMenuVisitTestVisitShipwright(int cityIndex);
bool TownMenuVisitTestDivideLoot();
bool TownMenuVisitTestFailAppend(const char* source);
