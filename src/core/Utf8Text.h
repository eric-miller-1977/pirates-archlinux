#pragma once

#include "core/Utf8.h"

#include <cstddef>
#include <iterator>
#include <string>
#include <string_view>

// An owning value for user-visible UTF-8 text.
//
// Utf8Text is deliberately distinct from the game's byte-oriented String,
// CP1251 data, resource identifiers, filesystem paths and UTF-16 values.
// It stores the exact validated UTF-8 bytes supplied by the caller; it does
// not normalize Unicode. Indices passed to code-point operations count
// Unicode scalar values, while Bytes() and byte offsets count UTF-8 bytes.
//
// Iteration is over Unicode code points, not grapheme clusters. A combining
// sequence or emoji ZWJ sequence may therefore contain multiple elements.
// This type does not provide implicit conversions to legacy String or
// std::string.
class Utf8Text {
public:
    class const_iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = char32_t;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = char32_t;

        const_iterator() = default;

        char32_t operator*() const;
        const_iterator& operator++();
        const_iterator operator++(int);

        friend bool operator==(const_iterator const& lhs, const_iterator const& rhs) noexcept {
            return lhs.m_text == rhs.m_text && lhs.m_byteOffset == rhs.m_byteOffset;
        }
        friend bool operator!=(const_iterator const& lhs, const_iterator const& rhs) noexcept {
            return !(lhs == rhs);
        }

    private:
        friend class Utf8Text;
        const_iterator(const Utf8Text* text, std::size_t byteOffset) noexcept
            : m_text(text), m_byteOffset(byteOffset) {}

        const Utf8Text* m_text = nullptr;
        std::size_t m_byteOffset = 0;
    };

    Utf8Text() = default;
    Utf8Text(const Utf8Text&) = default;
    Utf8Text& operator=(const Utf8Text&) = default;
    Utf8Text(Utf8Text&& other) noexcept;
    Utf8Text& operator=(Utf8Text&& other) noexcept;

    // Strictly validate input and replace output only on success.
    // Rejects malformed UTF-8, embedded U+0000 and an initial U+FEFF BOM.
    // A failed call leaves output unchanged.
    static bool TryCreate(std::string_view bytes, Utf8Text& output);

    // Applies the same user-text restrictions as TryCreate.
    static bool IsValid(std::string_view bytes) noexcept;

    std::size_t CodePointCount() const noexcept { return m_codePointCount; }
    bool Empty() const noexcept { return m_bytes.empty(); }

    // A view of the exact stored UTF-8 bytes. The view is invalidated by
    // mutating this Utf8Text or destroying it.
    std::string_view Bytes() const noexcept { return m_bytes; }
    const char* c_str() const noexcept { return m_bytes.c_str(); }

    // Convert a zero-based code-point index to a byte offset. The index equal
    // to CodePointCount() maps to Bytes().size(). Output is unchanged on failure.
    bool ByteOffsetForCodePoint(
        std::size_t codePointIndex,
        std::size_t& byteOffset) const noexcept;

    const_iterator begin() const noexcept { return const_iterator(this, 0); }
    const_iterator end() const noexcept { return const_iterator(this, m_bytes.size()); }
    const_iterator cbegin() const noexcept { return begin(); }
    const_iterator cend() const noexcept { return end(); }

    // Append one Unicode scalar value. U+0000 is always rejected; U+FEFF is
    // rejected when it would become the first code point. Invalid input leaves
    // the object unchanged.
    bool AppendCodePoint(char32_t codePoint);

    // Insert at a code-point index or erase a range. Erasing past the end is
    // clipped; an index beyond the end is rejected. U+FEFF cannot be inserted
    // or exposed as the first code point.
    bool InsertCodePoint(std::size_t codePointIndex, char32_t codePoint);
    bool EraseCodePoints(std::size_t codePointIndex, std::size_t count);

    // Remove one final code point. Returns false for an empty value.
    bool PopBackCodePoint();

    // Keep at most codePointCount code points. A count at or beyond the
    // current length is a successful no-op.
    bool TruncateCodePoints(std::size_t codePointCount);

private:
    std::string m_bytes;
    std::size_t m_codePointCount = 0;
};


// A small editor for user-entered UTF-8 fields. Cursor and selection indices
// are Unicode code-point offsets, never byte offsets. It deliberately does not
// attempt grapheme-cluster navigation or Unicode normalization.
class Utf8TextEditor {
public:
    explicit Utf8TextEditor(std::size_t maxCodePoints = 25) noexcept
        : m_maxCodePoints(maxCodePoints) {}
    Utf8TextEditor(std::string_view initialText, std::size_t maxCodePoints = 25)
        : m_maxCodePoints(maxCodePoints) { SetText(initialText); }

    bool SetText(std::string_view text);
    bool InsertCodePoint(char32_t codePoint);
    // Invalid UTF-8 leaves the editor unchanged. Clipboard controls are ignored;
    // valid input is inserted up to the configured code-point limit.
    bool InsertText(std::string_view text);
    bool Backspace();
    bool DeleteForward();
    void MoveLeft(bool extendSelection = false);
    void MoveRight(bool extendSelection = false);
    void MoveHome(bool extendSelection = false);
    void MoveEnd(bool extendSelection = false);
    void SelectAll();
    void Clear();
    void TrimAsciiSpaces();

    const Utf8Text& Text() const noexcept { return m_text; }
    std::size_t Cursor() const noexcept { return m_cursor; }
    std::size_t CodePointCount() const noexcept { return m_text.CodePointCount(); }
    bool HasSelection() const noexcept;
    std::size_t SelectionStart() const noexcept;
    std::size_t SelectionEnd() const noexcept;
    std::string SelectedText() const;
    std::string TextWithCursor(std::string_view marker) const;

private:
    static constexpr std::size_t NoSelection = static_cast<std::size_t>(-1);
    void BeginSelection(bool extendSelection) noexcept;
    void ClearSelection() noexcept { m_anchor = NoSelection; }

    Utf8Text m_text;
    std::size_t m_cursor = 0;
    std::size_t m_anchor = NoSelection;
    std::size_t m_maxCodePoints;
};
