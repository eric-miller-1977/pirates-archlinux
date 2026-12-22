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

    def test_quick_save_and_load_do_not_collide_with_hjkl(self):
        self.assertEqual(self.groups["Sail"].get("I"), "L")
        self.assertEqual(self.groups["Sail"].get("O"), "S")
        self.assertEqual(self.groups["Sail"].get("R"), "A")

    def test_menu_and_shell_remain_unmapped(self):
        self.assertEqual(self.groups["Menu"], {})
        self.assertEqual(self.groups["Shell"], {})


if __name__ == "__main__":
    unittest.main()
