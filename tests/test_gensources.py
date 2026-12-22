"""Behavioural tests for linux/tools/gensources.py."""

import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

PORT_STUB = '''\
import os
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WORK = os.path.join(ROOT, 'build', 'gamebryo')
LIBS = {
    'nicore': ('sdk/NiCore', 'Release'),
    'nimain': ('sdk/NiMain', 'Release'),
}
'''

NICORE_VCPROJ = r'''<?xml version="1.0" encoding="Windows-1252"?>
<VisualStudioProject Name="NiCore">
  <Configurations>
    <Configuration Name="Release">
      <Tool Name="VCCLCompilerTool"
            PreprocessorDefinitions="WIN32;NDEBUG;_LIB;NICORE_DLL;NICORE_ANSWER=42"
            AdditionalIncludeDirectories="..\..\Include;..\..\Shared"/>
    </Configuration>
    <Configuration Name="Debug">
      <Tool Name="VCCLCompilerTool" PreprocessorDefinitions="WIN32;_DEBUG;SHOULD_NOT_APPEAR"/>
    </Configuration>
  </Configurations>
  <Files>
    <File RelativePath="..\..\nicoremain.cpp"/>
    <File RelativePath="..\..\Pch.cpp"/>
    <File RelativePath="..\..\WindowsOnly.cpp">
      <FileConfiguration Name="Release" ExcludedFromBuild="TRUE"/>
    </File>
    <File RelativePath="..\..\Header.h"/>
    <File RelativePath="..\..\Ghost.cpp"/>
  </Files>
</VisualStudioProject>
'''

NIMAIN_VCPROJ = r'''<?xml version="1.0" encoding="Windows-1252"?>
<VisualStudioProject Name="NiMain">
  <Configurations>
    <Configuration Name="Release">
      <Tool Name="VCCLCompilerTool" PreprocessorDefinitions="WIN32;NDEBUG;_LIB"/>
    </Configuration>
  </Configurations>
  <Files><File RelativePath="..\..\NiMain.cpp"/></Files>
</VisualStudioProject>
'''

GAME_VCXPROJ = r'''<Project>
  <ItemGroup>
    <ClCompile Include="src\game\Alpha.cpp" />
    <ClCompile Include="src/cpu_gate.cpp" />
    <ClCompile Include="src/platform/CrashHandler.cpp" />
    <ClCompile Include="src\game\Beta.cpp" />
    <ClCompile Include="src/game/Absent.cpp" />
  </ItemGroup>
</Project>
'''


class GensourcesTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        script = self.root / "linux/tools/gensources.py"
        script.parent.mkdir(parents=True)
        shutil.copyfile(ROOT / "linux/tools/gensources.py", script)
        port = self.root / "tools/gamebryo/port.py"
        port.parent.mkdir(parents=True)
        port.write_text(PORT_STUB, encoding="utf-8")

        core = self.root / "build/gamebryo/sdk/NiCore"
        project = core / "Win32/VC71"
        project.mkdir(parents=True)
        for name in ("NiCoreMain.cpp", "Pch.cpp", "WindowsOnly.cpp", "Header.h"):
            (core / name).write_text("", encoding="utf-8")
        for name in ("Include", "Shared", "DX9"):
            (core / name).mkdir()
        (project / "NiCore.vcproj").write_text(NICORE_VCPROJ, encoding="utf-8")

        main = self.root / "build/gamebryo/sdk/NiMain"
        project = main / "Win32/VC71"
        project.mkdir(parents=True)
        (main / "NiMain.cpp").write_text("", encoding="utf-8")
        (project / "NiMain.vcproj").write_text(NIMAIN_VCPROJ, encoding="utf-8")

        for relative in (
            "src/game/Alpha.cpp", "src/game/Beta.cpp",
            "src/cpu_gate.cpp", "src/platform/CrashHandler.cpp"
        ):
            file = self.root / relative
            file.parent.mkdir(parents=True, exist_ok=True)
            file.write_text("", encoding="utf-8")
        (self.root / "pirates.vcxproj").write_text(GAME_VCXPROJ, encoding="utf-8")

        result = subprocess.run([sys.executable, str(script)], capture_output=True,
                                text=True, timeout=60)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.stderr = result.stderr
        self.cmake = (self.root / "linux/sources.cmake").read_text(encoding="utf-8")

    def block(self, name):
        match = re.search(r"set\(" + re.escape(name) + r"\n(.*?)\)", self.cmake, re.S)
        self.assertIsNotNone(match, name)
        return [line.strip() for line in match.group(1).splitlines() if line.strip()]

    def defines(self, name):
        match = re.search(r"set\(" + re.escape(name) + r" (.*)\)", self.cmake)
        self.assertIsNotNone(match, name)
        return match.group(1)

    def test_engine_sources_respect_case_pch_and_exclusions(self):
        self.assertEqual(self.block("NICORE_SOURCES"),
                         ["build/gamebryo/sdk/NiCore/NiCoreMain.cpp"])
        self.assertEqual(self.block("NIMAIN_SOURCES"),
                         ["build/gamebryo/sdk/NiMain/NiMain.cpp"])

    def test_defines_come_from_the_selected_configuration(self):
        self.assertEqual(self.defines("NICORE_DEFINES"), "NICORE_DLL NICORE_ANSWER=42")
        self.assertEqual(self.defines("NIMAIN_DEFINES"), "")
        self.assertNotIn("SHOULD_NOT_APPEAR", self.cmake)

    def test_include_directories_are_resolved_relative_to_the_project(self):
        self.assertEqual(self.block("GAMEBRYO_INCLUDE_DIRS"), [
            "build/gamebryo/sdk/NiCore/Include",
            "build/gamebryo/sdk/NiCore/Shared",
            "build/gamebryo/sdk/NiCore",
            "build/gamebryo/sdk/NiCore/Win32",
            "build/gamebryo/sdk/NiCore/DX9",
            "build/gamebryo/sdk/NiMain",
            "build/gamebryo/sdk/NiMain/Win32",
        ])

    def test_game_sources_skip_windows_only_and_missing_files(self):
        self.assertEqual(self.block("GAME_SOURCES"), ["src/game/Alpha.cpp", "src/game/Beta.cpp"])

    def test_missing_engine_files_are_reported(self):
        self.assertIn("missing nicore", self.stderr)
        self.assertTrue(self.cmake.startswith("# Generated by linux/tools/gensources.py."))


if __name__ == "__main__":
    unittest.main()
