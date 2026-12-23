#include "core/Utf8NamesCodec.h"

#include "core/Utf8.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <limits>
#include <vector>
#include <string_view>
#include <utility>

namespace Utf8NamesCodec {
namespace {

constexpr std::size_t HEADER_SIZE = 8;
constexpr std::size_t RECORD_HEADER_SIZE = 12;
constexpr std::size_t CHECKSUM_SIZE = 4;
constexpr std::uint32_t CRC32_POLYNOMIAL = 0xEDB88320u;
constexpr std::array<std::uint8_t, 3> UTF8_BOM = {0xEFu, 0xBBu, 0xBFu};

void AppendU16(std::vector<std::uint8_t>& output, std::uint16_t value) {
    output.push_back(static_cast<std::uint8_t>(value & 0xFFu));
    output.push_back(static_cast<std::uint8_t>((value >> 8) & 0xFFu));
}

void AppendU32(std::vector<std::uint8_t>& output, std::uint32_t value) {
    output.push_back(static_cast<std::uint8_t>(value & 0xFFu));
    output.push_back(static_cast<std::uint8_t>((value >> 8) & 0xFFu));
    output.push_back(static_cast<std::uint8_t>((value >> 16) & 0xFFu));
    output.push_back(static_cast<std::uint8_t>((value >> 24) & 0xFFu));
}

bool ReadU16(
    const std::uint8_t* data,
    std::size_t limit,
    std::size_t& offset,
    std::uint16_t& value) noexcept {
    if (offset > limit || limit - offset < 2) {
        return false;
    }
    value = static_cast<std::uint16_t>(data[offset]) |
            static_cast<std::uint16_t>(
                static_cast<std::uint16_t>(data[offset + 1]) << 8);
    offset += 2;
    return true;
}

bool ReadU32(
    const std::uint8_t* data,
    std::size_t limit,
    std::size_t& offset,
    std::uint32_t& value) noexcept {
    if (offset > limit || limit - offset < 4) {
        return false;
    }
    value = static_cast<std::uint32_t>(data[offset]) |
            (static_cast<std::uint32_t>(data[offset + 1]) << 8) |
            (static_cast<std::uint32_t>(data[offset + 2]) << 16) |
            (static_cast<std::uint32_t>(data[offset + 3]) << 24);
    offset += 4;
    return true;
}

bool HasLeadingBom(std::string_view value) noexcept {
    return value.size() >= UTF8_BOM.size() &&
           static_cast<std::uint8_t>(static_cast<unsigned char>(value[0])) == UTF8_BOM[0] &&
           static_cast<std::uint8_t>(static_cast<unsigned char>(value[1])) == UTF8_BOM[1] &&
           static_cast<std::uint8_t>(static_cast<unsigned char>(value[2])) == UTF8_BOM[2];
}

Result ValidateName(std::string_view value) noexcept {
    if (value.size() > MAX_NAME_BYTES) {
        return Result::SizeLimitExceeded;
    }
    if (value.find('\0') != std::string_view::npos ||
        HasLeadingBom(value) ||
        !Utf8::IsValid(value)) {
        return Result::InvalidData;
    }
    return Result::Success;
}

void AppendRecord(
    std::vector<std::uint8_t>& output,
    std::uint16_t field,
    std::uint32_t index,
    std::string_view value) {
    AppendU16(output, field);
    AppendU16(output, 0);
    AppendU32(output, index);
    AppendU32(output, static_cast<std::uint32_t>(value.size()));
    output.insert(
        output.end(),
        reinterpret_cast<const std::uint8_t*>(value.data()),
        reinterpret_cast<const std::uint8_t*>(value.data()) + value.size());
}

} // namespace

std::uint32_t Crc32(const std::uint8_t* data, std::size_t size) noexcept {
    if (data == nullptr && size != 0) {
        return 0;
    }

    std::uint32_t crc = 0xFFFFFFFFu;
    for (std::size_t i = 0; i < size; ++i) {
        crc ^= data[i];
        for (std::size_t bit = 0; bit < 8; ++bit) {
            const std::uint32_t mask = 0u - (crc & 1u);
            crc = (crc >> 1) ^ (CRC32_POLYNOMIAL & mask);
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

std::uint32_t Crc32(std::string_view data) noexcept {
    return Crc32(
        reinterpret_cast<const std::uint8_t*>(data.data()),
        data.size());
}

Result Encode(const Names& names, std::vector<std::uint8_t>& output) {
    std::size_t totalSize =
        HEADER_SIZE + RECORD_COUNT * RECORD_HEADER_SIZE + CHECKSUM_SIZE;

    const auto validateAndAdd = [&totalSize](std::string_view value) -> Result {
        const Result validation = ValidateName(value);
        if (validation != Result::Success) {
            return validation;
        }
        totalSize += value.size();
        return totalSize <= MAX_PAYLOAD_BYTES
            ? Result::Success
            : Result::SizeLimitExceeded;
    };

    Result result = validateAndAdd(names.playerName);
    if (result != Result::Success) {
        return result;
    }
    for (const std::string& value : names.cityNames) {
        result = validateAndAdd(value);
        if (result != Result::Success) {
            return result;
        }
    }
    for (const std::string& value : names.playerShipNames) {
        result = validateAndAdd(value);
        if (result != Result::Success) {
            return result;
        }
    }

    std::vector<std::uint8_t> encoded;
    encoded.reserve(totalSize);
    AppendU16(encoded, SCHEMA_VERSION);
    AppendU16(encoded, ENCODING_UTF8);
    AppendU32(encoded, static_cast<std::uint32_t>(RECORD_COUNT));

    AppendRecord(encoded, 1, 0, names.playerName);
    for (std::size_t index = 0; index < names.cityNames.size(); ++index) {
        AppendRecord(
            encoded,
            2,
            static_cast<std::uint32_t>(index),
            names.cityNames[index]);
    }
    for (std::size_t index = 0; index < names.playerShipNames.size(); ++index) {
        AppendRecord(
            encoded,
            3,
            static_cast<std::uint32_t>(index),
            names.playerShipNames[index]);
    }

    AppendU32(encoded, Crc32(encoded.data(), encoded.size()));
    if (encoded.size() > MAX_PAYLOAD_BYTES) {
        return Result::SizeLimitExceeded;
    }

    output.swap(encoded);
    return Result::Success;
}

Result Decode(
    const std::uint8_t* data,
    std::size_t size,
    Names& output) {
    if (size > MAX_PAYLOAD_BYTES) {
        return Result::SizeLimitExceeded;
    }

    constexpr std::size_t MINIMUM_SIZE =
        HEADER_SIZE + RECORD_COUNT * RECORD_HEADER_SIZE + CHECKSUM_SIZE;
    if (data == nullptr || size < MINIMUM_SIZE) {
        return Result::InvalidData;
    }

    const std::size_t payloadEnd = size - CHECKSUM_SIZE;
    std::size_t offset = 0;
    std::uint16_t schemaVersion = 0;
    std::uint16_t encoding = 0;
    std::uint32_t recordCount = 0;

    if (!ReadU16(data, payloadEnd, offset, schemaVersion) ||
        !ReadU16(data, payloadEnd, offset, encoding) ||
        !ReadU32(data, payloadEnd, offset, recordCount)) {
        return Result::InvalidData;
    }
    if (schemaVersion != SCHEMA_VERSION) {
        return Result::UnsupportedVersion;
    }
    if (encoding != ENCODING_UTF8) {
        return Result::UnsupportedEncoding;
    }
    if (recordCount != RECORD_COUNT) {
        return Result::InvalidData;
    }

    std::size_t checksumOffset = payloadEnd;
    std::uint32_t storedChecksum = 0;
    if (!ReadU32(data, size, checksumOffset, storedChecksum) ||
        checksumOffset != size ||
        Crc32(data, payloadEnd) != storedChecksum) {
        return Result::InvalidData;
    }

    Names decoded;
    for (std::size_t record = 0; record < RECORD_COUNT; ++record) {
        std::uint16_t field = 0;
        std::uint16_t reserved = 0;
        std::uint32_t index = 0;
        std::uint32_t byteLength = 0;

        if (!ReadU16(data, payloadEnd, offset, field) ||
            !ReadU16(data, payloadEnd, offset, reserved) ||
            !ReadU32(data, payloadEnd, offset, index) ||
            !ReadU32(data, payloadEnd, offset, byteLength)) {
            return Result::InvalidData;
        }

        std::uint16_t expectedField = 0;
        std::uint32_t expectedIndex = 0;
        if (record == 0) {
            expectedField = 1;
            expectedIndex = 0;
        } else if (record <= CITY_NAME_COUNT) {
            expectedField = 2;
            expectedIndex = static_cast<std::uint32_t>(record - 1);
        } else {
            expectedField = 3;
            expectedIndex = static_cast<std::uint32_t>(
                record - 1 - CITY_NAME_COUNT);
        }

        if (field != expectedField || reserved != 0 || index != expectedIndex) {
            return Result::InvalidData;
        }
        if (byteLength > MAX_NAME_BYTES) {
            return Result::SizeLimitExceeded;
        }
        if (offset > payloadEnd ||
            static_cast<std::size_t>(byteLength) > payloadEnd - offset) {
            return Result::InvalidData;
        }

        const std::string_view value(
            reinterpret_cast<const char*>(data + offset),
            static_cast<std::size_t>(byteLength));
        const Result validation = ValidateName(value);
        if (validation != Result::Success) {
            return validation;
        }

        if (record == 0) {
            decoded.playerName.assign(value.data(), value.size());
        } else if (record <= CITY_NAME_COUNT) {
            decoded.cityNames[record - 1].assign(value.data(), value.size());
        } else {
            decoded.playerShipNames[record - 1 - CITY_NAME_COUNT].assign(
                value.data(), value.size());
        }
        offset += static_cast<std::size_t>(byteLength);
    }

    if (offset != payloadEnd) {
        return Result::InvalidData;
    }

    output = std::move(decoded);
    return Result::Success;
}

const char* ResultName(Result result) noexcept {
    switch (result) {
    case Result::Success:
        return "Success";
    case Result::InvalidData:
        return "InvalidData";
    case Result::UnsupportedVersion:
        return "UnsupportedVersion";
    case Result::UnsupportedEncoding:
        return "UnsupportedEncoding";
    case Result::SizeLimitExceeded:
        return "SizeLimitExceeded";
    }
    return "Unknown";
}

} // namespace Utf8NamesCodec
