// Production-linked UTF-8 name lifecycle harness.
// Real lifecycle/game/save/name-table implementations are linked from src/.
// Only file/asset, formatter UI, renderer/audio and SDL boundaries are stubbed.
#include "core/FileStream.h"
#include "core/Remarks.h"
#include "core/TextFile.h"
#include "core/TextFormat.h"
#include "core/Utf8NamesCodec.h"
#include "core/Utf8TextFile.h"
#include "game/Challenge.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "game/NameTables.h"
#include "game/P64XSaveExtension.h"
#include "game/SaveGame.h"
#include "game/ShipSpawn.h"
#include "game/Utf8Names.h"
#include "platform/CrashHandler.h"
#include "platform/SdlHost.h"
#include "render/Wake.h"
#include "ui/MessageBox.h"

#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

namespace LifecycleTest {
extern std::vector<std::uint8_t> disk;
extern std::size_t filePosition;
extern bool fileExists;
extern std::string cityVersion;

using Names = Utf8NamesCodec::Names;

struct Tag4 {
    std::size_t extension = 0;
    std::size_t payload = 0;
    std::size_t size = 0;
};

void Require(bool ok, const char* message);
std::string Fixture(const char* path);
Names MakeNames(const std::string& prefix);
bool EqualNames(const Names& a, const Names& b);
std::uint32_t ReadU32(const std::vector<std::uint8_t>& bytes, std::size_t at);
Tag4 FindTag4(const std::vector<std::uint8_t>& bytes);
std::vector<std::uint8_t> Tag4Payload(const std::vector<std::uint8_t>& bytes);
void SetRecord(NameRecord& record, const std::string& text, int gender, int plural);
void SetLegacyMirrors();
void InstallNames(const Names& names);
void PrepareFleet();
void PrepareSaveWorld();
void RequireNamesEqual(const Names& actual, const Names& expected, const char* context);
void ReconcileWithDiagnostics(const char* context);
} // namespace LifecycleTest
