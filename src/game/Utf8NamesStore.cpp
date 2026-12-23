#include "game/Utf8NamesStore.h"

#include "core/Cp1251.h"
#include "core/Utf8.h"

#include <string>
#include <utility>
#include <vector>

namespace {

bool LegacyCp1251ToUtf8(std::string_view input, std::string* output) {
    if (output == nullptr) return false;

    std::string converted;
    converted.reserve(input.size() * 2);
    for (unsigned char byte : input) {
        char32_t codePoint = 0;
        if (!Cp1251::DecodeByte(byte, &codePoint) || codePoint == 0 ||
            !Utf8::Encode(codePoint, converted)) {
            return false;
        }
    }
    if (converted.size() > Utf8NamesCodec::MAX_NAME_BYTES) return false;

    *output = std::move(converted);
    return true;
}

bool ValidateNames(const Utf8NamesCodec::Names& names) {
    std::vector<std::uint8_t> payload;
    return Utf8NamesCodec::Encode(names, payload) == Utf8NamesCodec::Result::Success;
}

} // namespace

bool Utf8NamesStore::ResetFromLegacy(
    std::string_view playerName,
    const CityLegacyNames& cityNames,
    const ShipLegacyNames& shipNames) {
    // A failed conversion must never leave names from the previously loaded career alive.
    m_names = Utf8NamesCodec::Names{};
    m_initialized = false;

    Utf8NamesCodec::Names converted;
    if (!LegacyCp1251ToUtf8(playerName, &converted.playerName)) return false;

    for (std::size_t i = 0; i < cityNames.size(); ++i) {
        if (!LegacyCp1251ToUtf8(cityNames[i], &converted.cityNames[i])) return false;
    }
    for (std::size_t i = 0; i < shipNames.size(); ++i) {
        if (!LegacyCp1251ToUtf8(shipNames[i], &converted.playerShipNames[i])) return false;
    }
    if (!ValidateNames(converted)) return false;

    m_names = std::move(converted);
    m_initialized = true;
    return true;
}

bool Utf8NamesStore::Replace(const Utf8NamesCodec::Names& names) {
    if (!ValidateNames(names)) return false;
    m_names = names;
    m_initialized = true;
    return true;
}

bool Utf8NamesStore::SyncCityName(std::size_t index, std::string_view legacyName) {
    if (!m_initialized || index >= m_names.cityNames.size()) return false;
    std::string converted;
    if (!LegacyCp1251ToUtf8(legacyName, &converted)) return false;
    m_names.cityNames[index] = std::move(converted);
    return true;
}

bool Utf8NamesStore::SyncPlayerName(std::string_view legacyName) {
    if (!m_initialized) return false;
    std::string converted;
    if (!LegacyCp1251ToUtf8(legacyName, &converted)) return false;
    m_names.playerName = std::move(converted);
    return true;
}

bool Utf8NamesStore::SyncPlayerShipName(std::size_t index, std::string_view legacyName) {
    if (!m_initialized || index >= m_names.playerShipNames.size()) return false;
    std::string converted;
    if (!LegacyCp1251ToUtf8(legacyName, &converted)) return false;
    m_names.playerShipNames[index] = std::move(converted);
    return true;
}

bool Utf8NamesStore::MovePlayerShipName(std::size_t fromIndex, std::size_t toIndex) {
    if (!m_initialized ||
        fromIndex >= m_names.playerShipNames.size() ||
        toIndex >= m_names.playerShipNames.size()) {
        return false;
    }
    Utf8NamesCodec::Names updated = m_names;
    updated.playerShipNames[toIndex] = updated.playerShipNames[fromIndex];
    if (!ValidateNames(updated)) return false;
    m_names = std::move(updated);
    return true;
}

bool Utf8NamesStore::IsInitialized() const noexcept {
    return m_initialized;
}

const Utf8NamesCodec::Names& Utf8NamesStore::Get() const noexcept {
    return m_names;
}
