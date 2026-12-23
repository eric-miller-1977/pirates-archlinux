#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace Utf8NamesCodec {

inline constexpr std::uint16_t P64X_TAG_UTF8_NAMES = 4;
inline constexpr std::uint16_t SCHEMA_VERSION = 1;
inline constexpr std::uint16_t ENCODING_UTF8 = 1;

inline constexpr std::size_t PLAYER_NAME_COUNT = 1;
inline constexpr std::size_t CITY_NAME_COUNT = 128;
inline constexpr std::size_t PLAYER_SHIP_NAME_COUNT = 8;
inline constexpr std::size_t RECORD_COUNT =
    PLAYER_NAME_COUNT + CITY_NAME_COUNT + PLAYER_SHIP_NAME_COUNT;

inline constexpr std::size_t MAX_NAME_BYTES = 1024;
inline constexpr std::size_t MAX_PAYLOAD_BYTES = 256 * 1024;

struct Names {
    std::string playerName;
    std::array<std::string, CITY_NAME_COUNT> cityNames;
    std::array<std::string, PLAYER_SHIP_NAME_COUNT> playerShipNames;
};

enum class Result {
    Success,
    InvalidData,
    UnsupportedVersion,
    UnsupportedEncoding,
    SizeLimitExceeded,
};

// Encode one complete tag-4 payload. output is changed only on success.
[[nodiscard]] Result Encode(const Names& names, std::vector<std::uint8_t>& output);

// Decode one complete tag-4 payload. output is changed only on success.
[[nodiscard]] Result Decode(
    const std::uint8_t* data,
    std::size_t size,
    Names& output);

[[nodiscard]] inline Result Decode(
    const std::vector<std::uint8_t>& data,
    Names& output) {
    return Decode(data.data(), data.size(), output);
}

// CRC-32/ISO-HDLC (reflected polynomial 0xEDB88320).
[[nodiscard]] std::uint32_t Crc32(
    const std::uint8_t* data,
    std::size_t size) noexcept;

[[nodiscard]] std::uint32_t Crc32(std::string_view data) noexcept;

[[nodiscard]] const char* ResultName(Result result) noexcept;

} // namespace Utf8NamesCodec
