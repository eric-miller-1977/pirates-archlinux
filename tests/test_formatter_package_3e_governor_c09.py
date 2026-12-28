#!/usr/bin/env python3
"""Static ownership/order contract for Governor fiancé challenge C09 (O60–O62)."""

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/town/Governor.cpp").read_text(encoding="utf-8")


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def function_body(signature: str) -> str:
    start = SOURCE.index(signature)
    opening = SOURCE.index("{", start)
    depth = 0
    quote = None
    escaped = False
    line_comment = False
    block_comment = False
    i = opening
    while i < len(SOURCE):
        char = SOURCE[i]
        nxt = SOURCE[i + 1] if i + 1 < len(SOURCE) else ""
        if line_comment:
            if char == "\n":
                line_comment = False
            i += 1
            continue
        if block_comment:
            if char == "*" and nxt == "/":
                block_comment = False
                i += 2
            else:
                i += 1
            continue
        if quote is not None:
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif char == quote:
                quote = None
            i += 1
            continue
        if char == "/" and nxt == "/":
            line_comment = True
            i += 2
            continue
        if char == "/" and nxt == "*":
            block_comment = True
            i += 2
            continue
        if char in ("'", '"'):
            quote = char
        elif char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
            if depth == 0:
                return SOURCE[opening : i + 1]
        i += 1
    raise AssertionError(f"unterminated function: {signature}")


BUILD = function_body("static void BuildGovernorFianceChallengeText(")
OWNER = function_body("static void ShowGovernorFianceChallenge(")

ordered = [
    "text.SetTokens(opening,",
    "text.AppendLiteral(attention, [] {",
    "text.AppendLiteral(duel, [] {",
]
cursor = 0
for fragment in ordered:
    position = BUILD.find(fragment, cursor)
    require(position >= 0, f"missing/out-of-order C09 operation: {fragment}")
    cursor = position + len(fragment)
require(BUILD.count("text.AppendLiteral(") == 2,
        "O61 and O62 must remain two separate append operations")
require("GovernorRankArgument(rankIndex), TownUtf8Chain::Argument::Name(g_playerName)" in BUILD,
        "O60 must preserve typed RANK then validated PCNAME arguments")

for source, call in (
    ("s_governorFianceChallengeOpening",
     "SetText(s_governorFianceChallengeOpening, rankIndex, g_playerName)"),
    ("s_governorFianceChallengeAttention",
     "AppendText(s_governorFianceChallengeAttention)"),
    ("s_governorFianceChallengeDuel",
     "AppendText(s_governorFianceChallengeDuel)"),
):
    require(source in BUILD and call in BUILD,
            f"complete C09 legacy replay is missing {source}")

for forbidden in (
    "PlayTownSceneAnimation", "g_pendingScreenFlash", "ShowGovernorBox",
    "GovernorPackage3ECaptureFianceBox", "StopTownDialogSounds",
    "romanceProgress", "stats.flags",
):
    require(forbidden not in BUILD, f"side effect {forbidden} entered the C09 formatter builder")

require("g_textFormatter.m_language == LANGUAGE_RUSSIAN && !g_bTalkLikeAPirateDay" in OWNER,
        "C09 must remain Russian-only and preserve the Talk Like a Pirate Day legacy path")
require(OWNER.index("fianceText.Wrap(56, 0);") <
        OWNER.index("fianceText.Publish();") <
        OWNER.index("PlayTownSceneAnimation(DAUGHTER_ANIM_FIANCE);"),
        "C09 must wrap and publish before the fiancé animation and first box")

owner_order = [
    "PlayTownSceneAnimation(DAUGHTER_ANIM_FIANCE);",
    "g_pendingScreenFlash = s_governorBoxAnchor;",
    "GovernorPackage3ECaptureFianceBox(",
    "StopTownDialogSounds();",
    'g_textFormatter.SetText("As much as I detest the thought of bloodshed',
    "WordWrap(48, 0);",
    "GovernorPackage3ECaptureFianceBox(",
    "StopTownDialogSounds();",
    "stats.flags = (eCityFlags)(stats.flags & ~CF_DaughterCameThisVisit);",
    "town.romanceProgress++;",
]
positions = []
cursor = 0
for fragment in owner_order:
    position = OWNER.find(fragment, cursor)
    require(position >= 0, f"missing/out-of-order C09 owner operation: {fragment}")
    positions.append(position)
    cursor = position + len(fragment)
require(positions == sorted(positions),
        "C09 first box, separate O63, cleanup and state mutation order changed")

branch = SOURCE.index("} else if (romance == RP_GaveJewelry)")
branch_end = SOURCE.index("} else if (romance == RP_WonDuel)", branch)
branch_text = SOURCE[branch:branch_end]
require("ShowGovernorFianceChallenge(stats, town);" in branch_text,
        "RP_GaveJewelry must delegate to the production C09 owner")
require("SetText(" not in branch_text and "AppendText(" not in branch_text,
        "C09 formatter operations must have a single production owner")

print("Governor C09 source contract passed")
