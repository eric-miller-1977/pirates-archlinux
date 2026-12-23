#include "game/Utf8Names.h"

#include "game/GameGlobals.h"
#include "game/GameTypes.h"
#include "game/Utf8NamesStore.h"

#include <array>
#include <cstddef>
#include <string_view>

static_assert(CITY_COUNT == static_cast<int>(Utf8NamesCodec::CITY_NAME_COUNT),
              "P64X schema v1 stores exactly 128 city names");
static_assert(FLEET_SIZE == static_cast<int>(Utf8NamesCodec::PLAYER_SHIP_NAME_COUNT),
              "P64X schema v1 stores exactly 8 player ship names");

namespace {

Utf8NamesStore s_utf8Names;

std::string_view LegacyText(const String& text) {
    const int length = text.Length();
    return std::string_view(text.m_chars, length > 0 ? static_cast<std::size_t>(length) : 0);
}

} // namespace

bool ResetUtf8NamesFromLegacy() {
    Utf8NamesStore::CityLegacyNames cities;
    Utf8NamesStore::ShipLegacyNames ships;
    for (std::size_t i = 0; i < cities.size(); ++i) cities[i] = LegacyText(g_cityNames[i].text);
    for (std::size_t i = 0; i < ships.size(); ++i) ships[i] = LegacyText(g_playerShipNames[i].text);
    return s_utf8Names.ResetFromLegacy(LegacyText(g_playerName.text), cities, ships);
}

bool EnsureUtf8NamesInitialized() {
    return s_utf8Names.IsInitialized() || ResetUtf8NamesFromLegacy();
}

const Utf8NamesCodec::Names& GetUtf8Names() {
    EnsureUtf8NamesInitialized();
    return s_utf8Names.Get();
}

bool SetUtf8Names(const Utf8NamesCodec::Names& names) {
    return s_utf8Names.Replace(names);
}

bool SyncUtf8PlayerNameFromLegacy() {
    return EnsureUtf8NamesInitialized() &&
           s_utf8Names.SyncPlayerName(LegacyText(g_playerName.text));
}

bool SyncUtf8PlayerShipNameFromLegacy(int index) {
    return index >= 0 && index < FLEET_SIZE && EnsureUtf8NamesInitialized() &&
           s_utf8Names.SyncPlayerShipName(
               static_cast<std::size_t>(index),
               LegacyText(g_playerShipNames[index].text));
}
