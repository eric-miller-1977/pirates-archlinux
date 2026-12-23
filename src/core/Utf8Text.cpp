#include "core/Utf8Text.h"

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
    if (codePoint == 0 || (m_codePointCount == 0 && codePoint == 0xFEFF)) {
        return false;
    }

    std::string encoded;
    if (!Utf8::Encode(codePoint, encoded)) {
        return false;
    }

    m_bytes.append(encoded);
    ++m_codePointCount;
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
