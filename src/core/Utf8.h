#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace Utf8 {

// C0 and C1 control code points are not accepted as visible user text.
constexpr bool IsTextControl(char32_t codePoint) noexcept {
    return codePoint < 0x20 || (codePoint >= 0x7F && codePoint <= 0x9F);
}

// DecodeNext reports whether one Unicode scalar value was decoded, the input
// ended exactly at byte_offset, or the bytes at byte_offset are malformed.
enum class DecodeStatus {
    Success,
    End,
    Invalid,
};

// Decode one code point from input at byte_offset.
//
// byte_offset and next_byte_offset are byte positions, not code point indices.
// Embedded NUL bytes are valid ASCII code points. input need not be NUL-terminated.
// On End or Invalid, code_point and next_byte_offset are left unchanged.
// An offset equal to input.size() returns End; an offset greater than size()
// or an offset inside a UTF-8 continuation sequence returns Invalid.
[[nodiscard]] DecodeStatus DecodeNext(
    std::string_view input,
    std::size_t byte_offset,
    char32_t& code_point,
    std::size_t& next_byte_offset) noexcept;

// Append the UTF-8 encoding of one Unicode scalar value to output.
// Surrogates and values above U+10FFFF are rejected; output is unchanged on
// invalid input. Existing output contents are preserved and appended to.
// Unicode noncharacters are accepted.
[[nodiscard]] bool Encode(char32_t code_point, std::string& output);

// Return true only if every byte in input belongs to a well-formed UTF-8
// sequence. The empty string and embedded NUL bytes are valid.
[[nodiscard]] bool IsValid(std::string_view input) noexcept;

// Count Unicode code points in input. count is unchanged if input is malformed.
// This counts scalar values, not grapheme clusters or user-perceived characters.
[[nodiscard]] bool CountCodePoints(
    std::string_view input,
    std::size_t& count) noexcept;

// Convert a zero-based code point index to its corresponding byte offset.
// The index equal to the number of code points maps to input.size().
// Indices beyond the end and malformed input are rejected; byte_offset is
// unchanged on failure.
[[nodiscard]] bool ByteOffsetForCodePoint(
    std::string_view input,
    std::size_t code_point_index,
    std::size_t& byte_offset) noexcept;

} // namespace Utf8
