"""Static regression tests for the shipped Vim-like keyboard map."""

from pathlib import Path
import re
import unittest


KEYMAP = Path(__file__).resolve().parents[1] / "dist" / "KeyMap_Vim.ini"


def parse_keymap(path):
    groups = {}
    current = None
    for raw_line in path.read_text(encoding="utf-8-sig").splitlines():
        line = raw_line.split(";", 1)[0].strip()
        if not line:
            continue
        if line.startswith("[") and line.endswith("]"):
            current = line[1:-1]
            groups[current] = {}
            continue
        if current is None or "=" not in line:
            continue
        name, value = (part.strip() for part in line.split("=", 1))
        game_key = name.rsplit("_", 1)[-1]
        # Mirror Input.cpp's accepted bound-key spellings.
        if value.lower() == "space":
            bound_key = " "
        elif re.fullmatch(r"(?i)num[1-9]", value):
            bound_key = value.upper()
        elif re.fullmatch(r"(?i)key[0-9]+", value):
            bound_key = value.upper()
        elif len(value) == 1 and value.isprintable():
            bound_key = value
        else:
            continue
        if bound_key in groups[current]:
            raise ValueError(f"duplicate binding in [{current}]: {value}")
        groups[current][bound_key] = game_key
    return groups


class VimKeymapTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.groups = parse_keymap(KEYMAP)

    def test_all_expected_contexts_exist(self):
        self.assertEqual(
            set(self.groups),
            {"Battle", "Dance", "Duel", "Fight", "Map", "Menu", "Sail", "Shell", "Sneak"},
        )

    def test_direction_keys_match_vim_layout(self):
        expected = {
            "Sail": {"k": "Num8", "j": "Num2", "h": "Num4", "l": "Num6"},
            "Battle": {"k": "Num8", "j": "Num2", "h": "Num4", "l": "Num6"},
            "Fight": {
                "y": "Num7", "k": "Num8", "u": "Num9",
                "h": "Num4", "l": "Num6",
                "b": "Num1", "j": "Num2", "n": "Num3",
            },
            "Map": {"k": "Num8", "j": "Num2", "h": "Num4", "l": "Num6"},
            "Sneak": {"k": "Num8", "j": "Num2", "h": "Num4", "l": "Num6"},
        }
        for group, bindings in expected.items():
            for bound, game_key in bindings.items():
                with self.subTest(group=group, bound=bound):
                    self.assertEqual(self.groups[group].get(bound), game_key)

    def test_keypad_and_land_unit_conflicts_are_reassigned(self):
        for group in ("Battle", "Dance", "Duel", "Fight", "Sail"):
            self.assertEqual(self.groups[group].get("?"), "h", group)
        self.assertEqual(self.groups["Fight"].get("m"), "n")
        self.assertEqual(self.groups["Fight"].get("n"), "Num3")

    def test_question_mark_keypad_hotkey_survives_land_battle_shift_layer(self):
        source = (Path(__file__).resolve().parents[1] / "src" / "land" / "LandBattleLoop.cpp").read_text(
            encoding="utf-8"
        )
        conditions = re.findall(r"if\s*\((.*?)\)\s*\{", source, re.DOTALL)
        shift_conditions = [
            condition for condition in conditions
            if "IsLandShiftHeld()" in condition or "GetAsyncKeyState(VK_SHIFT)" in condition
        ]
        self.assertEqual(len(shift_conditions), 2)
        for condition in shift_conditions:
            with self.subTest(condition=condition.strip()):
                self.assertRegex(condition, r"key\s*!=\s*'h'")

    def test_quick_save_and_load_do_not_collide_with_hjkl(self):
        self.assertEqual(self.groups["Sail"].get("I"), "L")
        self.assertEqual(self.groups["Sail"].get("O"), "S")
        self.assertEqual(self.groups["Sail"].get("R"), "A")


    def test_shift_and_ctrl_layers_follow_the_vim_cluster(self):
        expected_shift = {
            "y": "Num7", "k": "Num8", "u": "Num9",
            "h": "Num4", "l": "Num6",
            "b": "Num1", "j": "Num2", "n": "Num3",
        }
        for bound, game_key in expected_shift.items():
            with self.subTest(layer="shift", bound=bound):
                self.assertEqual(self.groups["Fight"].get(bound.upper()), game_key)
        expected_ctrl = {
            "KEY25": "Num7", "KEY11": "Num8", "KEY21": "Num9",
            "KEY8": "Num4", "KEY12": "Num6",
            "KEY2": "Num1", "KEY10": "Num2", "KEY14": "Num3",
        }
        for bound, game_key in expected_ctrl.items():
            with self.subTest(layer="ctrl", bound=bound):
                self.assertEqual(self.groups["Fight"].get(bound), game_key)

    def test_duel_dance_and_map_bindings(self):
        self.assertEqual(
            {key: self.groups["Duel"].get(key) for key in ("y", "h", "b", "k", "j", "l", " ")},
            {"y": "Num7", "h": "Num4", "b": "Num1", "k": "Num8", "j": "Num2", "l": "Num6", " ": "Num5"},
        )
        self.assertEqual(
            {key: self.groups["Dance"].get(key) for key in ("h", "j", "k", "l", "y", "u", "b", "n")},
            {"h": "Num4", "j": "Num2", "k": "Num8", "l": "Num6",
             "y": "Num7", "u": "Num9", "b": "Num1", "n": "Num3"},
        )
        self.assertEqual(self.groups["Map"].get("q"), "Num7")
        self.assertEqual(self.groups["Map"].get("e"), "Num9")

    def test_custom_maps_use_physical_keyboard_positions_on_sdl_platforms(self):
        root = Path(__file__).resolve().parents[1]
        input_source = (root / "src" / "input" / "Input.cpp").read_text(encoding="utf-8")
        host_source = (root / "src" / "platform" / "SdlHost.cpp").read_text(encoding="utf-8")
        self.assertRegex(
            input_source,
            r"SdlSetPhysicalKeyMap\s*\(\s*g_controlScheme\s*!=\s*CTRL_SCHEME_Numpad\s*\)",
        )
        self.assertIn("if (s_bPhysicalKeyMap)", host_source)
        self.assertIn("USCharacterForScancode(key->scancode, key->mod)", host_source)

    def test_menu_and_shell_remain_unmapped(self):
        self.assertEqual(self.groups["Menu"], {})
        self.assertEqual(self.groups["Shell"], {})


if __name__ == "__main__":
    unittest.main()
