# MapFeatures UTF-8 migration

## Scope and baseline

This change migrates the 22 original `g_textFormatter.SetText` operations owned by
`DescribeMapFeature()` in `src/quest/MapFeatures.cpp`. The implementation baseline is
`8b63dd835eea1230d0a736b86328392fbcb0ccf4`.

No other production subsystem is changed. In particular, this migration does not
modify `TreasureMaps.cpp`, `Missions.cpp`, `VillainQuests.cpp`, map generation,
the `DescribeMapFeature()` interface, the map feature/icon enums, localization
catalogues, resource identifiers, save data, `linux/tests/CMakeLists.txt`, or the
shared formatter migration ledger.

## Operation inventory

The 22 operations divide into six tokenized source operations and 16 literal
source operations.

### Tokenized operations (6)

| Operation | Original source | Token type in `localization/ru/text.ini` | Typed argument(s) |
|---|---|---|---|
| City label | `@CITYNAME` | `CITYNAME = __PER` | Validated `NameRecord` from the existing `GetCityAtPosition(xPosLo, yPosLo)` result |
| Named landmark | `@TREASURE @ROCK` | Both `__VAR` | `ListIndex(variant % 20)`, `ListIndex(variant / 20 % 7)` |
| Lost relative | `Lost @RELATIVE!` | `RELATIVE = __VAR` | `ListIndex(g_player.nRelativesFound)` |
| Lost city | `Lost City of the @LOSTCITY!` | `LOSTCITY = __VAR` | `ListIndex(g_player.nLostCitiesFound)` |
| Buried treasure owner | `@TOP10's Treasure!` | `TOP10 = __MALE` | Validated `NameRecord` for the same selected top pirate |
| Treasure temple | `@TREASURE @TEMPLE` | Both `__VAR` | `ListIndex(variant % 20)`, `ListIndex(variant / 20 % 7)` |

The token kinds above were checked against the actual Russian `text.ini`, rather
than inferred from token names. The player counters for RELATIVE and LOSTCITY are
list indices, not numeric substitutions. CITYNAME and TOP10 are converted with
`Utf8FormatName::TryCreate`; legacy name bytes are never interpreted directly as
UTF-8.

### Literal operations (16)

| Feature branch | Original literal | Return icon |
|---|---|---|
| `MQ_MontalbansHideout` | `Montalban's Hideout` | `MFI_Treasure` |
| `MFE_IncaTemple` | `Inca Temple` | `MFI_Temple` |
| `MFE_DesertedCabin1` / `MFE_DesertedCabin2` | `Deserted Cabin` | `MFI_Building` |
| `MFE_Geyser` | `Geyser` | `MFI_Geyser` |
| `MFE_DeadTrees`, `yPosLo % 3 == 0` | `Dead Tree` | `MFI_Trees` |
| `MFE_DeadTrees`, `yPosLo % 3 == 1` | `2 Dead Trees` | `MFI_Trees` |
| `MFE_DeadTrees`, `yPosLo % 3 == 2` | `3 Dead Trees` | `MFI_Trees` |
| `MFE_ArchRock`, `RV_ArchRock` / `RV_ArchRock2` | `Arch rock` | `MFI_Rock` |
| `MFE_ArchRock`, `RV_HorseshoeRock` | `Horseshoe rock` | `MFI_Rock` |
| `MFE_ArchRock`, `RV_StoneHead` | `Stone Head` | `MFI_Rock` |
| `MFE_ArchRock`, `RV_DesertedCabin` | `Deserted cabin` | `MFI_Rock` |
| `MFE_PalmTrees`, `yPosLo % 3 == 0` | `Palm Tree` | `MFI_Trees` |
| `MFE_PalmTrees`, `yPosLo % 3 == 1` | `2 Palm Trees` | `MFI_Trees` |
| `MFE_PalmTrees`, `yPosLo % 3 == 2` | `3 Palm Trees` | `MFI_Trees` |
| `MFE_StoneHead` | `Stone Head` | `MFI_StoneHead` |
| `MFE_TotemPole` | `Indian Totem` | `MFI_TotemPole` |

The `Stone Head` literal intentionally has two separate call sites: one in the
nested rock-variant switch and one for the standalone `MFE_StoneHead` feature.
Token-free sources use `FormatUtf8Literal`; token-bearing sources use
`FormatUtf8` with explicit `Utf8FormatArgument` kinds.

## Compatibility and failure behavior

The UTF-8 path is selected only when all of the following hold:

- the Modern build is active;
- `g_textFormatter.m_language == LANGUAGE_RUSSIAN`;
- `g_bTalkLikeAPirateDay` is false; and
- the active `StringTable` exists and reports a valid UTF-8 catalogue.

Non-Russian locales, Russian Pirate Day, missing/non-UTF-8 catalogues and non-Modern
builds retain the original legacy `SetText` operation and its original arguments.

Each source operation is an independent single-operation caption. The helper first
formats into an owning `Utf8Text` and then publishes the entire result with
`CopyUtf8TextToBuffer` into `g_strBuffer`. The copy checks the complete byte length,
reserves the terminating NUL, and writes nothing when the output does not fit.
Formatting, name-conversion, token validation or capacity failure returns to the
call-site, which executes that operation's original `SetText` exactly once. No
partial UTF-8 output is exposed, and no unrelated map/game operation is repeated.

The coordinate-derived `variant` formula, its treasure/rock index calculations,
the city lookup coordinates and call count, `yPosLo % 3` tree choices, feature
selection, empty default caption and every `MFI_*` return value are preserved.

## Existing rock-variant dispatch limitation

The nested `RV_ArchRock` switch contains source mappings for values 24–28.
However, the outer dispatch first assigns every positive feature-map cell to
`feature`. Consequently, only cell value 24 reaches the outer
`case MFE_ArchRock` (24) and its nested rock switch. Values 25, 26 and 27
instead collide with the outer `MFE_PalmTrees`, `MFE_StoneHead` and
`MFE_TotemPole` cases; value 28 falls through to the default case. For the
runtime fixture at `yPosLo == 1`, these cells therefore produce `2 Palm Trees`,
`Stone Head`, `Indian Totem` and an empty caption respectively, not their
nested rock-switch labels. This is existing `DescribeMapFeature()` behavior,
not introduced by the UTF-8 migration.

The migration preserves those nested labels and adds a runtime regression that
records the current outer-dispatch behavior for positive cell values 25–28. It
does not change dispatch or map generation to make those rock variants
reachable. A behavior-changing correction requires separate owner authorization
and is outside this task's scope. Runtime display of Horseshoe Rock and the
secondary rock labels therefore remains an existing limitation.

## Test coverage

`tests/test_map_features_utf8_migration.py` compiles the exact production
`DescribeMapFeature()` definition and the actual Modern UTF-8 helper definitions
from `MapFeatures.cpp`. It also compiles the production
`TextFormatter::FormatUtf8Literal`, `TextFormatter::FormatUtf8`,
`StringTable::LookupUtf8`, `Utf8FormatName::TryCreate`, and the UTF-8 core
implementation. Stubs are confined to the engine/global map state, city lookup
boundary and legacy `SetText` sink.

The scenarios cover:

- typed CITYNAME and TOP10 name conversion and translated output;
- TREASURE, ROCK, RELATIVE, LOSTCITY and TEMPLE list-index arguments and output;
- all token-free Russian literal labels;
- all three dead-tree and palm-tree choices;
- the reachable arch-rock branch and unchanged positive-cell dispatch for values 25–28;
- return-icon preservation, empty default output, NUL termination and no map/player/
  quest-state mutation;
- non-Russian, Russian Pirate Day and missing UTF-8 catalogue legacy routes;
- invalid name metadata, token-kind mismatch, out-of-range list index and output
  capacity failure, each with one original fallback operation and no partial
  UTF-8 prefix.

A Python source-contract check supplements, but does not replace, the production-linked
runtime harness. The harness does not run the interactive treasure-map renderer,
measure on-screen label layout, or establish visual parity in a complete game session.

## Verification record

Verification is recorded by the implementation PR and its CI run. The dedicated
Python test, full Python/tool test discovery, Linux build, native CTest suite and
Arch package build must be reported individually; a skipped or unavailable check
must not be described as passing.
