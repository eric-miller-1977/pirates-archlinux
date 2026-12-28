#!/usr/bin/env python3
"""Source ownership/order contract for Governor Package 3E G3E-12 (O34/O35)."""

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/town/Governor.cpp").read_text(encoding="utf-8")


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def body_after(signature: str, end_signature: str) -> str:
    start = SOURCE.index(signature)
    end = SOURCE.index(end_signature, start)
    return SOURCE[start:end]


ESTATE = body_after(
    "static void GrantGovernorEstate",
    "#ifdef PIRATES_MODERN\nstatic void ResetGovernorFavorAfterPromotion",
)
RESET = body_after(
    "static void ResetGovernorFavorAfterPromotion",
    "#endif\n\n#ifdef PIRATES_FORMATTER_PACKAGE_3E_GOVERNOR_TESTING\nvoid GovernorTestRunEstateGrant",
)
SPEAK = body_after("void SpeakToLeader(int cityIndex)", "\nnearestEnemy:")

require('static const char s_governorEstateGrantText[]' in SOURCE and
        'static const char s_governorEstateIncreaseText[]' in SOURCE,
        "O34 and O35 must remain distinct source fragments")
require('I am also pleased to grant you an estate of @NUM acres on the outskirts of town.\\n' in SOURCE and
        'I am happy to increase the size of your estate by @NUM acres.\\n' in SOURCE,
        "the exact original O34/O35 English source strings and newlines must be preserved")
require("if (standing > 0)" in ESTATE,
        "the original positive-standing guard must remain")
require("const bool firstEstate = town.playerEstate == 0;" in ESTATE and
        "firstEstate ? s_governorEstateGrantText : s_governorEstateIncreaseText" in ESTATE,
        "zero estate must select O34 and every nonzero estate must select O35")
require("const int acres = standing * s_governorAcresPerFavor;" in ESTATE,
        "the exact standing * s_governorAcresPerFavor acreage must be snapshotted")
require("g_textFormatter.m_language == LANGUAGE_RUSSIAN && !g_bTalkLikeAPirateDay" in ESTATE,
        "the UTF-8 gate must exclude Pirate Day and all non-Russian locales")
require("text.SetTokens(source, {acreage}," in ESTATE and
        "TownUtf8Chain::Argument::Number(acres)" in ESTATE,
        "the selected independent source fragment must use the typed numeric formatter API")
require("text.Publish();" in ESTATE,
        "the complete selected UTF-8 message must be published before gameplay/UI side effects")
require("g_textFormatter.SetText(source, acres);" in ESTATE,
        "the legacy callback must replay the original SetText with the captured acreage value")
require(ESTATE.index("town.playerEstate += standing;") <
        ESTATE.index("PlayTownSceneAnimation(GOVERNOR_ANIM_AT_PEACE);") <
        ESTATE.index("WordWrap(48, 0);") <
        ESTATE.index("g_pendingScreenFlash = s_governorBoxAnchor;") <
        ESTATE.index("ShowGovernorBox(g_hudWidth / 12, g_hudHeight / 16, MESSAGE_BOX_NO_TIMEOUT);") <
        ESTATE.index("StopTownDialogSounds();") <
        ESTATE.index("g_player.favorWithNations[stats.nation] -= standing;"),
        "estate mutation, animation, wrapping, flash, box, sound cleanup and favor subtraction order changed")
require("#ifdef PIRATES_BUGFIX" in ESTATE and "#endif" in ESTATE,
        "StopTownDialogSounds must remain under the existing PIRATES_BUGFIX guard")
require("PlayTownSceneAnimation" not in ESTATE[ESTATE.index("text.SetTokens"):ESTATE.index("text.Publish();")] and
        "ShowGovernorBox" not in ESTATE[ESTATE.index("text.SetTokens"):ESTATE.index("text.Publish();")],
        "the legacy formatter callback must not contain gameplay or UI side effects")
require("if (g_bResetFavorOnPromotion && promoted && g_player.favorWithNations[stats.nation] > 0)" in RESET and
        "g_player.favorWithNations[stats.nation] = 0;" in RESET,
        "the existing Modern promotion-favor reset condition and assignment must remain unchanged")
require(SPEAK.index("grantEstate:") < SPEAK.index("GrantGovernorEstate(stats, town, standing);") <
        SPEAK.index("ResetGovernorFavorAfterPromotion(stats, promoted);"),
        "SpeakToLeader must preserve the estate/reset ownership and order")

print("Governor G3E-12 O34/O35 source contract passed")
