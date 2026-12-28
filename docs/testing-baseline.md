# Regression-test baseline

## Purpose

This is a characterization pass before the content and architecture work. Its first job is to record what the current game actually does and make regressions detectable. Tests added in this phase should exercise the existing implementation; they should not require gameplay changes or a preparatory rewrite.

A green test suite is evidence for the scenarios it runs, not proof that the whole game is correct. Keep that distinction explicit.

## Existing checks

| Layer | What it covers today | How to run | Important limits |
|---|---|---|---|
| Localization unit tests | Catalogue parsing and validation, UTF-8/runtime encoding, overlays, name lists, long text and regression cases | `python -m unittest discover -s tools/localization -p "test_*.py" -v` | Automated by the existing Localization tests workflow. |
| FPK extraction | Supported archive versions, nested paths, CP1251 names, truncation, unsafe paths and out-of-range payloads | `python -m unittest discover -s tests -p "test_*.py" -v` | Six tests in `tests/test_unfpk.py`; now also run by a dedicated CI workflow. |
| Ship data contracts | Legacy ship IDs, 27 `ShipType` initializers, sailing/trader/warship tables, explosion sizes, wake-depth initializer and world/low-detail/battle model ordering | Same Python unittest command | Source-level golden-master checks in `tests/test_ship_contracts.py`; useful for pinning data, but not a linked runtime test of the game code. |
| Game String and asset-name contracts | `String` wrapping/search/slicing, CP1251 name scramble, capacity and escape parsing; CRC-32 table, running name hash, path normalization and ASCII case-folding | `python -m unittest discover -s tests -p "test_*.py" -v` | Compiler-backed harnesses compile production `String.cpp` and `Crc32Table.cpp` plus the extracted production `AssetEntry::HashName` / `AssetMap::Find` bodies; skipped if no C++ compiler. |
| Standalone UTF-8 primitives | Strict UTF-8 scalar decoding/encoding, whole-buffer validation, code-point counts and code-point-index-to-byte-offset mapping; includes embedded NUL, malformed sequences and exhaustive scalar round trips | `python -m unittest tests.test_utf8_primitives -v` | Compiler-backed harness compiles production `src/core/Utf8.cpp` and includes `src/core/Utf8.h`; it does not exercise or modify the legacy runtime text paths. |
| String catalogue UTF-8 import and lookup | Production TSV loader, exact UTF-8 storage, `LookupUtf8`, legacy CP1251 projection, and production `StringTable::Open` failure cleanup; static/dynamic catalogues, Unicode preservation, malformed bytes and duplicate hashes | `python -m unittest tests.test_string_catalogue_runtime tests.test_string_table_utf8_lookup -v` | Compiler-backed harness extracts the production loader, `StringTable::Open`, `Lookup`, and `LookupUtf8`; a failed static or dynamic load must leave both maps empty. Russian catalogue validation rejects non-CP1251 text in both TSV files. |
| Production-linked name lifecycle | UTF-8 name store, legacy reconciliation, fleet capture/removal, flagship promotion, production save/load round-trip and P64X tag 4 | `cmake --build build/linux --target utf8_name_lifecycle_check && ctest --test-dir build/linux --output-on-failure -R '^game\.utf8_name_lifecycle\.'` | Nine separate-process scenarios, including `r4_collision_remove` and `r4_collision_flagship`. Compiles production `Utf8Names.cpp`, `Utf8NamesStore.cpp`, `GameState.cpp`, `NameTables.cpp`, `SaveGame.cpp`, `P64XSaveExtension.cpp` and codec. The R4 tests execute real fleet-removal and flagship-promotion wrapper paths with colliding CP1251 projections. Stubs renderer/audio/SDL and engine file/asset boundaries. Does not exercise full Signup, QuickStart, world generation or the full career-creation/rename journey. |
| WASD keymap | All INI sections and command/value pairs, duplicate and malformed bindings, W/A/S/D↔Num8/4/2/6 and Q/E/Z/C↔Num7/9/1/3 aliases | Same Python unittest command | The shipped `dist/KeyMap_WASD.ini` is UTF-16 LE with BOM and CRLF; CI sparse-checkout explicitly includes this file. |
| Winshim file I/O and sync | CreateFile dispositions/error codes, read-write turnabout, seek/size/truncate, file times and date formats, temp names, file mapping (shared/COW/offset); events/mutexes/semaphores/timers/waits, thread suspend-resume, critical sections, SRW contention, TLS, clocks | `ctest --test-dir build/linux --output-on-failure` (built with BUILD_TESTING=ON) | Native Arch build only; characterization records shim deviations (no WAIT_ABANDONED, OPEN_ALWAYS error cleared, same-process named mutex). |
| Winshim paths and text | Windows-to-Unix path mapping and case resolution, file enumeration/wildcards, file-API error codes, CRT text modes, CP1251 conversion, locale-to-LANGID selection and `MulDiv` | `cmake --build build/linux`, then `ctest --test-dir build/linux --output-on-failure` | Native Arch Linux test; exercises the production winshim without starting the game. Built by default when `BUILD_TESTING=ON`. The short-buffer conversion assertion characterizes current shim behaviour, not full Win32 compatibility. |
| Winshim Microsoft CRT | Microsoft printf dialect (`%I64`, `%S`, `%ls`, `%hs`, `%C`, `%p`), formatting flags and `%n`, `snprintf` / `_snprintf` / `_snprintf_s` truncation rules, wide `swprintf`, integer and path helpers, bit rotations, FP-control stubs, aligned allocation and secure wide-string copies | `ctest --test-dir build/linux --output-on-failure -R winshim.microsoft_crt` | Native Arch Linux test against production `winshim/crt.cpp`; characterizes the shim's supported CRT subset, not the complete Microsoft CRT or invalid-parameter handler semantics. |
| Text file encoding detection | UTF-8, UTF-16 LE/BE and UTF-32 BE BOM detection, no-BOM and partial-BOM fallback; compares `PIRATES_BUGFIX` with original UTF-8-BOM handling | `python -m unittest discover -s tests -p "test_*.py" -v` | Compiler-backed harness extracts production `TextFileStream::DetectEncoding` and uses an in-memory stream; skipped without a C++ compiler. UTF-32 LE shares the UTF-16 LE prefix and is currently characterized as UTF-16 with a two-byte offset. |
| Text truncation and HUD text fitting | `TruncateTextToLine`, `TruncateTextToWidth`, `WordWrapToThreeLines`, and `WordWrap` orchestration | `python -m unittest tests.test_text_wrap_contracts -v` | Compiler-backed harness extracts production `TextWrap.cpp` functions and compiles them with production `String.cpp`; only the font measurement/Gamebryo boundary is stubbed. It characterizes legacy byte-based truncation, ellipsis and line-fitting behavior; no rasterized screen output. |
| Key-map bound-name parser | Printable characters, `Space`, `NumN`, `KeyN`, case-insensitivity, rejected names and every binding in the shipped Vim map | `python -m unittest discover -s tests -p "test_*.py" -v` | Compiler-backed harness extracts production `ParseKeyName`, its helpers and numpad table; skipped without a C++ compiler. The Vim-map cross-check skips when the fixture is absent. |
| Winshim shell, COM, version and RIFF | Save-folder selection (`PIRATES64_DOCUMENTS` / `XDG_DATA_HOME`), registry no-op results, COM class-not-registered behaviour, GUIDs/VARIANT/BSTR helpers, version-resource queries, shell URL restriction and RIFF chunk traversal (including odd-size padding and parent end) | `ctest --test-dir build/linux --output-on-failure -R winshim.misc_shell_com_version_mmio` | Native Arch Linux test against production `winshim/misc.cpp`; no game startup. The HTTP success path of `ShellExecuteA` is intentionally not called because it opens a desktop browser. It characterizes the reader's chunk search, not full malformed-RIFF validation. |
| Logic oracle | 16 differential scenarios against the original GOG executable: world generation; monthly updates and three start-state variants; land battle and three scripted outcomes; save and repair-state save; sailing and four control/heading scripts | `python tests/logic/run.py --all` | Defaults to seeds 1–3. Requires Windows, the x86 MSVC toolchain, the original game installation and its assets. Not suitable for a hosted Linux runner. |
| Engine asset loader | Loads NIF/KF/KFM assets with the modern Gamebryo build; can run a deterministic 200-file sample or all files; separately checks controller/interpolator binding in NIF/KF files | `python tests/engine/nifload.py build`, then `python tests/engine/nifload.py run --sample 0` and `python tests/engine/nifload.py bind` | Requires the local extracted game assets, the Gamebryo build and MSVC. |
| Reconstruction gates | Per-function structural comparison with the original, stricter constant/string/call checks, header include/build checks, progress accounting and modern-compiler compatibility | `python tools/gate/tucheck.py <file.cpp>`, `python tools/gate/strict.py <file.cpp>`, `python tools/gate/buildcheck.py <header>`, `python tools/modern/scan.py -p Win32 <file.cpp>` | These protect reconstruction and compilation contracts; they are not end-to-end gameplay tests. |
| Native Linux build | Builds the runnable x86-64 game; CMake exposes an AddressSanitizer build option. CTest includes compile-time ship ID and binary-layout guards plus native winshim checks. | `./build.sh && ctest --test-dir build/linux --output-on-failure`; for ASan pass `-DPIRATES_ASAN=ON` through `CMAKE_ARGS` | The ship contract test compiles production `GameTypes.h` declarations but does not link or execute gameplay code. All registered native test executables are built by default when `BUILD_TESTING=ON`. The Linux build is not yet an automated gameplay integration test. |

The two files under `tests/pilot/` are examples for the reconstruction gate (`GetCrewHappiness` and `GetShipName`), not a broad gameplay test suite. `tests/toolchain/smoke.cpp` is a dependency/link smoke test, not a game-behaviour test.

## Text subsystem snapshot

This section records the pre-migration state. Passing these tests means that the listed legacy behavior is
repeatable; it does not mean the current byte-oriented behavior is correct Unicode behavior.

| Area | Production-backed coverage | Remaining boundary |
|---|---|---|
| New standalone `Utf8` primitives | Production `Utf8.cpp`/`Utf8.h`: strict scalar-value decoder and encoder, validator using the same decoder, code-point count and byte-offset lookup; compiler-backed tests include exhaustive round-trip across every Unicode scalar value. | Independent foundation only: no normalization, case folding, grapheme segmentation, shaping, width calculation, locale conversion or legacy subsystem integration. |
| `String` / `WideString` | Narrow string lifecycle, byte indexing, mutation, wrapping and formatting; a 16-bit-`wchar_t` harness covers wide copy/assignment/append/termination, `AssignWide`, `AssignNarrow`, `WideString::Format`, and `String::Format` with `%I64d`, `%S`, and `%hs`. The narrow and wide formatting entry points are extracted from production `linux/winshim/crt.cpp`. | Only the Windows-1251 mapping edge is stubbed for ASCII fixtures in the standalone harness; the production mapping and Microsoft CRT dialect are exercised separately by native `winshim.microsoft_crt` CTest. |
| `TextFileStream` | BOM detection, byte-preserving UTF-8 loading, narrow reads/writes, UTF-16LE file loading through `LoadText`, `ReadLineWide` and `ReadWideChar`, UTF-16-unit `WriteWideLine`, seek and EOF behavior. Wide methods compile with a 16-bit `wchar_t`. | UTF-16BE is detected but byte order is not normalized. Host locale conversions are not treated as Unicode acceptance. |
| `StringTable` / STBL | Production catalogue parsing, hash/index lookup, narrow and wide entries, empty strings, truncated payloads and hostile length fields using a 16-bit `wchar_t` build and production `String.cpp`. | Record offsets, fixed slot bounds, remaining file bytes and allocation/terminator arithmetic are validated before `GetBuffer`. Native-endian header/index behavior remains a legacy format constraint. |
| `FFont` / `.fnt` | Production `FFont::Load` reads each checked-in Russian `.fnt` and builds a glyph map; separate tests characterize glyph lookup, markup, measurement, wrapping and generated quad data. | Texture creation and Gamebryo property submission are stubbed. Glyph-layout tests use a synthetic map. This does not yet test the complete renderer or on-screen rasterization. |
| Text wrapping / truncation | Production `TextWrap.cpp` functions with real `String.cpp`; empty text, UTF-8 byte truncation, ellipsis, unbroken words and line-tail preservation. `FFont::WrapText` additionally covers markup and UTF-8 byte sequences. | The HUD font-measurement boundary remains deterministic and stubbed in the TextWrap harness. Legacy byte-oriented truncation can split a UTF-8 sequence by design. |

### Safety guarantees covered by this baseline

- `FFont::ParseMarkup` recognizes only complete colour/revert tags. Incomplete or malformed `<COLOR:` prefixes are left unconsumed as ordinary text; the ASan harness exercises short inputs at their actual allocated length (including the NUL terminator) and requires successful completion.
- `TextFileStream::ReadWideChar` checks the cursor against `m_wideText.Length()`, reads every UTF-16 code unit loaded by `LoadText`, and returns EOF at the wide-buffer boundary. The 16-bit-`wchar_t` harness also checks empty and out-of-range positions.
- `StringTable::ReadEntry` validates the record offset, fixed payload slot, remaining file bytes, signed length, UTF-16 byte count and `BasicString` capacity/terminator allocation arithmetic before calling `GetBuffer`. Invalid or truncated entries are rejected; a short read exposes only bytes actually received.
- UTF-8 bytes are not Unicode scalar values in the current `String`, `FFont`, and `TextWrap` implementations. Byte positions, byte lengths and legacy bitmap glyph lookups are characterized intentionally.
- The 16-bit wide harness replaces the host C library's wide-character ABI helpers with small deterministic test adapters. It exercises the production game methods with 16-bit code units, but it is not a full reproduction of Microsoft's CRT or locale-dependent conversions.

### Unicode migration acceptance criteria

The migration is accepted only when all of the following are covered by tests against the production implementation, not by a duplicate test-only algorithm.

1. **Encoding boundaries:** UTF-8 is the canonical runtime text encoding. UTF-8 BOM, no-BOM input, UTF-16LE/BE imports and legacy CP1251 assets have explicit, tested conversion rules. Invalid UTF-8 is handled deterministically (reject or replace according to a documented API contract); it must never be silently treated as unrelated bytes.
2. **String semantics:** APIs distinguish byte offsets from Unicode-aware positions. Length, slicing, searching, insertion, deletion and iteration are tested with ASCII, 2/3/4-byte UTF-8, combining sequences, supplementary characters, empty strings and malformed sequences. No API may silently return an offset in a different unit from the one its name/documentation promises.
3. **File streams:** `LoadText`, line/character reads, seeking, writing and round trips are tested for UTF-8 and imported UTF-16. Wide reads use their own buffer length. BOM removal, newline handling, embedded NUL policy and partial reads are explicit.
4. **Localization/STBL:** Dynamic and static catalogues have a single documented runtime encoding. CP1251 conversion is confined to a clearly named compatibility/import boundary. Narrow and wide STBL entries, truncated files, oversized lengths and integer-overflow cases are tested safely.
5. **Fonts and layout:** The real font loader is tested with shipped resources. Unicode code points map to suitable glyphs or a documented fallback; missing-glyph behavior is deterministic. Measurement, markup parsing, wrapping and truncation never split a UTF-8 sequence or grapheme cluster, and malformed tags cannot read beyond the input.
6. **Rendering:** Tests cover glyph advances, combining marks, supplementary characters, bidirectional text where supported, line height, clipping and generated geometry. The final acceptance includes a deterministic renderer smoke test using the real font/texture path, not only synthetic glyphs.
7. **Compatibility and safety:** Existing save files, catalogues and shipped resources retain a tested migration path. Sanitizer runs cover malformed text, malformed STBL data and markup boundaries. No known out-of-bounds read, unchecked allocation length or encoding-dependent undefined behavior remains.
8. **Documentation:** Public APIs state whether lengths/offsets are bytes, code points or grapheme clusters. Resource encoding and conversion policy are documented alongside migration fixtures and the expected legacy compatibility behavior.

Do not mark Unicode support complete merely because the source files are UTF-8 or because Cyrillic text appears on screen. Every layer from file loading through string operations, layout, font lookup and rendering must satisfy the contracts above.

## What the current oracle proves — and what it does not

The logic oracle is the strongest existing behavioural check:

- **World generation** compares the generated world state and random state.
- **Monthly updates** compare state after each month, across the standard start and repairs, desertion and starvation variants.
- **Land battles** compare scripted battle state and outcomes. Rendering, camera movement, pause-menu interaction and some engine/audio effects are deliberately skipped or replayed.
- **Saves** compare the generated save file with the original and load the original save back into the reconstructed code. These are specific start-state scenarios, not a complete save compatibility matrix.
- **Sailing** compares the logic frame by frame over 3,000 frames per script. The separately recorded HUD/render segments and the real terrain queries are not independently tested by this scenario.

This suite does not yet provide comparable behavioural coverage for the full naval battle loop, town scenes and commerce, quest/dialogue flows, duels, dance, sneak, menu/pedia flows, audio, input devices, or the Linux rendering/window lifecycle. Some of these systems are reached incidentally by existing scenarios, but that is not the same as testing their contracts directly.

The ship audit is backed by source-level golden-master checks in `tests/test_ship_contracts.py`: they pin all 27 ship IDs and ship-stat rows, the sailing/trader/warship tables, explosion sizes, wake-depth initializer and model-family ordering. They detect changes to the current C++ initializers, but do not yet execute the game code or independently verify collision behaviour and spawn-selection logic. The `GetShipName` pilot exercises one function, not the complete ship lifecycle.

There is also no focused regression suite yet for the resource system's contracts: archive versus loose-file lookup, overlay precedence, path/case handling, missing resources and stream lifetime.

## Coverage work, in order

1. **Freeze binary and data contracts.** Add executable checks for enum values, struct sizes/offsets, table lengths and sentinel values. Start with ships because their legacy IDs and 9-by-3 grouping have already been audited. Include save-file compatibility checks before changing any serialized structures.
2. **Protect resource loading.** Test FPK parsing and extraction (already partly covered), then exercise the actual AssetIndex/AssetStream lookup rules, loose-file overlays, priority and failure paths. Do not create a second asset manager for tests.
3. **Extend differential gameplay scenarios.** Add direct scenarios for naval battles, town/economy interactions, quest progression and other high-risk state transitions. Keep random state pinned and compare both resulting state and random-state advancement.
4. **Cover the remaining game domains.** Add focused tests for duels, dance, sneak, dialogue, menus/pedia, input and audio where deterministic assertions are possible. Use integration smoke scenarios for flows that cannot sensibly be tested as isolated functions.
5. **Exercise the actual Linux runtime.** Add a repeatable smoke path for startup, main menu, new career, sailing, entering a town, a battle, save and load. Run memory-safety checks separately so failures are diagnosable.
6. **Make every portable check automatic.** Keep game-install-dependent/original-executable tests local unless a runner can provide the required licensed game installation and toolchain safely. Hosted CI must not pretend those tests ran when it only ran Python checks.

## Rule for the refactor

Do not start a domain refactor until its baseline tests pass and its known limitations are written down. When adding a test, demonstrate that it detects a deliberate change to the contract where practical. Do not "fix" a failing baseline by changing game behaviour during the characterization pass; first determine whether the failure is an existing bug, a harness problem or an incorrect expectation, and record that distinction.

## Formatter consumer-migration regression checks

**Status baseline:** main `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5` (2026-12-25). These are production-linked consumer tests added by PRs #131–#133.

| Package | What it exercises | Command | Limits |
|---|---|---|---|
| Formatter Package 3A — TradeScreen + Shipwright | Production `TradeScreen::Run/Draw`, `Shipwright::Run`, formatter, StringTable, wrapping, file readers and relevant crew/commerce paths; real Russian catalogue fixtures; UTF-8 success and whole-chain legacy fallback. | `cmake --build build/linux --target formatter_package_3a_check && ctest --test-dir build/linux --output-on-failure -R '^game\.formatter_package_3a\.'` | 15 CTest scenarios. Headless compile-time boundaries isolate renderer, assets and engine services. The prize-ship panel, fleet-full warning and Shipwright refusal were subsequently migrated (PR #156 for the panel; PRs #140/#141 for the residuals). The earlier audit status in this baseline is historical; see the current Package 3 ledger below. See `docs/formatter-package-3-trade-fleet-full-audit.md`, `docs/formatter-package-3-shipwright-refusal-audit.md` and the Shipwright harness audit. |
| Formatter Package 3B — TownMenu::VisitTown | Production `TownMenu::VisitTown` path; 12 town-card composition and 8 notification operations; deterministic UI boundaries and UTF-8/legacy fallback assertions. | `cmake --build build/linux --target townmenu_visit_utf8_check && ctest --test-dir build/linux --output-on-failure -R '^game\.formatter_package_3b\.visit_town\.'` | 15 CTest scenarios. Does not imply that other TownMenu functions share this test path: VisitMerchant (3) and DivideLoot (20) are separate consumers, both migrated in PR #156 and covered under “Current implementation and runtime coverage — additional Package 3 consumers” below. |
| IntroScene Package 4A | Six narrative captions through production shared caption/formatter helpers. | `ctest --test-dir build/linux --output-on-failure -R '^game\.formatter_package_4a\.intro_caption_formatter$'` | Does not compile the complete engine-heavy `IntroScene.cpp` translation unit or prove the full scene/rendering lifecycle. |

### CI evidence for PRs #131–#133

| PR | PR-level workflow | Post-merge workflow | Interpretation |
|---|---|---|---|
| #131 | [Run #622](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/51760791983) — success | #623 — cancelled | PR-level Python and Linux/native checks succeeded. |
| #132 | [Run #617](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/51758890227) — success, Package build included | [Run #624](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/51763222533) — success, Package build skipped | The PR-level run is the one that exercised the Package build. |
| #133 | [Run #625](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/51763720438) — success, Package build included | [Run #626](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/51764600008) — success, Package build and artifact upload skipped | The integrated main run passed tool tests, localization, Russian catalogue validation, Linux build and native CTest. Do not report skipped steps as passed. |

The Package 3A and 3B groups each register 15 CTest scenarios. These tests improve production-path consumer coverage; they do not establish full visual parity or close every formatter-core compatibility gap. See `docs/formatter-compatibility-audit.md` for the remaining parity, `OnTextFormatted`, buffer-contract, literal-hashing and legacy-quirk gaps.


## Implemented test design — Formatter Package 3C (validation pending)

**Implementation base:** upstream main after PR #134, \`db945a6713508994d1a7ddaccb57c8e2bacd58e5\`.  
**Audit baseline:** \`e5c2cc66c9fa67a8c6df719efb137b207a1d45a5\`.

The feature branch adds the production-linked target \`formatter_package_3c_check\`. It compiles the **real** \`src/town/TownLeaders.cpp\` and \`src/town/TownGossip.cpp\`, the production formatter, StringTable, INI/text readers, UTF-8 helpers, typed-name conversion and WordWrap. The target loads the real Russian \`localization/ru/text.ini\` and \`localization/ru/strings.tsv\`.

Narrow test seams cover:
- TownScene Begin/Update/End and PirateCaptainEncounter Begin/Draw/End/globals.
- A non-null fake SceneModel for L4/L5/L6; \`GetAnimation()\` returns null so the caller's inline duration read is deterministic before MessageBox.
- MessageBox entry capture, scripted choices, audio handles, city lookup, mission creation, event-log mutation and RNG sequence.

The real \`TownScene.cpp\` and \`PirateCaptainEncounter.cpp\` renderer/scene translation units are deliberately not compiled. Tests capture text at MessageBox entry, after the caller's production WordWrap. They do not claim camera, animation fidelity, lighting, renderer, real UI input, audio playback or visual parity.

### Native CTest coverage

The target registers 18 native scenarios. The real consumer source keeps the typed UTF-8 implementation behind `PIRATES_MODERN`; the non-modern matching-oracle path retains direct legacy `SetText`/`AppendText` calls at the original call sites. The shared `TownUtf8Chain` header exposes only `WordWrap` and a no-op `Publish` in that configuration, so `std::function`, `std::optional`, `std::string_view` and `std::vector` are not required by the matching compile.

| Group | CTest case(s) | Contract |
|---|---|---|
| Shared formatter | \`typed_catalogue_keys\`, \`chain_whole_fallback\` | 306D04D1 distinct-argument reorder, D17701D0 order control, invalid indices/wrong numeric kinds, output/buffer atomicity, source-identifying fallback diagnostic, whole-chain legacy replay including overflow |
| TownGossip villain | \`gossip_villain_a\`, \`gossip_villain_b\`, \`gossip_no_match_buffer\` | Both producer branches, argument order, exact log/update side effects, prefix preservation and return-zero buffer invariants |
| TownGossip goods | \`gossip_goods_prices\` | Four goods, local and remote market wording, literal price 1 versus indexed number greater than 1, and preservation of the 0x01 currency control byte in all 32 catalogue rows |
| TownGossip upgrade | \`gossip_upgrade_set_append\` | All eight UPGRADE/UPGRADED pairs, SetText/AppendText composition, candidate global mutation, return-zero path |
| TownGossip daughter | \`gossip_daughter_branches\` | Dynamic/current-city introduced and not-introduced paths, overwrite semantics and the audited synthetic unreachable state |
| TownLeaders L1–L3 | \`L1_indian_no_help\`, \`L2_indian_no_risk\`, \`L3_indian_cruel\` | Indian chief refusal variants, exact WordWrap(32,0), cooldown, no mission/RNG |
| TownLeaders L4–L5 | \`L4_pirate_hunter_refusal\`, \`L5_haven_plunder_refusal\` | Exact WordWrap(48,0) English-source fallback, no cooldown, non-null fake captain at MessageBox |
| TownLeaders L6 | \`L6_active_pirate_captain_control\` | Active-captain branch bypasses no-captain refusals; separate treasure-grudge literal; balanced scene helper |
| TownLeaders L7 | \`L7_abbot_no_help\` | Exact WordWrap(48,0) AbbotNoHelp fallback, cooldown, no mission |
| Additional leader paths | \`pirate_captain_cooldown\`, \`mayor_governor_delivery\`, \`abbot_amnesty\` | Cooldown text, governor mission/ship side effects, amnesty token chain and accepted choice follow-up |

The two Python contracts are separate from runtime formatter behavior:
- \`game.formatter_package_3c.catalogue_contract\` reconstructs and validates the 87 exact keys, duplicate/missing/unexpected family rows, token kinds/indices, placeholder multisets/order, the one allowed 306D04D1 reorder, D17701D0 order-preserving control, and eight UPGRADE/UPGRADED enum/value mappings.
- \`game.formatter_package_3c.source_scope_contract\` asserts 58 + 10 chain operations and one modern replay callback and one matching direct legacy call per original operation.

### Commands

\`\`\`sh
cmake --build build/linux --target formatter_package_3c_check
ctest --test-dir build/linux --output-on-failure -R '^game\\.formatter_package_3c\\.'
./build.sh
\`\`\`

**Execution status:** these tests and the build are pending CI validation. No local execution is claimed. The PR must report exact workflow commands/results and distinguish any skipped coverage. The static catalogue test does not substitute for the production resolver tests, and source-scope counts do not substitute for runtime caller assertions.


## Current implementation and runtime coverage — Formatter Package 3D Tavern

**Implementation:** merged in upstream PR #136, merge commit `a6b592a3cb53844fd5ad6ebd97779789758912b2`.  
**Upstream PR:** [#136 — Agent A: Migrate Formatter Package 3D Tavern](https://github.com/knightofflamingsword-beep/pirates-archlinux/pull/136) (merged 2026-12-27).  
**Audit baseline:** `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.  
**Merged dependency:** upstream PR #135 (Package 3C), merge commit `ff830672b1e2988d59877897e33fae28cdc47935`.

The implementation migrates **all 84 audited original formatter operations** in `VisitTavern` (55 `SetText` + 29 `AppendText`); no direct legacy formatter calls remain there. Two original raw newline appends and the English event suffix use `AppendRawLiteral`. All 17 `WordWrap` and seven `WordWrapToThreeLines` publication points remain at their original boundaries.

`TavernUtf8Chain` stages the complete logical dialogue in Modern for every language: Russian uses typed UTF-8 formatting, while non-Russian locales replay the recorded legacy formatter operations at the same publication boundary. Matching retains synchronous legacy calls. EventLog, delivery and Raymondo helpers have optional text sinks; gameplay, mission, ship, quest, log and RNG side effects remain in one-shot producers and are not part of formatter fallback.

### Production-linked test target

`formatter_package_3d_chain_check` compiles and executes the real production `Tavern.cpp`, `EventLog.cpp`, `Missions.cpp`, TextFormatter, StringTable, UTF-8 name store and WordWrap implementation with the real Russian `text.ini` and `strings.tsv`. Only narrow scene/UI/audio/gameplay seams are stubbed. The test captures actual published `g_strBuffer` contents at the UI boundary and scripts production choices.

**36 production-linked CTest scenarios** are registered, plus the supplementary static `game.formatter_package_3d.source_contract` test:

1. Chain/publication: `typed_names_and_raw_separators`, `raw_token_like_literal`, `three_line_wrap_publication`, `legacy_language_replay`.
2. Producers/fallback: `event_log_sink`, `delivery_mission_sink`, `delivery_type_matrix`, `delivery_side_effects_not_replayed`.
3. Tavern entry/bartender: `visit_tavern_leave`, `hostile_pirate_haven_refusal`, `visit_tavern_intro_matrix`, `bartender_city_remark_matrix`, `bartender_annoying_captain_refusal`, `bartender_gossip_helper_short_circuit_matrix`.
4. Villain/challenge: `barmaid_guard_apology`, `villain_duel_daughter_rescue`, `villain_duel_prison_loss`, `barmaid_guard_challenge_win_loss`, `bartender_villain_name_matrix`, `bartender_villain_travel_matrix`.
5. Traveler: `traveler_map_offer_matrix`, `traveler_map_insufficient_gold`, `traveler_item_offer_matrix`, `traveler_news_offer_matrix`, `traveler_family_offer_decline`, `traveler_family_offer_accept`, `traveler_family_active_quest_suppresses_offer`.
6. Barmaid/recruit: `barmaid_promotion_and_empty_rumour_retry`, `barmaid_rumour_specialist`, `barmaid_rumour_notoriety`, `barmaid_rumour_treasure_fleet`, `barmaid_rumour_top_pirate`, `barmaid_rumour_bounty`, `barmaid_rumour_quiet`, `barmaid_rumour_rich_ship`, `recruit_offer_matrix`.

### 37-category audit matrix: evidence and remaining gaps

| Audit ID | Current production-linked evidence | Disposition / remaining gap |
|---|---|---|
| 3D-01 | Static 84-callsite contract + 36 scene/chain scenarios | **Partial:** not every original callsite is dynamically exercised in every possible state. |
| 3D-02 | English/Russian × player/world intro-event matrix | **Covered** for the four audited combinations. |
| 3D-03 | EventLog sink and intro path against the real event formatter | **Partial:** representative event variants; not every event type/dashed-log setting. |
| 3D-04 | All five bartender city remarks | **Covered** for all five remark branches. |
| 3D-05 | Hostile pirate-haven gate/refusal | **Covered** for refusal and normal-entry paths. |
| 3D-06 | Villain-name matrix and three-kind travel matrix | **Partial:** all three name kinds represented; not every location/quest/caller combination. |
| 3D-07 | Criminal letter matrix covers mission indices 1–26 | **Covered** for A–Z and modulo wraparound. |
| 3D-08 | Mendoza daughter/prison branches and Raymondo family quest creation/reuse | **Partial:** complete ApprehendCriminal reward/rare-property and Montalban outcome matrices remain. |
| 3D-09 | Currency marker in map/family/item dialogue samples | **Partial:** byte-exact marker coverage is not exhaustive for every reward route. |
| 3D-10 | Mendoza victory/daughter rescue and villain-duel loss/prison | **Covered** for the selected production result paths; other quest-specific result permutations remain under 3D-08. |
| 3D-11 | Delivery type matrix exercises all established stock-reachable delivery types | **Covered** for the stock-game type matrix. |
| 3D-12 | Immigrant/amnesty/troop/new-governor spawn and existing-ship cases; side-effect fallback test | **Partial:** producer/RNG parity is not asserted across every spawned-delivery seed. |
| 3D-13 | No active stock-game `DeliveryMission` producer is established for `MT_NationAttacksTown` | **Deferred:** no synthetic edited/modded record is fabricated; external record compatibility is outside the established contract. |
| 3D-14 | Bartender helper caller replacement/short-circuit seam; Package 3C separately tests production TownGossip helpers | **Partial:** caller replacement is covered through a narrow seam, not every helper-owned goods/upgrade/daughter output end-to-end. |
| 3D-15 | Both bartender gossip helpers declining preserves caller prefix and city remark | **Covered** for the caller fallback branch. |
| 3D-16 | Three villain kinds × four travel states (12 combinations) | **Covered** for the report/name/state matrix; Russian catalogue translations and English fallbacks are distinguished by actual source rows. |
| 3D-17 | Barmaid apology plus captain challenge win/loss | **Covered** for choice mapping and selected outcome effects. |
| 3D-18 | Promotion plus all seven rumor types | **Covered** for all eight rumor categories; not every RNG/state permutation. |
| 3D-19 | Deterministic empty-QUIET retry to a later message | **Partial:** all possible empty-rumor/retry-order permutations are not exercised. |
| 3D-20 | Specialist/rich-ship follow-up route consumers | **Partial:** selected route labels/ship references are tested; all route-consumer lifetime/window boundaries are not. |
| 3D-21 | Recruit wealth-band and accept/decline matrix | **Covered** for the four dialogue bands and primary choices. |
| 3D-22 | Initial/additional map, discounted rank, decline rollback and insufficient-gold paths | **Partial:** not every eligibility flag/coordinate/RNG boundary combination. |
| 3D-23 | All 17 APROP1 indices, existing-item APROP2, buy/decline and unaffordable branch | **Covered** for the audited item-format/purchase branches. |
| 3D-24 | Item purchase/decline asserts gold, inventory, unique-item and event effects | **Covered** for selected purchase and decline cases. |
| 3D-25 | Traveler city-news accept/decline and details-known/map publication | **Partial:** full eligible-city retry/boundary and 100-attempt exhaustion matrix remains. |
| 3D-26 | Family-news accept/decline; relatives 0–3; new/existing Raymondo; docked/en-route | **Covered** for the listed family-offer/helper branches. |
| 3D-27 | Invalid delivery ship-name forces full legacy replay without repeating ship side effects | **Partial:** invalid token/name/list/missing-argument failure at every chain stage is not exhaustively injected. |
| 3D-28 | Raw token-like literal and helper-produced text checked at publication | **Partial:** all already-formatted producer/consumer combinations are not covered. |
| 3D-29 | Source contract counts wrap/publication sites; real UI seam captures selected outputs | **Partial:** not every MessageBox/route/window consumer and clear boundary has a dedicated runtime assertion. |
| 3D-30 | Intro, duel, traveler family and follow-up UI order samples | **Partial:** exhaustive prefix/timing parity for every window boundary remains. |
| 3D-31 | `DuelOptions` owns intro/prison text through later global-buffer rewrites | **Covered** for tested daughter-win and prison-loss ownership paths. |
| 3D-32 | Real Russian resources and selected typed token/name arguments in production target | **Partial:** complete token-kind, linked-list, placeholder reorder/repeat and bounds matrix remains. |
| 3D-33 | Authoritative UTF-8 player/city/player-ship names and representative NPC names | **Partial:** invalid byte, all gender/plural metadata and complete name/codepage matrix remain. |
| 3D-34 | English US exercises legacy replay path | **Partial:** English UK/Canada and translated non-Russian locale/hook matrix remain. |
| 3D-35 | Assertions cover selected ships, missions, logs, gold, flags, inventory, maps and crew | **Partial:** broad before/after whole-game state snapshots are not implemented. |
| 3D-36 | Deterministic seeds and next-RNG observation in selected family/traveler cases | **Partial:** broad per-helper and whole-flow RNG parity is not proven. |
| 3D-37 | Production WordWrap and captured UI bytes are exercised | **Partial:** no in-game visual sign-off, screenshot/layout review or rendered Russian-glyph/currency proof is claimed. |

### Validation and merge evidence

Pre-merge CI failures below are historical triage records, not the current result. The final merged heads have complete green Linux/Arch CI:

- **PR #136 / CI #844**, head `a3fb10d7b370bcd5568af83aed0def2bff69cd8a`: Python/tool and localization/catalogue validation passed; Linux/Arch build passed; native CTest **110/110 passed**; package build passed. This validates the final 36-scenario Tavern implementation plus its static source contract.
- **PR #137 / CI #846**, head `8645704c85aaabe1b3679c69b69648de5179e1a2`: Python/tool and localization/catalogue validation passed; Linux/Arch build passed; native CTest **116/116 passed**; package build passed.
- **PR #138 / CI #849**, head `9025c8149b5f650c59b2aa025f567148b2a32d0d`: Python/tool and localization/catalogue validation passed; Linux/Arch build passed; native CTest **122/122 passed**; package build passed.

Earlier CI #837 exposed the Tavern rumour-loop brace error; subsequent commits fixed the production block and added a lexical brace-depth assertion to its source contract. CI #839–#842 exposed test-fixture issues; the final active-quest suppression scenario distinguishes the valid family-news acceptance path from the production guard that correctly suppresses it when a Raymondo mission is already active. CI #844 is the verified green result after those corrections.

The wider 37-category Tavern audit matrix is still partial. No local build or in-game visual-parity run is claimed. The stock-unreachable edited `DeliveryMission` scenario is intentionally not fabricated.

```sh
./build.sh
ctest --test-dir build/linux --output-on-failure
```

This is GitHub Actions evidence only; no local checkout/build is claimed. No in-game visual-parity run is claimed. The stock-unreachable edited `DeliveryMission` scenario is intentionally not fabricated.


## Current implementation and runtime coverage — Formatter Package 3E Governor

The accepted read-only Governor inventory contains 83 original operations (45 `SetText`, 38 `AppendText`). **28/83 are now migrated; 55 remain**, all within Package 3E.

| Chain | Operations | Migrated | Evidence |
|---|---|---:|---|
| C02 | O07–O18 | 12 | PR #156; production-linked scenarios |
| C05 | O29–O31 | 3 | PR #137; six CTest scenarios |
| C06 | O32–O33 | 2 | PR #138; five production-linked scenarios + source contract |
| C07 | O42–O43 | 2 | PR #144; six production-linked scenarios + source contract |
| C08 | O53–O58 | 6 | PR #156; production-linked scenarios |
| C09 | O60–O62 | 3 | PR #156; production-linked scenarios |
| **Total** | | **28** | |
| Remaining | Other Governor operations | **55** | Legacy-retained |

PR #156 was squash-merged at `ef193d43b0308e8baaab542df0ec6d007a8ceba5`. CI #958 passed Python/tool tests, localization tests, Russian catalogue validation, Linux/Arch build, native CTest **186/186**, and Arch package build.

### Existing evidence from PRs #137–#144

C05 preserves cost calculation, favor reduction, clamping, apprentice handling, zero-cost behavior, raw trailing newline, animation selection, affordability check, choices and gameplay effects. CI #846 passed **116/116 CTest** plus Linux/Arch and package builds.

C06 keeps promotion, favor, allegiance, animation, sound, event-log and morale side effects in the production owner; formatter fallback cannot repeat them. CI #849 passed **122/122 CTest** plus Linux/Arch and package builds.

C07 keeps the invitation and fencing-choice fragments distinct and ordered. Russian UTF-8 is gated away from non-Russian and Pirate-Day legacy paths. The owner retains lost-duel flag handling, animation, sound, camera, practice choice and single Duel side effects. CI #875 passed the complete workflow.

### Next bounded Governor candidate — not implemented

- C10/O64–O68: suitor duel invitation and choices (5 operations).
- C11/O70–O71: lost-duel response (2 operations).

These seven operations are part of the 55 remaining and are not included in the migrated count. Preserve B14's conditional overwrite/unconditional consumer behavior and buffer carry-forward; side-effecting helper chains must not be moved into replayable formatter callbacks.

## Current implementation and runtime coverage — additional Package 3 consumers (PRs #140–#156)

| PR | Migrated scope | Production-linked test evidence | CI |
|---|---|---|---|
| #140 | TradeScreen fleet-full warning, 1 residual operation | Six cases capture actual HUD text publication and preserve draw conditions/layout; non-Russian and Pirate-Day legacy behavior | #853 — success |
| #141 | Shipwright PirateHunter/CaptainGrudge refusal, 1 residual operation | Dedicated non-Headless harness compiles real `Shipwright.cpp` and `Challenge.cpp`; production refusal helper, priority/fallback and MessageBox output; source contract for guard/early return | #871 — success |
| #143 | VisitMerchant selected-refusal formatter operation, 1 of 3 | Production publication helper for six alternatives, failure fallback, non-Russian/Pirate-Day path, wrapping and MessageBox parameters; source contract | #867 — success |
| #144 | Governor C07/O42–O43, 2 operations | Six production-linked C07 scenarios plus source contract; atomic fallback and original duel/scene side effects | #875 — success |
| #156 | Governor C02/C08/C09 (21 operations) and all Package 3F (33 operations) | Production-linked Governor chains; VisitMerchant helper/source contract; real DivideLoot control flow; real TradeScreen prize-panel draw block under test switches | #958 — success |

PR #156 merge commit: `ef193d43b0308e8baaab542df0ec6d007a8ceba5`. CI #958 ran on PR head `233500473dec95d93f848f7a6d7e8d6044f604cd`; both jobs completed successfully. Python/tool tests, localization, Russian catalogue validation, Linux/Arch build, native CTest **186/186**, and Arch package build all passed. Exact workflow: [CI #958](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52232507050).

### Current Package 3 accounting

| Group | Total | Migrated | Remaining |
|---|---:|---:|---:|
| 3A | 35 | 35 | 0 |
| 3B | 20 | 20 | 0 |
| 3C | 68 | 68 | 0 |
| 3D | 84 | 84 | 0 |
| 3E Governor | 83 | 28 | 55 |
| 3F Exceptional dialogues | 33 | 33 | 0 |
| Separate residuals | 2 | 2 | 0 |
| **Total** | **325** | **270** | **55** |

**Overall Package 3 migration: 270/325 (83.1%).** The 28 migrated Governor operations are C02/O07–O18 (12), C05/O29–O31 (3), C06/O32–O33 (2), C07/O42–O43 (2), C08/O53–O58 (6), and C09/O60–O62 (3). All 55 remaining operations belong to Governor Package 3E.

Package 3F is complete: VisitMerchant 3/3, DivideLoot 20/20, and prize-ship panel 10/10. Both separate residual operations are complete as well. Governor has 28/83 migrated (C02, C05, C06, C07, C08, C09) and 55 remaining; C10/O64–O68 and C11/O70–O71 are the next bounded candidate, not implemented.

**Evidence limits:** PR #141 tests the production helper and non-Headless guard, not the complete interactive Shipwright Run loop. PR #143 tests the selected-refusal publication helper plus a source contract; the full VisitMerchant scene is outside the harness. PR #156's DivideLoot and prize-panel tests exercise the production functions through narrow switches/stubs; stubbed engine function internals are not tested. No in-game visual sign-off is claimed. The 37-category Tavern matrix remains partial. No Russian refusal translation rows were added.
