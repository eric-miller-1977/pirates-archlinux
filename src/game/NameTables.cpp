#include "game/NameTables.h"

#include <string.h>
#include <wchar.h>

#include "core/AssetIndex.h"
#include "core/String.h"
#include "core/TextFile.h"
#include "core/TextFormat.h"
#ifdef PIRATES_BUGFIX
#include "core/Remarks.h"
#endif
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "game/ShipSpawn.h"
#ifdef PIRATES_MODERN
#include "game/Utf8Names.h"
#endif

enum {
    SHIP_NAME_CLASSES = 3,  // merchant ships, warships, pirates
    SHIP_NAMES_PER_LIST = 64,
    LOCATION_NAME_NATIONS = NAT_Jesuit + 1,
    LOCATION_NAMES_PER_NATION = 20,
    PIRATE_NATIONS = NAT_Dutch + 1,
    PIRATE_NAMES_PER_NATION = 16,
};

#define NAME_COUNT(names) (sizeof(names) / sizeof((names)[0]))

// Builds "<base><language suffix>.txt", the name of a text file in the language pack.
static __forceinline void MakeNameFilePath(String& path, const char* baseName)
{
    String suffix = g_textFormatter.GetLanguageCode();
    path = baseName + suffix + ".txt";
}

#ifdef PIRATES_BUGFIX
static __forceinline bool OpenNameTextFile(TextFileStream& file, const String& path)
{
    if (file.OpenText(path.m_chars, FM_Read, FF_None, 0) != FR_Ok) {
        OutputDebugStringF("Failed to open name table '%s'.", path.m_chars);
        return false;
    }
    return true;
}
#endif

// One line, without leading and trailing white space; a UTF-16 file's lines are converted to the code page.
static __forceinline void ReadNameLine(TextFileStream& file, String& line)
{
    if (file.m_bWide == 1) {
        WideString wideLine;
        file.ReadLineWide(&wideLine);
        if (wideLine.m_chars != NULL) {
            int length = wcslen(wideLine.m_chars);
            if (length >= 0) {
                WideString wideCopy(wideLine.m_chars, length);
                String converted;
                converted.Format("%S", wideCopy.m_chars);
                line.Assign(converted.m_chars, converted.Length());
            }
        }
    } else {
        file.ReadLine(&line);
    }
    line.TrimStart();
    line.TrimEnd();
}

// The name lists in PirateNames: lines up to the next list fill names[0], names[stride], ... until count names are
// read or the file ends. Headers and comments are skipped, not counted.
static __forceinline void ReadPirateNameList(TextFileStream& file, String& line, NameRecord* names, size_t count,
                                              int stride)
{
    NameRecord* end = names + count * stride;
    for (NameRecord* name = names; !file.AtEnd() && name < end;) {
        ReadNameLine(file, line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != ';' && first != '#') {
            String* text = &name->text;
            name += stride;
            *text = line.m_chars;
        }
    }
}

void LoadCityLocations()
{
    AssetStream file;
    file.AssetStream::Open("cityloc.dta", FM_Read, FF_None, 0x8000);
    if (file.m_entry == NULL) {
        file.FileStream::Read(g_cityLocations, sizeof(g_cityLocations));
    } else {
        file.m_archive->ReadEntry(sizeof(g_cityLocations), file.m_entry, g_cityLocations);
    }
}

void LoadCityNames()
{
    String line;
    TextFileStream file;
    MakeNameFilePath(line, "CityNames");
#ifdef PIRATES_BUGFIX
    if (!OpenNameTextFile(file, line)) {
        return;
    }
#else
    file.OpenText(line.m_chars, FM_Read, FF_None, 0);
#endif
    NameRecord* name = g_cityNames;
    while (!file.AtEnd()) {
        ReadNameLine(file, line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != '#' && first != ';') {
            ParseNameRecord(&line, name);
            name++;
        }
    }
    file.Close();
}

void LoadShipNames()
{
    TextFileStream file;
    String line;
    int shipClass = -1;
    int index = 0;
    MakeNameFilePath(line, "ShipNames");
#ifdef PIRATES_BUGFIX
    if (!OpenNameTextFile(file, line)) {
        return;
    }
#else
    file.OpenText(line.m_chars, FM_Read, FF_None, 0);
#endif
    // The lists are in nation order, SHIP_NAME_CLASSES lists per nation, each opened by a '#' header.
    int nationList = 0;
    do {
        ReadNameLine(file, line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != ';') {
            if (first == '#') {
                if (++shipClass >= SHIP_NAME_CLASSES) {
                    shipClass = 0;
                    nationList += SHIP_NAME_CLASSES;
                }
                index = 0;
            } else {
                ParseNameRecord(&line, &g_shipNames[(nationList + shipClass) * SHIP_NAMES_PER_LIST + index]);
                index++;
            }
        }
#ifdef PIRATES_BUGFIX
    // A file with fewer lists than nations would be read past its end for ever.
    } while (nationList <= NAT_Pirate * SHIP_NAME_CLASSES && !file.AtEnd());
#else
    } while (nationList <= NAT_Pirate * SHIP_NAME_CLASSES);
#endif
    file.Close();
}

void NamePlayerShipsRevenge()
{
    g_textFormatter.SetText("Revenge");
    for (int i = 0; i < FLEET_SIZE; i++) {
        g_playerShipNames[i].text = g_strBuffer;
#ifdef PIRATES_MODERN
        SyncUtf8PlayerShipNameFromLegacy(i);
#endif
    }
}

void LoadLocationNames()
{
    TextFileStream file;
    String line;
    int index = 0;
    MakeNameFilePath(line, "Location_Names");
#ifdef PIRATES_BUGFIX
    memset(g_locationNamesUsed, 0, sizeof(g_locationNamesUsed));
    if (!OpenNameTextFile(file, line)) {
        return;
    }
#else
    file.OpenText(line.m_chars, FM_Read, FF_None, 0);
#endif
    // One list per nation, each opened by a '#' header.
    int list = -LOCATION_NAMES_PER_NATION;
    do {
        ReadNameLine(file, line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != ';') {
            if (first == '#') {
                list += LOCATION_NAMES_PER_NATION;
                index = 0;
            } else {
                ParseNameRecord(&line, &g_locationNames[list + index]);
                index++;
            }
        }
#ifdef PIRATES_BUGFIX
    // A file with fewer lists than nations would be read past its end for ever.
    } while (list <= NAT_Jesuit * LOCATION_NAMES_PER_NATION && !file.AtEnd());
#else
    } while (list <= NAT_Jesuit * LOCATION_NAMES_PER_NATION);
#endif
    file.Close();
#ifndef PIRATES_BUGFIX
    memset(g_locationNamesUsed, 0, sizeof(g_locationNamesUsed));
#endif
}

void LoadPirateNames()
{
    TextFileStream file;
    String line;
    MakeNameFilePath(line, "PirateNames");
#ifdef PIRATES_BUGFIX
    if (!OpenNameTextFile(file, line)) {
        return;
    }
#else
    file.OpenText(line.m_chars, FM_Read, FF_None, 0);
#endif
    ReadPirateNameList(file, line, g_topPirateNames, NAME_COUNT(g_topPirateNames), 1);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_Spanish], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_English], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_French], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_Dutch], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, g_evilNames, NAME_COUNT(g_evilNames), 1);
    ReadPirateNameList(file, line, g_criminalNames, NAME_COUNT(g_criminalNames), 1);
    file.Close();
}
