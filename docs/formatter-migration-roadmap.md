# Formatter migration roadmap — plan after analytical closure

**Status:** Six PRs (#159, #161–#165) have been squash-merged into upstream `main`. The merged Package 3 ledger is **277/325 (85.2%)**, with **35/83 Governor operations migrated and 48 remaining**. G3E-12 implements O34/O35 on `feat/governor-estate-utf8-o34-o35`; that branch ledger is **279/325 (85.8%)**, with **37/83 Governor operations migrated and 46 remaining after integration**. Three additional consumer migrations outside the historical Package 3 census add **102 operations**: TreasureMaps (5), MapFeatures (22), and EventLog (75). Test-only PRs #159 and #161 add regression coverage without changing the Package 3 operation count.
**Current upstream main:** `cb563b2c593667aa80db4e2a948ce153990b9ac3` (upstream documentation refresh after PR #165).  
**Historical audit baseline:** e5c2cc66c9fa67a8c6df719efb137b207a1d45a5  
**PR #156 historical merge commit:** `ef193d43b0308e8baaab542df0ec6d007a8ceba5`  
**Resources submodule:** 9670b872380232611887a65837e1841314b07fe7  
**Platform:** Linux/Arch only.  
**Remaining Package 3 inventory:** 48 Governor operations on merged `main`.

| PR | Scope | Squash merge commit | Individual CI |
|---|---|---|---|
| [#159](https://github.com/knightofflamingsword-beep/pirates-archlinux/pull/159) | TextFileStream short-read / malformed UTF-16 tests | `c6b5f213458b0ef86dc740e421125342c5d0559a` | [#52236344227](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52236344227) — passed |
| [#161](https://github.com/knightofflamingsword-beep/pirates-archlinux/pull/161) | StringTable TSV/hash parser edge tests | `3951a5f91db2c20ff3b2aa6cc1d27090c98b545d` | [#52237543898](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52237543898) — passed |
| [#162](https://github.com/knightofflamingsword-beep/pirates-archlinux/pull/162) | Governor C10/C11, 7 operations | `7adafef3c7e5f907a5f9a0537c59b2bc0a0d7bf1` | [#52240695102](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52240695102) — passed |
| [#163](https://github.com/knightofflamingsword-beep/pirates-archlinux/pull/163) | TreasureMaps, 5 operations outside Package 3 | `abf9e273c3cca352239d3dc37531ceedeb74019b` | [#52240370296](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52240370296) — passed |
| [#164](https://github.com/knightofflamingsword-beep/pirates-archlinux/pull/164) | MapFeatures, 22 operations outside Package 3 | `a7eb22f8b7518092da14a0beea2e92cfec5b0d94` | [#52240974000](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52240974000) — passed after correcting the TOP10 test fixture |
| [#165](https://github.com/knightofflamingsword-beep/pirates-archlinux/pull/165) | EventLog, 75 operations outside Package 3 | `53d5bc68fcda1315fe76ee6397f0d6e02f8fd8b1` | [#52243537557](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52243537557) — passed |

All six PRs were squash-merged. Their changed files were disjoint, and the repository has no remaining open PRs as of this update.

**Integrated main CI:** [run #52245308801](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52245308801) is the post-merge workflow for `53d5bc68fcda1315fe76ee6397f0d6e02f8fd8b1`. At the time of this documentation update, Python/tool tests, localization tests and Russian catalogue validation have passed; the Linux/Arch build is still running, and native CTest plus Arch package build have not yet completed. Do not treat the integrated run as green until its final conclusion is success.

## 1. Current inventory and status

Package 3 retains its historical census of 325 raw formatter operations across seven source files. The current merged-main ledger after PR #162 is:

| Group | Total | Migrated | Remaining |
|---|---:|---:|---:|
| 3A | 35 | 35 | 0 |
| 3B | 20 | 20 | 0 |
| 3C | 68 | 68 | 0 |
| 3D | 84 | 84 | 0 |
| 3E Governor | 83 | 35 | 48 |
| 3F Exceptional dialogues | 33 | 33 | 0 |
| Separate residuals | 2 | 2 | 0 |
| **Total** | **325** | **277** | **48** |

**Merged upstream main: 277/325 (85.2%).** The 35 migrated Governor operations are C02/O07–O18 (12), C05/O29–O31 (3), C06/O32–O33 (2), C07/O42–O43 (2), C08/O53–O58 (6), C09/O60–O62 (3), C10/O64–O68 (5), and C11/O70–O71 (2). Upstream `main` has 48 remaining Governor operations.

Package 3F is complete: VisitMerchant 3/3, DivideLoot 20/20, and the TradeScreen prize panel 10/10. The two separately scoped residuals are also complete: TradeScreen fleet-full warning (1) and Shipwright refusal (1). See [the full Package 3F audit](formatter-package-3f-exceptional-dialogues-audit.md).

PR #156's Governor implementation comprises:
- C02/O07–O18: diplomatic summary, 12 operations.
- C05/O29–O31: Letter of Marque, 3 operations.
- C06/O32–O33: Governor promotion, 2 operations.
- C07/O42–O43: fencing-master offer, 2 operations.
- C08/O53–O58: jewelry request/response, 6 operations.
- C09/O60–O62: fiancé challenge, 3 operations.

The 48 operations remaining on merged upstream `main` all belong to Governor Package 3E. C10/O64–O68 and C11/O70–O71 are implemented, CI-validated, and merged in PR #162.

The original 325-operation source census and accepted read-only audits remain immutable. The current count is an implementation ledger, not blanket authorization for any further migration.

## 2. Read-only analytical closure and owner review

The accepted Package 3 analysis remains reconciled in [docs/formatter-analytical-closure.md](formatter-analytical-closure.md). Its original audit baselines are historical and remain unchanged. The merged upstream `main` at `53d5bc68fcda1315fe76ee6397f0d6e02f8fd8b1` includes PR #162 and is at 277/325.

PR #156 is merged. Its final PR-level CI run [#958](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52232507050) completed successfully:
- Python/tool tests passed.
- Localization tests and Russian catalogue validation passed.
- Linux/Arch build passed.
- Native CTest passed **186/186**.
- Arch package build passed.

Keep the evidence categories distinct: CI success establishes the recorded automated checks; production-linked tests establish only their exercised runtime paths; neither establishes complete interactive game or visual parity. The Tavern 37-category matrix and in-game visual sign-off remain partial. The Package 3F scene harness limits are recorded in its audit and in [the testing baseline](testing-baseline.md).

Do not repeat accepted source analysis without a concrete discrepancy. Preserve historical audit snapshots, shared migration invariants, and evidence boundaries.

## 3. Package status and remaining implementation sequence

The provisional order follows the accepted Package 3 inventory. Once the owner authorizes implementation, adjust sequencing only for a concrete dependency or risk found during implementation review; do not reopen accepted audits without a source discrepancy.

### Stage 3C — TownLeaders + TownGossip (complete, PR #135)

- TownLeaders: 58 operations; all operations migrated through the town-only typed UTF-8 chain adapter.
- TownGossip: 10 operations; all operations migrated with independent typed lookups and preserved helper return/buffer semantics.
- Combined inventory: 68 operations, implemented and merged in PR #135. The production-linked native CTest suite and static catalogue/source-scope contracts passed the required Linux/Arch CI.

Detailed TownGossip audit: [formatter-package-3c-towngossip-audit.md](formatter-package-3c-towngossip-audit.md). The implementation was completed and merged in upstream PR #135 after its Linux CI jobs passed. TownLeaders TL-A / TL-B / TL-C remain internal coverage groupings, not separate PRs. The target compiles the real two production TUs with narrow scene/UI/gameplay seams; TownScene and PirateCaptainEncounter renderers remain outside the test.

### Stage 3D — Tavern (complete, PR #136)

- Inventory: 84 original operations; read-only audit accepted at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Full evidence: [formatter-package-3d-tavern-audit.md](formatter-package-3d-tavern-audit.md).
- B1 is closed for unmodified stock-game reachability; no active `MT_NationAttacksTown` `DeliveryMission` producer is established. External edited/modded record semantics remain unknown; OOB is not confirmed.
- Merged upstream PR #136 at `a6b592a3cb53844fd5ad6ebd97779789758912b2`; final CI #844 passed the complete workflow.
- 84/84 original formatter operations are migrated (55 `SetText`, 29 `AppendText`); no direct legacy formatter calls remain in `VisitTavern`. Two additional raw newline appends use `AppendRawLiteral` (typed staging in Modern, original `strcat` in Matching). All 17 `WordWrap` and seven `WordWrapToThreeLines` sites publish atomically through the adapter.
- `DescribeLogEvent`, `DescribeNearbyDeliveryMission` and `CreateRaymondoQuest` use optional text sinks; only their formatter operations are replayable. Event selection, delivery launch/name/rumour mutations, Raymondo ship/quest creation, RNG and log mutations stay outside fallback callbacks. `CommentAboutDaughterOrUpgradeOrGoods` retains its original one-or-two call short-circuit and independent buffer ownership.
- The Linux production-linked target compiles and executes the real `Tavern.cpp`, `TextFormatter`, `WordWrap`, EventLog/delivery producers and real Russian resources through narrow headless seams. Thirty-six production-linked Package 3D CTest scenarios cover typed names/raw separators, event and delivery chains, delivery-type/side-effect behavior, non-Russian replay, actual scene leave, hostile-haven refusal, the four intro variants, five bartender remarks, captain refusal and barmaid apology. CI #844 passed 110/110 native tests, Linux/Arch build and package build. No visual parity check or full 37-category matrix is claimed.
- Do not invent a stock `DeliveryMission` fixture or infer a modded field contract. The 37-category matrix remains partial; `docs/testing-baseline.md` maps every audit ID to existing evidence and remaining gaps. PR #136 is merged; no complete visual/gameplay parity is claimed.

### Stage 3E — Governor (partial: 35/83 migrated on merged main)

- Inventory: 83 operations; immutable read-only audit baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- PR #156 completed C02/O07–O18 (12), C05/O29–O31 (3), C06/O32–O33 (2), C07/O42–O43 (2), C08/O53–O58 (6), and C09/O60–O62 (3): 28 operations.
- PR #162 is now merged at `7adafef3c7e5f907a5f9a0537c59b2bc0a0d7bf1`. It adds C10/O64–O68 (5) and C11/O70–O71 (2), bringing Governor to **35/83 migrated; 48 remain**. Its CI [#52240695102](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52240695102) passed Python/tool tests, localization, Russian catalogue validation, Linux/Arch build, native CTest and Arch package build.
- G3E-12 on branch `feat/governor-estate-utf8-o34-o35` migrates O34/O35, bringing the branch implementation count to **37/83 Governor operations** and leaving **46** after integration. The merged baseline remains 35/83 until this PR merges.
- O34/O35 keep separate dynamic source keys and independent typed `Number` lookups. The Russian/non-Pirate-Day gate is based on the `OnTextFormatted` audit. Non-Russian and Pirate Day retain the legacy hook. A single selected `SetText` callback runs before estate/gameplay mutations on failure; `WordWrap(48, 0)` remains at the original box boundary.
- Preserve the audit's B14 conditional overwrite/unconditional consumer behavior and buffer carry-forward. Side-effecting helper ownership remains outside formatter fallback/replay.
- Do not infer interactive in-game or visual parity from production-linked tests.

### Stage 3F — Exceptional dialogues (complete: 33/33 operations migrated)

PR #156 completes the accepted 33-operation scope:
- VisitMerchant: 3/3, including the six selected refusal alternatives and the shared typed `NATIONALITY` fallback.
- DivideLoot: 20/20.
- TradeScreen prize-ship panel: 10/10.

The production-linked coverage compiles and exercises the real DivideLoot control flow and the TradeScreen prize-panel draw block behind narrow test switches. Runtime scenarios cover the forced-retirement and new-voyage paths, selected RNG/side-effect invariants, prize selection and panel branches, plus UTF-8/legacy fallback. VisitMerchant's production formatter helpers are exercised with source-contract checks for callsites; the full VisitMerchant/leader scene entry is not executed by the harness. Stubs at engine boundaries do not validate the internals of those engine functions. See the [Package 3F audit](formatter-package-3f-exceptional-dialogues-audit.md).

### Separately scoped residuals (complete in PRs #140 and #141)

The two raw residual operations remain separately accounted for and are now implemented: TradeScreen fleet-full warning in PR #140, and Shipwright's dynamic PirateHunter/CaptainGrudge refusal in PR #141. Their focused audits remain linked above; CI #853 and #871 passed. The Shipwright harness exercises the production helper and non-Headless guard, not the full interactive Run loop. Refusal translations remain deferred; the current English fallback is unchanged.

### Consumer migrations outside the 325-operation Package 3 census (merged)

These migrations are tracked separately and must not be added to the Package 3 denominator:

| PR | Consumer | Operations | Merge commit |
|---|---|---:|---|
| #163 | TreasureMaps | 5 | `abf9e273c3cca352239d3dc37531ceedeb74019b` |
| #164 | MapFeatures | 22 | `a7eb22f8b7518092da14a0beea2e92cfec5b0d94` |
| #165 | EventLog::FormatLogbookEntry | 75 (1 SetText + 74 AppendText) | `53d5bc68fcda1315fe76ee6397f0d6e02f8fd8b1` |
| **Total** | | **102** | |

All three use the established typed UTF-8 formatting infrastructure with their documented Russian Modern / non-Pirate-Day gates, bounded output publication and original legacy fallback behavior. Their focused migration records are [TreasureMaps](treasure-maps-utf8-migration.md), [MapFeatures](map-features-utf8-migration.md), and [EventLog](event-log-utf8-migration.md).

## 4. Shared implementation contract

Subject to the final audit and owner approval, every consumer migration should follow these rules:

- Use the established UTF-8 formatter APIs; do not redefine global String / WideString semantics or redesign the formatter core as part of a consumer migration.
- Preserve the established Russian-only UTF-8 gate where the consumer audit confirms it. Keep non-Russian behavior on the legacy path unless an explicit, separately reviewed decision changes that contract.
- Stage UTF-8 output and publish only complete logical chains. On conversion, formatting, validation or publication failure, discard the staged chain and replay the entire chain through the legacy path. Never mix UTF-8 and CP1251 fragments or expose partial output.
- Preserve SetText overwrite and AppendText append semantics, output buffer ownership, NUL termination, capacity handling and the exact placement of WordWrap.
- Use typed token APIs and validate indices before conversion to unsigned sizes. Preserve current missing-key, gender and plural fallbacks; do not invent catalogue entries in a formatter migration.
- Audit OnTextFormatted per consumer. Do not assume the legacy hook is irrelevant without tracing its language/date/global-state conditions.
- Preserve selection indices, cancel/Escape paths, gameplay side effects, mission/state transitions and all non-formatting behavior.
- Keep existing known hazards out of scope unless a separate task explicitly authorizes their correction.

## 5. Test and PR strategy

For each approved coherent migration group:

1. Add a native CTest target that compiles and exercises the actual production consumer and formatter implementation.
2. Use only narrow link-time stubs at engine/render/audio/world boundaries. Do not replace production formatting behavior with test-only reimplementations.
3. Cover real Russian catalogue data, translated and missing-key cases, gender/plural fallbacks, literal-only formats, complete append chains, wrapping order, non-Russian legacy behavior and whole-chain fallback after injected failures.
4. Keep Python/source assertions supplementary; they do not substitute for production-linked behavior tests.
5. Run the Linux/Arch build and the group's native CTest suite. Report skipped checks accurately.
6. Put consumer implementation, its production-linked tests and directly related documentation in one PR for that coherent migration group. Do not split internal stages into separate PRs, and do not combine unrelated consumer migrations merely to reduce PR count.
7. Do not merge until reviewed and required CI checks are green.

## 6. Explicit project guardrail

**Implementation authorization is task-scoped.** Package 3A–3D, Governor C02/C05/C06/C07/C08/C09/C10/C11 (35 operations), all 33 Package 3F operations and both separate residuals are merged. The Package 3 remainder is 48 Governor operations. TreasureMaps, MapFeatures and EventLog are also merged as 102 additional operations outside the 325-operation Package 3 census. Refusal translations remain deferred; preserve the English-source fallback. The six formatter-core gaps retain their individual dispositions. The broader 37-category Tavern matrix and in-game visual sign-off remain outstanding.

## 7. Related records

- docs/formatter-package-3-inventory.md — line-level 325-operation inventory and current package status.
- docs/formatter-analytical-closure.md — owner-review synthesis of all Package 3 audits, residual dispositions, shared invariants, test evidence and remaining decisions.
- docs/utf8-migration-audit.md — consolidated UTF-8 migration findings and invariants.
- docs/testing-baseline.md — existing production-linked test coverage and CI evidence.
- docs/formatter-compatibility-audit.md — legacy/modern formatter compatibility gaps.


## 8. Current integration evidence — 2026-12-28

All six individual PR workflows passed before merge. The post-merge workflow [#52245308801](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52245308801), attempt 2 on code head `53d5bc68fcda1315fe76ee6397f0d6e02f8fd8b1`, completed successfully: Python/tool tests, localization tests, Russian-catalogue validation, Linux/Arch production build, and native CTest **199/199** all passed. The Arch package-build step was intentionally skipped because this run was triggered by `push` to `main`; `.github/workflows/ci.yml` runs that packaging step only for `pull_request` or `workflow_dispatch`. This is a successful integrated build/test run, but it does not claim a package artifact was produced.


### G3E-12 — estate award O34/O35 (implementation branch)

The focused branch `feat/governor-estate-utf8-o34-o35`, created from task baseline `22b1c4ed917390c92df62c450a1386627a601ce1` and updated to include upstream `cb563b2c593667aa80db4e2a948ce153990b9ac3`, migrates the first-estate grant (O34) and estate increase (O35). Its branch ledger is 37/83 Governor operations; the merged-main ledger remains 35/83 pending PR integration.

The two original English fragments remain distinct and retain independent dynamic catalogue lookups. Each uses a typed `TownUtf8Chain::Argument::Number` for the snapshotted acreage `standing * s_governorAcresPerFavor`. The gate is Russian and not Pirate Day: `FormatUtf8` bypasses `OnTextFormatted`, whose legacy hook applies Pirate Day substitutions/prefixes and the Canadian `, eh?` suffix. Other locales and Pirate Day therefore keep the original `SetText` path.

The complete selected text is published at the original SetText position, before the estate and scene side effects. On a typed-format failure, only the selected original SetText callback is replayed; estate mutation, animation, WordWrap(48, 0), flash, message box, bugfix sound cleanup and national-favor mutation each execute once in their original order. The existing Modern promotion-favor reset remains after the estate sequence and is shared with the production-linked scenarios.

The existing `formatter_package_3e_governor_check` target adds eight O34/O35 scenarios and a supplementary source contract. It exercises the real Governor.cpp, formatter, StringTable/dynamic Russian catalogue and WordWrap implementation, with narrow message-box/audio/animation seams. The scenarios cover O34/O35 selection and acreage, standing <= 0, Canadian legacy behavior, Pirate Day, selected-message fallback and both reset-option settings. **CI validation:** workflow [#52251295831](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52251295831) completed successfully on 2026-12-28 for source/test commit \`8f893de950b10a4ad9d03c09e9ce9195cf15cdcf\`. Python/tool tests: **409 passed**; localization tests: **89 passed**; Russian catalogue validation: **passed**; Linux/Arch production build: **passed**; native CTest: **208/208 passed**, including all eight G3E-12 runtime scenarios and the G3E-12 source contract; Arch package build: **passed** (created \`pirates64.tar.gz\`). The separate Actions artifact-upload step was skipped by the workflow and is not counted as passed. No interactive in-game visual sign-off is claimed.
