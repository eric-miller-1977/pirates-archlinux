# Production-linked UTF-8 name lifecycle test report

**Repository:** \`knightofflamingsword-beep/pirates-archlinux\`  
**Baseline:** \`963d2ded1182cd4b2c9c94dad8fd938c42051680\`  
**Harness:** \`linux/tests/utf8_name_lifecycle.cpp\`  
**CTest:** \`game.utf8_name_lifecycle\`

## Scope and implementation boundary

The harness compiles and calls the production implementations of:

- \`src/game/Utf8Names.cpp\`
- \`src/game/Utf8NamesStore.cpp\`
- \`src/game/GameState.cpp\`
- \`src/game/NameTables.cpp\`
- \`src/game/SaveGame.cpp\`
- \`src/game/P64XSaveExtension.cpp\`
- \`src/core/Utf8NamesCodec.cpp\`

It additionally compiles production \`String.cpp\`, \`Utf8.cpp\`, \`Utf8Text.cpp\`, and \`ShipSpawn.cpp\`, which are required by the retained production code paths.

The following boundaries are substituted:

- \`FileStream\` and \`AssetStream\` bytes are supplied by deterministic in-memory streams.
- \`ReadUtf8TextAssetWithDiagnostics\` supplies valid test resource bytes. Production UTF-8 validation, name-table text conversion, structural validation, record publication, and UTF-8 store synchronization remain active.
- \`TextFileStream\` I/O is stubbed; tested Modern Russian name-table paths use the UTF-8 asset reader instead of the legacy text-file fallback.
- The formatter's UI/description text presentation is stubbed. The save header still goes through production \`SaveGame\` and \`LoadSavedGame\`; the stub only supplies a predictable description containing the legacy player-name token.
- Renderer, audio, SDL cursor, watchdog and debug-output edges are stubbed.

No production gameplay, name-store, name-table parsing/publication, fleet mutation, save/load, P64X, or codec implementation is copied into the harness. No production source, P64X schema, or save layout is changed.

## Executed production scenarios

| Scenario | Production functions actually called | Assertions |
|---|---|---|
| QuickStart name initialization | \`LoadShipNames\`, \`LoadCityNames\`, \`LoadLocationNames\`, \`LoadPirateNames\`, \`NamePlayerShipsRevenge\`, \`EnsureUtf8NamesInitialized\` | All 128 UTF-8 city slots match the published legacy table (47 loaded records plus empty remaining slots); all 8 player ship names become \`Revenge\`. |
| Signup initialization timing (R3) | \`ResetUtf8NamesFromLegacy\`, \`LoadCityNames\`, \`ReconcileUtf8NamesWithLegacy\` | Observes the current pre-load reset ordering, then proves production reconciliation repairs the city names after publication. This characterizes the existing behavior; it does not change it. |
| Fleet capture and removal | \`CaptureShip\`, \`GetShipName\`, \`SyncUtf8PlayerShipNameFromLegacy\`, \`RemoveShipFromFleet\`, \`MoveUtf8PlayerShipName\`, \`ReconcileUtf8NamesWithLegacy\` | Checks every fleet slot after compaction: UTF-8 bytes, legacy text, gender, plural and reconciled snapshot identity, including the original duplicated trailing slot. |
| Flagship promotion | \`MakeFlagship(2)\`, \`CaptureShip\`, \`RemoveShipFromFleet\`, \`GetUtf8PlayerShipName\`, \`SetUtf8PlayerShipName\` | Promoted UTF-8 name is at slot 0; former flagship UTF-8 name and legacy metadata are at the last active slot; untouched middle ship remains unchanged. |
| Save/load round trip | \`SaveGame\`, \`LoadSavedGame\`, internal \`PrepareUtf8NamesForSave\`, \`LoadOrSaveGameCore\`, \`LoadOrSaveExtension\`, \`P64XSaveExtension::Write/Read\`, \`Utf8NamesCodec::Encode/Decode\` | Runs Save → Load → Save → Load. Compares all 137 UTF-8 strings and requires byte-identical tag-4 payload after the second save. |
| Failed save preparation | \`SaveGame\`, \`PrepareUtf8NamesForSave\`, \`ReconcileUtf8NamesWithLegacy\`, production store validation | A 1025-byte legacy name exceeds the 1024-byte name limit. Save returns false before opening the file for write; the existing file remains byte-identical. |
| Failed name-store reset / next save | \`LoadSavedGame\`, \`LoadOrSaveGameCore\`, \`LoadOrSaveExtension\`, \`ResetUtf8NamesFromLegacy\`, \`EnsureUtf8NamesInitialized\`, \`SaveGame\` | A legacy-only save has an oversized captain name and no tag 4. Failed reset clears the previous career's 137 names; the following save is refused and does not change the file. |

### Precise signup / QuickStart scope

The requested production source list does not include \`src/menu/NewGame.cpp\` or \`src/menu/MainMenu.cpp\`. Accordingly, the harness does not claim to execute the whole \`BeginSignupSheet\`, \`MMA_QuickStart\`, or full world-generation routine \`InitializeGameData\`.

Instead it executes the real lifecycle calls those entry points rely on: the signup reset before city-table publication, and the post-table \`NamePlayerShipsRevenge\` lazy initialization path used at the end of game-data initialization. This keeps the test linked to the required production files without stubbing or reimplementing world generation.

## Audit findings and deliberately unmodified questions

- **R3 — signup city timing:** the test observes that signup reset precedes city-table publication; the UTF-8 city slots are temporarily stale until production reconciliation. The test proves the repair path. No behavior change is made.
- **R4 — equal legacy projections:** not guessed or patched. Collision reachability remains a separate question for crafted or cross-codepage names.
- **R6 — gender/plural policy:** fleet move and flagship tests verify that current operations preserve the matching legacy metadata. The broader second-career reset/inheritance policy is not inferred or changed.
- **Pipe character:** intentionally omitted here; that case belongs to assignment 1.
- **R7/R9 and unrelated matrix entries:** Hall of Fame encoding, full-load failure policy, changed-resource authority and the unreachable \`MakeFlagship(0)\` path are not changed by this test task.

## Run locally

\`\`\`sh
cmake --build build/linux --target utf8_name_lifecycle_check
ctest --test-dir build/linux --output-on-failure -R '^game\\.utf8_name_lifecycle$'
\`\`\`

CI status is recorded in the pull request after the run for its final head completes.
