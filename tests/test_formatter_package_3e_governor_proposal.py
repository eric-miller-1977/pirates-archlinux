#!/usr/bin/env python3
"""Source contract for Governor O72/O73 typed UTF-8 proposal migration."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
G=(ROOT/"src/town/Governor.cpp").read_text(encoding="utf-8")
T=(ROOT/"linux/tests/formatter_package_3e_governor.cpp").read_text(encoding="utf-8")
b=G[G.index("static const char s_governorProposalPrompt[]"):G.index("static const char s_governorWeddingPronouncement[]")]
for s in ("I believe you have a very important question to ask my father","I ask for your daughter's hand in marriage.","Sorry, got to run.","I am the luckiest woman in the Western Hemisphere!"):
 assert s in b,f"missing original proposal literal: {s}"
assert b.count("static void ShowGovernorProposal")==2
assert b.count("GovernorRankArgument(rankSnapshot)")==2
assert b.count("Utf8FormatName::TryCreate(playerNameSnapshot)")==2
assert b.count(".Wrap(48, 0);")==2 and b.count(".Publish();")==2
o72=b[b.index("static void ShowGovernorProposalPrompt"):b.index("static void ShowGovernorProposalAcceptedReply")]
o73=b[b.index("static void ShowGovernorProposalAcceptedReply"):]
assert "s_governorProposalTestFailure == 1" in o72 and "s_governorProposalTestFailure == 2" in o73
for h,label in ((o72,"O72"),(o73,"O73")):
 cb=h[h.index(".SetTokens"):h.index(".Wrap(48, 0);")]
 for forbidden in ("ShowGovernorBox","PlayTownSceneAnimation","StopTownDialogSounds","PlayWeddingScene","g_gameFlags","romanceProgress","g_cityStats"):
  assert forbidden not in cb,f"{label} fallback contains side effect {forbidden}"
start=G.index("// The proposal.")
p=G[start:G.index("DescribeNearbyDeliveryMission",start)]
assert "ShowGovernorProposalPrompt(proposalRankSnapshot, proposalNameSnapshot);" in p
assert "const int acceptedReplyRankSnapshot = RankWith(stats.nation);" in p
assert "const NameRecord acceptedReplyNameSnapshot = g_playerName;" in p
assert "ShowGovernorProposalAcceptedReply(acceptedReplyRankSnapshot, acceptedReplyNameSnapshot);" in p
assert p.index("ShowGovernorProposalPrompt")<p.index("ShowGovernorBox")<p.index("ShowGovernorProposalAcceptedReply")
assert "MESSAGE_BOX_NO_TIMEOUT" in p and "s_governorWeddingTimeout" in p
assert "SetGovernorWeddingPronouncement();" in p and "PlayWeddingScene(g_lastCityVisited, 0, 0);" in p
assert "g_gameFlags |= GF_Married;" in p
for s in ("g3e_o72_o73_russian_ask","g3e_o72_o73_decline","g3e_o72_o73_non_russian_legacy","g3e_o72_o73_pirate_day_legacy","g3e_o72_fallback","g3e_o73_fallback"):
 assert s in T,f"missing production-linked scenario {s}"
assert "GovernorTestRunSpeakToLeaderProposal" in T
assert "declining O72 must not format, wrap, publish or replay O73" in T
assert "an O72 failure must replay only O72's original SetText and WordWrap exactly once" in T
assert "an O73 failure must replay only O73's original SetText and WordWrap exactly once" in T
print("Governor O72/O73 typed UTF-8 source contract: OK")

assert "s_governorProposalTestStopAfterReply" not in G
assert "bool GovernorTestRunSpeakToLeaderProposal(int cityIndex, int choice, int failure)\\n{" not in T
assert "bool GovernorTestRunSpeakToLeaderProposal(int cityIndex, int choice, int failure);" in T
assert "run.weddingSceneCalls = s_governorOpeningWeddingSceneCalls;" in T
assert "run.eventType == LE_PlayerMarried" in T
assert "run.weddingMusicCalls == 1" in T
assert "decline must not enter the wedding path or mutate marriage state" in T
