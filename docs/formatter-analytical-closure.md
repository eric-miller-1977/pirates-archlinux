# Formatter migration — consolidated analytical closeout

**Status:** historical analytical closeout; immutable analytical sections remain historical, and current implementation state is recorded in §9 (270/325 Package 3 operations migrated on main `ef193d43b0308e8baaab542df0ec6d007a8ceba5`, 83.1%).  
**Repository:** `knightofflamingsword-beep/pirates-archlinux`  
**Primary runtime and CI platform:** Linux / Arch Linux. Preserve the cl 13.10 / x86 matching-oracle compile path as a C++03-compatible non-`PIRATES_MODERN` branch.  
**Current source baseline used by the Package 3 audits:** `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`  
**Original Package 3 inventory baseline:** `d25baaae555ede05294f90f3c19cca7d2d2b918a`  
**Resources submodule baseline used by the font/text audits:** `9670b872380232611887a65837e1841314b07fe7`

> **Historical-snapshot note:** Sections 1–8 preserve the analytical closeout as it stood before the later implementation PRs. Their old implementation counts and pending-state statements are not the live ledger; use §9 and `docs/formatter-migration-roadmap.md` for the current state.

## 1. Executive conclusion

The Package 3 source inventory and all subsequent Package 3 analysis are now reconciled. Each of the 325 raw formatter operations has an implementation status or an accepted read-only disposition. That accounting does **not** mean every remaining call must be migrated.

- 55 operations have been migrated and merged in PRs #131 and #133.
- Package 3C adds a further 68 operations on the feature branch `feat/formatter-package3c-townleaders-towngossip`; the branch is based on upstream main `db945a6713508994d1a7ddaccb57c8e2bacd58e5`. PR review and Linux/Arch validation remain pending.
- 202 raw operations outside Package 3C remain in the source inventory. They are classified across accepted read-only packages and two separately scoped residual candidates.
- Package 3D–3F and the two residuals have not been implemented.
- The two residuals are technically suitable UTF-8 candidates. Russian translation coverage for shared refusal literals is deferred outside the UTF-8 migration; current English-source fallback remains unchanged.
- The overall Package 3 analytical exit gate remains open for Package 3D–3F and the two residuals. Package 3C implementation was explicitly authorized as a separate task; this closeout does not authorize implementation beyond that scope.

The six historical formatter-core compatibility gaps have individual dispositions in [the gap-disposition report](formatter-core-six-gap-disposition.md). They are not one blanket blocker: buffer publication is mandatory per consumer, literal API selection is constrained, and several global characterization suites are deferred until language expansion or legacy-path retirement.

## 2. Reconciled Package 3 inventory — historical implementation snapshot

The original inventory enumerates 325 direct `g_textFormatter.SetText` / `AppendText` calls across seven town source files: 200 `SetText` and 125 `AppendText`. Its original audit baseline is retained in the inventory document; the subsequent focused Package 3 audits use the current source baseline listed above.

**Historical implementation snapshot:** the implementation-status column below records the state at the original analytical closeout, before the later migrations in PRs #135–#156. It is retained as historical evidence only. For current progress and remaining scope, use §9; the figures in this table must not be read as the current ledger.

| Group | Scope | Raw operations | Analytical status | Implementation status |
|---|---|---:|---|---|
| 3A | TradeScreen + Shipwright labels/prompts | 35 | Completed | Merged, PR #133 |
| 3B | TownMenu::VisitTown | 20 | Completed | Merged, PR #131 |
| 3C | TownLeaders (58) + TownGossip (10) | 68 | Accepted audits; complete implementation and tests on feature branch | PR/CI pending |
| 3D | Tavern narrative state machines | 84 | Accepted read-only audit; B1 closed for ordinary stock-game reachability | Not implemented |
| 3E | Governor dialogue | 83 | Accepted read-only audit; B1 stock path resolved; B14 and side-effect constraints recorded | Not implemented |
| 3F | VisitMerchant (3), DivideLoot (20), TradeScreen prize-ship panel (10) | 33 | Accepted read-only audit | Not implemented |
| Residuals | TradeScreen fleet-full warning (1), Shipwright refusal (1) | 2 | Both accepted as UTF-8 migration candidates | Not implemented |
| **Total** |  | **325** | **55 implemented; all 270 remaining operations have an analytical disposition** | **55 merged; 270 not migrated** |

PR #132 separately migrated six IntroScene narrative captions (Package 4A). Those six captions are not part of the 325-operation Package 3 inventory.

The remaining raw count is `325 - 55 = 270`. This is an inventory count, not a recommendation to mechanically migrate all 270 calls.

## 3. Accepted package findings

### Package 3C — TownLeaders and TownGossip

The 58 TownLeaders operations and 10 TownGossip operations have accepted read-only audits and are now implemented together on one feature branch. The original source-fragment counts are preserved: TownLeaders 36 Set + 22 Append; TownGossip 6 Set + 4 Append. Every source operation has an independent typed-formatter call and a corresponding legacy text-only fallback callback. Under `PIRATES_MODERN`, failed staging logs the source fragment and replays the complete legacy chain. Under the matching configuration, each site compiles to its direct original `SetText`/`AppendText` call; the `ListNearbyColonies` helper signature also retains its original parameter list. No lambda, `std::function`, `std::optional`, `std::string_view` or `std::vector` dependency leaks into that branch. No gameplay mutation, RNG or scene transition is captured for replay.

The cross-cutting follow-up resolved the previously open token and producer checks:

- `@TOP10`: TownGossip, TownMenu::VisitTown and Tavern independently produce rival-pirate indices in `[1, TOP_PIRATE_COUNT)`, i.e. 1–9, for ordinary stock-game state. Quest consumers do not enforce the lower bound themselves; the conclusion relies on valid producer-created state. Malformed or externally edited records remain outside this proven contract.
- `@UPGRADE` and `@UPGRADED`: both Russian lists have eight semantically aligned values for zero-based upgrade indices 0–7. TownGossip and Shipwright pass the same index to both tokens. `VillainQuests.cpp` is an additional `@UPGRADE` consumer. The reciprocal `Link` metadata in `text.ini` is not read or validated by `TextFormatter::LoadTokens()`; ordered value rows are the actual pairing contract.
- Test boundary: the new `formatter_package_3c_check` target compiles real `TownLeaders.cpp`, `TownGossip.cpp`, the production formatter/StringTable/UTF-8/name/wrapping stack, and real Russian resources. Narrow scene/audio/MessageBox/gameplay seams are supplied by test support. `TownScene.cpp` and `PirateCaptainEncounter.cpp` are excluded; L4–L6 use a non-null fake `SceneModel` with deterministic null `GetAnimation()` for the pre-MessageBox duration read.
- The target registers 18 native scenarios (including the accepted L1–L7 matrix, TownGossip branches, all eight upgrade/effect pairs and leader side-effect cases), plus separate static 87-key catalogue and 68-operation source-scope CTest contracts. The latter checks both the modern replay callbacks and matching direct legacy calls. The matching branch is statically checked for the absence of modern-only C++11/17 facilities; the cl 13.10 compiler itself is not available in Linux CI and is not claimed as executed.

The accepted 87-key TownGossip catalogue audit found 86 entries preserving source placeholder order and one benign reorder, `306D04D1`. The `D17701D0` branch-B control preserves source order. The FEMALE `CITYNAME` index 1 is the starting/observed city; MALE `CITYNAME` index 2 is the destination. Static catalogue-contract validation remains distinct from runtime formatter placeholder handling.

### Package 3D — Tavern

The accepted audit covers 84 direct operations (55 `SetText`, 29 `AppendText`) and records the complete dialogue/helper ownership, text fragments, side effects, token producers, buffer boundaries and a proposed 37-scenario production-linked test matrix.

B1 is closed for the ordinary unmodified stock-game path:

- The monthly invasion path creates a `Mission` in `g_missions`, not an active `DeliveryMission` in `g_deliveryMissions`.
- The recorded upstream original-image scan reports no active `g_deliveryMissions.type/targetCity` writes in either examined compile. The scan script itself is untracked in the upstream repository and could not be independently rerun; this remains recorded upstream reverse-engineering evidence, not a test executed in this audit.
- No confirmed out-of-bounds access is established in normal stock gameplay. For records from a save editor, mod, memory patch or other nonstandard source, the `delivery.ship` field contract remains unknown. Do not invent a nation-index or ship-index interpretation, clamp the value, or alter the shared postlude on an assumption.

The helper `DescribeNearbyDeliveryMission()` remains side-effecting for other supported delivery types. A formatting fallback must not invoke it a second time. Other helper/chain owners that can create quests, ships or mutate state must also be treated as one-shot actions rather than replayable formatting functions.

The 37-scenario test matrix is proposed only; it has not been implemented or executed.

### Package 3E — Governor

The accepted audit covers 83 operations (45 `SetText`, 38 `AppendText`), O01–O83 and the corrected C01–C13 control-flow/ownership map.

Implementation constraints that must remain explicit:

- The shared B1 result is the same as Tavern: `MT_NationAttacksTown` is not produced as an active stock-game `DeliveryMission`; external edited/modded records remain outside the established field contract.
- B14: O75/O76 conditionally replace the buffer for their specific detailed types, but the active-mission consumer path is unconditional. For other detailed types, existing `g_strBuffer` contents may carry forward into `WordWrap`, `ShowGovernorBox` and the route consumer. Do not clear the buffer or skip the consumers on an unrecognized type.
- `DescribeNearbyDeliveryMission`, `CreateMendozaQuest` and `ReceiveGiftFromDaughter` are side-effecting owners. Keep their complete owner chains on the legacy path until a one-shot action result and pure cached text/replay boundary exist. Never repeat mission creation, RNG, scene changes or player-state mutation to recover a formatter failure.

The G3E-01–G3E-35 test matrix is proposed only; no test/build/game run was performed for it.

### Package 3F — exceptional dialogue chains

The accepted audit covers 33 operations: VisitMerchant (3), DivideLoot (20) and the TradeScreen prize-ship panel (10). It records refusal selection, fragment order, state and choice semantics, share formulas, repeated RNG conditions, crew/cargo consequences and fleet-slot invariants.

Do not fold these chains into the two residual operations. Do not repeat the accepted 33-operation audit without a concrete source discrepancy. Its proposed test matrix is not an executed test suite.

## 4. Separately scoped residual dispositions

### TradeScreen — `Your fleet is full.`

The warning is drawn only when `g_player.nShips == FLEET_SIZE && !m_prizeOffered`; merchant mode returns before it. It is outside the Package 3A Headless compile-time draw guard and is therefore testable in the existing Headless Package 3A consumer target.

The checked-in Russian catalogue already contains hash `E4D7E39C`:

`Your fleet is full.` → `Во флоте нет места для новых кораблей.`

The existing `TryPackage3ASetLiteral()` helper provides the correct literal formatting and publishes the complete UTF-8 value to `g_strBuffer`, which the following `MeasureTextScaled` and `DrawHudText` calls consume. Preserve the existing HUD size, geometry, alignment and colour. The proposed test needs a small `DrawHudText` capture because the current test stub is a no-op.

The audit records one narrow missing-catalogue/Pirate-Day fallback caveat; the current Russian entry exists. The operation is accepted as a UTF-8 candidate, not implemented.

### Shipwright — dynamic PirateHunter / CaptainGrudge refusal

The single `SetText(refusal)` operation can receive either of two ASCII global literals from `Challenge.cpp`:

- PirateHunter, source hash `EC07CDB5`;
- CaptainGrudge, source hash `14F2B6ED`.

Neither exact key appears in the current Russian static or dynamic TSV catalogues. The current Russian path therefore falls back to the English source text. A similar but source-less `FC316DB7` row (“Прочь, грязный пират!”) is not the same key and must not be reused by guess.

Selection priority remains: PirateHunter when pirate favour is below -1; otherwise CaptainGrudge only when the pure `HasHavenCaptainGrudge(cityIndex)` predicate returns true. That predicate scans rival-pirate slots 1–9 and checks the resident captain's treasure flag; it has no gameplay side effects or RNG. Preserve `WordWrap(48, 0)`, the no-timeout MessageBox contract, scene callback and immediate return from `Shipwright::Run()`.

The UTF-8 candidate uses `TryFormatUtf8LiteralToBuffer()` for Russian when `g_bTalkLikeAPirateDay` is false, with the original legacy `SetText(refusal)` path on formatting failure, for non-Russian languages, and for pirate-day mode. The normal Russian language-selection path does not enable pirate-day or Canadian-English decorations; the explicit global guard preserves an unusual/stale state.

The globals are shared with TownMenu::VisitMerchant and Tavern consumers. Russian translation coverage is outside this UTF-8 migration; no catalogue wording or entries are changed, and the current English-source fallback remains. Translation can be reviewed separately. The separate Headless=false helper-test design is recorded but not implemented.

## 5. Shared migration contract for every future implementation

1. **Keep source fragments separate.** Every original `SetText` / `AppendText` fragment has its own lookup and placeholder resolution. Do not combine source fragments before translation.
2. **Preserve buffer ownership.** Legacy formatter calls mirror into `m_output` / `g_strBuffer`; the new UTF-8 APIs return `Utf8Text` and do not publish there automatically. Explicitly publish the complete result before any `WordWrap`, measure, draw, MessageBox or helper that reads the game buffer.
3. **Fallback is whole-chain and atomic.** Stage the complete logical chain. If formatting, validation, conversion or copy fails, discard the entire staged chain and replay all formatting fragments through the legacy path. Never publish a UTF-8 prefix followed by CP1251 legacy bytes.
4. **Never replay side effects.** A helper that creates missions/ships, changes flags, consumes RNG, changes scene state or mutates player state must run at most once. Cache a pure text result or keep the complete owner chain legacy.
5. **Respect language hooks.** Use the established Russian-only UTF-8 gate where the consumer audit confirms it; keep non-Russian paths legacy. The legacy `OnTextFormatted` hook handles English Pirate-Day substitutions and Canadian “, eh?” decoration; the Russian path normally does not activate those decorations. Retain explicit fallback where the audited consumer needs it.
6. **Respect literal hashing.** `FormatUtf8Literal` hashes raw UTF-8 source bytes, whereas the legacy catalogue lookup uses configured legacy-codepage bytes. ASCII source literals have matching bytes; non-ASCII literal sources can silently miss. Use the typed/tokenized path where it preserves the legacy lookup key, or retain legacy behavior until the mismatch is explicitly tested and resolved.
7. **Preserve wrapping and UI order.** Keep the exact `WordWrap` width/indent, buffer publication point, MessageBox/box consumer, dimensions and choice handling.
8. **Keep gameplay and serialization invariants out of scope.** Do not change global `String` / `WideString` semantics, save layout/P64X schema, FPK IDs/CRCs, resources, fonts, input or quest/gameplay behavior as an incidental formatter migration.
9. **Use producer-backed token domains.** Preserve the proven `@TOP10` and upgrade index domains, and trace other tokens to the actual producer rather than assuming a generic valid range.

## 6. Test evidence and limits

### Existing merged consumer evidence

- Package 3A registers 15 production-linked CTest scenarios in `formatter_package_3a_check`, using real TradeScreen/Shipwright consumer paths, formatter, StringTable, wrapping and Russian catalogue fixtures.
- Package 3B registers 15 production-linked CTest scenarios in `townmenu_visit_utf8_check`, using the real VisitTown path.
- IntroScene Package 4A exercises six captions through production shared caption/formatter helpers; it does not compile the complete engine-heavy `IntroScene.cpp`.
- PR-level CI records for #131, #132 and #133 are documented in `docs/testing-baseline.md`; do not report skipped post-merge jobs as executed successes.

### Implemented on the Package 3C feature branch; validation pending

- Package 3C production-linked TownLeaders/TownGossip target and L1–L7/TownGossip cases are implemented and registered. The static catalogue and source-scope checks are separate CTest entries. No local build or CTest execution is claimed; the upstream PR's Linux/Arch workflow must validate them.

### Proposed but not implemented

- Package 3D Tavern 37-scenario matrix.
- Package 3E Governor G3E-01–G3E-35 matrix.
- Package 3F exceptional-dialogue tests.
- TradeScreen fleet-full HUD draw capture.
- Separate Headless=false Shipwright refusal-helper target and scenarios.

No local `./build.sh`, Package 3C target build or CTest execution has been performed in this execution environment. The feature branch's Linux/Arch workflow must run the full build and the `^game\.formatter_package_3c\.` CTest filter; skipped checks must be reported separately. A registered test is not evidence that it passed. No game run or visual parity check is claimed.

### Formatter-core compatibility gap dispositions

The six historical gaps are individually classified in [the canonical disposition report](formatter-core-six-gap-disposition.md). The current migration requirements are:

- Every migrated consumer proves complete g_strBuffer publication, SetText/AppendText semantics, wrapping order and whole-chain fallback.
- FormatUtf8Literal is used only for pure-ASCII literals without @; use FormatUtf8(source, {}, output) for non-ASCII source text.
- English/non-Russian consumers remain on the legacy path until hook and language-table behavior are explicitly addressed.
- A global side-by-side parity suite, broad hook/legacy-quirk characterization and the CP1251-invalid-list fixture are deferred to the conditions stated in the disposition report.

The #131/#133 consumer tests are existing evidence for their own callers; they do not claim global core parity. No new tests were run in this closeout.

## 7. UTF-8 migration scope — refusal translations deferred

Russian translations for the nine shared refusal literals are not part of the UTF-8 migration: IndianNoHelp, IndianNoRisk, IndianCruel, AbbotNoHelp, PirateHunter, HavenPlunder, CaptainGrudge, MerchantEnemy, and MerchantVillain.

No translation text or catalogue row is added in this workstream. The current English-source fallback remains unchanged. This is a scope separation, not a decision that the English wording must remain permanently; localization can be reviewed as a separate task after the technical migration.

## 8. Analytical exit-gate status

**Reconciled:** the 325-operation source inventory, the 55 merged operations, the 270 remaining raw operations and their package/residual dispositions. Shared caller chains, buffer ownership, token domains, major side-effect constraints and test-harness boundaries are recorded in the linked package reports.

**Still open:** PR review and Linux/Arch build/CTest proof for the implemented Package 3C branch; implementation/build proof for Package 3D–3F and residual test harnesses; and owner review for those separately scoped tasks. The Package 3C implementation was explicitly authorized by the user's implementation task; that authorization does not extend to other packages. The six formatter-core questions now have documented dispositions; they do not all block incremental Russian consumer migrations.

**Decision:** Package 3C is implemented on a feature branch and awaits one coherent upstream PR review plus CI validation; it must not be merged until the required checks pass and the owner directs merge. Package 3D–3F and the two residuals remain read-only analysis and are not authorized by the Package 3C task.


## 9. Current implementation follow-up after PR #156 — 2026-12-28

**Verified upstream main / PR #156 merge commit:** `ef193d43b0308e8baaab542df0ec6d007a8ceba5`.  
**PR:** [#156 — Integrate pending UTF-8 formatter migrations](https://github.com/knightofflamingsword-beep/pirates-archlinux/pull/156).  
**PR-level CI:** [#958](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52232507050) — completed successfully.  
**Resources submodule:** `9670b872380232611887a65837e1841314b07fe7`.  
**Historical source inventory:** 325 raw operations across seven source files.

The current implementation ledger supersedes earlier implementation snapshots in this document. Sections 1–8 preserve the accepted historical analysis and their original baselines; their historical counts and recommendations are not current implementation status.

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

The 28 Governor migrations are:
- C02/O07–O18: 12 operations.
- C05/O29–O31: 3 operations.
- C06/O32–O33: 2 operations.
- C07/O42–O43: 2 operations.
- C08/O53–O58: 6 operations.
- C09/O60–O62: 3 operations.

All 55 remaining operations belong to Governor Package 3E. C10/O64–O68 (suitor duel invitation and choices) and C11/O70–O71 (lost-duel response) are the next bounded implementation candidate and are not migrated.

Package 3F is complete: VisitMerchant 3/3, DivideLoot 20/20, and the TradeScreen prize-ship panel 10/10. The two separate residual operations are complete as well: TradeScreen fleet-full warning and Shipwright refusal.

### PR #156 validation evidence

CI #958 ran against PR head `233500473dec95d93f848f7a6d7e8d6044f604cd` and completed with conclusion `success`:
- Python/tool tests — passed.
- Localization tests — passed.
- Russian catalogue validation — passed.
- Linux/Arch build — passed.
- Native CTest — **186/186 passed**.
- Arch package build — passed.

This records automated CI and production-linked tests only. It does not claim that every migrated scene was exercised interactively or that rendered visual parity was verified. The broader Tavern 37-category matrix and in-game visual sign-off remain incomplete.

The original analytical findings, source evidence, and immutable audit baselines above are retained as historical records. No source analysis or accepted audit is rewritten by this status update.
