#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "audio/GameAudio.h"
#include "core/TextFormat.h"
#include "core/TextWrap.h"
#include "core/Utf8FormatName.h"
#include "core/Utf8Text.h"
#include "duel/Duel.h"
#include "formatter_package_3a_test_support.h"
#include "game/EventLog.h"
#include "game/GameGlobals.h"
#include "scene/TownInterior.h"
#include "town/TownLeaders.h"
#include "ui/MessageBox.h"

bool GovernorTestFormatPromotionText(int nationalityIndex, int rankIndex, int rankBonusIndex,
                                     int failOperation);
bool GovernorTestRunPromotion(int cityIndex, int failOperation);
bool GovernorTestRunFencingMasterOffer(int cityIndex, unsigned int gameFlags,
                                       int difficulty, int choice, int failOperation);
bool GovernorTestRunFianceChallenge(int cityIndex, int failOperation);

float g_pendingScreenFlash = 0.0f;
Sound2D* g_sceneSpeech = nullptr;
Sound2D* g_daughterSpeech = nullptr;
Sound2D* g_governorSpeech = nullptr;

namespace {
int s_fallbackDiagnostics = 0;
int s_redressCalls = 0;
int s_soundCalls = 0;
int s_animationCalls = 0;
int s_messageBoxCalls = 0;
int s_releaseSpeechCalls = 0;
int s_lastRedressCity = -1;
int s_lastRedressNation = 0;
int s_lastSoundScript = -1;
int s_lastSoundVolume = 0;
int s_lastSoundPan = 0;
int s_lastSoundPitch = 0;
Sound2D** s_lastSoundHandle = nullptr;
float s_lastSoundFadeIn = 0.0f;
int s_lastSoundVariant = 0;
int s_lastAnimation = -1;
std::string s_messageBoxText;
int s_fencingBoxCalls = 0;
int s_fencingBoxX = 0;
int s_fencingBoxY = 0;
unsigned int s_fencingBoxTimeout = 0;
int s_fencingStopMansionCalls = 0;
bool s_fencingStopMansionArgument = false;
int s_fencingPopCameraCalls = 0;
int s_fencingRestoreCameraCalls = 0;
int s_fencingStartGovernorSoundsCalls = 0;
int s_fencingMusicCalls = 0;
int s_fencingDuelCalls = 0;
unsigned int s_fencingFlagsAtDuel = 0;
std::string s_fencingTextAtDuel;
int s_fencingDuelStage = -1;
int s_fencingDuelNation = -1;

struct FianceBoxCall {
    int x;
    int y;
    unsigned int timeout;
    std::string text;
};
bool s_captureFianceEvents = false;
std::vector<std::string> s_fianceEvents;
std::vector<FianceBoxCall> s_fianceBoxes;

void Require(bool condition, const std::string& message)
{
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void ResetEffects()
{
    s_fallbackDiagnostics = 0;
    s_redressCalls = 0;
    s_soundCalls = 0;
    s_animationCalls = 0;
    s_messageBoxCalls = 0;
    s_releaseSpeechCalls = 0;
    s_lastRedressCity = -1;
    s_lastRedressNation = 0;
    s_lastSoundScript = -1;
    s_lastSoundVolume = 0;
    s_lastSoundPan = 0;
    s_lastSoundPitch = 0;
    s_lastSoundHandle = nullptr;
    s_lastSoundFadeIn = 0.0f;
    s_lastSoundVariant = 0;
    s_lastAnimation = -1;
    s_messageBoxText.clear();
    s_fencingBoxCalls = 0;
    s_fencingBoxX = 0;
    s_fencingBoxY = 0;
    s_fencingBoxTimeout = 0;
    s_fencingStopMansionCalls = 0;
    s_fencingStopMansionArgument = false;
    s_fencingPopCameraCalls = 0;
    s_fencingRestoreCameraCalls = 0;
    s_fencingStartGovernorSoundsCalls = 0;
    s_fencingMusicCalls = 0;
    s_fencingDuelCalls = 0;
    s_fencingFlagsAtDuel = 0;
    s_fencingTextAtDuel.clear();
    s_fencingDuelStage = -1;
    s_fencingDuelNation = -1;
    s_captureFianceEvents = false;
    s_fianceEvents.clear();
    s_fianceBoxes.clear();
}

void Initialize(int nation, int rankBeforePromotion)
{
    ResetEffects();
    Package3AInitializeFormatter();
    g_bTalkLikeAPirateDay = false;

    std::memset(g_eventLog, 0, sizeof(g_eventLog));
    g_logEventCount = 0;
    g_strBuffer[0] = '\0';

    g_cityStats[0].nation = static_cast<eNation>(nation);
    g_cityStats[0].flags = CF_None;
    g_player.promotions[nation] = static_cast<short>(rankBeforePromotion);
    g_player.promotionCities[nation] = 37;
    g_player.favorWithNations[nation] = 6;
    g_player.allegiance = NAT_Dutch;
    g_player.morale = 19;
    g_player.stock[GT_Gold] = 1234;
    g_cities[0].playerFavor = 5;
    g_topPirates[0].promotionsEarned = 11;
    g_pendingScreenFlash = 0.0f;
}

std::string WrappedExpected(const std::string& text)
{
    Require(text.size() < sizeof(g_strBuffer), "expected fixture exceeds the production buffer");
    char saved[sizeof(g_strBuffer)];
    std::memcpy(saved, g_strBuffer, sizeof(saved));
    std::memcpy(g_strBuffer, text.data(), text.size());
    g_strBuffer[text.size()] = '\0';
    WordWrap(48, 0);
    const std::string wrapped(g_strBuffer);
    std::memcpy(g_strBuffer, saved, sizeof(saved));
    return wrapped;
}

std::string LegacyWrappedExpected(int nationalityIndex, int rankIndex, int rankBonusIndex)
{
    char saved[sizeof(g_strBuffer)];
    std::memcpy(saved, g_strBuffer, sizeof(saved));
    g_textFormatter.SetText(
        "In recognition of your service to the @NATIONALITY crown, I am pleased to promote you "
        "to the rank of @RANK, Congratulations! ",
        nationalityIndex, rankIndex);
    g_textFormatter.AppendText("(@RANKBONUS in @NATIONALITY ports)\n",
                                rankBonusIndex, nationalityIndex);
    WordWrap(48, 0);
    const std::string wrapped(g_strBuffer);
    std::memcpy(g_strBuffer, saved, sizeof(saved));
    return wrapped;
}

void VerifyPromotionSideEffects(int nation, int rankBeforePromotion)
{
    Require(g_player.promotions[nation] == rankBeforePromotion + 1,
            "the production C06 path must increment the rank exactly once");
    Require(g_player.promotionCities[nation] == 0,
            "the production C06 path must assign the promotion city exactly once");
    Require(g_player.favorWithNations[nation] == 6 && g_cities[0].playerFavor == 6,
            "the production C06 path must preserve national favor and increment town favor once");
    Require(g_player.allegiance == nation,
            "the production C06 path must update allegiance exactly once");
    Require(g_player.morale == 20,
            "the production C06 path must increment morale exactly once");
    Require(g_cityStats[0].flags & CF_PromotedThisVisit,
            "the production C06 path must set the promoted-this-visit flag");
    Require(g_topPirates[0].promotionsEarned == 12,
            "the production C06 path must increment the top-pirate promotion counter exactly once");
    Require(g_logEventCount == 1,
            "the real EventLog::AddLogEvent must append exactly one promotion event");
    Require(g_eventLog[0].type == LE_PlayerGotPromoted &&
            g_eventLog[0].arg1 == (nation << 4 | (rankBeforePromotion + 1)) &&
            g_eventLog[0].arg2 == 0 && g_eventLog[0].arg3 == 0,
            "the promotion event must retain its original type and payload");
    Require(s_redressCalls == 1 && s_lastRedressCity == 0 && s_lastRedressNation == -1,
            "promotion scene redress must occur exactly once with the original arguments");
    Require(s_soundCalls == 1 && s_lastSoundScript == S2D_Generic_FameSting,
            "the promotion fame sound must be queued exactly once");
    Require(s_lastSoundVolume == -1 && s_lastSoundPan == -1 && s_lastSoundPitch == -1 &&
            s_lastSoundHandle == nullptr && s_lastSoundFadeIn == -1.0f && s_lastSoundVariant == -1,
            "the fame sound must retain every original QueuePlaySound2D argument");
    Require(s_animationCalls == 1 && s_lastAnimation == 1070,
            "the promotion animation must play exactly once");
    Require(s_messageBoxCalls == 1,
            "the production C06 path must show exactly one message box");
    Require(s_releaseSpeechCalls == 3,
            "one StopTownDialogSounds call must release the three original speech handles exactly once");
    Require(g_pendingScreenFlash == -0.5f,
            "the original promotion message-box flash must remain in place");
}

void TestRussianRawChain()
{
    Initialize(NAT_Spanish, R_Captain);
    const std::string expected =
        "За верную службу короне Испании вас повышают до звания «Майор». Поздравляем! "
        "(Отныне ремонт кораблей будет обходиться дешевле в портах Испании)\n";

    Require(GovernorTestFormatPromotionText(NAT_Spanish, R_Major, R_Major, 0),
            "Russian C06 O32/O33 raw chain should publish its staged UTF-8 value");
    Require(std::string(g_strBuffer) == expected,
            "raw O32/O33 output must preserve fragment order, punctuation, O32 trailing space, and O33 newline");
}

void TestRussianChainOutput()
{
    Initialize(NAT_Spanish, R_Captain);
    const std::string expected =
        "За верную службу короне Испании вас повышают до звания «Майор». Поздравляем! "
        "(Отныне ремонт кораблей будет обходиться дешевле в портах Испании)\n";
    const std::string expectedWrapped = WrappedExpected(expected);

    Require(GovernorTestRunPromotion(0, 0),
            "successful Russian C06 production path should report the promotion");
    Require(s_messageBoxText == expectedWrapped,
            "the complete O32/O33 Russian message at ShowMessageBox differs after WordWrap(48, 0)");
    Require(std::string(g_strBuffer) == expectedWrapped,
            "the published Governor buffer must match the text captured at the real box boundary");
    Require(s_messageBoxText.find("«Майор»") != std::string::npos,
            "O32 must resolve the post-increment RANK index as Major");
    Require(s_messageBoxText.find("Испании") != std::string::npos,
            "O33 must resolve NATIONALITY after RANKBONUS despite WordWrap inserting line breaks");
    VerifyPromotionSideEffects(NAT_Spanish, R_Captain);
    Require(s_fallbackDiagnostics == 0,
            "valid Russian C06 fragments must not use legacy fallback");
}

void TestTypedTokenDomainsAndOrder()
{
    Initialize(NAT_Dutch, R_Count);
    const std::string expected =
        "За верную службу короне Голландии вас повышают до звания «Маркиз». Поздравляем! "
        "(Теперь купцы будут предлагать гораздо больше товаров в портах Голландии)\n";
    const std::string expectedWrapped = WrappedExpected(expected);

    Require(GovernorTestRunPromotion(0, 0),
            "valid Dutch/Marquis C06 production path should report the promotion");
    Require(s_messageBoxText == expectedWrapped,
            "NATIONALITY, RANK and RANKBONUS substitutions or O33 argument order changed");
    VerifyPromotionSideEffects(NAT_Dutch, R_Count);
    Require(s_fallbackDiagnostics == 0,
            "valid second Russian C06 fixture must not use legacy fallback");
}

void TestAtomicFallback(int failOperation)
{
    Initialize(NAT_Spanish, R_Captain);
    const std::string expectedLegacyWrapped = LegacyWrappedExpected(NAT_Spanish, R_Major, R_Major);

    Require(GovernorTestRunPromotion(0, failOperation),
            "formatting fallback must not suppress the production promotion action");
    Require(s_messageBoxText == expectedLegacyWrapped,
            "whole-chain fallback must replay the original legacy O32, O33 and WordWrap before ShowMessageBox");
    Require(std::string(g_strBuffer) == expectedLegacyWrapped,
            "whole-chain fallback must publish the exact original legacy output buffer");
    Require(s_fallbackDiagnostics == 1,
            "one failed Russian C06 chain must emit exactly one fallback diagnostic");
    VerifyPromotionSideEffects(NAT_Spanish, R_Captain);
}

void InitializeFencingMaster(int language = LANGUAGE_RUSSIAN)
{
    Package3AResetGameState();
    Initialize(NAT_Spanish, R_Captain);
    g_textFormatter.m_language = language;
    g_bTalkLikeAPirateDay = false;
    g_cityStats[0].nation = NAT_Spanish;
    g_difficulty = DIF_Journeyman;
    g_gameFlags = 0;
    g_hudWidth = 640;
    g_hudHeight = 480;
    g_cities[0].daughterBeauty = 0;
}

std::string LegacyFencingMasterWrappedExpected()
{
    char saved[sizeof(g_strBuffer)];
    std::memcpy(saved, g_strBuffer, sizeof(saved));
    g_textFormatter.SetText(
        "I see by the scar on your cheek that you have been wounded in battle. Perhaps a brief "
        "session with my fencing master will sharpen your skills.");
    g_textFormatter.AppendText("\n No, it is but a scratch.\n Well, practice makes perfect.\n");
    WordWrap(48, 0);
    const std::string wrapped(g_strBuffer);
    std::memcpy(g_strBuffer, saved, sizeof(saved));
    return wrapped;
}

std::string RussianFencingMasterWrappedExpected()
{
    const std::string raw =
        "Судя по шраму на твоей щеке, ты был ранен в бою. Возможно, несколько уроков у моего мастера "
        "фехтования помогут тебе отточить мастерство.\n Нет, это просто царапина.\n "
        "Что ж, чем больше практики, чем лучше.\n";
    return WrappedExpected(raw);
}

void VerifyFencingMasterPromptEffects()
{
    Require(s_animationCalls == 1 && s_lastAnimation != -1,
            "the fencing-master animation must run exactly once");
    Require(s_fencingBoxCalls == 1,
            "the original fencing-master message box must be shown exactly once");
    Require(s_fencingBoxX == g_hudWidth / 12 && s_fencingBoxY == g_hudHeight / 16 &&
            s_fencingBoxTimeout == MESSAGE_BOX_NO_TIMEOUT,
            "the fencing-master message-box coordinates and timeout must remain unchanged");
    Require(s_releaseSpeechCalls == 3,
            "StopTownDialogSounds must release each of the three speech handles exactly once");
    Require(g_pendingScreenFlash != 0.0f,
            "the original fencing-master screen flash must remain present");
}

void TestRussianFencingMasterOutput()
{
    InitializeFencingMaster();
    const std::string expectedWrapped = RussianFencingMasterWrappedExpected();

    Require(GovernorTestRunFencingMasterOffer(0, GF_LostDuel | GF_InTownScene,
                                               DIF_Journeyman, 0, 0),
            "the original lost-duel/easy-difficulty condition must enter C07");
    Require(s_messageBoxText == expectedWrapped,
            "C07 Russian output mismatch. Expected: [" + expectedWrapped + "] Actual: [" + s_messageBoxText + "]");
    Require(std::string(g_strBuffer) == expectedWrapped,
            "the complete UTF-8 C07 chain must be published before the message box");
    VerifyFencingMasterPromptEffects();
    Require(s_fallbackDiagnostics == 0,
            "a valid Russian C07 chain must not invoke the legacy fallback");
    Require(s_fencingDuelCalls == 0,
            "the scratch choice must not start a duel");
    Require((g_gameFlags & GF_LostDuel) == 0 && (g_gameFlags & GF_InTownScene) != 0,
            "C07 must clear only the lost-duel flag and preserve unrelated game flags");
}

void TestNonRussianFencingMasterOutput()
{
    InitializeFencingMaster(LANGUAGE_ENGLISH_US);
    const std::string expectedWrapped = WrappedExpected(
        "I see by the scar on your cheek that you have been wounded in battle. Perhaps a brief "
        "session with my fencing master will sharpen your skills."
        "\n No, it is but a scratch.\n Well, practice makes perfect.\n");

    Require(GovernorTestRunFencingMasterOffer(0, GF_LostDuel, DIF_Apprentice, 0, 0),
            "the non-Russian lost-duel branch must remain active");
    Require(s_messageBoxText == expectedWrapped,
            "non-Russian locales must retain the original legacy C07 formatting output");
    VerifyFencingMasterPromptEffects();
    Require(s_fallbackDiagnostics == 0,
            "the non-Russian legacy path is not a UTF-8 failure");
    Require(s_fencingDuelCalls == 0,
            "the scratch choice must not start a duel");
}

void TestPirateDayKeepsLegacyFencingMasterPath()
{
    InitializeFencingMaster(LANGUAGE_RUSSIAN);
    g_bTalkLikeAPirateDay = true;
    const std::string expectedWrapped = LegacyFencingMasterWrappedExpected();

    Require(GovernorTestRunFencingMasterOffer(0, GF_LostDuel, DIF_Journeyman, 0, 0),
            "C07 must remain available when Pirate Day is active");
    Require(s_messageBoxText == expectedWrapped,
            "Russian Pirate Day must use the original OnTextFormatted legacy chain");
    VerifyFencingMasterPromptEffects();
    Require(s_fallbackDiagnostics == 0,
            "the intentional Pirate Day legacy path is not a UTF-8 formatting failure");
    Require(s_fencingDuelCalls == 0,
            "the Pirate Day scratch choice must not start a duel");
}

void TestFencingMasterAtomicFallback(int failOperation)
{
    InitializeFencingMaster();
    const std::string expectedLegacyWrapped = LegacyFencingMasterWrappedExpected();

    Require(GovernorTestRunFencingMasterOffer(0, GF_LostDuel, DIF_Journeyman, 0, failOperation),
            "a failed UTF-8 C07 chain must not suppress the original offer");
    Require(s_messageBoxText == expectedLegacyWrapped,
            "failure at either C07 operation must replay both legacy formatter operations and WordWrap");
    Require(std::string(g_strBuffer) == expectedLegacyWrapped,
            "complete C07 legacy replay must publish the same output shown by the message box");
    VerifyFencingMasterPromptEffects();
    Require(s_fallbackDiagnostics == 1,
            "one failed C07 chain must emit exactly one fallback diagnostic");
    Require(s_fencingDuelCalls == 0,
            "formatter fallback must not change the scratch choice into a duel");
}

void TestFencingMasterConditionAndPracticeChoice()
{
    InitializeFencingMaster();
    Require(!GovernorTestRunFencingMasterOffer(0, GF_InTownScene, DIF_Journeyman, 1, 0),
            "C07 must not run without GF_LostDuel");
    Require(s_animationCalls == 0 && s_fencingBoxCalls == 0 && s_releaseSpeechCalls == 0 &&
            g_gameFlags == GF_InTownScene,
            "the absent-lost-duel path must not run scene, sound or game-state actions");

    InitializeFencingMaster();
    Require(!GovernorTestRunFencingMasterOffer(0, GF_LostDuel, DIF_Adventurer, 1, 0),
            "C07 must not run at or above DIF_Adventurer");
    Require(s_animationCalls == 0 && s_fencingBoxCalls == 0 && s_releaseSpeechCalls == 0 &&
            g_gameFlags == GF_LostDuel,
            "the high-difficulty path must leave the lost-duel state untouched");

    InitializeFencingMaster();
    char savedInstructorBuffer[sizeof(g_strBuffer)];
    std::memcpy(savedInstructorBuffer, g_strBuffer, sizeof(savedInstructorBuffer));
    g_textFormatter.SetText("Instructor");
    const std::string expectedInstructorLabel(g_strBuffer);
    std::memcpy(g_strBuffer, savedInstructorBuffer, sizeof(savedInstructorBuffer));

    Require(GovernorTestRunFencingMasterOffer(0, GF_LostDuel | GF_InTownScene,
                                               DIF_Apprentice, 1, 0),
            "the practice choice must run inside the original C07 condition");
    VerifyFencingMasterPromptEffects();
    Require(s_fencingDuelCalls == 1 && s_fencingDuelStage == DST_GardenPool &&
            s_fencingDuelNation == NAT_Spanish,
            "the practice choice must call the original fencing-master duel exactly once");
    Require((s_fencingFlagsAtDuel & GF_LostDuel) != 0 &&
            (s_fencingFlagsAtDuel & GF_Practice) != 0,
            "GF_LostDuel and GF_Practice must retain their original state when Duel starts");
    Require(s_fencingTextAtDuel == expectedInstructorLabel,
            "the separate legacy Instructor label must retain its original formatter output");
    Require(s_fencingStopMansionCalls == 1 && s_fencingStopMansionArgument,
            "the mansion sound cleanup must run exactly once with stopMusic=true");
    Require(s_fencingPopCameraCalls == 1 && s_fencingRestoreCameraCalls == 1,
            "the camera must be popped and restored exactly once around the duel");
    Require(s_fencingStartGovernorSoundsCalls == 1 && s_fencingMusicCalls == 1,
            "the governor scene sounds and music must each restart exactly once");
    Require((g_gameFlags & GF_Practice) == 0 && (g_gameFlags & GF_LostDuel) == 0 &&
            (g_gameFlags & GF_InTownScene) != 0,
            "the practice and lost-duel flags must be cleared without disturbing unrelated flags");
    Require(s_fallbackDiagnostics == 0,
            "the valid Russian C07 chain must not fall back while handling the practice choice");
}

const char kFianceOpening[] =
    "'@RANK @PCNAME, I was so hoping you would return. ";
const char kFianceAttention[] =
    "However, your generous gift has come to the attention of my fiance, a very jealous senior "
    "lieutenant. ";
const char kFianceDuel[] =
    "In fact, he has challenged you to a duel upon your next visit!\n";
const char kFianceO63[] =
    "As much as I detest the thought of bloodshed, I do hope that you will prove yourself to be "
    "a fearless swordsman upon your return.\n";

void InitializeFianceChallenge(int language = LANGUAGE_RUSSIAN, bool pirateDay = false)
{
    Package3AResetGameState();
    Initialize(NAT_Spanish, R_Captain);
    Package3ASetPlayerNames();
    g_textFormatter.m_language = language;
    g_bTalkLikeAPirateDay = pirateDay;
    g_cityStats[0].nation = NAT_Spanish;
    g_cityStats[0].flags = (eCityFlags)(CF_DaughterCameThisVisit | CF_MetDaughter);
    g_cities[0].romanceProgress = RP_GaveJewelry;
    g_hudWidth = 640;
    g_hudHeight = 480;
    g_pendingScreenFlash = 0.0f;
    s_captureFianceEvents = true;
}

std::string ExpectedFianceUtf8Fragment(const char* source,
                                       const std::vector<Utf8FormatArgument>& arguments)
{
    Utf8Text formatted;
    Require(g_textFormatter.FormatUtf8(source, arguments, &formatted),
            std::string("reference FormatUtf8 failed for C09 fragment: ") + source);
    const std::string_view bytes = formatted.Bytes();
    return std::string(bytes.data(), bytes.size());
}

std::string WrappedExpectedAtWidth(const std::string& text, int width)
{
    Require(text.size() < sizeof(g_strBuffer), "C09 expected fixture exceeds the production buffer");
    char saved[sizeof(g_strBuffer)];
    std::memcpy(saved, g_strBuffer, sizeof(saved));
    std::memcpy(g_strBuffer, text.data(), text.size());
    g_strBuffer[text.size()] = '\0';
    WordWrap(width, 0);
    const std::string wrapped(g_strBuffer);
    std::memcpy(g_strBuffer, saved, sizeof(saved));
    return wrapped;
}

std::string RussianFianceFirstWrappedExpected()
{
    const auto playerName = Utf8FormatName::TryCreate(g_playerName);
    Require(playerName.has_value(), "C09 PCNAME must have valid UTF-8 NameRecord metadata");
    std::string raw;
    raw += ExpectedFianceUtf8Fragment(
        kFianceOpening, {Utf8FormatArgument::ListIndex(R_Captain), *playerName});
    raw += ExpectedFianceUtf8Fragment(kFianceAttention, {});
    raw += ExpectedFianceUtf8Fragment(kFianceDuel, {});
    return WrappedExpectedAtWidth(raw, 56);
}

std::string LegacyFianceFirstWrappedExpected()
{
    char saved[sizeof(g_strBuffer)];
    std::memcpy(saved, g_strBuffer, sizeof(saved));
    g_textFormatter.SetText(kFianceOpening, R_Captain, g_playerName);
    g_textFormatter.AppendText(kFianceAttention);
    g_textFormatter.AppendText(kFianceDuel);
    WordWrap(56, 0);
    const std::string wrapped(g_strBuffer);
    std::memcpy(g_strBuffer, saved, sizeof(saved));
    return wrapped;
}

std::string LegacyFianceO63WrappedExpected()
{
    char saved[sizeof(g_strBuffer)];
    std::memcpy(saved, g_strBuffer, sizeof(saved));
    g_textFormatter.SetText(kFianceO63);
    WordWrap(48, 0);
    const std::string wrapped(g_strBuffer);
    std::memcpy(g_strBuffer, saved, sizeof(saved));
    return wrapped;
}

void VerifyFianceChallengeEffects(const std::string& firstExpected,
                                  const std::string& secondExpected)
{
    Require(s_fianceBoxes.size() == 2,
            "C09 must show exactly the fiancé challenge and separate O63 message boxes");
    Require(s_fianceBoxes[0].text == firstExpected,
            "C09 O60–O62 first-box output mismatch. Expected: [" + firstExpected +
                "] Actual: [" + s_fianceBoxes[0].text + "]");
    Require(s_fianceBoxes[1].text == secondExpected,
            "the independent legacy O63 second-box output must remain unchanged");
    Require(std::string(g_strBuffer) == secondExpected,
            "O63 must remain the final legacy message after the second box");
    Require(s_fianceBoxes[0].x == g_hudWidth / 8 && s_fianceBoxes[0].y == 8 &&
                s_fianceBoxes[0].timeout == MESSAGE_BOX_NO_TIMEOUT,
            "C09 first message box coordinates and timeout must remain unchanged");
    Require(s_fianceBoxes[1].x == g_hudWidth / 6 && s_fianceBoxes[1].y == 16 &&
                s_fianceBoxes[1].timeout == MESSAGE_BOX_NO_TIMEOUT,
            "the separate O63 box coordinates and timeout must remain unchanged");
    const std::vector<std::string> expectedEvents = {
        std::string("animation:") + std::to_string(DAUGHTER_ANIM_FIANCE),
        "box", "release", "release", "release",
        "box", "release", "release", "release"
    };
    Require(s_fianceEvents == expectedEvents,
            "C09 must preserve fiancé animation, first box, sound cleanup, O63 box and second cleanup order");
    Require(s_animationCalls == 1 && s_lastAnimation == DAUGHTER_ANIM_FIANCE,
            "C09 must play its fiancé animation exactly once");
    Require(s_releaseSpeechCalls == 6,
            "each of the two StopTownDialogSounds calls must release all three speech handles");
    Require(g_pendingScreenFlash != 0.0f,
            "the original C09 screen flash must remain present");
    Require(g_cities[0].romanceProgress == static_cast<int>(RP_GaveJewelry) + 1,
            "C09 must advance romance progress exactly once after both boxes");
    Require((g_cityStats[0].flags & CF_DaughterCameThisVisit) == 0 &&
                (g_cityStats[0].flags & CF_MetDaughter) != 0,
            "C09 must clear only CF_DaughterCameThisVisit and preserve unrelated city flags");
}

void TestRussianFianceChallenge()
{
    InitializeFianceChallenge();
    const std::string firstExpected = RussianFianceFirstWrappedExpected();
    const std::string secondExpected = LegacyFianceO63WrappedExpected();
    Require(GovernorTestRunFianceChallenge(0, 0), "production C09 handler must run");
    VerifyFianceChallengeEffects(firstExpected, secondExpected);
    Require(s_fallbackDiagnostics == 0, "valid Russian C09 must not fall back");
}

void TestLegacyFianceChallenge(int language, bool pirateDay)
{
    InitializeFianceChallenge(language, pirateDay);
    const std::string firstExpected = LegacyFianceFirstWrappedExpected();
    const std::string secondExpected = LegacyFianceO63WrappedExpected();
    Require(GovernorTestRunFianceChallenge(0, 0), "C09 must run through intentional legacy path");
    VerifyFianceChallengeEffects(firstExpected, secondExpected);
    Require(s_fallbackDiagnostics == 0,
            "intentional non-Russian / Pirate-Day legacy path must not report UTF-8 fallback");
}

void TestFianceChallengeAtomicFallback(int failOperation)
{
    InitializeFianceChallenge();
    const std::string firstExpected = LegacyFianceFirstWrappedExpected();
    const std::string secondExpected = LegacyFianceO63WrappedExpected();
    Require(GovernorTestRunFianceChallenge(0, failOperation),
            "formatting failure must not suppress either C09/O63 dialogue box");
    VerifyFianceChallengeEffects(firstExpected, secondExpected);
    Require(s_fallbackDiagnostics == 1, "one C09 failure must report one complete legacy fallback");
}

} // namespace

int GovernorPackage3ECaptureFianceBox(int x, int y, unsigned int timeoutMs, const char* text)
{
    if (s_captureFianceEvents) {
        s_fianceEvents.emplace_back("box");
    }
    s_fianceBoxes.push_back({x, y, timeoutMs, text != nullptr ? text : ""});
    return 0;
}

void OutputRemarkStringF(const char*, ...)
{
    ++s_fallbackDiagnostics;
}

void RedressTownScenePlayer(int cityIndex, int nation)
{
    ++s_redressCalls;
    s_lastRedressCity = cityIndex;
    s_lastRedressNation = nation;
}

void PlayTownSceneAnimation(int animation)
{
    ++s_animationCalls;
    s_lastAnimation = animation;
    if (s_captureFianceEvents) {
        s_fianceEvents.emplace_back(std::string("animation:") + std::to_string(animation));
    }
}

// ShowMessageBox receives this callback but does not invoke it in the promotion test harness.
unsigned int DrawTownScene()
{
    return 0;
}

void ReleaseSound2D(Sound2D** handle)
{
    ++s_releaseSpeechCalls;
    if (s_captureFianceEvents) {
        s_fianceEvents.emplace_back("release");
    }
    if (handle != nullptr) {
        *handle = nullptr;
    }
}

int GovernorPackage3ECaptureFencingMasterBox(int x, int y, unsigned int timeoutMs,
                                             const char* text, int choice)
{
    ++s_fencingBoxCalls;
    s_fencingBoxX = x;
    s_fencingBoxY = y;
    s_fencingBoxTimeout = timeoutMs;
    s_messageBoxText = text != nullptr ? text : "";
    return choice;
}

void GovernorPackage3ERecordFencingStopMansionSounds(bool stopMusic)
{
    ++s_fencingStopMansionCalls;
    s_fencingStopMansionArgument = stopMusic;
}

void GovernorPackage3ERecordFencingPopCamera()
{
    ++s_fencingPopCameraCalls;
}

void GovernorPackage3ERecordFencingRestoreTownCamera()
{
    ++s_fencingRestoreCameraCalls;
}

void GovernorPackage3ERecordFencingStartGovernorSounds()
{
    ++s_fencingStartGovernorSoundsCalls;
}

void GovernorPackage3ERecordFencingMusic()
{
    ++s_fencingMusicCalls;
}

DuelOutcome* Duel(int stage, DuelOutcome* pOutcome, int playerCrew, int playerLevel, int opponentCrew,
                  int opponentLevel, int nation, eVillain villain, int pirateCaptain, SceneModel* tavernInterface,
                  DuelOptions* options)
{
    (void)playerCrew;
    (void)playerLevel;
    (void)opponentCrew;
    (void)opponentLevel;
    (void)villain;
    (void)pirateCaptain;
    (void)tavernInterface;
    (void)options;
    ++s_fencingDuelCalls;
    s_fencingFlagsAtDuel = g_gameFlags;
    s_fencingTextAtDuel = g_strBuffer;
    s_fencingDuelStage = stage;
    s_fencingDuelNation = nation;
    pOutcome->wonLost = DO_Won;
    return pOutcome;
}

int GovernorPackage3ECaptureMessageBox(const char* text)
{
    ++s_messageBoxCalls;
    s_messageBoxText = text != nullptr ? text : "";
    return 1;
}

void GovernorPackage3ERecordQueuedSound(int script, int volume, int pan, int pitch,
                                        Sound2D** handle, float fadeIn, int variant)
{
    ++s_soundCalls;
    s_lastSoundScript = script;
    s_lastSoundVolume = volume;
    s_lastSoundPan = pan;
    s_lastSoundPitch = pitch;
    s_lastSoundHandle = handle;
    s_lastSoundFadeIn = fadeIn;
    s_lastSoundVariant = variant;
}

int main(int argc, char** argv)
{
    try {
        Require(argc == 2, "expected one Governor formatter scenario name");
        const std::string scenario(argv[1]);
        if (scenario == "russian_raw_chain") {
            TestRussianRawChain();
        } else if (scenario == "russian_chain_output") {
            TestRussianChainOutput();
        } else if (scenario == "typed_token_domains") {
            TestTypedTokenDomainsAndOrder();
        } else if (scenario == "first_fragment_fallback") {
            TestAtomicFallback(1);
        } else if (scenario == "second_fragment_fallback") {
            TestAtomicFallback(2);
        } else if (scenario == "c07_russian_output") {
            TestRussianFencingMasterOutput();
        } else if (scenario == "c07_non_russian_legacy") {
            TestNonRussianFencingMasterOutput();
        } else if (scenario == "c07_pirate_day_legacy") {
            TestPirateDayKeepsLegacyFencingMasterPath();
        } else if (scenario == "c07_first_fragment_fallback") {
            TestFencingMasterAtomicFallback(1);
        } else if (scenario == "c07_second_fragment_fallback") {
            TestFencingMasterAtomicFallback(2);
        } else if (scenario == "c07_condition_and_choice") {
            TestFencingMasterConditionAndPracticeChoice();
        } else if (scenario == "c09_russian_output") {
            TestRussianFianceChallenge();
        } else if (scenario == "c09_non_russian_legacy") {
            TestLegacyFianceChallenge(LANGUAGE_ENGLISH_US, false);
        } else if (scenario == "c09_pirate_day_legacy") {
            TestLegacyFianceChallenge(LANGUAGE_RUSSIAN, true);
        } else if (scenario == "c09_first_fragment_fallback") {
            TestFianceChallengeAtomicFallback(1);
        } else if (scenario == "c09_middle_fragment_fallback") {
            TestFianceChallengeAtomicFallback(2);
        } else if (scenario == "c09_last_fragment_fallback") {
            TestFianceChallengeAtomicFallback(3);
        } else {
            throw std::runtime_error("unknown Governor formatter scenario: " + scenario);
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
