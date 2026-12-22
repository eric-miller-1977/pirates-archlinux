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
| WASD keymap | All INI sections and command/value pairs, duplicate and malformed bindings, W/A/S/D↔Num8/4/2/6 and Q/E/Z/C↔Num7/9/1/3 aliases | Same Python unittest command | The shipped `dist/KeyMap_WASD.ini` is UTF-16 LE with BOM and CRLF; CI sparse-checkout explicitly includes this file. |
| Winshim file I/O and sync | CreateFile dispositions/error codes, read-write turnabout, seek/size/truncate, file times and date formats, temp names, file mapping (shared/COW/offset); events/mutexes/semaphores/timers/waits, thread suspend-resume, critical sections, SRW contention, TLS, clocks | `ctest --test-dir build/linux --output-on-failure` (built with BUILD_TESTING=ON) | Native Arch build only; characterization records shim deviations (no WAIT_ABANDONED, OPEN_ALWAYS error cleared, same-process named mutex). |
| Winshim paths and text | Windows-to-Unix path mapping and case resolution, file enumeration/wildcards, file-API error codes, CRT text modes, CP1251 conversion, locale-to-LANGID selection and `MulDiv` | `cmake --build build/linux`, then `ctest --test-dir build/linux --output-on-failure` | Native Arch Linux test; exercises the production winshim without starting the game. Built by default when `BUILD_TESTING=ON`. The short-buffer conversion assertion characterizes current shim behaviour, not full Win32 compatibility. |
| Winshim shell, COM, version and RIFF | Save-folder selection (`PIRATES64_DOCUMENTS` / `XDG_DATA_HOME`), registry no-op results, COM class-not-registered behaviour, GUIDs/VARIANT/BSTR helpers, version-resource queries, shell URL restriction and RIFF chunk traversal (including odd-size padding and parent end) | `ctest --test-dir build/linux --output-on-failure -R winshim.misc_shell_com_version_mmio` | Native Arch Linux test against production `winshim/misc.cpp`; no game startup. The HTTP success path of `ShellExecuteA` is intentionally not called because it opens a desktop browser. It characterizes the reader's chunk search, not full malformed-RIFF validation. |
| Logic oracle | 16 differential scenarios against the original GOG executable: world generation; monthly updates and three start-state variants; land battle and three scripted outcomes; save and repair-state save; sailing and four control/heading scripts | `python tests/logic/run.py --all` | Defaults to seeds 1–3. Requires Windows, the x86 MSVC toolchain, the original game installation and its assets. Not suitable for a hosted Linux runner. |
| Engine asset loader | Loads NIF/KF/KFM assets with the modern Gamebryo build; can run a deterministic 200-file sample or all files; separately checks controller/interpolator binding in NIF/KF files | `python tests/engine/nifload.py build`, then `python tests/engine/nifload.py run --sample 0` and `python tests/engine/nifload.py bind` | Requires the local extracted game assets, the Gamebryo build and MSVC. |
| Reconstruction gates | Per-function structural comparison with the original, stricter constant/string/call checks, header include/build checks, progress accounting and modern-compiler compatibility | `python tools/gate/tucheck.py <file.cpp>`, `python tools/gate/strict.py <file.cpp>`, `python tools/gate/buildcheck.py <header>`, `python tools/modern/scan.py -p Win32 <file.cpp>` | These protect reconstruction and compilation contracts; they are not end-to-end gameplay tests. |
| Native Linux build | Builds the runnable x86-64 game; CMake exposes an AddressSanitizer build option. CTest includes compile-time ship ID and binary-layout guards plus native winshim checks. | `./build.sh && ctest --test-dir build/linux --output-on-failure`; for ASan pass `-DPIRATES_ASAN=ON` through `CMAKE_ARGS` | The ship contract test compiles production `GameTypes.h` declarations but does not link or execute gameplay code. All registered native test executables are built by default when `BUILD_TESTING=ON`. The Linux build is not yet an automated gameplay integration test. |

The two files under `tests/pilot/` are examples for the reconstruction gate (`GetCrewHappiness` and `GetShipName`), not a broad gameplay test suite. `tests/toolchain/smoke.cpp` is a dependency/link smoke test, not a game-behaviour test.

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
