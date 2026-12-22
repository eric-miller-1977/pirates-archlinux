"""Behavioural tests for linux/tools/casefix.py."""

import os
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


@unittest.skipUnless(sys.platform.startswith("linux"), "casefix creates POSIX symlinks")
class CasefixTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        script = self.root / "linux/tools/casefix.py"
        script.parent.mkdir(parents=True)
        shutil.copyfile(ROOT / "linux/tools/casefix.py", script)

        engine = self.root / "build/gamebryo/src"
        (engine / "core").mkdir(parents=True)
        (engine / "core/NiMain.h").write_text("", encoding="utf-8")
        (engine / "core/Detail.inl").write_text("", encoding="utf-8")
        (engine / "Stdio.h").write_text("", encoding="utf-8")

        game = self.root / "src/game"
        game.mkdir(parents=True)
        (game / "NIMAIN.H").write_text("", encoding="utf-8")
        (game / "Game.cpp").write_text(
            '#include "nimain.h"\n'
            '  # include "detail.inl"\n'
            '#include <stdio.h>\n'
            '#include "compat.h"\n'
            '#include "bonus.h"\n',
            encoding="utf-8")
        (game / "Other.cpp").write_text(
            '#include "nimain.h"\n'
            '#include "NiMain.h"\n'
            '#include "sub/nimain.h"\n'
            '#include "nosuch.h"\n',
            encoding="utf-8")

        compat = self.root / "linux/compat/include"
        compat.mkdir(parents=True)
        (compat / "Compat.h").write_text("", encoding="utf-8")
        self.extra = self.root / "extra"
        self.extra.mkdir()
        (self.extra / "Bonus.h").write_text("", encoding="utf-8")

        self.out = self.root / "build/casefix"
        self.out.mkdir(parents=True)
        (self.out / "stale.h").write_text("", encoding="utf-8")

    def run_casefix(self, *extra):
        result = subprocess.run(
            [sys.executable, str(self.root / "linux/tools/casefix.py"), *extra],
            capture_output=True, text=True, timeout=60
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        return int(result.stdout.split()[0])

    def test_creates_aliases_only_for_case_mismatches(self):
        self.assertEqual(self.run_casefix(str(self.extra)), 4)
        self.assertEqual(set(os.listdir(self.out)), {"nimain.h", "detail.inl", "compat.h", "bonus.h"})
        expected = {
            "nimain.h": self.root / "build/gamebryo/src/core/NiMain.h",
            "detail.inl": self.root / "build/gamebryo/src/core/Detail.inl",
            "compat.h": self.root / "linux/compat/include/Compat.h",
            "bonus.h": self.extra / "Bonus.h",
        }
        for name, target in expected.items():
            link = self.out / name
            self.assertTrue(os.path.islink(link), name)
            self.assertEqual(Path(os.readlink(link)), target)

    def test_system_headers_are_not_aliased(self):
        self.run_casefix(str(self.extra))
        self.assertFalse((self.out / "stdio.h").exists())

    def test_stale_aliases_are_removed_and_rerun_is_stable(self):
        self.run_casefix(str(self.extra))
        self.assertFalse((self.out / "stale.h").exists())
        self.assertEqual(self.run_casefix(str(self.extra)), 4)
        self.assertEqual(set(os.listdir(self.out)), {"nimain.h", "detail.inl", "compat.h", "bonus.h"})

    def test_extra_include_dirs_are_optional(self):
        self.assertEqual(self.run_casefix(), 3)
        self.assertFalse((self.out / "bonus.h").exists())


if __name__ == "__main__":
    unittest.main()
