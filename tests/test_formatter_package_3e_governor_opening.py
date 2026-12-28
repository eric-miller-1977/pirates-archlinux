#!/usr/bin/env python3
"""Source contract for Governor Package 3E opening messages O01-O06."""

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/town/Governor.cpp").read_text(encoding="utf-8")
RUNTIME_TEST = (ROOT / "linux/tests/formatter_package_3e_governor.cpp").read_text(encoding="utf-8")


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def body_after(start: str, end: str) -> str:
    first = SOURCE.index(start)
    last = SOURCE.index(end, first)
    return SOURCE[first:last]


SPEAK = body_after("void SpeakToLeader(int cityIndex)", "\nnearestEnemy:")
RANK_NAME = body_after(
    "static void FormatGovernorOpeningRankNameMessage",
    "static void FormatGovernorLostCityStory",
)
LOST_CITY = body_after(
    "static void FormatGovernorLostCityStory",
    "static const char s_governorEstateGrantText[]",
)
TEST_RUNNER = body_after(
    "bool GovernorTestRunSpeakToLeader",
    "\n#endif",
)

# Exact and separate source ownership. Keep punctuation, spaces and newlines.
require(r"""static const char s_governorRescuedDaughterOpening[] =
    "'Father, brave @RANK @PCNAME has rescued me from the evil Colonel Mendoza!'\n";""" in SOURCE,
        "O01 source fragment changed")
require(r"""static const char s_governorLostCityStoryOpening[] =
    "'I have an amazing story to tell you, my love. ";""" in SOURCE,
        "O02 source fragment or trailing space changed")
require(r"""static const char s_governorLostCityMapPiece[] =
    "While held captive I managed to obtain this piece of a map to the legendary lost "
    "city of the @LOSTCITY! ";""" in SOURCE,
        "O03 source fragment or trailing space changed")
require(r"""static const char s_governorLostCityStoryEnding[] =
    "I will trust it to you for safekeeping.'\n";""" in SOURCE,
        "O04 source fragment changed")
require(r"""static const char s_governorRingRequest[] =
    "'Father, I have much to tell you. However, I believe when @RANK @PCNAME returns he will "
    "have a very important question to ask you!'\n";""" in SOURCE,
        "O05 source fragment changed")
require(r"""static const char s_governorOrdinaryGreeting[] =
    "My dear @RANK @PCNAME, please come in...\n";""" in SOURCE,
        "O06 source fragment changed")

# Typed arguments and snapshot-only legacy callbacks.
require("const int rankSnapshot = rankIndex;" in RANK_NAME and
        "const NameRecord nameSnapshot = g_playerName;" in RANK_NAME,
        "RANK/PCNAME legacy replay must capture rank and NameRecord by value")
require("GovernorRankArgument(rankSnapshot)" in RANK_NAME,
        "RANK must use the existing validated typed ListIndex helper")
require("TownUtf8Chain::Argument::Name(nameSnapshot)" in RANK_NAME,
        "PCNAME must use the validated NameRecord bridge")
require("text.SetTokens(source, {rank, playerName}," in RANK_NAME and
        "g_textFormatter.SetText(source, rankSnapshot, nameSnapshot);" in RANK_NAME,
        "O01/O05/O06 must use typed lookup and original captured SetText arguments")
require("g_textFormatter.m_language == LANGUAGE_RUSSIAN && !g_bTalkLikeAPirateDay" in SOURCE,
        "the UTF-8 gate must be Russian and explicitly exclude Pirate Day")
require("if (index < 0 || index >= 4)" in SOURCE and
        "TownUtf8Chain::Argument::ListIndex(static_cast<std::size_t>(index))" in SOURCE,
        "LOSTCITY must validate against its four-entry production token domain")

# C01 must stage three separate source lookups in order and one atomic publish.
require("text.SetLiteral(openingSource" in LOST_CITY and
        "text.AppendTokens(mapPieceSource, {lostCity}" in LOST_CITY and
        "text.AppendLiteral(endingSource" in LOST_CITY and
        "text.Wrap(56, 0);" in LOST_CITY and
        "text.Publish();" in LOST_CITY,
        "C01 must retain O02/O03/O04 as independent source fragments in one atomic chain")
require("g_textFormatter.SetText(s_governorLostCityStoryOpening);" in LOST_CITY and
        "g_textFormatter.AppendText(s_governorLostCityMapPiece, lostCitySnapshot);" in LOST_CITY and
        "g_textFormatter.AppendText(s_governorLostCityStoryEnding);" in LOST_CITY,
        "C01 fallback must replay only the three original formatter operations")
for forbidden in (
    "PlayTownSceneAnimation", "ShowGovernorBox", "StopTownDialogSounds",
    "AddLogEvent", "GiveMapPiece", "totalDanceScore", "romanceProgress",
    "GetRandom", "RandomInt", "rand(",
):
    require(forbidden not in RANK_NAME and forbidden not in LOST_CITY,
            f"formatter helpers/fallback callbacks must not replay side effects or RNG: {forbidden}")

# The test seam must call the actual production entry point and must not reproduce branches.
require("SpeakToLeader(cityIndex);" in TEST_RUNNER,
        "runtime test runner must execute the real SpeakToLeader")
for forbidden in (
    "if (town.romanceProgress", "GF_Married", "nLostCitiesFound",
    "FormatGovernorOpeningRankNameMessage", "FormatGovernorLostCityStory",
    "ShowGovernorBox",
):
    require(forbidden not in TEST_RUNNER,
            f"test runner must not duplicate production branches or formatter calls: {forbidden}")
require("GovernorTestRunOpeningMessage" not in SOURCE and
        "GovernorTestRunOpeningMessage" not in RUNTIME_TEST,
        "the old manual formatter dispatcher must be removed")
require("GOV_OPEN_FAIL_O01" in SOURCE and
        "GOV_OPEN_FAIL_C01_FIRST" in SOURCE and
        "GOV_OPEN_FAIL_C01_MIDDLE" in SOURCE and
        "GOV_OPEN_FAIL_C01_LAST" in SOURCE and
        "GOV_OPEN_FAIL_O05" in SOURCE and
        "GOV_OPEN_FAIL_O06" in SOURCE,
        "single-message and C01 failure injection points must have distinct identifiers")
require("s_governorOpeningTestFailure == operationFailure" in RANK_NAME,
        "single-message fallback must use the operation-specific failure identifier")
require("s_governorOpeningTestFailure == GOV_OPEN_FAIL_C01_FIRST" in LOST_CITY and
        "s_governorOpeningTestFailure == GOV_OPEN_FAIL_C01_MIDDLE" in LOST_CITY and
        "s_governorOpeningTestFailure == GOV_OPEN_FAIL_C01_LAST" in LOST_CITY,
        "C01 first/middle/last failure injection must be independent of O01")
require("GovernorTestRunSpeakToLeader(0, failOperation, ordinary)" in RUNTIME_TEST and
        "RequireSameGovernorOpeningEffects(success, fallback);" in RUNTIME_TEST,
        "runtime tests must compare success and fallback on the full production path")
require("run.eventType == LE_PlayerRescuedDaughter" in RUNTIME_TEST and
        "run.mapPieces.size() == (hasLostCity ? 1u : 0u)" in RUNTIME_TEST and
        "run.releaseCalls == expectedStops * 3" in RUNTIME_TEST,
        "runtime tests must observe the real rescue event and once-only map/sound boundaries")
require("s_governorOpeningBoxes.push_back" in RUNTIME_TEST and
        "g_cities[0].totalDanceScore" in RUNTIME_TEST and
        "g_logEventCount" in RUNTIME_TEST,
        "message-box observations must capture gameplay state at the production consumer")

# Production branch gates, wrap widths, consumers and gameplay side-effect order.
o01 = SPEAK.index("if (romance == RP_Rescued)")
require(SPEAK.index("PlayTownSceneAnimation(GOVERNOR_ANIM_RESCUED);", o01) <
        SPEAK.index("FormatGovernorOpeningRankNameMessage(s_governorRescuedDaughterOpening", o01) <
        SPEAK.index("ShowGovernorBox(g_hudWidth / 8, s_governorDaughterTop, MESSAGE_BOX_NO_TIMEOUT);", o01) <
        SPEAK.index("StopTownDialogSounds();", o01) <
        SPEAK.index("town.totalDanceScore += s_daughterRescueDanceScore;", o01) <
        SPEAK.index("town.romanceProgress++;", o01) <
        SPEAK.index("town.playerFavor++;", o01) <
        SPEAK.index("AddLogEvent(LE_PlayerRescuedDaughter, cityIndex, 0, 0);", o01),
        "O01 must preserve rescued branch and animation/message/score/favor/event order")

c01 = SPEAK.index("if (g_player.nLostCitiesFound < s_daughterMaxLostCityMaps)", o01)
require(SPEAK.index("AddLogEvent(LE_PlayerRescuedDaughter, cityIndex, 0, 0);", o01) < c01 and
        SPEAK.index("FormatGovernorLostCityStory(static_cast<int>(g_player.nLostCitiesFound));", c01) <
        SPEAK.index("g_pendingScreenFlash = s_governorBoxAnchor;", c01) <
        SPEAK.index("PlayTownSceneAnimation(DAUGHTER_ANIM_REWARD_INFO);", c01) <
        SPEAK.index("ShowGovernorBox(g_hudWidth / 8, s_governorDaughterTop, MESSAGE_BOX_NO_TIMEOUT);", c01) <
        SPEAK.index("StopTownDialogSounds();", c01) <
        SPEAK.index("GiveMapPiece(MQ_LostCity, stats.xPosLo, stats.yPosLo, 1, 0);", c01),
        "C01 must retain its map guard and original event/flash/animation/box/sound/map order")

o05 = SPEAK.index("if (!(g_gameFlags & GF_Married))", c01)
require(SPEAK.index("FormatGovernorOpeningRankNameMessage(s_governorRingRequest", o05) <
        SPEAK.index("g_pendingScreenFlash = s_governorBoxAnchor;", o05) <
        SPEAK.index("PlayTownSceneAnimation(DAUGHTER_ANIM_RING_REQUEST);", o05) <
        SPEAK.index("ShowGovernorBox(g_hudWidth / 8, s_governorDaughterTop, MESSAGE_BOX_NO_TIMEOUT);", o05) <
        SPEAK.index("StopTownDialogSounds();", o05),
        "O05 must remain an unmarried-only message before its original presentation actions")

o06 = SPEAK.index("FormatGovernorOpeningRankNameMessage(s_governorOrdinaryGreeting")
require(SPEAK.index("PlayTownSceneAnimation(GOVERNOR_ANIM_GREETING);") < o06 <
        SPEAK.index("g_pendingScreenFlash = s_governorBoxAnchor;", o06) <
        SPEAK.index("ShowGovernorBox(g_hudWidth / 8, g_hudHeight / 12, MESSAGE_BOX_NO_TIMEOUT);", o06) <
        SPEAK.index("StopTownDialogSounds();", o06),
        "O06 must remain on the ordinary greeting path with original presentation order")
require("s_governorOpeningTestStopAfterGreeting" in SPEAK and
        SPEAK.index("s_governorOpeningTestStopAfterGreeting", o06) >
        SPEAK.index("StopTownDialogSounds();", o06) and
        SPEAK.index("goto sayFarewell;", SPEAK.index("s_governorOpeningTestStopAfterGreeting", o06)) >
        SPEAK.index("s_governorOpeningTestStopAfterGreeting", o06),
        "ordinary runtime test exit must happen only after the actual O06 actions and use production farewell")

require("FormatGovernorOpeningRankNameMessage(s_governorRescuedDaughterOpening,\n                                             RankWith(stats.nation), 48, 1);" in SPEAK and
        "FormatGovernorOpeningRankNameMessage(s_governorRingRequest,\n                                                 RankWith(stats.nation), 48, 5);" in SPEAK and
        "FormatGovernorOpeningRankNameMessage(s_governorOrdinaryGreeting,\n                                         RankWith(stats.nation), 48, 6);" in SPEAK,
        "O01/O05/O06 must preserve WordWrap(48, 0) width")
require("text.Wrap(56, 0);" in LOST_CITY and
        "FormatGovernorLostCityStory(static_cast<int>(g_player.nLostCitiesFound));" in SPEAK,
        "C01 must preserve WordWrap(56, 0) width")

print("Governor Package 3E O01-O06 source contract passed")
