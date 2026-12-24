# Production-linked UTF-8 name lifecycle test report

**Repository:** `knightofflamingsword-beep/pirates-archlinux`  
**Baseline:** `963d2ded1182cd4b2c9c94dad8fd938c42051680`  
**Harness:** `linux/tests/utf8_name_lifecycle.cpp`, `utf8_name_lifecycle_support.{h,cpp}`, `utf8_name_lifecycle_stubs.cpp`  
**CTest:** seven independent `game.utf8_name_lifecycle.*` cases

## Scope and implementation boundary

The harness compiles and calls the production implementations of:

- `src/game/Utf8Names.cpp`
- `src/game/Utf8NamesStore.cpp`
- `src/game/GameState.cpp`
- `src/game/NameTables.cpp`
- `src/game/SaveGame.cpp`
- `src/game/P64XSaveExtension.cpp`
- `src/core/Utf8NamesCodec.cpp`

It additionally compiles production `String.cpp`, `Utf8.cpp`, `Utf8Text.cpp`, and `ShipSpawn.cpp`, which are required by the retained production code paths.

The following boundaries are substituted:

- `FileStream` and `AssetStream` bytes are supplied by deterministic in-memory streams.
- `ReadUtf8TextAssetWithDiagnostics` supplies valid test resource bytes. Production UTF-8 validation, name-table text conversion, structural validation, record publication, and UTF-8 store synchronization remain active.
- `TextFileStream` I/O is stubbed; tested Modern Russian name-table paths use the UTF-8 asset reader instead of the legacy text-file fallback.
- The formatter's UI/description text presentation is stubbed. The save header still goes through production `SaveGame` and `LoadSavedGame`; the stub only supplies a predictable description containing the legacy player-name token.
- Renderer, audio, SDL cursor, watchdog and debug-output edges are stubbed.

No production gameplay, name-store, name-table parsing/publication, fleet mutation, save/load, P64X, or codec implementation is copied into the harness. No production source, P64X schema, or save layout is changed.

## Executed production scenarios

| Scenario | Production functions actually called | Assertions |
|---|---|---|
| QuickStart name initialization | `LoadShipNames`, `LoadCityNames`, `LoadLocationNames`, `LoadPirateNames`, `NamePlayerShipsRevenge` | Reads the UTF-8 store directly after the production call, without invoking `EnsureUtf8NamesInitialized` from the test. All 128 city slots match the published legacy table; all 8 player ship names become `Revenge`. |
| Signup initialization and pre-save reconciliation (R3) | `ResetUtf8NamesFromLegacy`, `LoadCityNames`, `SaveGame`, `PrepareUtf8NamesForSave`, `ReconcileUtf8NamesWithLegacy` | Loads the new city table after signup reset, then uses production `SaveGame` as the reconciliation entry point and verifies all 128 city slots. It does not assert that the transient R3 mismatch must remain. |
| Fleet capture and removal | `CaptureShip`, `GetShipName`, `SyncUtf8PlayerShipNameFromLegacy`, `RemoveShipFromFleet`, `MoveUtf8PlayerShipName`, `ReconcileUtf8NamesWithLegacy` | Checks every fleet slot after compaction: UTF-8 bytes, legacy text, gender, plural and reconciled snapshot identity, including the original duplicated trailing slot. |
| Flagship promotion | `MakeFlagship(2)`, `CaptureShip`, `RemoveShipFromFleet`, `GetUtf8PlayerShipName`, `SetUtf8PlayerShipName` | Promoted UTF-8 name is at slot 0; former flagship UTF-8 name and legacy metadata are at the last active slot; untouched middle ship remains unchanged. |
| Save/load round trip | `SaveGame`, `LoadSavedGame`, internal `PrepareUtf8NamesForSave`, `LoadOrSaveGameCore`, `LoadOrSaveExtension`, `P64XSaveExtension::Write/Read`, `Utf8NamesCodec::Encode/Decode` | Runs Save → Load → Save → Load. Compares all 137 UTF-8 strings and requires byte-identical tag-4 payload after the second save. |
| Failed save preparation | `SaveGame`, `PrepareUtf8NamesForSave`, `ReconcileUtf8NamesWithLegacy`, production store validation | A 1025-byte legacy name exceeds `Utf8NamesCodec::MAX_NAME_BYTES` (1024). Save returns false before opening the file for write; the existing file remains byte-identical. |
| Failed name-store reset / next save | `LoadSavedGame`, `LoadOrSaveGameCore`, `LoadOrSaveExtension`, `ResetUtf8NamesFromLegacy`, `EnsureUtf8NamesInitialized`, `SaveGame` | A legacy-only save has an oversized captain name and no tag 4. Failed reset clears the previous career's 137 names; the following save is refused and does not change the file. |

### Precise signup / QuickStart scope

The requested production source list does not include `src/menu/NewGame.cpp` or `src/menu/MainMenu.cpp`. Accordingly, the harness does not claim to execute the whole `BeginSignupSheet`, `MMA_QuickStart`, or full world-generation routine `InitializeGameData`.

Instead it executes the real lifecycle calls those entry points rely on: the signup reset before city-table publication, and the post-table `NamePlayerShipsRevenge` lazy initialization path used at the end of game-data initialization. This keeps the test linked to the required production files without stubbing or reimplementing world generation.

## Audit findings and deliberately unmodified questions

- **R3 — signup city timing:** the test exercises the real SaveGame pre-save reconciliation path after the new city table is published. It verifies the final 128 UTF-8 city slots without requiring the transient stale state to remain.
- **R4 — equal legacy projections:** not guessed or patched. Collision reachability remains a separate question for crafted or cross-codepage names.
- **R6 / T10 — second-career metadata policy:** fleet move and flagship tests verify that the exercised operations preserve matching legacy metadata. The separate second-career reset/inheritance invariant in T10 is not inferred or changed.
- **R7 / T11 — Champions:** UTF-8 champion persistence is outside this task; no Hall of Fame or champion-save behavior is changed.
- **R8 / T7 — `MakeFlagship(0)`:** not exercised. This task tests the requested live `k > 0` path; the audit classifies the zero path as currently unreachable.
- **R9 / T12 — failed full load:** no caller-side load-failure contract is changed. T14 only verifies the UTF-8 reset-failure and next-save refusal path.
- **T13 — changed city resources:** the authority relationship between tag-4 city names and a changed name-table resource remains a separate design decision; this harness does not choose one.
- **Pipe character / R5 / T9:** intentionally omitted here; that case belongs to assignment 1.

## Run locally

```sh
cmake --build build/linux --target utf8_name_lifecycle_check
ctest --test-dir build/linux --output-on-failure -R '^game\.utf8_name_lifecycle\.'
```

Each scenario runs in a separate process, so the static UTF-8 store and production globals are fresh for every case. To run one scenario, append its full CTest name to the `-R` expression.


## Review notes

- The former monolithic source is divided by responsibility: scenario runner, shared fixtures/helpers, and production-global plus external-boundary stubs.
- Google Test is not introduced as a new dependency. CTest invokes the native executable once per scenario; this gives each scenario a clean process and allows an individual case to be selected by name.
- The in-memory FileStream implementation remains an intentional file-I/O boundary. FileStream.cpp is not linked into this target; the save/load lifecycle, P64X extension, codec, and name-store production code remain linked.
- The -fno-rtti and -Wno-everything options match the native production target settings in linux/common.cmake. AddressSanitizer is available through the existing PIRATES_ASAN CMake option.

- The QuickStart assertion reads `GetUtf8Names()` directly after `NamePlayerShipsRevenge()`; it does not call `EnsureUtf8NamesInitialized()` and therefore cannot mask a missing production synchronization.
