"""Compile the production credits resource selector in modern and matching modes."""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER = r"""
#include <cstring>
#include "ui/CreditsResource.h"

int main() {
    const char* selected = GetRussianCreditsResourcePath(true, "_ENU");
    if (selected == NULL || std::strcmp(selected, "__EXPECTED_PATH__") != 0) {
        return 1;
    }
    if (GetRussianCreditsResourcePath(true, "_FRA") != NULL) {
        return 2;
    }
    if (GetRussianCreditsResourcePath(true, NULL) != NULL) {
        return 3;
    }
    if (GetRussianCreditsResourcePath(false, "_ENU") != NULL) {
        return 4;
    }
    return 0;
}
"""


class CreditsResourceSelectionTests(unittest.TestCase):
    def test_modern_and_matching_builds_select_their_own_resources(self):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            self.skipTest("no C++ compiler available")

        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            for name, define, expected in (
                ("modern", "-DPIRATES_MODERN", "Credits_ENU.txt"),
                ("matching", None, "Credits_CP1251_ENU.txt"),
            ):
                source = directory / f"{name}.cpp"
                executable = directory / name
                source.write_text(
                    DRIVER.replace("__EXPECTED_PATH__", expected),
                    encoding="utf-8",
                )
                command = [compiler, "-std=c++98", "-I", str(ROOT / "src")]
                if define is not None:
                    command.append(define)
                command.extend([str(source), "-o", str(executable)])
                build = subprocess.run(
                    command,
                    capture_output=True,
                    text=True,
                    timeout=60,
                )
                self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
                result = subprocess.run(
                    [str(executable)],
                    capture_output=True,
                    text=True,
                    timeout=30,
                )
                self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == "__main__":
    unittest.main()
