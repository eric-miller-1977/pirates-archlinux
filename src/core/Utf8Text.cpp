#include "core/Utf8Text.h"

#include <algorithm>
#include <utility>

namespace {

bool HasForbiddenUserTextBytes(std::string_view bytes) noexcept {
    if (bytes.find('\0') != std::string_view::npos) {
        return true;
    }

    // A byte-order mark is not part of user-visible text. Reject it only at
    // the beginning; an interior U+FEFF remains an ordinary Unicode scalar.
    return bytes.size() >= 3 &&
        static_cast<unsigned char>(bytes[0]) == 0xEF &&
        static_cast<unsigned char>(bytes[1]) == 0xBB &&
        static_cast<unsigned char>(bytes[2]) == 0xBF;
}

} // namespace

Utf8Text::Utf8Text(Utf8Text&& other) noexcept
    : m_bytes(std::move(other.m_bytes)),
      m_codePointCount(other.m_codePointCount) {
    other.m_bytes.clear();
    other.m_codePointCount = 0;
}

Utf8Text& Utf8Text::operator=(Utf8Text&& other) noexcept {
    if (this != &other) {
        m_bytes = std::move(other.m_bytes);
        m_codePointCount = other.m_codePointCount;
        other.m_bytes.clear();
        other.m_codePointCount = 0;
    }
    return *this;
}

bool Utf8Text::IsValid(std::string_view bytes) noexcept {
    return !HasForbiddenUserTextBytes(bytes) && Utf8::IsValid(bytes);
}

bool Utf8Text::TryCreate(std::string_view bytes, Utf8Text& output) {
    if (!IsValid(bytes)) {
        return false;
    }

    std::size_t count = 0;
    if (!Utf8::CountCodePoints(bytes, count)) {
        return false;
    }

    Utf8Text replacement;
    if (!bytes.empty()) {
        replacement.m_bytes.assign(bytes.data(), bytes.size());
    }
    replacement.m_codePointCount = count;
    output = std::move(replacement);
    return true;
}

bool Utf8Text::ByteOffsetForCodePoint(
    std::size_t codePointIndex,
    std::size_t& byteOffset) const noexcept {
    return Utf8::ByteOffsetForCodePoint(m_bytes, codePointIndex, byteOffset);
}

char32_t Utf8Text::const_iterator::operator*() const {
    char32_t codePoint = 0;
    std::size_t nextOffset = 0;
    if (m_text == nullptr ||
        Utf8::DecodeNext(m_text->m_bytes, m_byteOffset, codePoint, nextOffset) !=
            Utf8::DecodeStatus::Success) {
        return 0;
    }
    return codePoint;
}

Utf8Text::const_iterator& Utf8Text::const_iterator::operator++() {
    if (m_text != nullptr && m_byteOffset < m_text->m_bytes.size()) {
        char32_t ignored = 0;
        std::size_t nextOffset = m_byteOffset;
        if (Utf8::DecodeNext(m_text->m_bytes, m_byteOffset, ignored, nextOffset) ==
            Utf8::DecodeStatus::Success) {
            m_byteOffset = nextOffset;
        }
    }
    return *this;
}

Utf8Text::const_iterator Utf8Text::const_iterator::operator++(int) {
    const_iterator previous = *this;
    ++(*this);
    return previous;
}

bool Utf8Text::AppendCodePoint(char32_t codePoint) {
    return InsertCodePoint(m_codePointCount, codePoint);
}

bool Utf8Text::InsertCodePoint(std::size_t codePointIndex, char32_t codePoint) {
    if (codePointIndex > m_codePointCount ||
        codePoint == 0 ||
        (codePointIndex == 0 && codePoint == 0xFEFF)) {
        return false;
    }

    std::string encoded;
    if (!Utf8::Encode(codePoint, encoded)) {
        return false;
    }

    std::size_t byteOffset = 0;
    if (!ByteOffsetForCodePoint(codePointIndex, byteOffset)) {
        return false;
    }

    m_bytes.insert(byteOffset, encoded);
    ++m_codePointCount;
    return true;
}

bool Utf8Text::EraseCodePoints(std::size_t codePointIndex, std::size_t count) {
    if (codePointIndex > m_codePointCount) {
        return false;
    }
    const std::size_t eraseCount = std::min(count, m_codePointCount - codePointIndex);
    if (eraseCount == 0) {
        return true;
    }

    std::size_t beginOffset = 0;
    std::size_t endOffset = 0;
    if (!ByteOffsetForCodePoint(codePointIndex, beginOffset) ||
        !ByteOffsetForCodePoint(codePointIndex + eraseCount, endOffset)) {
        return false;
    }

    // Removing a prefix must not expose an interior BOM as the first code point.
    if (codePointIndex == 0 && eraseCount < m_codePointCount) {
        char32_t newFirstCodePoint = 0;
        std::size_t nextOffset = endOffset;
        if (Utf8::DecodeNext(m_bytes, endOffset, newFirstCodePoint, nextOffset) != Utf8::DecodeStatus::Success ||
            newFirstCodePoint == 0xFEFF) {
            return false;
        }
    }

    m_bytes.erase(beginOffset, endOffset - beginOffset);
    m_codePointCount -= eraseCount;
    return true;
}

bool Utf8Text::PopBackCodePoint() {
    if (m_codePointCount == 0) {
        return false;
    }

    // The value is already validated, so the final code point starts at the
    // last non-continuation byte. Walk backward rather than rescanning the
    // entire string from its beginning.
    std::size_t lastByteOffset = m_bytes.size() - 1;
    while (lastByteOffset > 0 &&
           (static_cast<unsigned char>(m_bytes[lastByteOffset]) & 0xC0) == 0x80) {
        --lastByteOffset;
    }

    m_bytes.resize(lastByteOffset);
    --m_codePointCount;
    return true;
}

bool Utf8Text::TruncateCodePoints(std::size_t codePointCount) {
    if (codePointCount >= m_codePointCount) {
        return true;
    }

    std::size_t byteOffset = 0;
    if (!Utf8::ByteOffsetForCodePoint(m_bytes, codePointCount, byteOffset)) {
        return false;
    }

    m_bytes.resize(byteOffset);
    m_codePointCount = codePointCount;
    return true;
}


bool Utf8TextEditor::SetText(std::string_view text) {
    Utf8Text replacement;
    if (!Utf8Text::TryCreate(text, replacement)) {
        return false;
    }
    if (!replacement.TruncateCodePoints(m_maxCodePoints)) {
        return false;
    }
    m_text = std::move(replacement);
    m_cursor = m_text.CodePointCount();
    ClearSelection();
    return true;
}

bool Utf8TextEditor::InsertCodePoint(char32_t codePoint) {
    std::string encoded;
    if (Utf8::IsTextControl(codePoint) || !Utf8::Encode(codePoint, encoded)) {
        return false;
    }
    return InsertText(encoded);
}

bool Utf8TextEditor::InsertText(std::string_view text) {
    Utf8Text inserted;
    if (!Utf8Text::TryCreate(text, inserted)) {
        return false;
    }
    if (inserted.Empty()) {
        return true;
    }

    bool hasVisibleText = false;
    for (char32_t codePoint : inserted) {
        if (!Utf8::IsTextControl(codePoint)) {
            hasVisibleText = true;
            break;
        }
    }
    if (!hasVisibleText) {
        return false;
    }

    Utf8Text replacement = m_text;
    std::size_t insertionPoint = m_cursor;
    if (HasSelection()) {
        insertionPoint = SelectionStart();
        if (!replacement.EraseCodePoints(insertionPoint, SelectionEnd() - insertionPoint)) {
            return false;
        }
    }

    for (char32_t codePoint : inserted) {
        if (Utf8::IsTextControl(codePoint)) {
            continue;
        }
        if (replacement.CodePointCount() >= m_maxCodePoints ||
            !replacement.InsertCodePoint(insertionPoint, codePoint)) {
            break;
        }
        ++insertionPoint;
    }

    const bool changed = replacement.Bytes() != m_text.Bytes();
    if (!changed && !HasSelection()) {
        return false;
    }
    m_text = std::move(replacement);
    m_cursor = insertionPoint;
    ClearSelection();
    return true;
}

bool Utf8TextEditor::Backspace() {
    if (HasSelection()) {
        const std::size_t start = SelectionStart();
        if (!m_text.EraseCodePoints(start, SelectionEnd() - start)) {
            return false;
        }
        m_cursor = start;
        ClearSelection();
        return true;
    }
    if (m_cursor == 0 || !m_text.EraseCodePoints(m_cursor - 1, 1)) {
        return false;
    }
    --m_cursor;
    return true;
}

bool Utf8TextEditor::DeleteForward() {
    if (HasSelection()) {
        const std::size_t start = SelectionStart();
        if (!m_text.EraseCodePoints(start, SelectionEnd() - start)) {
            return false;
        }
        m_cursor = start;
        ClearSelection();
        return true;
    }
    if (m_cursor >= m_text.CodePointCount()) {
        return false;
    }
    return m_text.EraseCodePoints(m_cursor, 1);
}

void Utf8TextEditor::BeginSelection(bool extendSelection) noexcept {
    if (extendSelection) {
        if (!HasSelection()) {
            m_anchor = m_cursor;
        }
    } else {
        ClearSelection();
    }
}

void Utf8TextEditor::MoveLeft(bool extendSelection) {
    if (!extendSelection && HasSelection()) {
        m_cursor = SelectionStart();
        ClearSelection();
        return;
    }
    BeginSelection(extendSelection);
    if (m_cursor > 0) {
        --m_cursor;
    }
}

void Utf8TextEditor::MoveRight(bool extendSelection) {
    if (!extendSelection && HasSelection()) {
        m_cursor = SelectionEnd();
        ClearSelection();
        return;
    }
    BeginSelection(extendSelection);
    if (m_cursor < m_text.CodePointCount()) {
        ++m_cursor;
    }
}

void Utf8TextEditor::MoveHome(bool extendSelection) {
    BeginSelection(extendSelection);
    m_cursor = 0;
}

void Utf8TextEditor::MoveEnd(bool extendSelection) {
    BeginSelection(extendSelection);
    m_cursor = m_text.CodePointCount();
}

void Utf8TextEditor::SelectAll() {
    if (m_text.Empty()) {
        ClearSelection();
        m_cursor = 0;
        return;
    }
    m_anchor = 0;
    m_cursor = m_text.CodePointCount();
}

void Utf8TextEditor::Clear() {
    m_text = Utf8Text();
    m_cursor = 0;
    ClearSelection();
}

void Utf8TextEditor::TrimAsciiSpaces() {
    while (!m_text.Empty() && m_text.Bytes().front() == ' ') {
        if (!m_text.EraseCodePoints(0, 1)) break;
        if (m_cursor > 0) --m_cursor;
        if (m_anchor != NoSelection && m_anchor > 0) --m_anchor;
    }
    while (!m_text.Empty() && m_text.Bytes().back() == ' ') {
        if (!m_text.EraseCodePoints(m_text.CodePointCount() - 1, 1)) break;
        if (m_cursor > m_text.CodePointCount()) m_cursor = m_text.CodePointCount();
        if (m_anchor != NoSelection && m_anchor > m_text.CodePointCount()) {
            m_anchor = m_text.CodePointCount();
        }
    }
    if (m_anchor == m_cursor) {
        ClearSelection();
    }
}

bool Utf8TextEditor::HasSelection() const noexcept {
    return m_anchor != NoSelection && m_anchor != m_cursor;
}

std::size_t Utf8TextEditor::SelectionStart() const noexcept {
    return HasSelection() ? std::min(m_anchor, m_cursor) : m_cursor;
}

std::size_t Utf8TextEditor::SelectionEnd() const noexcept {
    return HasSelection() ? std::max(m_anchor, m_cursor) : m_cursor;
}

std::string Utf8TextEditor::SelectedText() const {
    if (!HasSelection()) {
        return {};
    }
    std::size_t beginOffset = 0;
    std::size_t endOffset = 0;
    if (!m_text.ByteOffsetForCodePoint(SelectionStart(), beginOffset) ||
        !m_text.ByteOffsetForCodePoint(SelectionEnd(), endOffset)) {
        return {};
    }
    return std::string(m_text.Bytes().substr(beginOffset, endOffset - beginOffset));
}

std::string Utf8TextEditor::TextWithCursor(std::string_view marker) const {
    std::size_t byteOffset = 0;
    if (!m_text.ByteOffsetForCodePoint(m_cursor, byteOffset)) {
        return std::string(m_text.Bytes());
    }
    std::string result;
    result.reserve(m_text.Bytes().size() + marker.size());
    result.append(m_text.Bytes().substr(0, byteOffset));
    result.append(marker);
    result.append(m_text.Bytes().substr(byteOffset));
    return result;
}
