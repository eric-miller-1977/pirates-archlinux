#!/usr/bin/env python3
"""Integration tests for the production P64X save-extension reader/writer and UTF-8 name store."""

from __future__ import annotations

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


DRIVER = r"""
#include "core/Utf8NamesCodec.h"
#include "game/P64XSaveExtension.h"
#include "game/Utf8NamesStore.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

class MemoryStream final : public P64XSaveExtension::Stream {
public:
    std::size_t Read(void* destination, std::size_t size) override {
        const std::size_t available = bytes.size() - position;
        const std::size_t count = std::min(size, available);
        if (count != 0) {
            std::memcpy(destination, bytes.data() + position, count);
            position += count;
        }
        return count;
    }

    std::size_t Write(const void* source, std::size_t size) override {
        if (size != 0) {
            const auto* begin = static_cast<const std::uint8_t*>(source);
            bytes.insert(bytes.end(), begin, begin + size);
            position += size;
        }
        return size;
    }

    std::uint64_t Position() override { return position; }
    std::uint64_t Length() override { return bytes.size(); }

    std::vector<std::uint8_t> bytes;
    std::size_t position = 0;
};

struct LegacyChunks {
    std::vector<std::uint8_t> population;
    std::vector<std::uint8_t> ironManName;
    std::vector<std::uint8_t> fight;
    int seenUnknown = 0;
};

void HandleLegacyChunk(
    std::uint32_t tag,
    P64XSaveExtension::ChunkInput& chunk,
    void* context) {
    auto& legacy = *static_cast<LegacyChunks*>(context);
    if (tag == P64XSaveExtension::TAG_CITY_POPULATION && chunk.Size() == 4) {
        legacy.population.resize(chunk.Size());
        (void)chunk.Read(legacy.population.data(), legacy.population.size());
    } else if (tag == P64XSaveExtension::TAG_IRON_MAN && chunk.Size() == 8) {
        legacy.ironManName.resize(chunk.Size());
        (void)chunk.Read(legacy.ironManName.data(), legacy.ironManName.size());
    } else if (tag == P64XSaveExtension::TAG_IRON_MAN_FIGHT && chunk.Size() == 7) {
        legacy.fight.resize(chunk.Size());
        (void)chunk.Read(legacy.fight.data(), legacy.fight.size());
    } else if (tag == 77) {
        legacy.seenUnknown++;
    }
}

void Require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

Utf8NamesCodec::Names MakeNames() {
    Utf8NamesCodec::Names names;
    names.playerName = "Ёжик 🏴‍☠️";
    for (std::size_t i = 0; i < names.cityNames.size(); ++i) {
        names.cityNames[i] = "Город-" + std::to_string(i);
    }
    for (std::size_t i = 0; i < names.playerShipNames.size(); ++i) {
        names.playerShipNames[i] = "Корабль-" + std::to_string(i);
    }
    names.cityNames[37] = "e\xCC\x81"; // Keep decomposed bytes; do not normalize.
    return names;
}

bool EqualNames(const Utf8NamesCodec::Names& left, const Utf8NamesCodec::Names& right) {
    return left.playerName == right.playerName &&
           left.cityNames == right.cityNames &&
           left.playerShipNames == right.playerShipNames;
}

std::uint32_t ReadU32(const std::vector<std::uint8_t>& bytes, std::size_t offset) {
    Require(offset + 4 <= bytes.size(), "u32 read outside buffer");
    return static_cast<std::uint32_t>(bytes[offset]) |
           (static_cast<std::uint32_t>(bytes[offset + 1]) << 8) |
           (static_cast<std::uint32_t>(bytes[offset + 2]) << 16) |
           (static_cast<std::uint32_t>(bytes[offset + 3]) << 24);
}

void AppendU32(std::vector<std::uint8_t>& bytes, std::uint32_t value) {
    bytes.push_back(static_cast<std::uint8_t>(value & 0xFFu));
    bytes.push_back(static_cast<std::uint8_t>((value >> 8) & 0xFFu));
    bytes.push_back(static_cast<std::uint8_t>((value >> 16) & 0xFFu));
    bytes.push_back(static_cast<std::uint8_t>((value >> 24) & 0xFFu));
}

std::vector<std::uint32_t> Tags(const std::vector<std::uint8_t>& bytes) {
    std::vector<std::uint32_t> tags;
    Require(bytes.size() >= 4, "missing magic");
    std::size_t offset = 4;
    for (;;) {
        Require(offset + 8 <= bytes.size(), "truncated chunk header");
        const std::uint32_t tag = ReadU32(bytes, offset);
        const std::uint32_t size = ReadU32(bytes, offset + 4);
        tags.push_back(tag);
        offset += 8;
        Require(size <= bytes.size() - offset, "truncated chunk body");
        offset += size;
        if (tag == P64XSaveExtension::TAG_END) {
            Require(size == 0, "END must be empty");
            Require(offset == bytes.size(), "unexpected bytes after END");
            return tags;
        }
    }
}

MemoryStream WriteRegular(const Utf8NamesCodec::Names& names) {
    MemoryStream stream;
    const std::array<std::uint8_t, 4> population = {1, 2, 3, 4};
    const std::array<std::uint8_t, 8> noIronManName{};
    const std::array<std::uint8_t, 7> noFight{};
    Require(P64XSaveExtension::Write(
        stream, population.data(), population.size(), false,
        noIronManName.data(), noIronManName.size(),
        noFight.data(), noFight.size(), names), "regular write failed");
    stream.position = 0;
    return stream;
}

void TestRegularContainsTag4() {
    const auto stream = WriteRegular(MakeNames());
    const auto tags = Tags(stream.bytes);
    Require(tags == std::vector<std::uint32_t>({1, 4, 0}),
            "regular chunk order must be 1,4,0");
}

void TestIronManOrderingAndPatchOffset() {
    MemoryStream stream;
    const auto names = MakeNames();
    const std::array<std::uint8_t, 4> population = {1, 2, 3, 4};
    const std::array<std::uint8_t, 8> ironManName = {'I','R','O','N','M','A','N',0};
    const std::array<std::uint8_t, 7> fight = {9, 8, 7, 6, 5, 4, 3};
    Require(P64XSaveExtension::Write(
        stream, population.data(), population.size(), true,
        ironManName.data(), ironManName.size(),
        fight.data(), fight.size(), names), "Ironman write failed");

    const auto tags = Tags(stream.bytes);
    Require(tags == std::vector<std::uint32_t>({1, 2, 4, 3, 0}),
            "Ironman order must be 1,2,4,3,0");

    std::size_t offset = 4;
    std::size_t fightPayload = 0;
    std::size_t endHeader = 0;
    for (std::uint32_t tag : tags) {
        const std::uint32_t size = ReadU32(stream.bytes, offset + 4);
        if (tag == P64XSaveExtension::TAG_IRON_MAN_FIGHT) fightPayload = offset + 8;
        if (tag == P64XSaveExtension::TAG_END) endHeader = offset;
        offset += 8 + size;
    }
    Require(endHeader == fightPayload + fight.size(), "fight must be immediately before END");
    Require(stream.bytes.size() - (fight.size() + 8) == fightPayload,
            "EOF-relative fight patch offset must remain unchanged");
    Require(std::equal(fight.begin(), fight.end(), stream.bytes.begin() + fightPayload),
            "fight payload changed");
}

void TestLegacyWithoutExtension() {
    MemoryStream stream;
    stream.bytes = {0xAA, 0xBB, 0xCC};
    stream.position = stream.bytes.size();
    Utf8NamesCodec::Names output;
    output.playerName = "legacy-sentinel";
    bool hasNames = true;
    const auto result = P64XSaveExtension::Read(
        stream, HandleLegacyChunk, nullptr, output, hasNames);
    Require(result == P64XSaveExtension::ReadResult::Missing,
            "legacy file should have no extension");
    Require(!hasNames && output.playerName == "legacy-sentinel",
            "missing extension changed names");
}

void TestOldP64XWithoutTag4() {
    MemoryStream stream;
    AppendU32(stream.bytes, P64XSaveExtension::MAGIC);
    AppendU32(stream.bytes, 1);
    AppendU32(stream.bytes, 4);
    stream.bytes.insert(stream.bytes.end(), {1, 2, 3, 4});
    AppendU32(stream.bytes, 0);
    AppendU32(stream.bytes, 0);

    LegacyChunks legacy;
    Utf8NamesCodec::Names output;
    output.playerName = "legacy-fallback";
    bool hasNames = false;
    const auto result = P64XSaveExtension::Read(
        stream, HandleLegacyChunk, &legacy, output, hasNames);
    Require(result == P64XSaveExtension::ReadResult::Complete,
            "old P64X extension should load");
    Require(!hasNames && output.playerName == "legacy-fallback",
            "old extension should retain legacy names");
    Require(legacy.population == std::vector<std::uint8_t>({1, 2, 3, 4}),
            "tag 1 was not passed through");
}

void TestAll137NamesRestore() {
    const auto expected = MakeNames();
    MemoryStream stream = WriteRegular(expected);
    LegacyChunks legacy;
    Utf8NamesCodec::Names output;
    bool hasNames = false;
    const auto result = P64XSaveExtension::Read(
        stream, HandleLegacyChunk, &legacy, output, hasNames);
    Require(result == P64XSaveExtension::ReadResult::Complete && hasNames,
            "valid UTF-8 chunk was not accepted");
    Require(EqualNames(output, expected), "one or more of the 137 names changed");
}

void TestBadTag4IsAtomicAndDoesNotAbortExtension() {
    MemoryStream stream = WriteRegular(MakeNames());
    std::size_t offset = 4;
    while (ReadU32(stream.bytes, offset) != P64XSaveExtension::TAG_UTF8_NAMES) {
        offset += 8 + ReadU32(stream.bytes, offset + 4);
    }
    const std::uint32_t size = ReadU32(stream.bytes, offset + 4);
    const std::size_t payload = offset + 8;
    stream.bytes[payload + size - 1] ^= 0x80;

    LegacyChunks legacy;
    Utf8NamesCodec::Names output;
    output.playerName = "must-stay";
    output.cityNames[0] = "city-stays";
    bool hasNames = true;
    const auto result = P64XSaveExtension::Read(
        stream, HandleLegacyChunk, &legacy, output, hasNames);
    Require(result == P64XSaveExtension::ReadResult::Utf8NamesRejected,
            "a bad optional tag 4 should be reported while preserving the extension");
    Require(!hasNames, "bad tag 4 was reported as restored");
    Require(output.playerName == "must-stay" && output.cityNames[0] == "city-stays",
            "bad tag 4 partially changed the output");
    Require(legacy.population == std::vector<std::uint8_t>({1, 2, 3, 4}),
            "other valid chunks were not processed after bad tag 4");
}

void TestUnknownChunksAreSkipped() {
    const auto valid = WriteRegular(MakeNames());
    std::vector<std::uint8_t> bytes(valid.bytes.begin(), valid.bytes.begin() + 4);
    const std::uint32_t populationSize = ReadU32(valid.bytes, 8);
    bytes.insert(bytes.end(), valid.bytes.begin() + 4,
                 valid.bytes.begin() + 12 + populationSize);
    AppendU32(bytes, 77);
    AppendU32(bytes, 5);
    bytes.insert(bytes.end(), {11, 22, 33, 44, 55});
    bytes.insert(bytes.end(), valid.bytes.begin() + 12 + populationSize, valid.bytes.end());

    MemoryStream stream;
    stream.bytes = std::move(bytes);
    LegacyChunks legacy;
    Utf8NamesCodec::Names output;
    bool hasNames = false;
    const auto result = P64XSaveExtension::Read(
        stream, HandleLegacyChunk, &legacy, output, hasNames);
    Require(result == P64XSaveExtension::ReadResult::Complete && hasNames,
            "unknown chunk prevented valid names from loading");
    Require(legacy.seenUnknown == 1, "unknown chunk was not seen by the skip path");
    Require(EqualNames(output, MakeNames()), "names changed while skipping unknown chunk");
}

void TestDuplicateTag4RejectsWholeNameSet() {
    auto valid = WriteRegular(MakeNames());
    std::size_t tagOffset = 4;
    while (ReadU32(valid.bytes, tagOffset) != P64XSaveExtension::TAG_UTF8_NAMES) {
        tagOffset += 8 + ReadU32(valid.bytes, tagOffset + 4);
    }
    const std::size_t tagBytes = 8 + ReadU32(valid.bytes, tagOffset + 4);
    const std::size_t endOffset = tagOffset + tagBytes;
    valid.bytes.insert(valid.bytes.begin() + endOffset,
                       valid.bytes.begin() + tagOffset,
                       valid.bytes.begin() + tagOffset + tagBytes);

    MemoryStream stream;
    stream.bytes = std::move(valid.bytes);
    LegacyChunks legacy;
    Utf8NamesCodec::Names output;
    output.playerName = "sentinel";
    bool hasNames = false;
    const auto result = P64XSaveExtension::Read(
        stream, HandleLegacyChunk, &legacy, output, hasNames);
    Require(result == P64XSaveExtension::ReadResult::Utf8NamesRejected,
            "duplicate optional chunk should be rejected without aborting legacy load");
    Require(!hasNames && output.playerName == "sentinel",
            "duplicate tag 4 must reject the entire name set");
}

void TestTruncatedOuterExtensionDoesNotPublishNames() {
    auto valid = WriteRegular(MakeNames());
    valid.bytes.resize(valid.bytes.size() - 8);
    MemoryStream stream;
    stream.bytes = std::move(valid.bytes);
    LegacyChunks legacy;
    Utf8NamesCodec::Names output;
    output.playerName = "sentinel";
    bool hasNames = false;
    const auto result = P64XSaveExtension::Read(
        stream, HandleLegacyChunk, &legacy, output, hasNames);
    Require(result == P64XSaveExtension::ReadResult::Invalid,
            "missing END must mark the extension invalid");
    Require(!hasNames && output.playerName == "sentinel",
            "truncated extension published tag 4");
}

void TestLoadSaveLoadPreservesEveryByte() {
    const auto expected = MakeNames();
    MemoryStream firstFile = WriteRegular(expected);

    LegacyChunks firstLegacy;
    Utf8NamesCodec::Names firstLoad;
    bool firstHasNames = false;
    Require(P64XSaveExtension::Read(
        firstFile, HandleLegacyChunk, &firstLegacy, firstLoad, firstHasNames) ==
            P64XSaveExtension::ReadResult::Complete && firstHasNames,
        "first load failed");

    Utf8NamesStore store;
    Require(store.Replace(firstLoad), "could not install loaded names in session store");
    MemoryStream secondFile;
    const std::array<std::uint8_t, 4> population = {1, 2, 3, 4};
    const std::array<std::uint8_t, 8> noName{};
    const std::array<std::uint8_t, 7> noFight{};
    Require(P64XSaveExtension::Write(
        secondFile, population.data(), population.size(), false,
        noName.data(), noName.size(), noFight.data(), noFight.size(),
        store.Get()), "resave failed");
    secondFile.position = 0;

    LegacyChunks secondLegacy;
    Utf8NamesCodec::Names secondLoad;
    bool secondHasNames = false;
    Require(P64XSaveExtension::Read(
        secondFile, HandleLegacyChunk, &secondLegacy, secondLoad, secondHasNames) ==
            P64XSaveExtension::ReadResult::Complete && secondHasNames,
        "second load failed");
    Require(EqualNames(secondLoad, expected), "load-save-load changed UTF-8 bytes");
}



void TestCityAndFleetSlotSyncPreservesUtf8() {
    Utf8NamesStore store;
    Utf8NamesCodec::Names names = MakeNames();
    names.playerShipNames[0] = "Flagship 🚢";
    names.playerShipNames[1] = "Escorting ⛵";
    Require(store.Replace(names), "store rejected initial Unicode names");

    Require(store.SyncCityName(7, "\xCA\xE8\xE5\xE2"),
            "late city CP1251 update failed");
    Require(store.Get().cityNames[7] == "Киев",
            "late city update was not decoded from explicit CP1251");

    Require(store.MovePlayerShipName(1, 0), "ship UTF-8 name move failed");
    Require(store.Get().playerShipNames[0] == "Escorting ⛵",
            "fleet slot move lost the full UTF-8 name");
    Require(store.Get().playerShipNames[1] == "Escorting ⛵",
            "fleet move unexpectedly changed the source slot");
}

void TestFailedLegacyResetDoesNotRetainPreviousCareer() {
    Utf8NamesStore store;
    const auto previous = MakeNames();
    Require(store.Replace(previous), "could not seed store");
    Utf8NamesStore::CityLegacyNames cities{};
    Utf8NamesStore::ShipLegacyNames ships{};
    for (auto& name : cities) name = "City";
    for (auto& name : ships) name = "Ship";
    cities[0] = std::string_view("\0", 1);
    Require(!store.ResetFromLegacy("Player", cities, ships),
            "legacy reset with embedded NUL should fail");
    Require(!store.IsInitialized(), "failed reset kept the old store initialized");
    Require(store.Get().playerName.empty() && store.Get().cityNames[0].empty(),
            "failed reset leaked names from the previous career");
}

void TestEditorSyncUsesExplicitCp1251() {
    Utf8NamesStore store;
    Utf8NamesStore::CityLegacyNames cities{};
    Utf8NamesStore::ShipLegacyNames ships{};
    for (auto& name : cities) name = "City";
    for (auto& name : ships) name = "Ship";
    Require(store.ResetFromLegacy("\xC8\xE2\xE0\xED", cities, ships),
            "CP1251 initialization failed");
    Require(store.Get().playerName == "Иван", "CP1251 player name decoded incorrectly");

    Require(store.SyncPlayerName("\xC0\xEB\xE5\xEA\xF1\xE5\xE9"),
            "player edit sync failed");
    Require(store.Get().playerName == "Алексей", "player editor did not update UTF-8 store");

    Require(store.SyncPlayerShipName(3, "\xD4\xEB\xE0\xE3\xEC\xE0\xED"),
            "ship edit sync failed");
    Require(store.Get().playerShipNames[3] == "Флагман",
            "ship editor did not update corresponding UTF-8 record");
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    try {
        const std::string test = argv[1];
        if (test == "regular") TestRegularContainsTag4();
        else if (test == "ironman") TestIronManOrderingAndPatchOffset();
        else if (test == "no-extension") TestLegacyWithoutExtension();
        else if (test == "old-extension") TestOldP64XWithoutTag4();
        else if (test == "restore") TestAll137NamesRestore();
        else if (test == "corrupt") TestBadTag4IsAtomicAndDoesNotAbortExtension();
        else if (test == "unknown") TestUnknownChunksAreSkipped();
        else if (test == "duplicate") TestDuplicateTag4RejectsWholeNameSet();
        else if (test == "truncated") TestTruncatedOuterExtensionDoesNotPublishNames();
        else if (test == "roundtrip") TestLoadSaveLoadPreservesEveryByte();
        else if (test == "editor") TestEditorSyncUsesExplicitCp1251();
        else if (test == "reset") TestFailedLegacyResetDoesNotRetainPreviousCareer();
        else if (test == "city-ship-sync") TestCityAndFleetSlotSyncPreservesUtf8();
        else return 3;
        std::cout << "ok\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
"""


class P64XSaveGameIntegrationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        compiler = shutil.which("c++") or shutil.which("g++") or shutil.which("clang++")
        if not compiler:
            raise unittest.SkipTest("a C++ compiler is required for P64X save integration tests")

        cls.temp_dir = tempfile.TemporaryDirectory(prefix="p64x-save-integration-")
        cls.executable = Path(cls.temp_dir.name) / "p64x-save-integration"
        driver = Path(cls.temp_dir.name) / "driver.cpp"
        driver.write_text(DRIVER, encoding="utf-8")
        command = [
            compiler,
            "-std=c++17",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-pedantic",
            "-I",
            str(ROOT / "src"),
            str(ROOT / "src/core/Utf8.cpp"),
            str(ROOT / "src/core/Utf8NamesCodec.cpp"),
            str(ROOT / "src/game/Utf8NamesStore.cpp"),
            str(ROOT / "src/game/P64XSaveExtension.cpp"),
            str(driver),
            "-o",
            str(cls.executable),
        ]
        subprocess.run(command, check=True, capture_output=True, text=True)

    @classmethod
    def tearDownClass(cls) -> None:
        if hasattr(cls, "temp_dir"):
            cls.temp_dir.cleanup()

    def run_case(self, name: str) -> None:
        completed = subprocess.run(
            [str(self.executable), name],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertEqual(
            completed.returncode,
            0,
            completed.stdout + completed.stderr,
        )
        self.assertEqual(completed.stdout.strip(), "ok")

    def test_regular_save_writes_tag4(self) -> None:
        self.run_case("regular")

    def test_ironman_tag4_precedes_fight_and_preserves_patch_offset(self) -> None:
        self.run_case("ironman")

    def test_legacy_save_without_p64x_loads(self) -> None:
        self.run_case("no-extension")

    def test_legacy_p64x_without_tag4_loads(self) -> None:
        self.run_case("old-extension")

    def test_valid_tag4_restores_all_137_names(self) -> None:
        self.run_case("restore")

    def test_corrupt_tag4_is_atomic_and_legacy_chunks_continue(self) -> None:
        self.run_case("corrupt")

    def test_unknown_chunks_are_skipped(self) -> None:
        self.run_case("unknown")

    def test_duplicate_tag4_rejects_complete_name_set(self) -> None:
        self.run_case("duplicate")

    def test_truncated_extension_does_not_publish_tag4(self) -> None:
        self.run_case("truncated")

    def test_load_save_load_preserves_utf8_bytes(self) -> None:
        self.run_case("roundtrip")

    def test_player_and_ship_editor_sync_with_explicit_cp1251(self) -> None:
        self.run_case("editor")

    def test_failed_legacy_reset_does_not_keep_previous_session_names(self) -> None:
        self.run_case("reset")

    def test_late_city_name_and_fleet_slot_sync_preserve_utf8(self) -> None:
        self.run_case("city-ship-sync")


if __name__ == "__main__":
    unittest.main()
