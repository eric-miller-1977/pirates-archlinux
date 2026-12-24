#include "utf8_name_lifecycle_support.h"

namespace LifecycleTest {
std::vector<std::uint8_t> disk;
std::size_t filePosition = 0;
bool fileExists = false;
std::string cityVersion = "1";

void Require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

std::string CityFixture() {
    std::string out = "#CITY_NAMES\n";
    for (int i = 0; i < 47; ++i)
        out += "City_" + cityVersion + "_" + std::to_string(i) + ", MS\n";
    return out;
}

std::string ShipFixture() {
    static const char* headers[] = {
        "#SPANISH MERCHANT SHIPS", "#SPANISH WARSHIPS", "#SPANISH PIRATES",
        "#ENGLISH MERCHANT SHIPS", "#ENGLISH WARSHIPS", "#ENGLISH PIRATES",
        "#FRENCH MERCHANT SHIPS", "#FRENCH WARSHIPS", "#FRENCH PIRATES",
        "#DUTCH MERCHANT SHIPS", "#DUTCH WARSHIPS", "#DUTCH PIRATES",
        "#PIRATE MERCHANT SHIPS", "#PIRATE WARSHIPS", "#PIRATE PIRATES",
        "#END ENGLISH SHIP NAMES"
    };
    static const int counts[] = {40,40,40,43,43,43,40,40,40,40,40,40,43,43,43,0};
    std::string out;
    for (int section = 0; section < 16; ++section) {
        out += headers[section];
        out += '\n';
        for (int i = 0; i < counts[section]; ++i)
            out += "ShipName_" + std::to_string(section) + "_" + std::to_string(i) + ", MS\n";
    }
    return out;
}

std::string LocationFixture() {
    static const char* headers[] = {
        "#SPANISH VILLAGE NAMES", "#ENGLISH VILLAGE NAMES", "#FRENCH VILLAGE NAMES",
        "#DUTCH VILLAGE NAMES", "#PIRATE HAVEN NAMES", "#INDIAN VILLAGE NAMES",
        "#MISSION NAMES", "#END INDIAN VILLAGE NAMES"
    };
    std::string out;
    for (int section = 0; section < 8; ++section) {
        out += headers[section];
        out += '\n';
        for (int i = 0; i < (section == 7 ? 0 : 20); ++i)
            out += "Location_" + std::to_string(section) + "_" + std::to_string(i) + ", FS\n";
    }
    return out;
}

std::string PirateFixture() {
    static const char* headers[] = {
        "#TOP10", "#SPANISH_PIRATES", "#ENGLISH_PIRATES", "#FRENCH_PIRATES",
        "#DUTCH_PIRATES", "#EVILNAME", "#NPCNAME"
    };
    static const int counts[] = {10,16,16,16,16,3,5};
    std::string out;
    for (int section = 0; section < 7; ++section) {
        out += headers[section];
        out += '\n';
        for (int i = 0; i < counts[section]; ++i)
            out += "Pirate_" + std::to_string(section) + "_" + std::to_string(i) + '\n';
    }
    return out;
}

std::string Fixture(const char* path) {
    if (!path) return {};
    if (std::strcmp(path, "CityNames_UTF8_ENU.txt") == 0) return CityFixture();
    if (std::strcmp(path, "ShipNames_UTF8_ENU.txt") == 0) return ShipFixture();
    if (std::strcmp(path, "Location_Names_UTF8_ENU.txt") == 0) return LocationFixture();
    if (std::strcmp(path, "PirateNames_UTF8_ENU.txt") == 0) return PirateFixture();
    return {};
}

Names MakeNames(const std::string& prefix) {
    Names out;
    out.playerName = prefix + " captain Ё 🌊";
    for (std::size_t i = 0; i < out.cityNames.size(); ++i)
        out.cityNames[i] = prefix + " город " + std::to_string(i) + " 🏝️";
    for (std::size_t i = 0; i < out.playerShipNames.size(); ++i)
        out.playerShipNames[i] = prefix + " корабль " + std::to_string(i) + " ⛵";
    return out;
}

bool EqualNames(const Names& a, const Names& b) {
    return a.playerName == b.playerName &&
           a.cityNames == b.cityNames &&
           a.playerShipNames == b.playerShipNames;
}

void RequireNamesEqual(const Names& actual, const Names& expected, const char* context) {
    if (actual.playerName != expected.playerName) {
        throw std::runtime_error(std::string(context) + ": player name differs; actual='" +
                                 actual.playerName + "' expected='" + expected.playerName + "'");
    }
    for (std::size_t i = 0; i < expected.cityNames.size(); ++i) {
        if (actual.cityNames[i] != expected.cityNames[i]) {
            throw std::runtime_error(std::string(context) + ": city[" + std::to_string(i) +
                                     "] differs; actual='" + actual.cityNames[i] +
                                     "' expected='" + expected.cityNames[i] + "'");
        }
    }
    for (std::size_t i = 0; i < expected.playerShipNames.size(); ++i) {
        if (actual.playerShipNames[i] != expected.playerShipNames[i]) {
            throw std::runtime_error(std::string(context) + ": ship[" + std::to_string(i) +
                                     "] differs; actual='" + actual.playerShipNames[i] +
                                     "' expected='" + expected.playerShipNames[i] + "'");
        }
    }
}

void PrepareSaveWorld() {
    g_playerXPosLo = 1;
    g_playerYPosLo = 2;
    g_cityStats[0].xPosLo = 10;
    g_cityStats[0].yPosLo = 20;
    g_eraStartYear = 1660;
    g_distFromLandMap[200 * MAP_HEIGHT + 200] = 1;
}

void ReconcileWithDiagnostics(const char* context) {
    if (ReconcileUtf8NamesWithLegacy()) return;

    std::vector<std::uint8_t> encoded;
    const auto validation = Utf8NamesCodec::Encode(GetUtf8Names(), encoded);
    std::string details = std::string(context) +
        "; codec validation=" + std::to_string(static_cast<int>(validation)) +
        "; player legacy='" + std::string(g_playerName.text.m_chars) + "'";
    for (std::size_t i = 0; i < CITY_COUNT; ++i) {
        const std::string legacy = g_cityNames[i].text.m_chars;
        if (!legacy.empty())
            details += "; city[" + std::to_string(i) + "] legacy='" + legacy +
                       "' utf8='" + GetUtf8Names().cityNames[i] + "'";
    }
    for (std::size_t i = 0; i < FLEET_SIZE; ++i) {
        details += "; ship[" + std::to_string(i) + "] legacy='" +
                   std::string(g_playerShipNames[i].text.m_chars) +
                   "' utf8='" + GetUtf8Names().playerShipNames[i] + "'";
    }
    throw std::runtime_error(details);
}

std::uint32_t ReadU32(const std::vector<std::uint8_t>& bytes, std::size_t at) {
    Require(at <= bytes.size() && bytes.size() - at >= 4, "truncated saved-file integer");
    return static_cast<std::uint32_t>(bytes[at]) |
           (static_cast<std::uint32_t>(bytes[at + 1]) << 8) |
           (static_cast<std::uint32_t>(bytes[at + 2]) << 16) |
           (static_cast<std::uint32_t>(bytes[at + 3]) << 24);
}

Tag4 FindTag4(const std::vector<std::uint8_t>& bytes) {
    std::size_t magic = bytes.size();
    for (std::size_t i = 0; i + 4 <= bytes.size(); ++i) {
        if (ReadU32(bytes, i) == P64XSaveExtension::MAGIC) { magic = i; break; }
    }
    Require(magic != bytes.size(), "P64X extension missing from production save");
    std::size_t cursor = magic + 4;
    while (cursor + 8 <= bytes.size()) {
        const std::uint32_t tag = ReadU32(bytes, cursor);
        const std::uint32_t size = ReadU32(bytes, cursor + 4);
        cursor += 8;
        Require(size <= bytes.size() - cursor, "P64X chunk exceeds saved file");
        if (tag == P64XSaveExtension::TAG_UTF8_NAMES) return {magic, cursor, size};
        if (tag == P64XSaveExtension::TAG_END) break;
        cursor += size;
    }
    throw std::runtime_error("tag 4 missing from production save");
}

std::vector<std::uint8_t> Tag4Payload(const std::vector<std::uint8_t>& bytes) {
    const Tag4 tag = FindTag4(bytes);
    return {bytes.begin() + static_cast<std::ptrdiff_t>(tag.payload),
            bytes.begin() + static_cast<std::ptrdiff_t>(tag.payload + tag.size)};
}

void SetRecord(NameRecord& record, const std::string& text, int gender, int plural) {
    record.text = text.c_str();
    record.gender = gender;
    record.plural = plural;
}

void SetLegacyMirrors() {
    SetRecord(g_playerName, "Captain legacy", NG_MALE, 0);
    for (std::size_t i = 0; i < CITY_COUNT; ++i)
        SetRecord(g_cityNames[i], "LegacyCity" + std::to_string(i), static_cast<int>(i % 3), i % 2);
    for (std::size_t i = 0; i < FLEET_SIZE; ++i)
        SetRecord(g_playerShipNames[i], "LegacyShip" + std::to_string(i),
                  static_cast<int>((i + 1) % 3), i % 2);
}

void InstallNames(const Names& names) {
    SetLegacyMirrors();
    Require(SetUtf8Names(names), "production SetUtf8Names rejected valid 137-name data");
}

void PrepareFleet() {
    for (int i = 0; i < FLEET_SIZE; ++i) {
        g_ships[i] = Ship{};
        g_ships[i].type = ST_None;
        SetRecord(g_playerShipNames[i], "FleetLegacy" + std::to_string(i), i % 3, i % 2);
    }
    g_player.nShips = 0;
}

} // namespace LifecycleTest
