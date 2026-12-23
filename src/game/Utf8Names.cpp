#include "game/Utf8Names.h"

#include "game/GameGlobals.h"
#include "game/GameTypes.h"
#include "game/Utf8NamesStore.h"

#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>

static_assert(CITY_COUNT == static_cast<int>(Utf8NamesCodec::CITY_NAME_COUNT),
              "P64X schema v1 stores exactly 128 city names");
static_assert(FLEET_SIZE == static_cast<int>(Utf8NamesCodec::PLAYER_SHIP_NAME_COUNT),
              "P64X schema v1 stores exactly 8 player ship names");

namespace {

Utf8NamesStore s_utf8Names;
std::string s_playerLegacySnapshot;
std::array<std::string, CITY_COUNT> s_cityLegacySnapshots;
std::array<std::string, FLEET_SIZE> s_shipLegacySnapshots;

std::string LegacyBytes(const String& text) {
    const int length = text.Length();
    return length > 0 ? std::string(text.m_chars, static_cast<std::size_t>(length)) : std::string();
}

void CaptureLegacySnapshots() {
    s_playerLegacySnapshot = LegacyBytes(g_playerName.text);
    for (std::size_t i = 0; i < s_cityLegacySnapshots.size(); ++i) {
        s_cityLegacySnapshots[i] = LegacyBytes(g_cityNames[i].text);
    }
    for (std::size_t i = 0; i < s_shipLegacySnapshots.size(); ++i) {
        s_shipLegacySnapshots[i] = LegacyBytes(g_playerShipNames[i].text);
    }
}

} // namespace

bool ResetUtf8NamesFromLegacy() {
    Utf8NamesStore::CityLegacyNames cities;
    Utf8NamesStore::ShipLegacyNames ships;
    for (std::size_t i = 0; i < cities.size(); ++i) {
        const int length = g_cityNames[i].text.Length();
        cities[i] = std::string_view(g_cityNames[i].text.m_chars,
            length > 0 ? static_cast<std::size_t>(length) : 0);
    }
    for (std::size_t i = 0; i < ships.size(); ++i) {
        const int length = g_playerShipNames[i].text.Length();
        ships[i] = std::string_view(g_playerShipNames[i].text.m_chars,
            length > 0 ? static_cast<std::size_t>(length) : 0);
    }

    const int playerLength = g_playerName.text.Length();
    const std::string_view player(
        g_playerName.text.m_chars,
        playerLength > 0 ? static_cast<std::size_t>(playerLength) : 0);
    if (!s_utf8Names.ResetFromLegacy(player, cities, ships)) {
        s_playerLegacySnapshot.clear();
        s_cityLegacySnapshots = {};
        s_shipLegacySnapshots = {};
        return false;
    }

    CaptureLegacySnapshots();
    return true;
}

bool EnsureUtf8NamesInitialized() {
    return s_utf8Names.IsInitialized() || ResetUtf8NamesFromLegacy();
}

const Utf8NamesCodec::Names& GetUtf8Names() {
    return s_utf8Names.Get();
}

bool SetUtf8Names(const Utf8NamesCodec::Names& names) {
    if (!s_utf8Names.Replace(names)) return false;
    // The valid UTF-8 set is authoritative while these matching CP1251 snapshots remain unchanged.
    CaptureLegacySnapshots();
    return true;
}

bool SyncUtf8PlayerNameFromLegacy() {
    if (!EnsureUtf8NamesInitialized() ||
        !s_utf8Names.SyncPlayerName(LegacyBytes(g_playerName.text))) {
        return false;
    }
    s_playerLegacySnapshot = LegacyBytes(g_playerName.text);
    return true;
}

bool SyncUtf8PlayerShipNameFromLegacy(int index) {
    if (index < 0 || index >= FLEET_SIZE || !EnsureUtf8NamesInitialized()) return false;
    if (!s_utf8Names.SyncPlayerShipName(
            static_cast<std::size_t>(index),
            LegacyBytes(g_playerShipNames[index].text))) {
        return false;
    }
    s_shipLegacySnapshots[static_cast<std::size_t>(index)] =
        LegacyBytes(g_playerShipNames[index].text);
    return true;
}

std::string GetUtf8PlayerShipName(int index) {
    if (index < 0 || index >= FLEET_SIZE || !EnsureUtf8NamesInitialized()) return {};
    return s_utf8Names.Get().playerShipNames[static_cast<std::size_t>(index)];
}

bool SetUtf8PlayerShipName(int index, const std::string& name) {
    if (index < 0 || index >= FLEET_SIZE || !EnsureUtf8NamesInitialized()) return false;
    Utf8NamesCodec::Names updated = s_utf8Names.Get();
    updated.playerShipNames[static_cast<std::size_t>(index)] = name;
    if (!s_utf8Names.Replace(updated)) return false;
    s_shipLegacySnapshots[static_cast<std::size_t>(index)] =
        LegacyBytes(g_playerShipNames[index].text);
    return true;
}

bool MoveUtf8PlayerShipName(int fromIndex, int toIndex) {
    if (fromIndex < 0 || fromIndex >= FLEET_SIZE ||
        toIndex < 0 || toIndex >= FLEET_SIZE ||
        !EnsureUtf8NamesInitialized()) {
        return false;
    }
    if (!s_utf8Names.MovePlayerShipName(
            static_cast<std::size_t>(fromIndex),
            static_cast<std::size_t>(toIndex))) {
        return false;
    }
    // AssignShipName has already moved the corresponding byte-oriented legacy name.
    s_shipLegacySnapshots[static_cast<std::size_t>(toIndex)] =
        LegacyBytes(g_playerShipNames[toIndex].text);
    return true;
}

bool ReconcileUtf8NamesWithLegacy() {
    if (!EnsureUtf8NamesInitialized()) return false;

    const std::string playerBytes = LegacyBytes(g_playerName.text);
    if (playerBytes != s_playerLegacySnapshot) {
        if (!s_utf8Names.SyncPlayerName(playerBytes)) return false;
        s_playerLegacySnapshot = playerBytes;
    }

    // City-name tables may be populated after the signup sheet. Refresh changed CP1251
    // slots at the save boundary without discarding untouched, authoritative UTF-8 bytes.
    for (std::size_t i = 0; i < s_cityLegacySnapshots.size(); ++i) {
        const std::string bytes = LegacyBytes(g_cityNames[i].text);
        if (bytes != s_cityLegacySnapshots[i]) {
            if (!s_utf8Names.SyncCityName(i, bytes)) return false;
            s_cityLegacySnapshots[i] = bytes;
        }
    }

    // Fleet mutations have explicit move hooks; this catches other direct legacy-name changes.
    const auto oldNames = s_utf8Names.Get().playerShipNames;
    const auto oldSnapshots = s_shipLegacySnapshots;
    std::array<bool, FLEET_SIZE> used = {};
    std::array<std::string, FLEET_SIZE> reconciledNames;
    std::array<std::string, FLEET_SIZE> currentSnapshots;

    for (std::size_t i = 0; i < currentSnapshots.size(); ++i) {
        currentSnapshots[i] = LegacyBytes(g_playerShipNames[i].text);
        if (currentSnapshots[i] == oldSnapshots[i]) {
            reconciledNames[i] = oldNames[i];
            used[i] = true;
        }
    }

    for (std::size_t i = 0; i < currentSnapshots.size(); ++i) {
        if (currentSnapshots[i] == oldSnapshots[i]) continue;

        std::size_t match = oldSnapshots.size();
        if (!currentSnapshots[i].empty()) {
            for (std::size_t j = 0; j < oldSnapshots.size(); ++j) {
                if (!used[j] && oldSnapshots[j] == currentSnapshots[i]) {
                    match = j;
                    break;
                }
            }
        }

        if (match != oldSnapshots.size()) {
            reconciledNames[i] = oldNames[match];
            used[match] = true;
        } else {
            // Conversion is explicitly CP1251; if it fails, do not write a stale/mixed name set.
            Utf8NamesCodec::Names temporary = s_utf8Names.Get();
            if (!s_utf8Names.SyncPlayerShipName(i, currentSnapshots[i])) return false;
            reconciledNames[i] = s_utf8Names.Get().playerShipNames[i];
            if (!s_utf8Names.Replace(temporary)) return false;
        }
    }

    Utf8NamesCodec::Names reconciled = s_utf8Names.Get();
    reconciled.playerShipNames = std::move(reconciledNames);
    if (!s_utf8Names.Replace(reconciled)) return false;
    s_shipLegacySnapshots = std::move(currentSnapshots);
    return true;
}
