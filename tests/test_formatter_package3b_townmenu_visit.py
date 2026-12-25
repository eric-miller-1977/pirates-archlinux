"""Regression contracts for the focused TownMenu::VisitTown UTF-8 migration."""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/town/TownMenu.cpp").read_text(encoding="utf-8")
TEXT_INI = (ROOT / "localization/ru/text.ini").read_text(encoding="utf-8-sig")

START = SOURCE.index("bool VisitTown(int cityIndex)")
END = SOURCE.index("\nvoid PushTownScreenState", START)
VISIT = SOURCE[START:END]

EXPECTED_TOKEN_TYPES = {
    "NATIONALITY": "__VAR",
    "CITYTYPE": "__VAR",
    "RANK": "__VAR",
    "UNIQUES": "__VAR",
    "CITYNAME": "__PER",
    "TOP10": "__MALE",
    "PCNAME": "__MALE",
    "NUM": "__NUM",
}

EXPECTED_DESCRIPTION_VARIANTS = (
    "is quiet and desolate.",
    "is baking in the sun.",
    "is bustling with activity.",
    "is clean and prosperous.",
    "is brimming with wealth.",
    "(pop. @NUM).",
)


def parse_token_types(text: str) -> dict[str, str]:
    result: dict[str, str] = {}
    current: str | None = None
    for raw_line in text.splitlines():
        line = raw_line.strip()
        if line.startswith("[") and line.endswith("]"):
            current = line[1:-1]
        elif current and line.lower().startswith("type"):
            key, _, value = line.partition("=")
            if key.strip().lower() == "type":
                result[current] = value.strip().upper()
    return result


class FormatterPackage3BTownMenuTests(unittest.TestCase):
    def test_exactly_twenty_visit_town_formatter_operations_are_migrated(self):
        self.assertEqual(len(re.findall(r"\bg_textFormatter\.SetText\s*\(", VISIT)), 0)
        self.assertEqual(len(re.findall(r"\bg_textFormatter\.AppendText\s*\(", VISIT)), 0)
        self.assertEqual(VISIT.count("setTownUtf8Tokens("), 5)
        self.assertEqual(VISIT.count("setTownUtf8Literal("), 1)
        self.assertEqual(VISIT.count("appendTownUtf8Tokens("), 3)
        self.assertEqual(VISIT.count("appendTownUtf8Literal("), 11)

    def test_actual_text_ini_token_types_match_typed_arguments(self):
        actual = parse_token_types(TEXT_INI)
        for token, expected in EXPECTED_TOKEN_TYPES.items():
            with self.subTest(token=token):
                self.assertEqual(actual.get(token), expected)

    def test_legacy_name_bridge_is_used_for_all_name_tokens(self):
        self.assertEqual(VISIT.count("Utf8FormatName::TryCreate("), 4)
        self.assertIn("Utf8FormatName::TryCreate(g_cityNames[cityIndex])", VISIT)
        self.assertIn("Utf8FormatName::TryCreate(g_topPirateNames[pirateHere])", VISIT)
        self.assertIn("Utf8FormatName::TryCreate(g_playerName)", VISIT)
        self.assertNotIn("Utf8FormatName::TryCreate(&", VISIT)

    def test_six_wealth_description_variants_and_default_are_preserved(self):
        for phrase in EXPECTED_DESCRIPTION_VARIANTS:
            with self.subTest(phrase=phrase):
                self.assertIn(phrase, VISIT)
        self.assertIn("switch (stats.wealthLevel / s_townWealthPerDescription)", VISIT)
        self.assertIn("case 0:", VISIT)
        self.assertIn("case 1:", VISIT)
        self.assertIn("case 8:", VISIT)
        self.assertIn("case 9:", VISIT)
        self.assertRegex(VISIT, r"default:\s*description\s*=\s*")

    def test_pirate_haven_sea_condition_and_side_effects_are_unchanged(self):
        self.assertIn("ship != -1 && !(g_ships[ship].flags & SF_Docked)", VISIT)
        self.assertIn("g_ships[ship].flags | SF_ReturningHome", VISIT)
        self.assertIn("disabledOptions |= 1 << TOWN_OPTION_TALK", VISIT)
        self.assertIn("g_ships[ship].startingCity = (short)GetCityNearShip(ship)", VISIT)
        self.assertIn("if (pirateHere == -1)", VISIT)

    def test_short_menu_choice_remapping_is_unchanged(self):
        self.assertIn(
            "if ((stats.type == CT_JesuitMission || stats.type == CT_IndianVillage) && choice > 0) {\n"
            "            choice += choice != 1 ? 3 : 1;\n"
            "        }",
            VISIT,
        )

    def test_settlement_and_colony_divide_thresholds_remain_separate(self):
        settlement = VISIT.index("case CT_Settlement:")
        common = VISIT.index("colonyOptions:", settlement)
        settlement_block = VISIT[settlement:common]
        common_block = VISIT[common:VISIT.index("if (!appendTownUtf8Literal(\" Check Status", common)]
        self.assertIn("g_player.monthsAtSea <", settlement_block)
        self.assertIn("g_elapsedGameTicks / TICKS_PER_MONTH <", common_block)
        self.assertIn("goto colonyOptions;", VISIT)

    def test_leave_text_and_town_card_fragment_order_are_preserved(self):
        self.assertIn("if (g_gameFlags & GF_InLandingParty)", VISIT)
        for phrase in ("Leave Pirate Haven", "Leave Village", "Leave Mission", "Leave Town", "Sail away"):
            with self.subTest(phrase=phrase):
                self.assertIn(phrase, VISIT)
        self.assertLess(VISIT.index("WrapTownUtf8Buffer(townUtf8Staging, 44, 0)"),
                        VISIT.index('appendTownUtf8Literal("\\\\nDo you...'))
        self.assertLess(VISIT.index('appendTownUtf8Literal(" Check Status'),
                        VISIT.index("PublishTownUtf8Buffer(townUtf8Staging)", VISIT.index('appendTownUtf8Literal(" Check Status')))

    def test_notifications_stage_wrap_append_then_publish(self):
        expected = (
            ("recruit", "crew.'\\\\n", " Let's sign them up."),
            ("governor", "company!'\\\\n", " Very well, tell him I'm coming."),
            ("merchant", "hauling.'\\\\n", " Let's sell them then."),
        )
        for name, first_fragment, append_fragment in expected:
            with self.subTest(notification=name):
                start = VISIT.index(first_fragment)
                end = VISIT.index("ShowTownCard(TOWN_CARD_WAIT, 0, cityIndex)", start)
                block = VISIT[start:end]
                self.assertLess(block.index("WrapTownUtf8Buffer"), block.index(append_fragment))
                self.assertLess(block.index(append_fragment), block.index("PublishTownUtf8Buffer"))

        self.assertIn("WrapTownUtf8Buffer(townUtf8Staging, 44, 0)", VISIT)
        self.assertIn("g_player.crew -= deserters;", VISIT)
        self.assertIn("UpdateCrewAndCargoAllocation(0, 0);", VISIT)
        self.assertLess(VISIT.index("g_player.crew -= deserters;"),
                        VISIT.index("UpdateCrewAndCargoAllocation(0, 0);"))

    def test_excluded_consumers_remain_legacy_and_unchanged(self):
        merchant_start = SOURCE.index("void VisitMerchant(int cityIndex)")
        merchant_end = SOURCE.index("void VisitShipwright(int cityIndex)", merchant_start)
        merchant = SOURCE[merchant_start:merchant_end]
        loot_start = SOURCE.index("bool DivideLoot()")
        loot_end = SOURCE.index("bool VisitTown(int cityIndex)", loot_start)
        loot = SOURCE[loot_start:loot_end]
        self.assertEqual(len(re.findall(r"\bg_textFormatter\.(?:SetText|AppendText)\s*\(", merchant)), 3)
        self.assertEqual(len(re.findall(r"\bg_textFormatter\.(?:SetText|AppendText)\s*\(", loot)), 20)


if __name__ == "__main__":
    unittest.main()
