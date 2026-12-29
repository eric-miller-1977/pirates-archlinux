#!/usr/bin/env python3
"""Source contract for Governor O36; runtime integration lives in the C++ fixture."""

from pathlib import Path
import re
import sys


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def main() -> int:
    root = Path(__file__).resolve().parents[1]
    source = (root / "src/town/Governor.cpp").read_text(encoding="utf-8")

    modern_start = source.find("// Gameplay fix (FIX_AllegiancePledge)")
    modern_end = source.find("#endif", modern_start)
    require(modern_start >= 0 and modern_end > modern_start,
            "CanPledgeAllegiance must remain in a Modern-only block")
    eligibility = source[modern_start:modern_end]
    require("static bool CanPledgeAllegiance(int nation)" in eligibility,
            "the production eligibility helper must remain the source of truth")
    require("nation < NAT_Spanish || nation > NAT_Dutch" in eligibility,
            "only the four crown nations are eligible")
    require("nation == g_player.allegiance" in eligibility,
            "the current allegiance crown must be rejected")
    require("RankWith(nation) == R_None" in eligibility,
            "a crown without a rank must be rejected")
    require("for (int other = NAT_Spanish; other <= NAT_Dutch; ++other)" in eligibility,
            "the comparison must include every other crown through Dutch")
    require("RankWith(other) > RankWith(nation)" in eligibility,
            "a strictly higher other-crown rank must reject the pledge")
    require("g_player.favorWithNations[other] > g_player.favorWithNations[nation]" in eligibility,
            "strictly greater other-crown favour must reject the pledge")

    pledge_pos = source.find("// The pledge of allegiance (CanPledgeAllegiance)")
    require(pledge_pos >= 0, "SpeakToLeader must retain the O36 pledge block")
    pledge_end = source.find("// A new privateer", pledge_pos)
    pledge = source[pledge_pos:pledge_end]
    require("if (IsFixEnabled(FIX_AllegiancePledge) && CanPledgeAllegiance(stats.nation))" in pledge,
            "O36 must use the feature switch and production eligibility helper")
    require("FormatGovernorAllegiancePledge(stats.nation)" in pledge,
            "O36 must have one production formatter owner")
    require("PLEDGE_CHOICE_YES" in pledge and "g_player.allegiance = stats.nation" in pledge,
            "choice zero must own the allegiance mutation")
    require("RedressTownScenePlayer(cityIndex, -1)" in pledge,
            "acceptance must redress the player")
    require("StopTownDialogSounds()" in pledge,
            "both choices must reach sound cleanup")

    formatter = re.search(
        r"static void FormatGovernorAllegiancePledge\(int nation\)\s*\{[\s\S]*?\n\}\n#endif",
        source,
    )
    require(formatter is not None, "the Modern O36 typed formatter must exist")
    body = formatter.group(0)
    require("TownUtf8Chain::Argument::Name(playerName)" in body,
            "PCNAME must use NameRecord metadata validation")
    require("GovernorRankArgument(rank)" in body and
            "GovernorNationalityArgument(nationality)" in body,
            "RANK and NATIONALITY must use bounded ListIndex helpers")
    require(re.search(r"\{\s*rankArgument,\s*playerNameArgument,\s*nationalityArgument\s*\}", body),
            "typed argument order must remain RANK, PCNAME, NATIONALITY")
    require("text.Wrap(48, 0)" in body,
            "Russian UTF-8 O36 must retain WordWrap(48, 0)")
    require("g_textFormatter.SetText(s_governorAllegiancePledge, rank, playerName, nationality)" in body,
            "the complete legacy replay must preserve the original source and argument order")

    print("Governor O36 source contract passed")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except AssertionError as error:
        print(f"O36 source contract failed: {error}", file=sys.stderr)
        raise SystemExit(1)
