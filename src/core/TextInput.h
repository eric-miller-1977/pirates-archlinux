#pragma once

#include <deque>

// A tagged key space for committed Unicode text. Ordinary game input uses
// ASCII characters, 0x80..0xFF for gamepad channels, 0x100..0x1FF for
// virtual keys and click regions. Tagged keys keep every Unicode scalar,
// including Latin-1, disjoint from those legacy ranges.
namespace TextInput {

inline constexpr int KEY_BASE = 0x200000;
inline constexpr int MAX_CODE_POINT = 0x10FFFF;

constexpr bool IsUnicodeScalar(char32_t codePoint) noexcept {
    return codePoint > 0 &&
        codePoint <= MAX_CODE_POINT &&
        !(codePoint >= 0xD800 && codePoint <= 0xDFFF);
}

constexpr int EncodeKey(char32_t codePoint) noexcept {
    return IsUnicodeScalar(codePoint) ? KEY_BASE + static_cast<int>(codePoint) : 0;
}

constexpr bool IsEncodedKey(int key) noexcept {
    return key > KEY_BASE && key <= KEY_BASE + MAX_CODE_POINT;
}

constexpr char32_t DecodeKey(int key) noexcept {
    return IsEncodedKey(key) ? static_cast<char32_t>(key - KEY_BASE) : 0;
}

// Untagged printable/control ASCII still comes from synthetic WM_CHAR keys
// such as Backspace and Ctrl+A. 0x80..0xFF are intentionally excluded.
constexpr bool IsTextKey(int key) noexcept {
    return (key > 0 && key < 0x80) || IsEncodedKey(key);
}

constexpr char32_t CodePoint(int key) noexcept {
    if (IsEncodedKey(key)) {
        return DecodeKey(key);
    }
    return key > 0 && key < 0x80 ? static_cast<char32_t>(key) : 0;
}

// WM_CHAR can carry a complete IME commit containing multiple Unicode scalars.
// Keep the input keys in arrival order until GetRawInput consumes them.
class KeyQueue {
public:
    void Push(int key) {
        if (key != 0) {
            m_keys.push_back(key);
        }
    }

    bool Pop(int& key) {
        if (m_keys.empty()) {
            return false;
        }
        key = m_keys.front();
        m_keys.pop_front();
        return true;
    }

    void Clear() noexcept {
        m_keys.clear();
    }

    bool Empty() const noexcept {
        return m_keys.empty();
    }

private:
    std::deque<int> m_keys;
};

} // namespace TextInput
