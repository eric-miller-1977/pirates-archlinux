"""Hardening tests for tools/fpk/unfpk.py."""

import contextlib
import csv
import io
import struct
import sys
import tempfile
import unittest
from pathlib import Path, PurePosixPath

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools" / "fpk"))
import unfpk
from test_unfpk import make_archive


class UnfpkHardeningTests(unittest.TestCase):
    def test_rejects_entry_overlapping_directory(self):
        data = bytearray(make_archive([("file.bin", b"x")]))
        struct.pack_into("<I", data, 32, 8)
        with self.assertRaisesRegex(ValueError, "overlaps the FPK directory"):
            unfpk.read_entries(io.BytesIO(data), len(data))

    def test_rejects_implausible_entry_count(self):
        data = struct.pack("<II", 2, 1000)
        with self.assertRaisesRegex(ValueError, "implausible FPK entry count"):
            unfpk.read_entries(io.BytesIO(data), len(data))

    def test_rejects_invalid_filename_lengths(self):
        # Keep the header large enough for the entry-count plausibility check.
        for length in (0, 1024 * 1024 + 1):
            data = struct.pack("<II", 2, 1) + struct.pack("<I", length) + b"\0" * 12
            with self.subTest(length=length):
                with self.assertRaisesRegex(ValueError, "invalid filename length"):
                    unfpk.read_entries(io.BytesIO(data), len(data))

    def test_safe_name_rejects_unsafe_forms(self):
        for name in ("", "/abs", "a\0b", "a/../b", "..", ".",
                     "tab\tname", "line\nname", "cr\rname"):
            with self.subTest(name=name):
                with self.assertRaisesRegex(ValueError, "unsafe archive path"):
                    unfpk.safe_name(name)
        for name in ("C:/x", "C:\\x"):
            with self.subTest(name=name):
                with self.assertRaisesRegex(ValueError, "absolute Windows path"):
                    unfpk.safe_name(name)

    def test_safe_name_normalises_separators_and_dots(self):
        self.assertEqual(unfpk.safe_name("a\\b/./c/"), PurePosixPath("a/b/c"))

    def test_rejects_names_in_wrong_encoding(self):
        data = make_archive([("имя.txt", b"x")])
        with self.assertRaisesRegex(ValueError, "not valid ascii"):
            unfpk.read_entries(io.BytesIO(data), len(data), encoding="ascii")

    def test_no_overwrite_refuses_existing_file(self):
        data = make_archive([("file.bin", b"x")])
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            archive = root / "Pak0.FPK"
            archive.write_bytes(data)
            destination = root / "out/Pak0"
            destination.mkdir(parents=True)
            with archive.open("rb") as source:
                entries = unfpk.read_entries(source, len(data))
            with archive.open("rb") as source:
                unfpk.extract(source, entries, root / "out", destination, True)
            self.assertEqual((destination / "file.bin").read_bytes(), b"x")
            with archive.open("rb") as source:
                with self.assertRaises(FileExistsError):
                    unfpk.extract(source, entries, root / "out", destination, False)

    def test_extract_refuses_output_outside_root(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp) / "out"
            root.mkdir()
            with self.assertRaisesRegex(ValueError, "output directory escapes destination"):
                unfpk.extract(io.BytesIO(b""), [], root, Path(temp) / "elsewhere", True)

    def run_main(self, argv):
        stdout, stderr = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(stdout), contextlib.redirect_stderr(stderr):
            code = unfpk.main(argv)
        return code, stdout.getvalue(), stderr.getvalue()

    def test_main_extracts_files_and_writes_index(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            assets = root / "Assets"
            assets.mkdir()
            (assets / "Pak0.FPK").write_bytes(
                make_archive([("a.txt", b"A"), ("dir/b.txt", b"BB")]))
            (assets / "Pak1.FPK").write_bytes(make_archive([("c.txt", b"CCC")]))
            output = root / "unpacked"
            code, _, error = self.run_main([str(assets), "-o", str(output)])
            self.assertEqual(code, 0, error)
            self.assertEqual((output / "Pak0/a.txt").read_bytes(), b"A")
            self.assertEqual((output / "Pak0/dir/b.txt").read_bytes(), b"BB")
            self.assertEqual((output / "Pak1/c.txt").read_bytes(), b"CCC")
            with (output / "index.tsv").open(encoding="utf-8", newline="") as stream:
                rows = list(csv.reader(stream, delimiter="\t"))
            self.assertEqual(rows[0], ["archive", "name", "size", "offset", "filetime"])
            self.assertEqual(len(rows), 4)
            self.assertEqual({row[1] for row in rows[1:]}, {"a.txt", "dir/b.txt", "c.txt"})

    def test_main_deduplicates_output_directories_case_insensitively(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            first, second = root / "a", root / "b"
            first.mkdir()
            second.mkdir()
            one, two = first / "Pak0.FPK", second / "PAK0.FPK"
            one.write_bytes(make_archive([("one.txt", b"1")]))
            two.write_bytes(make_archive([("two.txt", b"2")]))
            output = root / "unpacked"
            code, _, error = self.run_main([str(one), str(two), "-o", str(output)])
            self.assertEqual(code, 0, error)
            self.assertEqual((output / "Pak0/one.txt").read_bytes(), b"1")
            self.assertEqual((output / "PAK0_2/two.txt").read_bytes(), b"2")

    def test_list_mode_does_not_extract(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            archive = root / "Pak0.FPK"
            archive.write_bytes(make_archive([("a.txt", b"A")]))
            output = root / "unpacked"
            code, stdout, error = self.run_main(["--list", str(archive), "-o", str(output)])
            self.assertEqual(code, 0, error)
            self.assertIn("a.txt", stdout)
            self.assertFalse(output.exists())

    def test_main_reports_missing_archive(self):
        with tempfile.TemporaryDirectory() as temp:
            code, _, error = self.run_main([str(Path(temp) / "absent.FPK")])
            self.assertEqual(code, 1)
            self.assertIn("archive not found", error)


if __name__ == "__main__":
    unittest.main()
