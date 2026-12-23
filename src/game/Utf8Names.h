#pragma once

#include "core/Utf8NamesCodec.h"

bool ResetUtf8NamesFromLegacy();
bool EnsureUtf8NamesInitialized();
const Utf8NamesCodec::Names& GetUtf8Names();
bool SetUtf8Names(const Utf8NamesCodec::Names& names);
bool SyncUtf8PlayerNameFromLegacy();
bool SyncUtf8PlayerShipNameFromLegacy(int index);
