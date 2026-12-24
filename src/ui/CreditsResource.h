#pragma once

#include <string.h>

// The Russian loose-file overlay deliberately retains the original _ENU resource suffix.
// Modern builds use UTF-8; matching builds use the generated CP1251 companion.
// Other language codes continue to use their original game assets.
inline const char* GetRussianCreditsResourcePath(bool isRussian, const char* languageCode) {
    if (!isRussian || languageCode == NULL || strcmp(languageCode, "_ENU") != 0) {
        return NULL;
    }
#ifdef PIRATES_MODERN
    return "Credits_ENU.txt";
#else
    return "Credits_CP1251_ENU.txt";
#endif
}
