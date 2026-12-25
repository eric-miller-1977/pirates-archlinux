"""Regression coverage for Formatter Package 2 Group B UTF-8 consumers."""

from __future__ import annotations

import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MIGRATED_SOURCE_OPERATIONS = {
    "src/ui/RetirementScreen.cpp": 30,
    "src/ui/HallOfFame.cpp": 43,
    "src/sailing/OverworldHud.cpp": 18,
}
# HallOfFame adds four checked UTF-8 newline appends around its existing narrative
# sections; these are buffer-safety operations, not extra migrated source calls.
EXPECTED_ADAPTER_CALLS = {
    "src/ui/RetirementScreen.cpp": 30,
    "src/ui/HallOfFame.cpp": 47,
    "src/sailing/OverworldHud.cpp": 18,
}
ADAPTER = re.compile(
    r"\bTry(?:Format|Append)Utf8(?:Literal|Tokens)ToBuffer\s*\("
)

CPP_HARNESS = r"""
#include <cstring>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/Utf8FormatBuffer.h"

static constexpr int LANGUAGE_RUSSIAN = 25;
static constexpr int LANGUAGE_ENGLISH_US = 6;

struct TestArgument {
    enum Kind { NumberKind, ListIndexKind, CharacterKind, NameKind };
    Kind kind = NumberKind;
    int number = 0;
    std::size_t index = 0;
    char32_t character = 0;
    std::string name;
    int gender = 0;
    bool plural = false;

    static TestArgument Number(int value) {
        TestArgument result;
        result.kind = NumberKind;
        result.number = value;
        return result;
    }

    static TestArgument ListIndex(std::size_t value) {
        TestArgument result;
        result.kind = ListIndexKind;
        result.index = value;
        return result;
    }

    static TestArgument Character(char32_t value) {
        TestArgument result;
        result.kind = CharacterKind;
        result.character = value;
        return result;
    }

    static TestArgument Name(std::string value, int nameGender, bool namePlural) {
        TestArgument result;
        result.kind = NameKind;
        result.name = std::move(value);
        result.gender = nameGender;
        result.plural = namePlural;
        return result;
    }
};

class TestFormatter {
public:
    int m_language = LANGUAGE_RUSSIAN;

    bool FormatUtf8(
        std::string_view source,
        const std::vector<TestArgument>& arguments,
        Utf8Text* output) const {
        if (output == nullptr) return false;

        if (source == "first") {
            if (arguments.size() != 1 || arguments[0].kind != TestArgument::NumberKind ||
                arguments[0].number != 7) return false;
            return Utf8Text::TryCreate("Начало 7", *output);
        }

        if (source == "second") {
            if (arguments.size() != 3 ||
                arguments[0].kind != TestArgument::ListIndexKind || arguments[0].index != 2 ||
                arguments[1].kind != TestArgument::CharacterKind || arguments[1].character != U'A' ||
                arguments[2].kind != TestArgument::NameKind || arguments[2].name != "капитан" ||
                arguments[2].gender != 1 || !arguments[2].plural) return false;
            return Utf8Text::TryCreate(" — список 2 A капитаны", *output);
        }

        if (source == "overflow") {
            return Utf8Text::TryCreate(std::string(256, 'x'), *output);
        }

        return false;
    }

    bool FormatUtf8Literal(std::string_view source, Utf8Text* output) const {
        return source == "end" && output != nullptr &&
               Utf8Text::TryCreate(" — конец", *output);
    }
};

int main() {
    TestFormatter formatter;
    char buffer[128] = {};

    if (!TryFormatUtf8TokensToBuffer(
            formatter, LANGUAGE_RUSSIAN, "first",
            {TestArgument::Number(7)}, buffer, sizeof(buffer))) return 1;

    if (!TryAppendUtf8TokensToBuffer(
            formatter, LANGUAGE_RUSSIAN, "second",
            {TestArgument::ListIndex(2), TestArgument::Character(U'A'),
             TestArgument::Name("капитан", 1, true)},
            buffer, sizeof(buffer))) return 2;

    if (!TryAppendUtf8LiteralToBuffer(
            formatter, LANGUAGE_RUSSIAN, "end", buffer, sizeof(buffer))) return 3;

    const std::string expected = "Начало 7 — список 2 A капитаны — конец";
    if (std::string(buffer) != expected) return 4;

    const std::string beforeOverflow(buffer);
    if (TryAppendUtf8TokensToBuffer(
            formatter, LANGUAGE_RUSSIAN, "overflow",
            {TestArgument::Number(1)}, buffer, sizeof(buffer))) return 5;
    if (std::string(buffer) != beforeOverflow) return 6;

    // A chain must not append UTF-8 to a CP1251/malformed prefix.
    char malformed[32] = {'x', static_cast<char>(0xFF), '\0'};
    char original[sizeof(malformed)];
    std::memcpy(original, malformed, sizeof(original));
    if (TryAppendUtf8TokensToBuffer(
            formatter, LANGUAGE_RUSSIAN, "first",
            {TestArgument::Number(7)}, malformed, sizeof(malformed))) return 7;
    if (std::memcmp(malformed, original, sizeof(original)) != 0) return 8;

    // A non-Russian Modern formatter must preserve the caller's legacy buffer.
    formatter.m_language = LANGUAGE_ENGLISH_US;
    char legacy[32] = "legacy";
    if (TryAppendUtf8TokensToBuffer(
            formatter, LANGUAGE_RUSSIAN, "first",
            {TestArgument::Number(7)}, legacy, sizeof(legacy))) return 9;
    if (std::strcmp(legacy, "legacy") != 0) return 10;

    return 0;
}
"""


def compile_and_run_harness() -> None:
    compiler = next(
        (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
        None,
    )
    if compiler is None:
        raise unittest.SkipTest("no C++ compiler available")

    with tempfile.TemporaryDirectory(prefix="formatter-package2-groupb-") as temp:
        directory = Path(temp)
        source = directory / "harness.cpp"
        executable = directory / "harness"
        source.write_text(CPP_HARNESS, encoding="utf-8")

        command = [
            compiler,
            "-std=c++17",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-DPIRATES_MODERN",
            "-I",
            str(ROOT / "src"),
            str(source),
            str(ROOT / "src/core/Utf8.cpp"),
            str(ROOT / "src/core/Utf8Text.cpp"),
            "-o",
            str(executable),
        ]
        build = subprocess.run(command, capture_output=True, text=True, timeout=180)
        if build.returncode != 0:
            raise AssertionError(
                "C++ harness compilation failed:\n" + build.stdout + build.stderr
            )

        run = subprocess.run(
            [str(executable)], capture_output=True, text=True, timeout=30
        )
        if run.returncode != 0:
            raise AssertionError(
                f"C++ harness failed with {run.returncode}:\n{run.stdout}{run.stderr}"
            )


def assert_preprocessor_conditionals_balanced(test: unittest.TestCase, path: str, source: str) -> None:
    stack: list[tuple[int, str]] = []
    for line_number, line in enumerate(source.splitlines(), start=1):
        directive = line.lstrip()
        if re.match(r"#\\s*(?:if|ifdef|ifndef)\\b", directive):
            stack.append((line_number, directive))
        elif re.match(r"#\\s*(?:else|elif)\\b", directive):
            test.assertTrue(stack, f"{path}:{line_number} has {directive.strip()} without an open conditional")
        elif re.match(r"#\\s*endif\\b", directive):
            test.assertTrue(stack, f"{path}:{line_number} has #endif without an open conditional")
            stack.pop()

    test.assertFalse(
        stack,
        f"{path} has unterminated preprocessor conditionals opened at "
        + ", ".join(f"line {line}: {directive.strip()}" for line, directive in stack),
    )


def assert_modern_guarded(test: unittest.TestCase, path: str, source: str) -> None:
    # Track nested preprocessor branches and prove every adapter call is inside
    # a positive PIRATES_MODERN branch, never its #else.
    stack: list[tuple[str, bool | None]] = []
    for line_number, line in enumerate(source.splitlines(), start=1):
        directive = line.lstrip()
        if directive.startswith("#ifdef PIRATES_MODERN") or re.match(
            r"#if\s+defined\s*\(\s*PIRATES_MODERN\s*\)", directive
        ):
            stack.append(("modern", True))
        elif directive.startswith("#ifndef PIRATES_MODERN"):
            stack.append(("modern", False))
        elif directive.startswith("#if") or directive.startswith("#ifdef") or directive.startswith("#ifndef"):
            stack.append(("other", None))
        elif directive.startswith("#else") and stack:
            kind, active = stack[-1]
            if kind == "modern":
                stack[-1] = (kind, not bool(active))
        elif directive.startswith("#elif") and stack:
            if "PIRATES_MODERN" in directive:
                stack[-1] = ("modern", True)
            elif stack[-1][0] == "modern":
                stack[-1] = ("modern", False)
        elif directive.startswith("#endif") and stack:
            stack.pop()

        if ADAPTER.search(line):
            states = [active for kind, active in stack if kind == "modern"]
            test.assertIn(True, states, f"{path}:{line_number} is not Modern-guarded")
            test.assertNotIn(False, states, f"{path}:{line_number} is in a non-Modern branch")


class FormatterPackage2GroupBTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.sources = {
            path: (ROOT / path).read_text(encoding="utf-8")
            for path in MIGRATED_SOURCE_OPERATIONS
        }

    def test_exact_migrated_call_inventory(self):
        self.assertEqual(sum(MIGRATED_SOURCE_OPERATIONS.values()), 91)
        for path, expected in EXPECTED_ADAPTER_CALLS.items():
            with self.subTest(path=path):
                self.assertEqual(len(ADAPTER.findall(self.sources[path])), expected)

    def test_excluded_dead_retirement_write_is_untouched(self):
        source = self.sources["src/ui/RetirementScreen.cpp"]
        statement = 'g_textFormatter.SetText("Marquis Montalban");'
        self.assertEqual(source.count(statement), 1)
        self.assertNotIn('TryFormatUtf8LiteralToBuffer(g_textFormatter, LANGUAGE_RUSSIAN, "Marquis Montalban"', source)

    def test_preprocessor_conditionals_are_balanced(self):
        for path, source in self.sources.items():
            with self.subTest(path=path):
                assert_preprocessor_conditionals_balanced(self, path, source)

    def test_all_adapter_calls_are_modern_guarded(self):
        for path, source in self.sources.items():
            with self.subTest(path=path):
                assert_modern_guarded(self, path, source)

    def test_typed_argument_semantics_and_name_metadata_bridge(self):
        retirement = self.sources["src/ui/RetirementScreen.cpp"]
        hall = self.sources["src/ui/HallOfFame.cpp"]
        hud = self.sources["src/sailing/OverworldHud.cpp"]

        self.assertEqual(retirement.count("Utf8FormatName::TryCreate("), 4)
        self.assertEqual(hall.count("Utf8FormatName::TryCreate("), 4)
        self.assertEqual(hud.count("Utf8FormatName::TryCreate("), 4)

        combined = retirement + hall + hud
        self.assertGreaterEqual(combined.count("Utf8FormatArgument::ListIndex("), 12)
        self.assertGreaterEqual(combined.count("Utf8FormatArgument::Number("), 10)
        self.assertEqual(combined.count("Utf8FormatArgument::Character("), 1)
        self.assertIn("Utf8FormatName::TryCreate(", combined)  # The bridge carries text plus gender/plural.
        self.assertNotIn("Cp1251::EncodeCodePoint", combined)

    def test_retirement_narrative_is_one_utf8_or_one_legacy_chain(self):
        source = self.sources["src/ui/HallOfFame.cpp"]
        start = source.index("static bool TryFormatRetirementTextUtf8")
        end = source.index("\n#endif\n\nvoid FormatRetirementText", start)
        utf8_chain = source[start:end]
        legacy_start = source.index("void FormatRetirementText(", end)
        legacy_end = source.index("\nString GetDaughterIconPath", legacy_start)
        legacy_chain = source[legacy_start:legacy_end]

        self.assertEqual(len(ADAPTER.findall(utf8_chain)), 23)  # 19 source operations plus 4 separator appends
        self.assertNotIn("g_textFormatter.SetText", utf8_chain)
        self.assertNotIn("g_textFormatter.AppendText", utf8_chain)
        self.assertNotIn("strcat(g_strBuffer", utf8_chain)
        self.assertIn("TryAppendUtf8LiteralToBuffer", utf8_chain)
        self.assertIn("TryAppendUtf8TokensToBuffer", utf8_chain)
        self.assertIn("if (g_textFormatter.m_language == LANGUAGE_RUSSIAN && TryFormatRetirementTextUtf8(record))", source)

        templates_start = source.index("static const char* const s_retirementTextTemplates[]")
        templates_end = source.index("\n};", templates_start)
        templates = source[templates_start:templates_end]
        self.assertEqual(source.count("s_retirementTextTemplates[]"), 1)
        self.assertIn("s_retirementTextTemplates[RETIREMENT_TEXT_OPENING]", utf8_chain)
        self.assertIn("s_retirementTextTemplates[RETIREMENT_TEXT_OPENING]", legacy_chain)
        self.assertEqual(source.count('"You retire at the age of @NUM in @HEALTH health. "'), 1)
        self.assertEqual(source.count('"Your promotion to @NATIONALITY @RANK gains you little respect. "'), 1)
        self.assertIn("RETIREMENT_TEXT_WEALTH_LOW", source)
        self.assertIn("RETIREMENT_TEXT_RELATIVES_SOME", source)
        self.assertIn("RETIREMENT_TEXT_ORDINAL_8_PLUS", source)

    def test_retirement_screen_long_narratives_fallback_from_the_start(self):
        source = self.sources["src/ui/RetirementScreen.cpp"]
        self.assertEqual(source.count("s_retirePromotionText"), 5)  # declaration plus four formatter uses
        self.assertEqual(source.count("s_retirePromotionBonus"), 5)
        self.assertEqual(
            source.count('"In recognition of your service to the @NATIONALITY crown, I am pleased to promote you to "'),
            1,
        )
        self.assertEqual(source.count('"(@RANKBONUS in @NATIONALITY ports)\\n"'), 1)

        promotion_start = source.index("bool promotionTextUtf8")
        redress = source.index("RedressTownScenePlayer(*city, -1);", promotion_start)
        utf8_suffix = source.index("if (promotionTextUtf8)", redress)
        promotion_end = source.index("PlayTownSceneAnimation", utf8_suffix)
        promotion = source[promotion_start:promotion_end]
        self.assertIn("TryFormatUtf8TokensToBuffer", promotion)
        self.assertIn("TryAppendUtf8TokensToBuffer", promotion)
        self.assertIn("if (!promotionTextUtf8)", promotion)
        self.assertIn("g_textFormatter.SetText(s_retirePromotionText", promotion)
        self.assertIn("g_textFormatter.AppendText(s_retirePromotionBonus", promotion)
        self.assertLess(promotion_start, redress)
        self.assertLess(redress, utf8_suffix)
        first_format_fallback = source.index("if (!promotionTextUtf8)", promotion_start)
        self.assertLess(first_format_fallback, redress)
        first_fallback_set = source.index(
            "g_textFormatter.SetText(s_retirePromotionText",
            first_format_fallback,
        )
        self.assertLess(first_fallback_set, redress)

        legacy_set = source.index(
            "g_textFormatter.SetText(s_retirePromotionText", promotion_start
        )
        legacy_redress = source.index("RedressTownScenePlayer(*city, -1);", legacy_set)
        legacy_suffix = source.index(
            "g_textFormatter.AppendText(s_retirePromotionBonus", legacy_redress
        )
        self.assertLess(legacy_set, legacy_redress)
        self.assertLess(legacy_redress, legacy_suffix)

        speech_start = source.index("bool montalbanSpeechUtf8")
        speech_end = source.index("#endif", speech_start)
        speech = source[speech_start:speech_end]
        self.assertEqual(len(ADAPTER.findall(speech)), 4)
        self.assertIn("if (!montalbanSpeechUtf8)", speech)
        self.assertEqual(speech.count("g_textFormatter.AppendText("), 6)  # three appends in each complete fallback branch

    def test_overworld_tooltip_owns_its_buffer_copy_and_hud_draw_path(self):
        source = self.sources["src/sailing/OverworldHud.cpp"]
        self.assertEqual(source.count("tooltip = g_strBuffer;"), 2)
        self.assertIn("tooltip.Length() != 0", source)
        self.assertIn("tooltip.m_chars", source)
        self.assertIn("MeasureTextScaled(NULL, g_strBuffer)", source)
        self.assertIn("DrawHudText(NULL, g_strBuffer", source)
        self.assertIn("g_strBuffer[0] = '\\0';", source)

    def test_production_buffer_adapter_append_chain(self):
        compile_and_run_harness()


if __name__ == "__main__":
    unittest.main()
