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

    // Remove one final code point. Returns false for an empty value.
    bool PopBackCodePoint();

    // Keep at most codePointCount code points. A count at or beyond the
    // current length is a successful no-op.
    bool TruncateCodePoints(std::size_t codePointCount);

private:
    std::string m_bytes;
    std::size_t m_codePointCount = 0;
};
