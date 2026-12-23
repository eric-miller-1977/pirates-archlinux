#pragma once

#include "core/Utf8NamesCodec.h"

#include <array>
#include <cstddef>
#include <string>
#include <string_view>

class Utf8NamesStore {
public:
    using CityLegacyNames = std::array<std::string_view, Utf8NamesCodec::CITY_NAME_COUNT>;
    using ShipLegacyNames = std::array<std::string_view, Utf8NamesCodec::PLAYER_SHIP_NAME_COUNT>;

    // Converts legacy byte strings as Windows-1251. The encoding is never guessed.
    // A failed reset clears the prior session's names rather than leaking them into a new save.
    [[nodiscard]] bool ResetFromLegacy(
        std::string_view playerName,
        const CityLegacyNames& cityNames,
        const ShipLegacyNames& shipNames);

    // Replaces the complete store only when all 137 names satisfy the codec contract.
    [[nodiscard]] bool Replace(const Utf8NamesCodec::Names& names);

    // Existing editors continue to produce legacy CP1251 bytes; update only the edited field.
    [[nodiscard]] bool SyncPlayerName(std::string_view legacyName);
    [[nodiscard]] bool SyncCityName(std::size_t index, std::string_view legacyName);
    [[nodiscard]] bool SyncPlayerShipName(std::size_t index, std::string_view legacyName);
    [[nodiscard]] bool MovePlayerShipName(std::size_t fromIndex, std::size_t toIndex);

    [[nodiscard]] bool IsInitialized() const noexcept;
    [[nodiscard]] const Utf8NamesCodec::Names& Get() const noexcept;

private:
    Utf8NamesCodec::Names m_names;
    bool m_initialized = false;
};
