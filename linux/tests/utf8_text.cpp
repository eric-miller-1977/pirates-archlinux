#include "core/Utf8Text.h"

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

} // namespace

int main() {
    TestCreationAndExactBytes();
    TestIteration();
    TestInvalidInputIsRejectedAtomically();
    TestOffsets();
    TestAppendPopAndTruncate();
    TestMoveOperationsKeepSourceConsistent();
    TestInteriorBomAndNoNormalization();
    std::cout << "Utf8Text tests passed\n";
    return 0;
}
