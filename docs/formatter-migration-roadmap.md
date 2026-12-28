# Formatter migration roadmap — plan after analytical closure

**Status:** Formatter Package 3 has **270/325 operations migrated** on upstream `main` (83.1%) at PR #156's merge commit. PR #156 completed the bounded Governor C02/C08/C09 migrations and all Package 3F migrations; PRs #140/#141 had already completed both separate residuals. CI #958 passed completely, including 186/186 native CTest. The broader Tavern 37-category audit matrix and full interactive game/visual parity remain partial.  
**Historical audit baseline:** e5c2cc66c9fa67a8c6df719efb137b207a1d45a5  
**Current upstream main:** `ef193d43b0308e8baaab542df0ec6d007a8ceba5`  
**PR #156 merge commit:** `ef193d43b0308e8baaab542df0ec6d007a8ceba5`  
**Resources submodule:** 9670b872380232611887a65837e1841314b07fe7  
**Platform:** Linux/Arch only.  
**Remaining Package 3 inventory:** 55 operations, all in Governor Package 3E.  

## 1. Current inventory and status

Package 3 retains its historical census of 325 raw formatter operations across seven source files. The current ledger after PR #156 is:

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

Package 3F is complete: VisitMerchant 3/3, DivideLoot 20/20, and the TradeScreen prize panel 10/10. The two separately scoped residuals are also complete: TradeScreen fleet-full warning (1) and Shipwright refusal (1). See [the full Package 3F audit](formatter-package-3f-exceptional-dialogues-audit.md).

PR #156's Governor implementation comprises:
- C02/O07–O18: diplomatic summary, 12 operations.
- C05/O29–O31: Letter of Marque, 3 operations.
- C06/O32–O33: Governor promotion, 2 operations.
- C07/O42–O43: fencing-master offer, 2 operations.
- C08/O53–O58: jewelry request/response, 6 operations.
- C09/O60–O62: fiancé challenge, 3 operations.

The remaining 55 operations all belong to Governor Package 3E. C10/O64–O68 (suitor duel invitation and choices) and C11/O70–O71 (lost-duel response) are the next bounded implementation candidate; neither is implemented or included in the migrated count.

The original 325-operation source census and accepted read-only audits remain immutable. The current count is an implementation ledger, not blanket authorization for any further migration.

## 2. Read-only analytical closure and owner review

The accepted Package 3 analysis remains reconciled in [docs/formatter-analytical-closure.md](formatter-analytical-closure.md). Its original audit baselines are historical and remain unchanged; current implementation accounting is 270/325 (83.1%) at `ef193d43b0308e8baaab542df0ec6d007a8ceba5`.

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

### Stage 3E — Governor (partial: 28/83 operations migrated)

- Inventory: 83 operations; immutable read-only audit baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- PR #156 migrated C02/O07–O18 (12), C08/O53–O58 (6), and C09/O60–O62 (3), completing the earlier C05/O29–O31 (3), C06/O32–O33 (2), and C07/O42–O43 (2): **28/83 migrated, 55 remaining**.
- PR #156's merge commit is `ef193d43b0308e8baaab542df0ec6d007a8ceba5`; CI #958 passed all jobs, including 186/186 native CTest and the Arch package build.
- The remaining 55 operations all belong to Governor Package 3E. C10/O64–O68 (suitor duel invitation and choices) and C11/O70–O71 (lost-duel response) are the next bounded implementation candidate, not completed work.
- Preserve B14's conditional overwrite/unconditional consumer behavior and buffer carry-forward. Side-effecting helper ownership remains outside formatter fallback/replay. Do not infer interactive game or visual parity from the production-linked tests.

### Stage 3F — Exceptional dialogues (complete: 33/33 operations migrated)

PR #156 completes the accepted 33-operation scope:
- VisitMerchant: 3/3, including the six selected refusal alternatives and the shared typed `NATIONALITY` fallback.
- DivideLoot: 20/20.
- TradeScreen prize-ship panel: 10/10.

The production-linked coverage compiles and exercises the real DivideLoot control flow and the TradeScreen prize-panel draw block behind narrow test switches. Runtime scenarios cover the forced-retirement and new-voyage paths, selected RNG/side-effect invariants, prize selection and panel branches, plus UTF-8/legacy fallback. VisitMerchant's production formatter helpers are exercised with source-contract checks for callsites; the full VisitMerchant/leader scene entry is not executed by the harness. Stubs at engine boundaries do not validate the internals of those engine functions. See the [Package 3F audit](formatter-package-3f-exceptional-dialogues-audit.md).

### Separately scoped residuals (complete in PRs #140 and #141)

The two raw residual operations remain separately accounted for and are now implemented: TradeScreen fleet-full warning in PR #140, and Shipwright's dynamic PirateHunter/CaptainGrudge refusal in PR #141. Their focused audits remain linked above; CI #853 and #871 passed. The Shipwright harness exercises the production helper and non-Headless guard, not the full interactive Run loop. Refusal translations remain deferred; the current English fallback is unchanged.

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

**Implementation authorization is task-scoped.** Package 3A–3D, Governor C02/C05/C06/C07/C08/C09 (28 operations), all 33 Package 3F operations, and both separate residuals are merged. Only 55 Governor operations remain; C10/C11 are the next bounded candidate and are not implemented. Refusal translations remain deferred; preserve the English-source fallback. The six formatter-core gaps retain their individual dispositions. The broader 37-category Tavern matrix and in-game visual sign-off remain outstanding.

The six formatter-core gaps retain their individual dispositions. The broader 37-category Tavern matrix and in-game visual sign-off remain outstanding.

## 7. Related records

- docs/formatter-package-3-inventory.md — line-level 325-operation inventory and current package status.
- docs/formatter-analytical-closure.md — owner-review synthesis of all Package 3 audits, residual dispositions, shared invariants, test evidence and remaining decisions.
- docs/utf8-migration-audit.md — consolidated UTF-8 migration findings and invariants.
- docs/testing-baseline.md — existing production-linked test coverage and CI evidence.
- docs/formatter-compatibility-audit.md — legacy/modern formatter compatibility gaps.
