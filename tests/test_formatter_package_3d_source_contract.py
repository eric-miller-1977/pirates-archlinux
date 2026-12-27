#!/usr/bin/env python3
"""Static source contract for the Tavern formatter migration.

This supplements, but does not replace, production-linked dialogue/gameplay tests.
The Linux game target compiles the real Tavern.cpp. Helper-sink checks guard the
once-only side-effect boundary; the 37-category audit matrix remains separate.
"""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
TAVERN = (ROOT / "src/town/Tavern.cpp").read_text(encoding="utf-8")
ADAPTER = (ROOT / "src/town/TavernUtf8Chain.h").read_text(encoding="utf-8")
CHAIN = (ROOT / "src/town/TownUtf8Chain.h").read_text(encoding="utf-8")
EVENT_LOG = (ROOT / "src/game/EventLog.cpp").read_text(encoding="utf-8")
MISSIONS = (ROOT / "src/quest/Missions.cpp").read_text(encoding="utf-8")


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)




def brace_depth_at(source: str, start: int, end: int) -> int:
    """Return C++ brace depth at end, ignoring comments and quoted literals."""
    depth = 0
    i = start
    while i < end:
        if source.startswith("//", i):
            newline = source.find("\n", i + 2, end)
            i = end if newline < 0 else newline + 1
            continue
        if source.startswith("/*", i):
            close = source.find("*/", i + 2, end)
            i = end if close < 0 else close + 2
            continue
        char = source[i]
        if char in ('"', "'"):
            quote = char
            i += 1
            while i < end:
                if source[i] == "\\":
                    i += 2
                    continue
                if source[i] == quote:
                    i += 1
                    break
                i += 1
            continue
        if char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
        i += 1
    return depth

def count(pattern: str, source: str) -> int:
    return len(re.findall(pattern, source))


def section(source: str, begin: str, end: str) -> str:
    start = source.index(begin)
    finish = source.index(end, start)
    return source[start:finish]


EVENT_DESCRIPTION = section(
    EVENT_LOG,
    "void DescribeLogEvent(int eventIndex, TavernUtf8Chain* textChain)",
    "void FormatLogbookEntry",
)
RAYMONDO = section(
    MISSIONS,
    "int CreateRaymondoQuest(TavernUtf8Chain* textChain)",
    "int GiveMontalbanMission",
)
DELIVERY = section(
    MISSIONS,
    "int DescribeNearbyDeliveryMission(int cityIndex, int maxDistance, int missionTypeFilter,",
    "void AppendShipMissionDescription",
)

# The 84 audited VisitTavern source operations now all use the typed adapter.
require(count(r"\btext\.SetText\s*\(", TAVERN) == 55,
        "expected all 55 original Tavern SetText operations to use the typed adapter")
require(count(r"\btext\.AppendText\s*\(", TAVERN) == 29,
        "expected all 29 original Tavern AppendText operations to use the typed adapter")
require(55 + 29 == 84, "the typed source-operation count must reconcile to the audit")
require(count(r"\bg_textFormatter\.(?:SetText|AppendText)\s*\(", TAVERN) == 0,
        "a direct legacy formatter call remains in VisitTavern")

# Raw separators preserve the old non-formatter append contract, including matching.
require(TAVERN.count('text.AppendRawLiteral("\\n");') == 2,
        "expected the two original raw newline appends")
require(TAVERN.count('text.AppendRawLiteral("! ");') == 1,
        "the English event-intro terminator must remain a raw append")
require('strcat(g_strBuffer, "\\n");' not in TAVERN and
        'strcat(g_strBuffer, "! ");' not in TAVERN,
        "a migrated raw separator still bypasses the staging chain")
require("std::strcat(g_strBuffer, literal)" in ADAPTER,
        "raw append fallback must retain raw-strcat semantics without formatter hooks")

# Wrapping remains at the original 24 consumption boundaries.
require(count(r"\btext\.Wrap\s*\(", TAVERN) == 17,
        "expected 17 wrapped Tavern message boundaries")
require(count(r"\btext\.WrapToThreeLines\s*\(", TAVERN) == 7,
        "expected seven three-line Duel/daughter/prison text boundaries")
require(count(r"\b(?<![\w.])WordWrap(?:ToThreeLines)?\s*\(", TAVERN) == 0,
        "a raw WordWrap call bypasses atomic chain publication")
require(count(r"\btext\.PublishAndReset\s*\(", TAVERN) == 5,
        "expected five no-wrap/retry publication points")

# Side-effecting producers are invoked once by the caller and never captured in formatter callbacks.
compact_tavern = re.sub(r"\s+", " ", TAVERN)
require(compact_tavern.count("DescribeLogEvent(eventIndex, &text)") == 1,
        "event-log helper must execute exactly once through the shared chain")
require(compact_tavern.count(
    "DescribeNearbyDeliveryMission(cityIndex, s_tavernNearbyDistance, -1, &text)") == 1,
        "delivery helper must execute exactly once through the shared chain")
require(compact_tavern.count("CommentAboutDaughterOrUpgradeOrGoods(cityIndex)") == 2,
        "preserve the original short-circuit gossip helper call count")
require(compact_tavern.count("CreateRaymondoQuest(&text)") == 1,
        "Raymondo quest producer must execute exactly once through the shared chain")
for helper in ("DescribeLogEvent", "DescribeNearbyDeliveryMission",
               "CommentAboutDaughterOrUpgradeOrGoods", "CreateRaymondoQuest"):
    require(helper not in ADAPTER,
            f"{helper} must never be replayed by a formatter fallback")

# EventLog is an append-only sink. Its 73 formatter fragments and both raw
# separators are staged; no event selection, city lookup or state change is replayed.
require(count(r"TavernTextSink::AppendText\(textChain,", EVENT_DESCRIPTION) == 73,
        "all 73 EventLog append fragments must use the optional chain sink")
require(count(r"g_textFormatter\.AppendText\s*\(", EVENT_DESCRIPTION) == 0,
        "EventLog helper must not call the legacy formatter directly in its chain-aware overload")
require('textChain->AppendRawLiteral("- ")' in EVENT_DESCRIPTION and
        'textChain->AppendRawLiteral("\\n")' in EVENT_DESCRIPTION,
        "EventLog dashed-line separators must join the staged chain")
require("DescribeLogEvent(eventIndex, NULL);" in EVENT_LOG,
        "the original no-sink API must retain its legacy behavior")

# Delivery and Raymondo helpers retain one-shot gameplay work outside replay
# callbacks while their formatter fragments are appended to the caller's chain.
require(count(r"TavernTextSink::AppendText\(textChain,", DELIVERY) == 9,
        "all nine delivery-mission text branches must append through the shared sink")
require(count(r"g_textFormatter\.AppendText\s*\(", DELIVERY) == 0,
        "chain-aware delivery helper contains a direct legacy formatter call")
require("LaunchDeliveryShip(" in DELIVERY and "GetShipName(delivery.ship)" in DELIVERY,
        "delivery ship side effects must remain in the producer, outside formatter callbacks")
require(count(r"TavernTextSink::SetText\(textChain,", RAYMONDO) == 1 and
        count(r"TavernTextSink::AppendText\(textChain,", RAYMONDO) == 4,
        "Raymondo helper must use one shared Set and four shared append fragments")
require("CreateVillainShip(" in RAYMONDO and "AddVillainQuest(" in RAYMONDO and
        "GetRandomDuelingSkill(" in RAYMONDO and "AddLogEvent(" in RAYMONDO,
        "Raymondo's ship/quest/RNG/log side effects must remain in the one-shot producer")
require(count(r"g_textFormatter\.(?:SetText|AppendText)\s*\(", RAYMONDO) == 0,
        "chain-aware Raymondo helper must not call the legacy formatter directly")
require("return CreateRaymondoQuest(NULL);" in MISSIONS and
        "return DescribeNearbyDeliveryMission(cityIndex, maxDistance, missionTypeFilter, NULL);" in MISSIONS,
        "existing helper APIs must preserve the no-sink legacy entry points")

# The original gossip helper owns its overwrite. The caller drops its prefix chain
# before continuing with a raw newline, but retains it on both false-return paths.
require("if (CommentAboutDaughterOrUpgradeOrGoods(cityIndex) ||" in TAVERN and
        "text.Reset();" in TAVERN,
        "successful gossip overwrite must discard the previous bartender prefix")
require("int raymondoShip = CreateRaymondoQuest(&text);" in TAVERN,
        "Raymondo's separate message must start a fresh chain after the family prompt")

# Every token family in the migrated Tavern and its three append-only producers
# has an explicit typed kind/domain mapping.
token_source = TAVERN + EVENT_DESCRIPTION + DELIVERY + RAYMONDO
used_tokens = set(re.findall(r"@([A-Z][A-Z0-9_]*)", token_source))
mapped_tokens = {
    "ANATIONALITY", "APROP1", "APROP2", "BEAUTY", "CHAR", "CITYNAME",
    "EVILNAME", "ITEM", "MONTH", "NATIONALITY", "NATION", "NPCADJECTIVE",
    "NPCNAME", "NUM", "ORDINAL", "PCNAME", "PROP3", "RANK", "RAREPROP1",
    "RAREPROP2", "RELATIVE", "ARELATIVE", "SHIPNAME", "SHIPTYPE", "SPEC",
    "TOP10", "UPGRADE", "UPGRADED",
}
require(used_tokens <= mapped_tokens,
        f"unmapped token family in migrated sources: {sorted(used_tokens - mapped_tokens)}")
for token in sorted(used_tokens):
    require(f'token == "{token}"' in ADAPTER,
            f"missing explicit typed argument handling for @{token}")

# UTF-8 names must preserve the authoritative player/city/fleet stores and
# grammatical metadata. Other NameRecords use strict code-page conversion.
require("EnsureUtf8NamesInitialized()" in ADAPTER and "GetUtf8Names()" in ADAPTER,
        "authoritative UTF-8 name store is not used")
require("Utf8FormatName::TryCreate(record)" in ADAPTER,
        "legacy NameRecord conversion must remain strict and metadata-aware")
require("record.gender" in ADAPTER and "record.plural" in ADAPTER,
        "NameRecord grammatical metadata is not validated/preserved")

# Chain API needed by Tavern: vector arguments, both wrappers, whole-chain
# fallback, raw literal support and explicit reset after publication.
for symbol in ("SetTokenVector", "AppendTokenVector", "WrapToThreeLines", "Reset", "AppendLiteral"):
    require(symbol in CHAIN, f"TownUtf8Chain is missing {symbol}")
require("Format(source, arguments, false)" in CHAIN and
        "Format(source, arguments, true)" in CHAIN,
        "vector-based typed formatter overloads are not connected")
require("m_legacyOperations" in CHAIN and "operation();" in CHAIN,
        "whole-chain legacy replay support is missing")

# Duel text snapshots, route title and farewell are published before consumers.
require("text.PublishAndReset(); DuelOutcome result;" in compact_tavern,
        "villain opponent label must be published before Duel")
require("text.PublishAndReset(); DuelOptions options;" in compact_tavern,
        "guard-captain label must be published before Duel")
require("text.PublishAndReset(); ShowShipRouteOnMap(g_strBuffer, shipToShow" in compact_tavern,
        "barmaid route title must be published before route UI")
require("text.PublishAndReset(); ShowTavernBox(g_hudWidth / 3" in compact_tavern,
        "farewell message must be published before its no-wrap UI consumer")
rumour_while = "while (g_strBuffer[0] == '\\0');"
rumour_while_at = TAVERN.rfind(rumour_while)
rumour_do_at = TAVERN.rfind("do {", 0, rumour_while_at)
rumour_publish_at = TAVERN.find("text.PublishAndReset();", rumour_do_at, rumour_while_at)
require(rumour_while_at >= 0 and rumour_do_at >= 0 and rumour_publish_at >= 0,
        "barmaid rumour retry must retain its do/publish/while sequence")
require(brace_depth_at(TAVERN, rumour_do_at, rumour_publish_at) == 1,
        "PublishAndReset must remain inside the do-body; the switch must not close the loop early")
require("text.PublishAndReset(); } while (g_strBuffer[0] == '\\0');" in compact_tavern,
        "rumour retry must close the do-body at its while condition after publishing")

print("Package 3D Tavern source contract passed")
