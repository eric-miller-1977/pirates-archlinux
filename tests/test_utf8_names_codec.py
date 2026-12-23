#!/usr/bin/env python3
"""Compiler-backed regression tests for the standalone P64X UTF-8 names codec."""

from __future__ import annotations

import os
import shutil
import struct
import subprocess
import tempfile
import unittest
import zlib
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
RECORD_COUNT = 137
MAX_NAME_BYTES = 1024
MAX_PAYLOAD_BYTES = 256 * 1024

# First record starts at byte 8; byteLength is at 16 and its data at 20.
FIRST_RECORD_LENGTH_OFFSET = 16
FIRST_RECORD_DATA_OFFSET = 20


DRIVER = r"""
#include "core/Utf8NamesCodec.h"

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using Utf8NamesCodec::Names;

bool ReadHex(const std::string& text, std::vector<std::uint8_t>& bytes) {
    if ((text.size() & 1u) != 0) return false;
    bytes.clear();
    bytes.reserve(text.size() / 2);
    for (std::size_t i = 0; i < text.size(); i += 2) {
        const auto digit = [](char c) -> int {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            return -1;
        };
        const int hi = digit(text[i]);
        const int lo = digit(text[i + 1]);
        if (hi < 0 || lo < 0) return false;
        bytes.push_back(static_cast<std::uint8_t>((hi << 4) | lo));
    }
    return true;
}

std::string ToHex(const std::string& value) {
    static constexpr char digits[] = "0123456789abcdef";
    std::string result;
    result.reserve(value.size() * 2);
    for (unsigned char byte : value) {
        result.push_back(digits[byte >> 4]);
        result.push_back(digits[byte & 0x0F]);
    }
    return result;
}

std::string ToHex(const std::vector<std::uint8_t>& value) {
    static constexpr char digits[] = "0123456789abcdef";
    std::string result;
    result.reserve(value.size() * 2);
    for (std::uint8_t byte : value) {
        result.push_back(digits[byte >> 4]);
        result.push_back(digits[byte & 0x0F]);
    }
    return result;
}

void PrintNames(const Names& names) {
    std::cout << ToHex(names.playerName) << '\n';
    for (const auto& value : names.cityNames) std::cout << ToHex(value) << '\n';
    for (const auto& value : names.playerShipNames) std::cout << ToHex(value) << '\n';
}

int main() {
    std::string operation;
    if (!std::getline(std::cin, operation)) return 2;

    if (operation == "encode") {
        Names names;
        std::string line;
        std::vector<std::uint8_t> bytes;
        for (std::size_t i = 0; i < Utf8NamesCodec::RECORD_COUNT; ++i) {
            if (!std::getline(std::cin, line) || !ReadHex(line, bytes)) return 3;
            const std::string value(bytes.begin(), bytes.end());
            if (i == 0) names.playerName = value;
            else if (i <= Utf8NamesCodec::CITY_NAME_COUNT) names.cityNames[i - 1] = value;
            else names.playerShipNames[i - 1 - Utf8NamesCodec::CITY_NAME_COUNT] = value;
        }

        std::vector<std::uint8_t> output = {0xAA};
        const auto result = Utf8NamesCodec::Encode(names, output);
        std::cout << Utf8NamesCodec::ResultName(result) << '\n';
        std::cout << ToHex(output) << '\n';
        return 0;
    }

    if (operation == "decode") {
        std::string line;
        std::vector<std::uint8_t> bytes;
        if (!std::getline(std::cin, line) || !ReadHex(line, bytes)) return 4;

        Names output;
        output.playerName = "sentinel";
        output.cityNames[0] = "city-sentinel";
        output.playerShipNames[0] = "ship-sentinel";
        const auto result = Utf8NamesCodec::Decode(bytes, output);
        std::cout << Utf8NamesCodec::ResultName(result) << '\n';
        PrintNames(output);
        return 0;
    }

    if (operation == "crc") {
        std::string line;
        std::vector<std::uint8_t> bytes;
        if (!std::getline(std::cin, line) || !ReadHex(line, bytes)) return 5;
        std::cout << std::hex << std::uppercase
                  << Utf8NamesCodec::Crc32(bytes.data(), bytes.size()) << '\n';
        return 0;
    }

    return 6;
}
"""


class Utf8NamesCodecTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        compiler = os.environ.get("CXX") or shutil.which("c++") or shutil.which("clang++")
        if not compiler:
            raise unittest.SkipTest("a C++ compiler is required for codec regression tests")

        cls.temp_dir = tempfile.TemporaryDirectory(prefix="p64x-utf8-names-")
        cls.executable = Path(cls.temp_dir.name) / "codec-driver"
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
            str(driver),
            "-o",
            str(cls.executable),
        ]
        subprocess.run(command, check=True, capture_output=True, text=True)

    @classmethod
    def tearDownClass(cls) -> None:
        if hasattr(cls, "temp_dir"):
            cls.temp_dir.cleanup()

    def run_driver(self, input_text: str) -> list[str]:
        completed = subprocess.run(
            [str(self.executable)],
            input=input_text,
            text=True,
            capture_output=True,
            check=True,
        )
        return completed.stdout.splitlines()

    @staticmethod
    def default_names() -> list[bytes]:
        return [b""] * RECORD_COUNT

    def encode(self, names: list[bytes]) -> tuple[str, bytes]:
        self.assertEqual(len(names), RECORD_COUNT)
        lines = ["encode", *(value.hex() for value in names)]
        output = self.run_driver("\n".join(lines) + "\n")
        return output[0], bytes.fromhex(output[1])

    def decode(self, payload: bytes) -> tuple[str, list[bytes]]:
        output = self.run_driver("decode\n" + payload.hex() + "\n")
        return output[0], [bytes.fromhex(line) for line in output[1:]]

    @staticmethod
    def fix_crc(payload: bytearray) -> None:
        struct.pack_into("<I", payload, len(payload) - 4, zlib.crc32(payload[:-4]))

    def valid_payload(self, player_name: bytes = b"captain") -> bytearray:
        names = self.default_names()
        names[0] = player_name
        status, payload = self.encode(names)
        self.assertEqual(status, "Success")
        return bytearray(payload)

    def test_crc32_iso_hdlc_known_vector(self) -> None:
        result = self.run_driver("crc\n" + b"123456789".hex() + "\n")
        self.assertEqual(result, ["CBF43926"])

    def test_empty_payload_names_round_trip(self) -> None:
        names = self.default_names()
        status, payload = self.encode(names)
        self.assertEqual(status, "Success")
        decoded_status, decoded = self.decode(payload)
        self.assertEqual(decoded_status, "Success")
        self.assertEqual(decoded, names)

    def test_ascii_cyrillic_and_four_byte_utf8_round_trip(self) -> None:
        names = self.default_names()
        names[0] = "Captain".encode()
        names[1] = "Ёжик".encode()
        names[2] = "город".encode()
        names[129] = "🏴‍☠️".encode()
        status, payload = self.encode(names)
        self.assertEqual(status, "Success")
        decoded_status, decoded = self.decode(payload)
        self.assertEqual(decoded_status, "Success")
        self.assertEqual(decoded, names)

    def test_combining_sequence_is_not_normalized(self) -> None:
        names = self.default_names()
        names[0] = "e\u0301".encode()
        names[1] = "\u00e9".encode()
        status, payload = self.encode(names)
        self.assertEqual(status, "Success")
        decoded_status, decoded = self.decode(payload)
        self.assertEqual(decoded_status, "Success")
        self.assertEqual(decoded[0], b"e\xcc\x81")
        self.assertEqual(decoded[1], b"\xc3\xa9")
        self.assertNotEqual(decoded[0], decoded[1])

    def test_record_count_and_fixed_order(self) -> None:
        names = self.default_names()
        names[0] = b"player"
        names[1] = b"city-0"
        names[128] = b"city-127"
        names[129] = b"ship-0"
        names[-1] = b"ship-7"
        status, payload = self.encode(names)
        self.assertEqual(status, "Success")
        self.assertEqual(struct.unpack_from("<HHI", payload), (1, 1, 137))

        offset = 8
        entries = []
        for _ in range(RECORD_COUNT):
            field, reserved, index, length = struct.unpack_from("<HHII", payload, offset)
            entries.append((field, reserved, index))
            offset += 12 + length
        expected = [(1, 0, 0)]
        expected.extend((2, 0, index) for index in range(128))
        expected.extend((3, 0, index) for index in range(8))
        self.assertEqual(entries, expected)
        self.assertEqual(offset, len(payload) - 4)

    def test_maximum_name_length_is_accepted(self) -> None:
        names = self.default_names()
        names[0] = b"x" * MAX_NAME_BYTES
        status, payload = self.encode(names)
        self.assertEqual(status, "Success")
        decoded_status, decoded = self.decode(payload)
        self.assertEqual(decoded_status, "Success")
        self.assertEqual(decoded[0], names[0])

    def test_oversized_name_is_rejected_atomically(self) -> None:
        names = self.default_names()
        names[0] = b"x" * (MAX_NAME_BYTES + 1)
        status, output = self.encode(names)
        self.assertEqual(status, "SizeLimitExceeded")
        self.assertEqual(output, b"\xaa")

    def test_writer_rejects_embedded_nul(self) -> None:
        names = self.default_names()
        names[0] = b"a\x00b"
        status, output = self.encode(names)
        self.assertEqual(status, "InvalidData")
        self.assertEqual(output, b"\xaa")

    def test_writer_rejects_malformed_utf8(self) -> None:
        for value in (b"\xc0\x80", b"\xed\xa0\x80", b"\xf4\x90\x80\x80", b"\xe2\x82"):
            with self.subTest(value=value):
                names = self.default_names()
                names[0] = value
                status, output = self.encode(names)
                self.assertEqual(status, "InvalidData")
                self.assertEqual(output, b"\xaa")

    def test_writer_rejects_leading_bom(self) -> None:
        names = self.default_names()
        names[0] = b"\xef\xbb\xbfCaptain"
        status, output = self.encode(names)
        self.assertEqual(status, "InvalidData")
        self.assertEqual(output, b"\xaa")

    def test_decode_rejects_corrupted_crc_without_mutating_output(self) -> None:
        payload = self.valid_payload()
        payload[-1] ^= 0x01
        status, decoded = self.decode(bytes(payload))
        self.assertEqual(status, "InvalidData")
        self.assertEqual(decoded[0], b"sentinel")
        self.assertEqual(decoded[1], b"city-sentinel")
        self.assertEqual(decoded[129], b"ship-sentinel")

    def test_unsupported_schema_version(self) -> None:
        payload = self.valid_payload()
        struct.pack_into("<H", payload, 0, 2)
        self.fix_crc(payload)
        status, _ = self.decode(bytes(payload))
        self.assertEqual(status, "UnsupportedVersion")

    def test_unsupported_encoding(self) -> None:
        payload = self.valid_payload()
        struct.pack_into("<H", payload, 2, 2)
        self.fix_crc(payload)
        status, _ = self.decode(bytes(payload))
        self.assertEqual(status, "UnsupportedEncoding")

    def test_wrong_record_count(self) -> None:
        payload = self.valid_payload()
        struct.pack_into("<I", payload, 4, 136)
        self.fix_crc(payload)
        status, _ = self.decode(bytes(payload))
        self.assertEqual(status, "InvalidData")

    def test_nonzero_reserved_field(self) -> None:
        payload = self.valid_payload()
        struct.pack_into("<H", payload, 10, 1)
        self.fix_crc(payload)
        status, _ = self.decode(bytes(payload))
        self.assertEqual(status, "InvalidData")

    def test_unknown_field_and_wrong_record_order(self) -> None:
        payload = self.valid_payload()
        struct.pack_into("<H", payload, 8, 99)
        self.fix_crc(payload)
        status, _ = self.decode(bytes(payload))
        self.assertEqual(status, "InvalidData")

    def test_duplicate_or_wrong_index_is_rejected(self) -> None:
        payload = self.valid_payload()
        second_record = 8 + 12 + len(b"captain")
        struct.pack_into("<I", payload, second_record + 4, 1)
        self.fix_crc(payload)
        status, _ = self.decode(bytes(payload))
        self.assertEqual(status, "InvalidData")

    def test_decode_rejects_trailing_data(self) -> None:
        payload = self.valid_payload()
        payload[-4:-4] = b"\x00"
        self.fix_crc(payload)
        status, _ = self.decode(bytes(payload))
        self.assertEqual(status, "InvalidData")

    def test_decode_rejects_truncated_and_short_headers(self) -> None:
        payload = self.valid_payload()
        for value in (bytes(payload[:-1]), b"\x00" * 7, b"\x00" * 32):
            with self.subTest(size=len(value)):
                status, decoded = self.decode(value)
                self.assertEqual(status, "InvalidData")
                self.assertEqual(decoded[0], b"sentinel")

    def test_decode_rejects_invalid_utf8_and_nul(self) -> None:
        for value in (b"\xc0\x80", b"\xed\xa0\x80", b"\xf4\x90\x80\x80", b"\xe2\x82", b"a\x00b"):
            with self.subTest(value=value):
                names = self.default_names()
                names[0] = b"abc"
                status, payload = self.encode(names)
                self.assertEqual(status, "Success")
                payload = bytearray(payload)
                payload[FIRST_RECORD_DATA_OFFSET:FIRST_RECORD_DATA_OFFSET + 3] = value
                struct.pack_into("<I", payload, FIRST_RECORD_LENGTH_OFFSET, len(value))
                self.fix_crc(payload)
                decoded_status, decoded = self.decode(bytes(payload))
                self.assertEqual(decoded_status, "InvalidData")
                self.assertEqual(decoded[0], b"sentinel")

    def test_decode_rejects_leading_bom(self) -> None:
        payload = self.valid_payload(b"abc")
        payload[20:23] = b"\xef\xbb\xbf"
        struct.pack_into("<I", payload, 16, 3)
        self.fix_crc(payload)
        status, decoded = self.decode(bytes(payload))
        self.assertEqual(status, "InvalidData")
        self.assertEqual(decoded[0], b"sentinel")

    def test_decode_rejects_field_larger_than_limit(self) -> None:
        payload = self.valid_payload(b"a")
        struct.pack_into("<I", payload, 16, MAX_NAME_BYTES + 1)
        self.fix_crc(payload)
        status, decoded = self.decode(bytes(payload))
        self.assertEqual(status, "SizeLimitExceeded")
        self.assertEqual(decoded[0], b"sentinel")

    def test_decode_rejects_payload_larger_than_limit(self) -> None:
        oversized = b"\x00" * (MAX_PAYLOAD_BYTES + 1)
        status, decoded = self.decode(oversized)
        self.assertEqual(status, "SizeLimitExceeded")
        self.assertEqual(decoded[0], b"sentinel")


if __name__ == "__main__":
    unittest.main()
