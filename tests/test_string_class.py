"""Behavioural tests for the game's String class (src/core/String.cpp).

String is the text foundation under the Russian localization: wrapping, searching
and the FPK/INI name scramble run through it. The class is CRT-only, so the test
compiles the real String.cpp with a small stdin/stdout driver, the production flags
PIRATES_BUGFIX/PIRATES_MODERN, and the real _strnset/_wtoi from linux/winshim/crt.cpp.
Only narrow (char) paths are exercised; wide paths route to winshim's 16-bit-wchar
implementations in production and are out of scope. Skipped without a C++ compiler.
"""

import random
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

SHIM = r'''
#pragma once
#define __forceinline inline __attribute__((always_inline))
#define __declspec(x)
#define _alloca __builtin_alloca
typedef long long __int64;
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <cstdarg>
#include <cwctype>
#include <cwchar>
static inline int HarnessVswprintf(wchar_t* b, const wchar_t* f, va_list a){ return vswprintf(b,4096,f,a); }
static inline int HarnessSwprintf(wchar_t* b, const wchar_t* f, ...){ va_list a; va_start(a,f); int n=HarnessVswprintf(b,f,a); va_end(a); return n; }
#define vswprintf HarnessVswprintf
#define swprintf HarnessSwprintf
extern "C" char* _strnset(char* text, int c, size_t count);
extern "C" int _wtoi(const wchar_t* text);
'''

DRIVER = r'''
#include "core/String.h"
#include <cstdio>
#include <string>
#include <vector>
static int HD(int c){ if(c>='0'&&c<='9')return c-'0'; if(c>='a'&&c<='f')return c-'a'+10; if(c>='A'&&c<='F')return c-'A'+10; return -1; }
static bool HX(const std::string& l, std::string* o){ if(l.size()%2)return false; o->clear();
    for(size_t i=0;i<l.size();i+=2){int h=HD(l[i]),k=HD(l[i+1]); if(h<0||k<0)return false; o->push_back((char)(h*16+k));} return true; }
static void PH(const String& s){ for(int i=0;i<s.Length();i++) std::printf("%02x",(unsigned char)s.m_chars[i]); }
static void FormatViaV(String* s, const char* format, ...){ va_list args; va_start(args,format); s->FormatV(format,args); va_end(args); }
static std::vector<std::string> SP(const std::string& l){ std::vector<std::string> p; std::string c;
    for(char ch:l){ if(ch=='\t'){p.push_back(c);c.clear();} else c.push_back(ch);} p.push_back(c); return p; }
int main(){ std::string line; int ch;
    while(true){ line.clear(); while((ch=std::fgetc(stdin))!=EOF && ch!='\n'){ if(ch!='\r')line.push_back((char)ch);}
        if(line.empty()){ if(std::feof(stdin))break; continue; }
        std::vector<std::string> p=SP(line); const std::string& op=p[0]; std::string a,b,c;
        if(p.size()>1)HX(p[1],&a); if(p.size()>2)HX(p[2],&b); if(p.size()>3)HX(p[3],&c);
        if(op=="wrap"){ String s(a.c_str()); int n=s.WordWrap(std::stoi(p[2])); std::printf("%d\t",n); PH(s); std::printf("\n"); }
        else if(op=="find"){ String s(a.c_str()); std::printf("%d\n", s.Find(b.c_str(), p.size()>3?std::stoi(p[3]):0)); }
        else if(op=="findc"){ String s(a.c_str()); std::printf("%d\n", s.Find(b[0], p.size()>3?std::stoi(p[3]):0)); }
        else if(op=="oneof"){ String s(a.c_str()); std::printf("%d\n", s.FindOneOf(b.c_str(), p.size()>3?std::stoi(p[3]):0)); }
        else if(op=="rfind"){ String s(a.c_str()); std::printf("%d\n", s.ReverseFind(b[0], p.size()>3?std::stoi(p[3]):-1)); }
        else if(op=="count"){ String s(a.c_str()); std::printf("%d\n", s.Count(b[0], p.size()>3?std::stoi(p[3]):0)); }
        else if(op=="mid"){ String s(a.c_str()); String r=s.Mid(std::stoi(p[2]),std::stoi(p[3])); PH(r); std::printf("\n"); }
        else if(op=="left"){ String s(a.c_str()); String r=s.Left(std::stoi(p[2])); PH(r); std::printf("\n"); }
        else if(op=="right"){ String s(a.c_str()); String r=s.Right(std::stoi(p[2])); PH(r); std::printf("\n"); }
        else if(op=="crypt"){ String s(a.c_str()); s.Encrypt(); PH(s); std::printf("\t"); s.Decrypt(); PH(s); std::printf("\n"); }
        else if(op=="parseint"){ String s(a.c_str()); std::printf("%d\n", s.ParseInt(std::stoi(p[2]))); }
        else if(op=="ext"){ String s(a.c_str()); String r=s.Extension(); PH(r); std::printf("\n"); }
        else if(op=="unescape"){ String s(a.c_str()); s.Unescape(); PH(s); std::printf("\n"); }
        else if(op=="cap"){ std::printf("%d\n", String::CapacityFor(std::stoi(p[1]))); }
        else if(op=="stats"){ String s(a.c_str()); std::printf("%d %d %d %d\t", s.Length(), String::TextLength(s.m_chars), s.Capacity(), s.m_chars[s.Length()] == 0); PH(s); std::printf("\n"); }
        else if(op=="life"){ String s(a.c_str()); String copied(s); String assigned; assigned=copied; assigned+=b.c_str(); assigned.AppendChar('!'); std::printf("%d %d %d\t", assigned.Length(), assigned.Capacity(), assigned.m_chars[assigned.Length()] == 0); PH(assigned); std::printf("\n"); }
        else if(op=="clearreuse"){ String s(a.c_str()); s.Clear(); s+=b.c_str(); s=""; s+=c.c_str(); std::printf("%d %d\t", s.Length(), s.m_chars[s.Length()] == 0); PH(s); std::printf("\n"); }
        else if(op=="insert"){ String s(a.c_str()); int n=s.Insert(std::stoi(p[2]), b.c_str()); std::printf("%d\t",n); PH(s); std::printf("\n"); }
        else if(op=="del"){ String s(a.c_str()); int n=s.Delete(std::stoi(p[2]),std::stoi(p[3])); std::printf("%d\t",n); PH(s); std::printf("\n"); }
        else if(op=="erase"){ String s(a.c_str()); int n=s.EraseAll(b.c_str()); std::printf("%d\t",n); PH(s); std::printf("\n"); }
        else if(op=="collapse"){ String s(a.c_str()); int n=s.CollapseRuns((char)std::stoi(p[2])); std::printf("%d\t",n); PH(s); std::printf("\n"); }
        else if(op=="replace"){ String s(a.c_str()); int n=s.Replace(b.c_str(),c.c_str()); std::printf("%d\t",n); PH(s); std::printf("\n"); }
        else if(op=="replacec"){ String s(a.c_str()); int n=s.Replace((char)std::stoi(p[2]),(char)std::stoi(p[3])); std::printf("%d\t",n); PH(s); std::printf("\n"); }
        else if(op=="trim"){ String s(a.c_str()); s.TrimStart(" \t"); s.TrimEnd(" \t"); PH(s); std::printf("\n"); }
        else if(op=="tokenize"){ String s(a.c_str()); int pos=std::stoi(p[2]); String token=s.Tokenize(&pos,(char)std::stoi(p[3])); std::printf("%d\t",pos); PH(token); std::printf("\n"); }
        else if(op=="between"){ String s(a.c_str()); int pos=std::stoi(p[2]); String part=s.Between(&pos,(char)std::stoi(p[3]),(char)std::stoi(p[4])); std::printf("%d\t",pos); PH(part); std::printf("\n"); }
        else if(op=="format"){ String s("previous contents"); s.Format("%s|%c|%d|%u|%x|%.2f|%02d|%%", "xy", 'Z', -12, 42, 42, 1.25, 7); PH(s); std::printf("\n"); }
        else if(op=="formatv"){ String s("old"); FormatViaV(&s, "%s:%d", "value", 17); PH(s); std::printf("\n"); }
        else if(op=="initformat"){ String s; s.InitFormat("%s:%02d", "item", 7); PH(s); std::printf("\n"); }
        else if(op=="wide"){ WideString w; w.AssignNarrow("ABC"); WideString copy(w); copy += L"D"; WideString assigned; assigned=copy; std::printf("%d %d", assigned.Length(), WideString::TextLength(assigned.m_chars)); for(int i=0;i<assigned.Length();i++) std::printf(" %04x",(unsigned int)assigned.m_chars[i]); String narrow; narrow.AssignWide(assigned.m_chars); std::printf("\t"); PH(narrow); std::printf("\n"); }
        else std::printf("ERR\n");
        std::fflush(stdout);
    } return 0; }
'''


class StringClassTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(n) for n in ("c++", "g++", "clang++") if shutil.which(n)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")
        crt = (ROOT / "linux/winshim/crt.cpp").read_text(encoding="utf-8")
        strnset = re.search(r'extern "C" char\* _strnset\(.*?\n\}', crt, re.S)
        wtoi = re.search(r'extern "C" int PiratesWtoi\(.*?\n\}', crt, re.S)
        if not strnset or not wtoi:
            raise AssertionError("_strnset/PiratesWtoi not found in crt.cpp; update the extraction")
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        d = Path(cls.temp.name)
        (d / "shim.h").write_text(SHIM, encoding="utf-8")
        (d / "crt_excerpt.cpp").write_text(
            strnset.group(0) + "\n\n" + wtoi.group(0).replace("PiratesWtoi", "_wtoi") + "\n", encoding="utf-8")
        (d / "driver.cpp").write_text(DRIVER, encoding="utf-8")
        cls.exe = d / "string_harness"
        build = subprocess.run(
            [compiler, "-std=gnu++17", "-fno-rtti", "-fno-exceptions", "-w", "-O0",
             "-DPIRATES_BUGFIX", "-DPIRATES_MODERN", "-I", str(ROOT / "src"),
             "-include", str(d / "shim.h"), str(d / "driver.cpp"),
             str(ROOT / "src/core/String.cpp"), str(d / "crt_excerpt.cpp"), "-o", str(cls.exe)],
            capture_output=True, text=True, timeout=180)
        if build.returncode != 0:
            raise AssertionError("failed to compile the String harness:\n" + build.stderr)

    def run_ops(self, lines):
        data = ("\n".join(lines) + "\n").encode("utf-8")
        r = subprocess.run([str(self.exe)], input=data, capture_output=True, timeout=60)
        self.assertEqual(r.returncode, 0, r.stderr.decode("utf-8", "replace"))
        return r.stdout.decode("ascii").split("\n")[:-1]

    def op(self, line):
        return self.run_ops([line])[0]

    @staticmethod
    def hx(b):
        return b.hex()

    def test_encrypt_matches_fpk_scramble_and_round_trips(self):
        # The FPK/INI name scramble: each byte +1, 0xFF wraps to 1 (skips the terminator).
        corpus = [bytes([b]) for b in range(1, 256)]
        corpus += ["Привет", "яЯ", "CityNames_ENU.txt", "a" * 300]
        corpus = [s.encode("cp1251") if isinstance(s, str) else s for s in corpus]
        lines = ["crypt\t" + self.hx(s) for s in corpus]
        for raw, out in zip(corpus, self.run_ops(lines)):
            enc, dec = out.split("\t")
            expected = bytes(1 if b == 0xFF else b + 1 for b in raw)
            self.assertEqual(bytes.fromhex(enc), expected, raw)
            self.assertEqual(bytes.fromhex(dec), raw, raw)

    def test_word_wrap_invariant_and_basics(self):
        self.assertEqual(self.op("wrap\t\t0"), "0\t")            # empty -> 0 lines
        rng = random.Random(56)
        words = ["aa", "bbbb", "c", "dddddd", "ee", "fff", "ggggg"]
        for _ in range(60):
            text = " ".join(rng.choice(words) for _ in range(rng.randint(1, 12)))
            text = text.replace(" ", rng.choice([" ", "  ", "\t"]))
            width = rng.randint(1, 12)
            out = self.op("wrap\t" + self.hx(text.encode("cp1251")) + "\t" + str(width))
            n, hexed = out.split("\t")
            result = bytes.fromhex(hexed)
            norm = re.sub(" +", " ", text.replace("\t", " ").strip(" "))
            # Breaks only replace spaces; the non-space content is preserved in order.
            self.assertEqual(result.replace(b"\n", b" "), norm.replace("\n", " ").encode("cp1251"))
            self.assertEqual(int(n), result.count(b"\n") + 1 if result else 0)

    def test_word_wrap_russian(self):
        out = self.op("wrap\t" + self.hx("Привет мир".encode("cp1251")) + "\t8")
        n, hexed = out.split("\t")
        self.assertEqual(int(n), 2)
        self.assertEqual(bytes.fromhex(hexed), "Привет\nмир".encode("cp1251"))

    def test_mid_left_right_clamp(self):
        s = self.hx(b"abcdef")
        self.assertEqual(self.op(f"mid\t{s}\t2\t3"), b"cde".hex())
        self.assertEqual(self.op(f"mid\t{s}\t-5\t3"), b"abc".hex())
        self.assertEqual(self.op(f"mid\t{s}\t4\t99"), b"ef".hex())
        self.assertEqual(self.op(f"mid\t{s}\t99\t3"), b"".hex())
        self.assertEqual(self.op(f"left\t{s}\t3"), b"abc".hex())
        self.assertEqual(self.op(f"right\t{s}\t3"), b"def".hex())

    def test_find_family_and_reverse_find_bound(self):
        s = self.hx(b"abcabc")
        self.assertEqual(self.op(f"find\t{s}\t{self.hx(b'bc')}\t0"), "1")
        self.assertEqual(self.op(f"find\t{s}\t{self.hx(b'bc')}\t2"), "4")
        self.assertEqual(self.op(f"find\t{s}\t{self.hx(b'zz')}\t0"), "-1")
        self.assertEqual(self.op(f"oneof\t{s}\t{self.hx(b'cb')}\t0"), "1")
        self.assertEqual(self.op(f"count\t{s}\t{self.hx(b'a')}\t0"), "2")
        # ReverseFind's default bound is exclusive: the last character is not searched.
        self.assertEqual(self.op(f"rfind\t{self.hx(b'cat')}\t{self.hx(b't')}"), "-1")
        self.assertEqual(self.op(f"rfind\t{self.hx(b'abcabc')}\t{self.hx(b'a')}\t5"), "3")

    def test_parse_int(self):
        self.assertEqual(self.op(f"parseint\t{self.hx(b'42')}\t10"), "42")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'-10')}\t10"), "-10")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'+42')}\t10"), "42")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'ff')}\t16"), "255")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'')}\t10"), "0")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'10')}\t1"), "0")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'10')}\t37"), "0")

    def test_extension(self):
        self.assertEqual(self.op(f"ext\t{self.hx(b'dir/file.txt')}"), b".txt".hex())
        self.assertEqual(self.op(f"ext\t{self.hx(b'dir\\file.txt')}"), b".txt".hex())
        self.assertEqual(self.op(f"ext\t{self.hx(b'dir.txt\\file')}"), b"".hex())
        self.assertEqual(self.op(f"ext\t{self.hx(b'file')}"), b"".hex())

    def test_unescape(self):
        self.assertEqual(self.op(f"unescape\t{self.hx(b'a\\nb')}"), b"a\nb".hex())
        self.assertEqual(self.op(f"unescape\t{self.hx(b'\\x41')}"), b"A".hex())
        self.assertEqual(self.op(f"unescape\t{self.hx(b'\\101')}"), b"A".hex())
        self.assertEqual(self.op(f"unescape\t{self.hx(b'\\q')}"), b"\\q".hex())

    def test_capacity_for_blocks(self):
        # Whole 32-byte blocks, less the terminator.
        for length in (0, 1, 30, 31, 32, 100):
            expected = ((((length + 1) + 31) & ~31)) - 1
            self.assertEqual(self.op(f"cap\t{length}"), str(expected))


    def test_legacy_utf8_lengths_search_and_slices_are_byte_based(self):
        samples = {
            "AéB": (4, 3, "c3a9", "c3"),
            "AЯB": (4, 3, "d0af", "d0"),
            "A€B": (5, 4, "e282ac", "e2"),
            "A中B": (5, 4, "e4b8ad", "e4"),
            "A🦜B": (6, 5, "f09fa69c", "f0"),
        }
        for value, (length, b_position, character, first_byte) in samples.items():
            raw = value.encode("utf-8")
            with self.subTest(value=value):
                stats = self.op("stats\t" + self.hx(raw)).split("\t")
                self.assertEqual(stats[0].split()[:2], [str(length), str(length)])
                self.assertEqual(stats[0].split()[-1], "1")
                self.assertEqual(bytes.fromhex(stats[1]), raw)
                self.assertEqual(self.op("find\t" + self.hx(raw) + "\t" + self.hx(b"B")), str(b_position))
                self.assertEqual(self.op("mid\t" + self.hx(raw) + "\t1\t" + str(len(character)//2)), character)
                self.assertEqual(self.op("mid\t" + self.hx(raw) + "\t1\t1"), first_byte)
                self.assertEqual(self.op("count\t" + self.hx(raw) + "\t" + self.hx(raw[1:2]) + "\t0"), "1")

    def test_copy_assignment_append_clear_and_capacity_contracts(self):
        short = self.op("life\t" + self.hx(b"base") + "\t" + self.hx(b"-tail"))
        length, capacity, terminated = short.split("\t")[0].split()
        self.assertEqual((int(length), int(capacity) >= int(length), terminated), (10, True, "1"))
        self.assertEqual(bytes.fromhex(short.split("\t")[1]), b"base-tail!")
        long_text = b"x" * 140
        output = self.op("life\t" + self.hx(long_text) + "\t" + self.hx(b"z"))
        fields, raw = output.split("\t")
        length, capacity, terminated = fields.split()
        self.assertEqual(int(length), 142)
        self.assertGreaterEqual(int(capacity), 142)
        self.assertEqual(terminated, "1")
        self.assertEqual(bytes.fromhex(raw), long_text + b"z!")
        self.assertEqual(
            self.op("clearreuse\t" + self.hx(b"old") + "\t" + self.hx(b"intermediate") + "\t" + self.hx(b"new")),
            "3 1\t" + b"new".hex(),
        )

    def test_editing_operations_and_boundary_indices(self):
        source = self.hx(b"abcd")
        self.assertEqual(self.op(f"insert\t{source}\t-9\t{self.hx(b'X')}"), "5\t" + b"Xabcd".hex())
        self.assertEqual(self.op(f"insert\t{source}\t2\t{self.hx(b'XY')}"), "6\t" + b"abXYcd".hex())
        self.assertEqual(self.op(f"insert\t{source}\t99\t{self.hx(b'!')}"), "5\t" + b"abcd!".hex())
        for index, count, expected in ((-3, 2, b"cd"), (0, 0, b"abcd"), (2, 2, b"ab"), (4, 8, b"abcd"), (8, 1, b"abcd")):
            with self.subTest(index=index, count=count):
                result = self.op(f"del\t{source}\t{index}\t{count}")
                self.assertEqual(result, str(len(expected)) + "\t" + expected.hex())
        self.assertEqual(self.op(f"erase\t{self.hx(b'one two two three')}\t{self.hx(b'two ')}"), "9\t" + b"one three".hex())
        self.assertEqual(self.op(f"collapse\t{self.hx(b'////a///b//')}\t47"), "6\t" + b"/a/b/".hex())
        self.assertEqual(self.op(f"replace\t{self.hx(b'cat cat')}\t{self.hx(b'cat')}\t{self.hx(b'dog')}"), "2\t" + b"dog dog".hex())
        self.assertEqual(self.op(f"replacec\t{self.hx(b'banana')}\t97\t111"), "3\t" + b"bonono".hex())
        self.assertEqual(self.op(f"trim\t{self.hx(b' \\t value \\t ')}"), b"value".hex())

    def test_tokenize_and_between_positions(self):
        text = self.hx(b"a,,b,")
        self.assertEqual(self.op(f"tokenize\t{text}\t0\t44"), "2\t" + b"a".hex())
        self.assertEqual(self.op(f"tokenize\t{text}\t2\t44"), "3\t" + b"".hex())
        self.assertEqual(self.op(f"tokenize\t{text}\t3\t44"), "5\t" + b"b".hex())
        self.assertEqual(self.op(f"tokenize\t{text}\t5\t44"), "-1\t" + b"".hex())
        self.assertEqual(self.op(f"between\t{self.hx(b'x<a>y<b>z')}\t0\t60\t62"), "4\t" + b"a".hex())
        self.assertEqual(self.op(f"between\t{self.hx(b'x<a>y<b>z')}\t4\t60\t62"), "8\t" + b"b".hex())

    def test_word_wrap_preserves_non_whitespace_bytes(self):
        samples = [
            (b"", 4, b""),
            (b"unbrokenword", 4, b"unbrokenword"),
            (b"one two three", 7, b"one\ntwo\nthree"),
            (b"  one\t\t two  ", 20, b"one two"),
            (b"one\n\nthree", 20, b"one\n\nthree"),
            ("Привет мир".encode("cp1251"), 8, "Привет\nмир".encode("cp1251")),
        ]
        for raw, width, expected in samples:
            with self.subTest(raw=raw, width=width):
                out = self.op("wrap\t" + self.hx(raw) + "\t" + str(width)).split("\t")
                self.assertEqual(bytes.fromhex(out[1]), expected)
        for text in ("café", "Привет", "€", "中文", "🦜", "e\u0301", "Hello, мир! 中文"):
            raw = text.encode("utf-8")
            out = self.op("wrap\t" + self.hx(raw) + "\t4").split("\t")
            wrapped = bytes.fromhex(out[1])
            self.assertEqual(wrapped.replace(b"\n", b""), raw)

    def test_format_formatv_and_initformat(self):
        self.assertEqual(bytes.fromhex(self.op("format")), b"xy|Z|-12|42|2a|1.25|07|%")
        self.assertEqual(bytes.fromhex(self.op("formatv")), b"value:17")
        self.assertEqual(bytes.fromhex(self.op("initformat")), b"item:07")

    def test_wide_string_ascii_round_trip_and_copy(self):
        output = self.op("wide").split("\t")
        self.assertEqual(output[0], "4 4 0041 0042 0043 0044")
        self.assertEqual(bytes.fromhex(output[1]), b"ABCD")

    def test_invalid_utf8_and_high_bytes_are_opaque_during_copy_and_concat(self):
        invalid = bytes.fromhex("c0af80e282")
        output = self.op("life\t" + self.hx(invalid) + "\t" + self.hx(bytes([0xFF])))
        raw = bytes.fromhex(output.split("\t")[1])
        self.assertEqual(raw, invalid + bytes([0xFF]) + b"!")


if __name__ == "__main__":
    unittest.main()
