#!/usr/bin/env python3
"""Source and CTest registration contract for Governor O72/O73."""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GOVERNOR = (ROOT / "src/town/Governor.cpp").read_text(encoding="utf-8")
HARNESS = (ROOT / "linux/tests/formatter_package_3e_governor.cpp").read_text(
    encoding="utf-8"
)
CMAKE = (ROOT / "linux/tests/CMakeLists.txt").read_text(encoding="utf-8")

O72_O73_CASES = (
    "g3e_o72_o73_russian_ask",
    "g3e_o72_o73_decline",
    "g3e_o72_o73_non_russian_legacy",
    "g3e_o72_o73_pirate_day_legacy",
    "g3e_o72_fallback",
    "g3e_o73_fallback",
)
O74_CASES = (
    "o74_russian_wedding_pronouncement",
    "o74_non_russian_legacy",
    "o74_pirate_day_legacy",
    "o74_fallback",
)


def require(condition, message):
    if not condition:
        raise AssertionError(message)


# Original message text and independent typed formatter chains.
proposal_text = GOVERNOR[
    GOVERNOR.index("static const char s_governorProposalPrompt[]") :
    GOVERNOR.index("static const char s_governorWeddingPronouncement[]")
]
for literal in (
    "I believe you have a very important question to ask my father",
    "I ask for your daughter's hand in marriage.",
    "Sorry, got to run.",
    "I am the luckiest woman in the Western Hemisphere!",
):
    require(literal in proposal_text, f"missing original proposal literal: {literal}")

require(
    proposal_text.count("static void ShowGovernorProposal") == 2,
    "O72 and O73 must remain separate formatter helpers",
)
require(
    proposal_text.count("GovernorRankArgument(rankSnapshot)") == 2,
    "both messages must use the typed rank argument",
)
require(
    proposal_text.count("Utf8FormatName::TryCreate(playerNameSnapshot)") == 2,
    "both messages must validate the snapshotted player name",
)
require(
    proposal_text.count(".Wrap(48, 0);") == 2
    and proposal_text.count(".Publish();") == 2,
    "both independent messages must wrap and publish once",
)

o72 = proposal_text[
    proposal_text.index("static void ShowGovernorProposalPrompt") :
    proposal_text.index("static void ShowGovernorProposalAcceptedReply")
]
o73 = proposal_text[
    proposal_text.index("static void ShowGovernorProposalAcceptedReply") :
]
require(
    "s_governorProposalTestFailure == 1" in o72
    and "s_governorProposalTestFailure == 2" in o73,
    "O72 and O73 fault injection points must remain independent",
)
for helper, label in ((o72, "O72"), (o73, "O73")):
    callback = helper[
        helper.index(".SetTokens") : helper.index(".Wrap(48, 0);")
    ]
    for forbidden in (
        "ShowGovernorBox",
        "PlayTownSceneAnimation",
        "StopTownDialogSounds",
        "PlayWeddingScene",
        "g_gameFlags",
        "romanceProgress",
        "g_cityStats",
    ):
        require(
            forbidden not in callback,
            f"{label} fallback callback contains unrelated side effect {forbidden}",
        )

# The ASK/decline control flow and the unchanged wedding continuation.
proposal_start = GOVERNOR.index("// The proposal.")
proposal_end = GOVERNOR.index("DescribeNearbyDeliveryMission", proposal_start)
proposal_branch = GOVERNOR[proposal_start:proposal_end]
for required in (
    "ShowGovernorProposalPrompt(proposalRankSnapshot, proposalNameSnapshot);",
    "const int acceptedReplyRankSnapshot = RankWith(stats.nation);",
    "const NameRecord acceptedReplyNameSnapshot = g_playerName;",
    "ShowGovernorProposalAcceptedReply(acceptedReplyRankSnapshot, acceptedReplyNameSnapshot);",
    "MESSAGE_BOX_NO_TIMEOUT",
    "s_governorWeddingTimeout",
    "SetGovernorWeddingPronouncement();",
    "PlayWeddingScene(g_lastCityVisited, 0, 0);",
    "g_gameFlags |= GF_Married;",
):
    require(required in proposal_branch, f"missing proposal-path operation: {required}")
require(
    proposal_branch.index("ShowGovernorProposalPrompt")
    < proposal_branch.index("ShowGovernorBox")
    < proposal_branch.index("ShowGovernorProposalAcceptedReply"),
    "O72 must be presented before the accepted-choice O73 reply",
)

# Production-linked test cases must be present in the harness dispatcher.
for case_name in O72_O73_CASES:
    require(case_name in HARNESS, f"missing production-linked scenario {case_name}")
for required in (
    "GovernorTestRunSpeakToLeaderProposal",
    "declining O72 must not format, wrap, publish or replay O73",
    "an O72 failure must replay only O72's original SetText and WordWrap exactly once",
    "an O73 failure must replay only O73's original SetText and WordWrap exactly once",
    "run.weddingSceneCalls = s_governorOpeningWeddingSceneCalls;",
    "run.eventType == LE_PlayerMarried",
    "run.weddingMusicCalls == 1",
    "decline must not enter the wedding path or mutate marriage state",
):
    require(required in HARNESS, f"missing production-linked assertion: {required}")
require(
    "s_governorProposalTestStopAfterReply" not in GOVERNOR,
    "accepted-path test seam must not skip O74 or the wedding/marriage sequence",
)
require(
    "bool GovernorTestRunSpeakToLeaderProposal(int cityIndex, int choice, int failure);" in HARNESS,
    "the harness translation unit must declare, not redefine, the production test hook",
)

# Guard the exact CTest wiring. This prevents the regression where scenarios
# existed in the executable but the normal Linux CTest suite never ran them.
o72_marker = "# G3E O72/O73: production-linked proposal prompt and accepted-reply scenarios."
o74_marker = "foreach(case_name IN ITEMS\n    o74_russian_wedding_pronouncement"
o72_start = CMAKE.find(o72_marker)
o74_start = CMAKE.find(o74_marker, o72_start + 1)
require(o72_start >= 0 and o74_start > o72_start, "O72/O73 CTest block is missing or misplaced")
ctest_block = CMAKE[o72_start:o74_start]

registration = re.search(
    r"foreach\(case_name IN ITEMS(?P<cases>.*?)\)\s*"
    r"add_test\(NAME game\.formatter_package_3e\.governor\.\$\{case_name\}\s*"
    r"COMMAND formatter_package_3e_governor_check \$\{case_name\}\)\s*"
    r"set_tests_properties\(game\.formatter_package_3e\.governor\.\$\{case_name\} PROPERTIES\s*"
    r'LABELS "(?P<labels>[^"]+)"\s+TIMEOUT (?P<timeout>\d+)\)\s*'
    r"endforeach\(\)",
    ctest_block,
    re.DOTALL,
)
require(registration is not None, "six O72/O73 production cases are not registered as CTest tests")
registered_cases = tuple(
    re.findall(r"(?m)^[ \t]+([a-z0-9_]+)[ \t]*$", registration.group("cases"))
)
require(
    registered_cases == O72_O73_CASES,
    f"O72/O73 CTest case list mismatch: {registered_cases!r}",
)
require(
    registration.group("labels")
    == "linux;unit;utf8;formatter;package3e;governor;production",
    "O72/O73 production CTest labels changed unexpectedly",
)
require(
    registration.group("timeout") == "60",
    "O72/O73 production CTest timeout must remain 60 seconds",
)

source_contract = re.search(
    r"add_test\(NAME game\.formatter_package_3e\.governor\.o72_o73_source_contract\s*"
    r"COMMAND \$\{Python3_EXECUTABLE\} \$\{ROOT\}/tests/test_formatter_package_3e_governor_proposal\.py\)\s*"
    r"set_tests_properties\(game\.formatter_package_3e\.governor\.o72_o73_source_contract PROPERTIES\s*"
    r'LABELS "(?P<labels>[^"]+)"\s+TIMEOUT (?P<timeout>\d+)\)',
    ctest_block,
    re.DOTALL,
)
require(source_contract is not None, "Python O72/O73 source contract is not registered in CTest")
require(
    source_contract.group("labels") == "linux;unit;utf8;formatter;package3e;governor;source",
    "O72/O73 source-contract CTest labels changed unexpectedly",
)
require(
    source_contract.group("timeout") == "30",
    "O72/O73 source-contract CTest timeout must remain 30 seconds",
)

# Preserve the pre-existing O74 tests and their independent source contract.
o74_end = CMAKE.find("endforeach()", o74_start)
require(o74_end > o74_start, "O74 production CTest block is incomplete")
o74_block = CMAKE[o74_start : o74_end + len("endforeach()")]
o74_cases_match = re.search(
    r"foreach\(case_name IN ITEMS(?P<cases>.*?)\)",
    o74_block,
    re.DOTALL,
)
require(o74_cases_match is not None, "O74 production CTest case list is missing")
registered_o74_cases = tuple(
    re.findall(r"(?m)^[ \t]+([a-z0-9_]+)[ \t]*$", o74_cases_match.group("cases"))
)
require(
    registered_o74_cases == O74_CASES,
    f"existing O74 CTest cases changed: {registered_o74_cases!r}",
)
require(
    "add_test(NAME game.formatter_package_3e.governor.o74_source_contract" in CMAKE
    and "${ROOT}/tests/test_formatter_package_3e_governor_o74.py" in CMAKE,
    "existing O74 Python source-contract test must remain registered",
)

print("Governor O72/O73 typed UTF-8 source and CTest contract: OK")
