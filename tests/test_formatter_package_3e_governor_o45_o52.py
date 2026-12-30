#!/usr/bin/env python3
"""Source/CTest contract for the Governor O45-O52 daughter dialogue migration."""

from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
GOVERNOR = (ROOT / "src/town/Governor.cpp").read_text(encoding="utf-8")
HARNESS = (ROOT / "linux/tests/formatter_package_3e_governor.cpp").read_text(
    encoding="utf-8"
)
CMAKE = (ROOT / "linux/tests/CMakeLists.txt").read_text(encoding="utf-8")

CASES = (
    "g3e_o45_o48_invitation_branching",
    "g3e_o49_apprentice_lesson",
    "g3e_o50_normal_difficulty_failure",
    "g3e_o50_dance_pass_boundary",
    "g3e_o51_o52_repeat_meetings",
    "g3e_o45_o52_legacy_locales",
    "g3e_o45_o52_independent_fallbacks",
)
O72_MARKER = "# G3E O72/O73: production-linked proposal prompt and accepted-reply scenarios."
O74_MARKER = "foreach(case_name IN ITEMS\n    o74_russian_wedding_pronouncement"


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def registered_cases(block: str) -> tuple[str, ...]:
    match = re.search(
        r"foreach\(case_name IN ITEMS(?P<cases>.*?)\)",
        block,
        re.DOTALL,
    )
    require(match is not None, "production CTest foreach block is missing")
    return tuple(re.findall(r"(?m)^\s+([a-z0-9_]+)\)?\s*$", match.group("cases")))


# The eight original English message sources remain local to this migration.
helper_start = GOVERNOR.index("enum eGovernorDaughterMessage")
helper_end = GOVERNOR.index("// Governor daughter proposal, O72 and O73.", helper_start)
helper = GOVERNOR[helper_start:helper_end]
message_ids = tuple(range(45, 53))
for message_id in message_ids:
    require(
        f"GOV_DAUGHTER_O{message_id} = {message_id}" in helper,
        f"missing O{message_id} message identity",
    )
    require(
        f"s_governorDaughterO{message_id}[]" in helper,
        f"missing O{message_id} original source literal",
    )
    require(
        f"case GOV_DAUGHTER_O{message_id}" in helper,
        f"missing O{message_id} formatter dispatch",
    )

for literal in (
    "handsome young ruffian. Perhaps when you have achieved the rank of @RANK",
    "she admires your stylish clothing",
    "she seems quite taken with you",
    "Surely you will accompany me to this evening's",
    "grand ball.' Do you...",
    "Just follow my hand gestures",
    "witty and charming. However, I hope your seamanship",
    "@RANK @PCNAME, how nice to see you",
    "again.'",
    "Darling! How wonderful to see you",
    "again.'",
):
    require(literal in helper, f"original O45-O52 text changed or missing: {literal}")

# Typed token ordering must match each legacy SetText signature.
o45_start = helper.index("case GOV_DAUGHTER_O45: {", helper.index("static void PrepareGovernorDaughterMessage"))
o45 = helper[o45_start:helper.index("case GOV_DAUGHTER_O46:", o45_start)]
o45_tokens = o45[o45.index("text.SetTokens"):o45.index("});")]
require(
    o45_tokens.index("ListIndex") < o45_tokens.index("nameArgument")
    < o45_tokens.index("GovernorRankArgument(rankSnapshot)"),
    "O45 must keep BEAUTY, PCNAME, RANK argument order",
)
o50_start = helper.index("case GOV_DAUGHTER_O50: {", helper.index("static void PrepareGovernorDaughterMessage"))
o50 = helper[o50_start:helper.index("case GOV_DAUGHTER_O51:", o50_start)]
o50_tokens = o50[o50.index("text.SetTokens"):o50.index("});")]
require(
    o50_tokens.index("GovernorRankArgument(rankSnapshot)") < o50_tokens.index("nameArgument"),
    "O50 must keep RANK, PCNAME argument order",
)
o51_start = helper.index("case GOV_DAUGHTER_O51: {", helper.index("static void PrepareGovernorDaughterMessage"))
o51 = helper[o51_start:helper.index("case GOV_DAUGHTER_O52:", o51_start)]
o51_tokens = o51[o51.index("text.SetTokens"):o51.index("});")]
require(
    o51_tokens.index("ListIndex") < o51_tokens.index("GovernorRankArgument(rankSnapshot)")
    < o51_tokens.index("nameArgument"),
    "O51 must keep BEAUTY, RANK, PCNAME argument order",
)
require(
    "text.SetLiteral(source, [beauty]" in helper
    and "g_textFormatter.SetText(s_governorDaughterO48, beauty)" in helper,
    "O48 must preserve its original unused BEAUTY argument in the legacy callback",
)
require(
    "text.SetLiteral(source, []" in helper
    and "g_textFormatter.SetText(s_governorDaughterO49)" in helper,
    "O49 must retain its no-argument literal and fallback",
)
require(
    helper.count("Utf8FormatName::TryCreate(nameSnapshot)") == 3,
    "O45, O50 and O51 must independently validate the player name",
)
require(
    "return g_textFormatter.m_language == LANGUAGE_RUSSIAN && !g_bTalkLikeAPirateDay;"
    in helper,
    "the UTF-8 path must be Russian Modern only outside Pirate Day",
)
require(
    "#ifdef PIRATES_MODERN" in helper and "return false;" in helper,
    "non-Modern builds must retain the legacy formatter path",
)

# Fallback callbacks may replay formatting only; no gameplay or UI actions belong there.
prepare_start = helper.index("static void PrepareGovernorDaughterMessage")
wrap_start = helper.index("static void WrapGovernorDaughterMessage", prepare_start)
fallback_region = helper[prepare_start:wrap_start]
for forbidden in (
    "ShowGovernorBox",
    "PlayTownSceneAnimation",
    "StopTownDialogSounds",
    "ReceiveGiftFromDaughter",
    "Dance(",
    "AddLogEvent",
    "QueuePlayMusic",
    "g_gameFlags",
    "romanceProgress",
    "g_cityStats",
):
    require(forbidden not in fallback_region,
            f"formatting fallback unexpectedly contains gameplay/UI action: {forbidden}")
require(
    "GovernorDaughterRecordReplay" in fallback_region
    and fallback_region.count("g_textFormatter.SetText") >= 8,
    "each message fallback must replay its own legacy formatter call",
)

# The real SpeakToLeader flow retains rank/hat selection, married replacement,
# Apprentice-only lesson, dance threshold, rewards, and repeat greeting conditions.
speak_start = GOVERNOR.index("void SpeakToLeader(int cityIndex)")
speak = GOVERNOR[speak_start:]
for required in (
    "if (RankWith(stats.nation) < danceRank)",
    "needed = beauty;",
    "needed < s_daughterHatLevelMin",
    "needed > s_daughterHatLevelMax",
    "g_player.specialItems[IT_StylishHat] < needed",
    "g_player.specialItems[IT_StylishHat] != 0",
    "if (stats.flags & CF_MarriedDaughter)",
    "publishedInvitationMessage = GOV_DAUGHTER_O48;",
    "if (g_difficulty == DIF_Apprentice)",
    "GOV_DAUGHTER_O49, beauty, 0, g_playerName",
    "const bool danceFailed = score < DANCE_PASS_SCORE;",
    "GOV_DAUGHTER_O50, beauty,",
    "WrapGovernorDaughterMessage(danceFailureText, useUtf8DanceFailure, GOV_DAUGHTER_O50, 56)",
    "PrepareGovernorDaughterMessage(repeatMeetingText, useUtf8RepeatGreeting,",
    "GOV_DAUGHTER_O51, beauty, repeatMeetingRankSnapshot",
    "if (romance > RP_Rescued)",
    "greetingMessage = GOV_DAUGHTER_O52;",
    "publishedGreetingText = &replacementGreetingText;",
    "WrapGovernorDaughterMessage(*publishedGreetingText, useUtf8RepeatGreeting,",
    "greetingMessage, 40)",
    "town.romanceProgress++;",
    "town.playerFavor++;",
    "town.totalDanceScore += score;",
    "ReceiveGiftFromDaughter(cityIndex, level)",
):
    require(required in speak, f"production SpeakToLeader behavior missing: {required}")

lesson_branch = speak[speak.index("if (g_difficulty == DIF_Apprentice)"):
                      speak.index("PlayTownSceneAnimation(DAUGHTER_ANIM_TO_BALL)")]
require(
    "GOV_DAUGHTER_O49" in lesson_branch
    and "MESSAGE_BOX_NO_TIMEOUT" in lesson_branch
    and "WrapGovernorDaughterMessage" in lesson_branch,
    "O49 must remain confined to the Apprentice lesson box",
)
require(
    "WrapGovernorDaughterMessage(*publishedInvitationText, useUtf8Invitation,"
    in speak and "publishedInvitationMessage, 48)" in speak,
    "O45-O48 must retain one shared width-48 invitation publication",
)
require(
    "WrapGovernorDaughterMessage(danceFailureText, useUtf8DanceFailure, GOV_DAUGHTER_O50, 56)"
    in speak,
    "O50 must retain width 56",
)

# The harness calls the real production entry point and verifies branch/locale/fallback behavior.
for test_name in (
    "TestGovernorO45O48InvitationBranching",
    "TestGovernorO49ApprenticeLesson",
    "TestGovernorO50NormalDifficultyFailure",
    "TestGovernorO50DancePassBoundary",
    "TestGovernorO51O52RepeatMeetings",
    "TestGovernorO45O52LegacyLocales",
    "TestGovernorO45O52IndependentFallbacks",
):
    require(test_name in HARNESS, f"missing production-linked test {test_name}")
require(
    "GovernorTestRunSpeakToLeaderDaughter" in HARNESS
    and "real SpeakToLeader production entry point" in HARNESS,
    "O45-O52 tests must go through SpeakToLeader, not the formatter in isolation",
)
require(
    "const int ids[] = {45,46,47,48,49,50,51,52};" in HARNESS
    and "fallback.replays == 1 && fallback.directSets == 0" in HARNESS
    and "GovernorDaughterLegacyExpected(id, beauty)" in HARNESS,
    "all eight messages need isolated legacy fallback verification",
)
require(
    "DAUGHTER_ANIM_BALL_REFUSED" in HARNESS
    and "DANCE_PASS_SCORE - 1" in HARNESS
    and "score exactly at DANCE_PASS_SCORE" in HARNESS
    and "DIF_Apprentice" in HARNESS
    and "DIF_Adventurer" in HARNESS,
    "choice, Apprentice/normal difficulty and dance-boundary coverage is incomplete",
)

# O45-O52 CTest registration must precede O72/O73 and must be disjoint.
o45_marker = "# G3E O45-O52: daughter invitation, lesson, dance result and repeat greeting scenarios."
o45_start = CMAKE.find(o45_marker)
o72_start = CMAKE.find(O72_MARKER)
o74_start = CMAKE.find(O74_MARKER, o72_start + 1)
require(0 <= o45_start < o72_start < o74_start,
        "O45-O52 CTest block must appear before the existing O72/O73 and O74 blocks")
ctest_block = CMAKE[o45_start:o72_start]
require(registered_cases(ctest_block) == CASES,
        "the seven O45-O52 production CTest scenarios changed or are incomplete")
require(
    'LABELS "linux;unit;utf8;formatter;package3e;governor;production"' in ctest_block
    and "TIMEOUT 60" in ctest_block,
    "O45-O52 production CTest labels/timeout changed",
)
require(
    "add_test(NAME game.formatter_package_3e.governor.o45_o52_source_contract" in ctest_block
    and "${ROOT}/tests/test_formatter_package_3e_governor_o45_o52.py" in ctest_block
    and 'LABELS "linux;unit;utf8;formatter;package3e;governor;source"' in ctest_block
    and "TIMEOUT 30" in ctest_block,
    "O45-O52 Python source-contract CTest registration is missing",
)

# Existing O72/O73 and O74 CTest blocks are not swallowed by the new registrations.
require(
    "g3e_o72_o73_russian_ask" in CMAKE[o72_start:o74_start]
    and "o74_russian_wedding_pronouncement" in CMAKE[o74_start:],
    "existing O72/O73 or O74 CTest registrations must remain present",
)

print("Governor O45-O52 typed UTF-8 source and CTest contract: OK")
