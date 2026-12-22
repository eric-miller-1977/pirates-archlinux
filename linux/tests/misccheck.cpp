// Characterization tests for the winshim's shell, registry, COM, version-resource and RIFF contracts
// (linux/winshim/misc.cpp). The fixture uses SDL's IO stream API but does not initialize SDL video or audio.
#include <windows.h>
#include <mmsystem.h>
#include <objbase.h>
#include <oleauto.h>
#include <shellapi.h>
#include <shlobj.h>
#include <winver.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>

#include "../winshim/winshim.h"

// Use the C library's own fopen for fixtures; the game's calls go through the shim.
#undef fopen

static int s_failures;

static void Check(bool ok, const char* what) {
    printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    s_failures += !ok;
}

static void AppendU32(std::string& out, unsigned value) {
    out += (char)(value & 0xff);
    out += (char)((value >> 8) & 0xff);
    out += (char)((value >> 16) & 0xff);
    out += (char)((value >> 24) & 0xff);
}

static bool DirExists(const std::string& path) {
    struct stat info;
    return stat(path.c_str(), &info) == 0 && S_ISDIR(info.st_mode);
}

static bool WriteBytes(const std::string& path, const std::string& bytes) {
    FILE* file = fopen(path.c_str(), "wb");
    if (file == NULL) {
        return false;
    }
    bool ok = fwrite(bytes.data(), 1, bytes.size(), file) == bytes.size();
    return fclose(file) == 0 && ok;
}

static void RemoveTree(const std::string& root, const std::string& docsOverride, const std::string& xdg,
                       const std::string& riffPath) {
    if (!riffPath.empty()) {
        unlink(riffPath.c_str());
    }
    if (!xdg.empty()) {
        rmdir((xdg + "/pirates64/Documents").c_str());
        rmdir((xdg + "/pirates64").c_str());
        rmdir(xdg.c_str());
    }
    if (!docsOverride.empty()) {
        rmdir(docsOverride.c_str());
    }
    rmdir(root.c_str());
}

int main() {
    char templ[] = "/tmp/pirates_misccheck_XXXXXX";
    char* temp = mkdtemp(templ);
    if (temp == NULL) {
        perror("mkdtemp");
        return 1;
    }
    const std::string root = temp;
    const std::string docsOverride = root + "/saves";
    const std::string xdg = root + "/xdg";
    const std::string riffPath = root + "/music.wav";

    // ---- The save folder: Documents-only and created even though the caller passes fCreate=false.
    setenv("PIRATES64_DOCUMENTS", docsOverride.c_str(), 1);
    char folder[MAX_PATH] = {};
    Check(SHGetSpecialFolderPathA(NULL, folder, 0, FALSE) &&
              strcmp(folder, WindowsPath(docsOverride).c_str()) == 0 && DirExists(docsOverride),
          "PIRATES64_DOCUMENTS names the save folder, creates it, and returns a Windows path");
    unsetenv("PIRATES64_DOCUMENTS");

    setenv("XDG_DATA_HOME", xdg.c_str(), 1);
    Check(SHGetSpecialFolderPathA(NULL, folder, 0, FALSE) &&
              strcmp(folder, WindowsPath(xdg + "/pirates64/Documents").c_str()) == 0 &&
              DirExists(xdg + "/pirates64/Documents"),
          "without the override the save folder is $XDG_DATA_HOME/pirates64/Documents");
    unsetenv("XDG_DATA_HOME");

    // ---- The registry is a deliberate no-op: the game reads it for the browser and the save-file type.
    HKEY key = NULL;
    Check(RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software", 0, KEY_READ, &key) == ERROR_FILE_NOT_FOUND,
          "RegOpenKeyExA reports that a key is absent");
    Check(RegCreateKeyExA(HKEY_CURRENT_USER, "Software", 0, NULL, 0, KEY_WRITE, NULL, &key, NULL) ==
              ERROR_ACCESS_DENIED,
          "RegCreateKeyExA refuses to create a key");
    Check(RegQueryValueExA(NULL, "value", NULL, NULL, NULL, NULL) == ERROR_FILE_NOT_FOUND,
          "RegQueryValueExA reports that a value is absent");
    Check(RegSetValueExA(NULL, "value", 0, REG_SZ, NULL, 0) == ERROR_ACCESS_DENIED,
          "RegSetValueExA refuses to write");
    Check(RegCloseKey(NULL) == ERROR_SUCCESS, "RegCloseKey succeeds for the no-op registry");

    // ---- COM: initialization succeeds, but no COM classes are registered.
    Check(CoInitialize(NULL) == S_OK, "CoInitialize succeeds");
    LPVOID object = (LPVOID)1;
    const GUID anyClsid = {0x12345678, 0x1234, 0x1234, {0, 0, 0, 0, 0, 0, 0, 0}};
    const GUID anyIid = {0x87654321, 0x4321, 0x4321, {0, 0, 0, 0, 0, 0, 0, 0}};
    Check(CoCreateInstance(anyClsid, NULL, CLSCTX_INPROC_SERVER, anyIid, &object) == REGDB_E_CLASSNOTREG &&
              object == NULL,
          "CoCreateInstance reports no class and clears the output object");

    GUID a = {}, b = {};
    Check(CoCreateGuid(&a) == S_OK && CoCreateGuid(&b) == S_OK && memcmp(&a, &b, sizeof(a)) != 0,
          "CoCreateGuid produces distinct ids");

    VARIANT variant;
    memset(&variant, 0xff, sizeof(variant));
    VariantInit(&variant);
    Check(variant.vt == VT_EMPTY, "VariantInit empties the variant");
    variant.vt = VT_I4;
    variant.lVal = 42;
    Check(VariantClear(&variant) == S_OK && variant.vt == VT_EMPTY,
          "VariantClear empties the variant");

    struct BstrFixture {
        UINT byteLength;
        WCHAR chars[4];
    } bstr = {3 * sizeof(WCHAR), {L'a', L'b', L'c', 0}};
    Check(SysStringLen(bstr.chars) == 3 && SysStringLen(NULL) == 0,
          "SysStringLen reads the byte-length prefix and treats NULL as empty");
    CoUninitialize();

    // ---- The shell opener is restricted to web pages. Do not exercise the HTTP path: it opens a desktop browser.
    Check((INT_PTR)ShellExecuteA(NULL, "open", "notepad.exe", NULL, NULL, 0) == ERROR_FILE_NOT_FOUND,
          "ShellExecuteA refuses a non-web target");
    SHChangeNotify(SHCNE_ALLEVENTS, SHCNF_IDLIST, NULL, NULL);

    // ---- The build's version resource is backed by the generated build version, not an on-disk executable.
    DWORD handle = 99;
    DWORD size = GetFileVersionInfoSizeA("pirates64.exe", &handle);
    Check(size >= sizeof(VS_FIXEDFILEINFO) && handle == 0, "GetFileVersionInfoSizeA sizes the version block");
    if (size >= sizeof(VS_FIXEDFILEINFO)) {
        std::string version(size, '\0');
        const bool loaded = GetFileVersionInfoA("pirates64.exe", 0, size, &version[0]) != FALSE;
        Check(loaded, "GetFileVersionInfoA fills the version block");
        Check(!GetFileVersionInfoA("pirates64.exe", 0, 1, &version[0]),
              "GetFileVersionInfoA refuses a short buffer");

        if (loaded) {
            LPVOID value = NULL;
            UINT length = 0;
            Check(VerQueryValueA(version.data(), "\\", &value, &length) &&
                      length == sizeof(VS_FIXEDFILEINFO) &&
                      ((VS_FIXEDFILEINFO*)value)->dwSignature == 0xfeef04bd,
                  "the fixed version block carries the Windows signature");
            Check(VerQueryValueA(version.data(), "\\VarFileInfo\\Translation", &value, &length) &&
                      length == 2 * sizeof(WORD) &&
                      ((WORD*)value)[0] == 0x0409 && ((WORD*)value)[1] == 1252,
                  "the version translation is US English, CP1252");
            Check(VerQueryValueA(version.data(), "\\StringFileInfo\\040904E4\\FileVersion", &value, &length) &&
                      length > 1,
                  "the FileVersion string is present for the advertised translation");
            Check(!VerQueryValueA(version.data(), "\\StringFileInfo\\040904E4\\ProductName", &value, &length),
                  "an unsupported version string is not found");
        }
    }

    // ---- The RIFF reader: a WAVE with an odd-sized chunk before the data chunk.
    std::string riff;
    riff += "RIFF";
    AppendU32(riff, 52);  // bytes after this field
    riff += "WAVE";       // form type; the RIFF data starts at offset 8
    riff += "fmt ";
    AppendU32(riff, 16);
    riff += std::string(16, 'F');  // 12..35
    riff += "odd ";
    AppendU32(riff, 3);
    riff += "abc";
    riff += '\0';  // 36..47, word-padded
    riff += "data";
    AppendU32(riff, 4);
    riff += "WXYZ";  // 48..59
    Check(riff.size() == 60 && WriteBytes(riffPath, riff), "create the RIFF fixture");

    Check(mmioStringToFOURCCA("wave", MMIO_TOUPPER) == mmioStringToFOURCCA("WAVE", 0),
          "mmioStringToFOURCCA upper-cases when requested");
    Check(mmioStringToFOURCCA("ab", 0) == mmioFOURCC('a', 'b', ' ', ' '),
          "mmioStringToFOURCCA space-pads short names");

    HMMIO mmio = mmioOpenA((LPSTR)riffPath.c_str(), NULL, MMIO_READ);
    Check(mmio != NULL, "mmioOpenA opens the RIFF file");
    if (mmio != NULL) {
        MMCKINFO form = {};
        form.fccType = mmioStringToFOURCCA("WAVE", 0);
        const MMRESULT foundForm = mmioDescend(mmio, &form, NULL, MMIO_FINDRIFF);
        Check(foundForm == 0 && form.ckid == FOURCC_RIFF && form.cksize == 52 && form.dwDataOffset == 8,
              "mmioDescend finds the RIFF form");

        if (foundForm == 0) {
            MMCKINFO fmt = {};
            fmt.ckid = mmioStringToFOURCCA("fmt ", 0);
            const MMRESULT foundFmt = mmioDescend(mmio, &fmt, &form, MMIO_FINDCHUNK);
            Check(foundFmt == 0 && fmt.cksize == 16 && fmt.dwDataOffset == 20,
                  "mmioDescend finds the first chunk within the RIFF form");

            if (foundFmt == 0) {
                char data[16] = {};
                Check(mmioSeek(mmio, (LONG)fmt.dwDataOffset, SEEK_SET) == 20 &&
                          mmioRead(mmio, data, 16) == 16 &&
                          memcmp(data, std::string(16, 'F').data(), 16) == 0,
                      "mmioSeek/mmioRead read the chunk data");
            }

            // Start at the first child: locating "data" must skip "fmt " and the odd-sized, word-padded "odd ".
            mmioSeek(mmio, 12, SEEK_SET);
            MMCKINFO wave = {};
            wave.ckid = mmioStringToFOURCCA("data", 0);
            const MMRESULT foundData = mmioDescend(mmio, &wave, &form, MMIO_FINDCHUNK);
            Check(foundData == 0 && wave.cksize == 4 && wave.dwDataOffset == 56,
                  "mmioDescend skips chunks using the RIFF word pad");

            if (foundData == 0) {
                char data[4] = {};
                Check(mmioSeek(mmio, (LONG)wave.dwDataOffset, SEEK_SET) == 56 &&
                          mmioRead(mmio, data, 4) == 4 && memcmp(data, "WXYZ", 4) == 0,
                      "the skipped-to data chunk can be read");
            }

            mmioSeek(mmio, 12, SEEK_SET);
            MMCKINFO missing = {};
            missing.ckid = mmioStringToFOURCCA("nope", 0);
            Check(mmioDescend(mmio, &missing, &form, MMIO_FINDCHUNK) == MMIOERR_CHUNKNOTFOUND,
                  "chunk search stops at the RIFF form's parent boundary");
        }
        Check(mmioClose(mmio, 0) == 0, "mmioClose closes the RIFF file");
    }

    RemoveTree(root, docsOverride, xdg, riffPath);
    return s_failures != 0;
}
