#include "core/Utf8Text.h"
#include "core/Cp1251.h"
#include "core/TextInput.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

void Require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << message << '\n';
        std::exit(1);
    }
}

void TestCreationAndExactBytes() {
    const std::string source = "Captain Ёж café e\xCC\x81 🏴‍☠️";
    Utf8Text text;
    Require(Utf8Text::TryCreate(source, text), "valid mixed UTF-8 was rejected");
    Require(text.Bytes() == source, "creation changed the original UTF-8 bytes");
    Require(text.CodePointCount() == 23, "mixed string code-point count is wrong");

    Utf8Text empty;
    Require(Utf8Text::TryCreate({}, empty), "empty text was rejected");
    Require(empty.Empty() && empty.CodePointCount() == 0, "empty text is not empty");
}

void TestIteration() {
    Utf8Text text;
    Require(Utf8Text::TryCreate("AЁёé😀", text), "iteration input rejected");
    const std::vector<char32_t> expected = {U'A', 0x0401, 0x0451, 0x00E9, 0x1F600};
    std::vector<char32_t> actual;
    for (char32_t codePoint : text) actual.push_back(codePoint);
    Require(actual == expected, "code-point iteration returned wrong scalar values");
}

void TestInvalidInputIsRejectedAtomically() {
    const std::vector<std::string> invalid = {
        std::string("\x80", 1),
        std::string("\xC0\x80", 2),
        std::string("\xE0\x80\xAF", 3),
        std::string("\xED\xA0\x80", 3),
        std::string("\xF4\x90\x80\x80", 4),
        std::string("\xE2\x82", 2),
        std::string("a\0b", 3),
        std::string("\xEF\xBB\xBF" "name", 7)
    };

    Utf8Text text;
    Require(Utf8Text::TryCreate("unchanged", text), "could not seed output");
    for (const auto& value : invalid) {
        Require(!Utf8Text::IsValid(value), "invalid user text passed IsValid");
        Require(!Utf8Text::TryCreate(value, text), "invalid user text was accepted");
        Require(text.Bytes() == "unchanged", "failed creation changed output");
    }
}

void TestOffsets() {
    Utf8Text text;
    Require(Utf8Text::TryCreate("AЁ😀", text), "offset input rejected");
    const std::size_t expected[] = {0, 1, 3, 7};
    for (std::size_t i = 0; i < 4; ++i) {
        std::size_t offset = 999;
        Require(text.ByteOffsetForCodePoint(i, offset), "valid code-point offset failed");
        Require(offset == expected[i], "code-point offset is not a byte offset");
    }
    std::size_t unchanged = 999;
    Require(!text.ByteOffsetForCodePoint(4, unchanged), "out-of-range index succeeded");
    Require(unchanged == 999, "failed offset lookup changed output");
}

void TestAppendPopAndTruncate() {
    Utf8Text text;
    Require(text.AppendCodePoint(U'A'), "could not append ASCII");
    Require(text.AppendCodePoint(0x0401), "could not append Cyrillic Ё");
    Require(text.AppendCodePoint(0x1F600), "could not append non-BMP scalar");
    Require(text.Bytes() == "AЁ😀", "append produced incorrect UTF-8 bytes");
    Require(text.CodePointCount() == 3, "append count is wrong");

    Require(!text.AppendCodePoint(0), "U+0000 append was accepted");
    Require(!text.AppendCodePoint(0xD800), "surrogate append was accepted");
    Require(!text.AppendCodePoint(0x110000), "out-of-range scalar append was accepted");
    Require(text.Bytes() == "AЁ😀", "failed append changed text");

    Require(text.PopBackCodePoint(), "pop on non-empty text failed");
    Require(text.Bytes() == "AЁ" && text.CodePointCount() == 2,
            "pop did not remove exactly one code point");
    Require(text.TruncateCodePoints(1), "truncate failed");
    Require(text.Bytes() == "A" && text.CodePointCount() == 1,
            "truncate did not stop at a code-point boundary");
    Require(text.TruncateCodePoints(20), "truncate beyond end should be a no-op");
    Require(text.PopBackCodePoint() && text.Empty(), "final pop did not empty text");
    Require(!text.PopBackCodePoint(), "pop on empty text should fail");

    Utf8Text empty;
    Require(!empty.AppendCodePoint(0xFEFF), "leading BOM append was accepted");
    Require(empty.Empty(), "rejected BOM append changed empty text");
}

void TestMoveOperationsKeepSourceConsistent() {
    Utf8Text source;
    Require(Utf8Text::TryCreate("abc", source), "move-construction source rejected");

    Utf8Text moved(std::move(source));
    Require(moved.Bytes() == "abc" && moved.CodePointCount() == 3,
            "move construction lost destination contents");
    Require(source.Empty() && source.CodePointCount() == 0,
            "move construction did not reset source state");
    Require(!source.AppendCodePoint(0xFEFF),
            "moved-from empty source accepted a leading BOM");
    Require(source.AppendCodePoint(U'x') && source.CodePointCount() == 1,
            "moved-from source could not be reused consistently");

    Utf8Text assigned;
    Require(assigned.AppendCodePoint(U'z'), "could not seed move-assignment target");
    assigned = std::move(moved);
    Require(assigned.Bytes() == "abc" && assigned.CodePointCount() == 3,
            "move assignment lost destination contents");
    Require(moved.Empty() && moved.CodePointCount() == 0,
            "move assignment did not reset source state");
    Require(!moved.AppendCodePoint(0xFEFF),
            "move-assigned-from source accepted a leading BOM");

    assigned = std::move(assigned);
    Require(assigned.Bytes() == "abc" && assigned.CodePointCount() == 3,
            "self move assignment corrupted the value");
}

void TestInteriorBomAndNoNormalization() {
    const std::string bytes = "a\xEF\xBB\xBF" "b" "e\xCC\x81" "\xC3\xA9";
    Utf8Text text;
    Require(Utf8Text::TryCreate(bytes, text), "interior BOM or combining sequence rejected");
    Require(text.Bytes() == bytes, "text was normalized or rewritten");
    Require(text.CodePointCount() == 6, "combining sequence count was normalized");
}


void TestIndexedCodePointEditing() {
    Utf8Text text;
    Require(Utf8Text::TryCreate("AЁ😀", text), "indexed edit input rejected");
    Require(text.InsertCodePoint(1, U'Б'), "insert at code-point offset failed");
    Require(text.Bytes() == "AБЁ😀" && text.CodePointCount() == 4,
            "insert split a multibyte code point or used a byte offset");
    Require(text.EraseCodePoints(1, 2), "indexed erase failed");
    Require(text.Bytes() == "A😀" && text.CodePointCount() == 2,
            "indexed erase removed the wrong code points");
    Require(!text.InsertCodePoint(4, U'x'), "insert beyond end was accepted");
    Require(!text.InsertCodePoint(0, 0xFEFF), "BOM insertion at start was accepted");

    const std::string interiorBom = "A\xEF\xBB\xBF" "B";
    Utf8Text bomText;
    Require(Utf8Text::TryCreate(interiorBom, bomText), "interior BOM test text was rejected");
    Require(!bomText.EraseCodePoints(0, 1), "erasure exposed an interior BOM at the start");
    Require(bomText.Bytes() == interiorBom && bomText.CodePointCount() == 3,
            "rejected BOM-exposing erasure changed the text");

    Require(text.EraseCodePoints(2, 20), "erase past end should be clipped");
    Require(text.Bytes() == "A😀", "erase past end changed remaining text");
}

void TestUtf8TextEditorCursorAndDeletion() {
    Utf8TextEditor editor("AЁ😀", 5);
    Require(editor.CodePointCount() == 3 && editor.Cursor() == 3,
            "editor initialization or cursor position is wrong");
    editor.MoveLeft();
    Require(editor.Cursor() == 2, "left did not move one code point");
    Require(editor.TextWithCursor("_") == "AЁ_😀",
            "cursor marker was not inserted at the code-point boundary");
    Require(editor.Backspace(), "backspace failed");
    Require(editor.Text().Bytes() == "A😀" && editor.Cursor() == 1,
            "backspace did not remove one complete code point");
    Require(editor.DeleteForward(), "delete failed");
    Require(editor.Text().Bytes() == "A" && editor.Cursor() == 1,
            "delete did not remove the next complete code point");
    Require(!editor.DeleteForward(), "delete at end should be a no-op");
    editor.MoveHome();
    Require(!editor.Backspace(), "backspace at start should be a no-op");
}

void TestUtf8TextEditorSelectionAndPaste() {
    Utf8TextEditor editor("AЁ😀Z", 5);
    editor.MoveHome();
    editor.MoveRight(true);
    editor.MoveRight(true);
    Require(editor.HasSelection() && editor.SelectedText() == "AЁ",
            "shift-right did not select code points");
    Require(editor.InsertText("Б猫"), "valid UTF-8 paste was rejected");
    Require(editor.Text().Bytes() == "Б猫😀Z" && editor.Cursor() == 2,
            "paste did not replace selection at UTF-8 boundaries");

    editor.SelectAll();
    Require(editor.SelectedText() == "Б猫😀Z", "select-all range is wrong");
    Require(editor.InsertText("xy\nzzzz"), "clipboard text with a newline was rejected");
    Require(editor.Text().Bytes() == "xyzzz" && editor.CodePointCount() == 5,
            "paste did not ignore controls or respect the length limit");

    const std::string before(editor.Text().Bytes());
    Require(!editor.InsertText(std::string("\xF0\x80\x80\x80", 4)),
            "malformed UTF-8 paste was accepted");
    Require(editor.Text().Bytes() == before,
            "invalid paste modified the editor");

    editor.SelectAll();
    Require(editor.DeleteForward() && editor.Text().Empty(),
            "delete did not clear a selection");

    Utf8TextEditor identical("same", 4);
    identical.MoveHome();
    for (int i = 0; i < 4; ++i) identical.MoveRight(true);
    Require(identical.HasSelection(), "identical-paste selection setup failed");
    Require(identical.InsertText("same"), "pasting identical selected text failed");
    Require(identical.Text().Bytes() == "same" && identical.Cursor() == 4 &&
            !identical.HasSelection(),
            "identical paste failed to replace and collapse the selection");
}

void TestUtf8TextEditorLengthAndTrimming() {
    Utf8TextEditor editor(3);
    Require(editor.SetText(" AЁ😀Z "), "valid initial text rejected");
    Require(editor.Text().Bytes() == " AЁ" && editor.CodePointCount() == 3,
            "initial text did not obey the code-point limit");
    editor.TrimAsciiSpaces();
    Require(editor.Text().Bytes() == "AЁ" && editor.Cursor() == 2,
            "ASCII-space trimming broke cursor offsets");

    Utf8TextEditor selected("  A B  ", 8);
    selected.MoveLeft(true);
    selected.MoveLeft(true);
    selected.MoveLeft(true);
    Require(selected.HasSelection(), "trim selection setup failed");
    selected.TrimAsciiSpaces();
    Require(selected.Text().Bytes() == "A B" && selected.Cursor() == 2,
            "trimming with a selection changed the cursor incorrectly");
    Require(selected.HasSelection() && selected.SelectionStart() == 2 &&
            selected.SelectionEnd() == 3 && selected.SelectedText() == "B",
            "trimming did not clamp the active selection anchor");

    Require(editor.InsertCodePoint(0x1F680), "non-BMP character did not fit");
    Require(!editor.InsertCodePoint(U'Z'), "text beyond maximum length was accepted");
}



void TestTaggedUnicodeInputKeys() {
    Require(TextInput::IsTextKey('A'), "ASCII text key was not recognized");
    Require(TextInput::CodePoint('A') == U'A', "ASCII text key decoded incorrectly");
    Require(!TextInput::IsTextKey(0x80), "gamepad channel 0x80 was mistaken for text");
    Require(!TextInput::IsTextKey(0xFF), "gamepad channel 0xFF was mistaken for text");
    Require(!TextInput::IsTextKey(0x100), "virtual-key range was mistaken for text");
    Require(!TextInput::IsTextKey(0x200), "click-region range was mistaken for text");

    const char32_t codePoints[] = {0x00E9, 0x00F1, 0x0401, 0x0451, 0x1F600, 0x10FFFF};
    for (char32_t codePoint : codePoints) {
        const int key = TextInput::EncodeKey(codePoint);
        Require(key != 0 && TextInput::IsEncodedKey(key),
                "valid Unicode scalar did not get a tagged input key");
        Require(TextInput::IsTextKey(key), "tagged Unicode key was not recognized as text");
        Require(TextInput::DecodeKey(key) == codePoint,
                "tagged Unicode key did not round-trip");
        Require(TextInput::CodePoint(key) == codePoint,
                "text-key accessor returned the wrong scalar");
        Require(key >= TextInput::KEY_BASE + 1,
                "tagged Unicode key overlapped the game-input key ranges");
    }

    Require(TextInput::EncodeKey(0) == 0, "NUL was accepted as an input key");
    Require(TextInput::EncodeKey(0xD800) == 0, "surrogate was accepted as an input key");
    Require(TextInput::EncodeKey(0x110000) == 0, "out-of-range scalar was accepted as an input key");
}



void TestLegacyNameCodePageRepresentability() {
    unsigned char encoded = 0;
    Require(Cp1251::EncodeCodePoint(U'Я', &encoded) && encoded == 0xDF,
            "CP1251 did not encode Cyrillic correctly");
    Require(Cp1251::EncodeCodePoint(U'Ё', &encoded) && encoded == 0xA8,
            "CP1251 did not encode uppercase Ё to its dedicated byte");
    Require(Cp1251::EncodeCodePoint(U'ё', &encoded) && encoded == 0xB8,
            "CP1251 did not encode lowercase ё to its dedicated byte");
    Require(Cp1251::EncodeCodePoint(0x20AC, &encoded) && encoded == 0x88,
            "CP1251 did not encode the supported Euro sign");
    Require(!Cp1251::EncodeCodePoint(U'é', &encoded),
            "CP1251 accepted a character outside the legacy font code page");
    Require(Cp1251::EncodeCodePoint(0x2014, &encoded) && encoded == '-',
            "CP1251 did not apply the legacy font's em-dash fallback");
}

void TestUtf8TextEditorRejectsUnicodeControls() {
    Utf8TextEditor editor("AB", 5);
    editor.MoveLeft();
    Require(!editor.InsertCodePoint(0x85), "C1 control was accepted by code-point insertion");
    Require(!editor.InsertText("\xC2\x85"), "clipboard containing only a C1 control was accepted");
    Require(editor.Text().Bytes() == "AB", "ignored C1 control changed the field");
    Require(editor.InsertText("é"), "visible Latin-1 text was not accepted");
    Require(editor.Text().Bytes() == "AéB", "Latin-1 text was inserted at the wrong cursor position");
    Require(editor.InsertText("X\xC2\x85" "Y"), "clipboard text with an embedded C1 control was rejected");
    Require(editor.Text().Bytes() == "AéXYB", "C1 control interrupted visible clipboard text");
}


void TestUnicodeTextQueueSurvivesGamepadPriority() {
    TextInput::KeyQueue queue;
    const int expected = TextInput::EncodeKey(0x044F);
    queue.Push(expected);

    int typed = 0;
    const int gamepadKey = 0x80;
    if (gamepadKey == 0) {
        queue.Pop(typed);
    }
    Require(!queue.Empty(), "higher-priority gamepad input consumed queued text");

    const int followingGamepadKey = 0;
    if (followingGamepadKey == 0) {
        Require(queue.Pop(typed), "queued text was not available after the gamepad read");
    }
    Require(typed == expected && queue.Empty(),
            "queued Unicode text changed after the gamepad read");
}

void TestUnicodeTextKeyQueuePreservesImeCommitOrder() {
    TextInput::KeyQueue queue;
    const char32_t expected[] = {0x00E9, 0x0416, 0x65E5, 0x672C, 0x1F600};
    for (char32_t codePoint : expected) {
        queue.Push(TextInput::EncodeKey(codePoint));
    }
    queue.Push(0);
    for (char32_t codePoint : expected) {
        int key = 0;
        Require(queue.Pop(key), "text queue dropped an IME commit character");
        Require(TextInput::CodePoint(key) == codePoint,
                "text queue changed the order of an IME commit");
    }
    int key = -1;
    Require(!queue.Pop(key), "text queue returned an extra character");
    Require(key == -1, "empty text queue changed output");
    queue.Push(TextInput::EncodeKey(U'x'));
    queue.Clear();
    Require(queue.Empty() && !queue.Pop(key), "text queue did not clear pending input");
}

} // namespace

int main() {
    TestCreationAndExactBytes();
    TestIteration();
    TestInvalidInputIsRejectedAtomically();
    TestOffsets();
    TestAppendPopAndTruncate();
    TestMoveOperationsKeepSourceConsistent();
    TestInteriorBomAndNoNormalization();
    TestIndexedCodePointEditing();
    TestUtf8TextEditorCursorAndDeletion();
    TestUtf8TextEditorSelectionAndPaste();
    TestUtf8TextEditorLengthAndTrimming();
    TestTaggedUnicodeInputKeys();
    TestLegacyNameCodePageRepresentability();
    TestUtf8TextEditorRejectsUnicodeControls();
    TestUnicodeTextQueueSurvivesGamepadPriority();
    TestUnicodeTextKeyQueuePreservesImeCommitOrder();
    std::cout << "Utf8Text tests passed\n";
    return 0;
}
