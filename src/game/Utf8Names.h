#pragma once

#include "core/Utf8NamesCodec.h"

#include <string>

bool ResetUtf8NamesFromLegacy();
bool EnsureUtf8NamesInitialized();
bool ReconcileUtf8NamesWithLegacy();

const Utf8NamesCodec::Names& GetUtf8Names();
bool SetUtf8Names(const Utf8NamesCodec::Names& names);

bool SyncUtf8PlayerNameFromLegacy();
bool SyncUtf8PlayerShipNameFromLegacy(int index);
// Update the UTF-8 store first, then its byte-oriented compatibility mirror and snapshot.
bool SetUtf8PlayerName(const std::string& name, const std::string& legacyName);

std::string GetUtf8PlayerShipName(int index);
bool SetUtf8PlayerShipName(int index, const std::string& name);
bool SetUtf8PlayerShipName(int index, const std::string& name, const std::string& legacyName);
bool MoveUtf8PlayerShipName(int fromIndex, int toIndex);
