# Formatter migration roadmap — plan after analytical closure

**Status:** Package 3D migrates all 84 audited Tavern formatter operations and registers 35 production-linked CTest scenarios plus a static source-contract test on `feat/formatter-package3d-tavern`; upstream Draft PR #136 remains open. CI #777 is historical evidence for the earlier 14-scenario snapshot. CI #824/#828 exposed CTest fixture expectation failures, and #835/#836 exposed stale source-contract assertions; those were corrected. CI #837 passed Python/tool, localization and catalogue checks but failed Linux compilation due the extra Tavern rumour-loop brace; CTest and package build were skipped. CI #838 on the first squash failed the Python source-contract regex after the brace-depth check passed; the over-escaped pattern was replaced by an exact compact-source assertion. CI #839 on `8effa20` passed Python/tool, localization/catalogue and Linux build but CTest was 106/109; the package build was skipped. Three fixture/expectation fixes are included in the amended squash. CI #840/#841 passed Python/tool, localization/catalogue and Linux build but CTest remained 108/109: the family-offer aggregate assertion failed, and the C++ `\\x01` literal itself is valid. The latest test separates the individual conditions and dumps escaped captured text; fresh complete CI is required. The 37-category matrix and visual/gameplay parity remain partial.  
**Audit baseline:** e5c2cc66c9fa67a8c6df719efb137b207a1d45a5  
**Current implementation base:** fork `main` synced with upstream after merged PR #135 (`ff830672b1e2988d59877897e33fae28cdc47935`); fork sync merge `ec15e0279dabf8720ac09e6dfc79330aa77548ab`.  
**Resources submodule:** 9670b872380232611887a65837e1841314b07fe7  
**Platform:** Linux/Arch only.

This document records the intended implementation approach and current task-scoped progress. It does not replace the read-only audits or authorize work outside the explicit Package 3D task. Package 3D implementation is now user-authorized; Package 3E/3F and the residual groups remain outside that authorization.

## 1. Current inventory and status

Package 3 starts from the historical inventory of **325 raw formatter operations** across seven source files. PRs #131 and #133 have migrated 55 operations:

| Area | Raw operations | Current status |
|---|---:|---|
| Package 3A — TradeScreen + Shipwright labels/prompts | 35 | Complete, PR #133 |
| Package 3B — TownMenu::VisitTown | 20 | Complete, PR #131 |
| Package 3C — TownLeaders | 58 | Accepted | Complete, merged in PR #135 |
| Package 3C — TownGossip | 10 | Accepted | Complete, merged in PR #135 |
| Package 3D — Tavern | 84 | Accepted | 84/84 migrated; 35 production-linked CTest scenarios + static source contract; CI #777 historical 14-scenario snapshot only; CI #837 Linux compile fixed; CI #839 CTest 106/109 fixes applied; CI #840/#841 CTest 108/109, family-offer assertion now emits individual flags and escaped text; fresh full CI pending; Draft PR #136 awaits review; broader 37-category matrix remains partial |
| Package 3E — Governor | 83 | Read-only audit accepted; implementation not authorized |
| Package 3F — VisitMerchant + DivideLoot + prize-ship panel | 33 | Read-only audit accepted; not implemented |
| **Separately scoped residuals** | **2** | Both read-only dispositions accepted as UTF-8 candidates; not implemented |

The remaining raw count after PRs #131/#133, #135 and the current Package 3D branch is **118** (325 − 55 − 68 − 84). This is an inventory count, not a claim that all 118 calls must be migrated.

Package 3F has an accepted read-only audit for 33 operations: TownMenu::VisitMerchant (3), TownMenu::DivideLoot (20), and the TradeScreen prize-ship panel (10). See [the full Package 3F audit](formatter-package-3f-exceptional-dialogues-audit.md).
The two separately scoped residual operations in the raw inventory both have accepted read-only UTF-8 candidate dispositions:
- separate TradeScreen "Your fleet is full" message: 1 — existing literal helper; [focused consumer audit](formatter-package-3-trade-fleet-full-audit.md);
- Shipwright refusal: 1 — dynamic PirateHunter/CaptainGrudge source literals, UTF-8 literal path for Russian with legacy pirate-day guard; [focused consumer audit](formatter-package-3-shipwright-refusal-audit.md).

The Shipwright non-Headless helper-test design is also documented separately; neither helper nor target is implemented. Russian translations for the nine shared refusal literals are deferred outside the UTF-8 migration; preserve the current English-source fallback. Both residual candidates are analytical dispositions only; the project-wide gate and explicit owner approval still apply.

## 2. Read-only analytical closure and owner review

The Package 3 read-only analysis is now complete and reconciled in [docs/formatter-analytical-closure.md](formatter-analytical-closure.md). That closeout links the canonical reports and reconciles the original 325-operation inventory. PRs #131/#133 merged 55 operations, PR #135 merged 68 Package 3C operations, and the current Package 3D branch migrates all 84 Tavern operations; 118 original operations remain unmigrated on this branch. The closeout also records shared migration invariants, test designs and evidence limits.

Accepted analytical inputs include:
- **Package 3C — TownLeaders (58) and TownGossip (10):** implementation complete and merged in PR #135; required Linux CI checks were green at merge. The `@TOP10` producer bounds, upgrade-list alignment and test scene boundaries are documented.
- **Package 3D — Tavern (84):** all 84 original operations (55 `SetText`, 29 `AppendText`) are migrated through typed staging on `feat/formatter-package3d-tavern`. EventLog, delivery and Raymondo helpers accept optional text sinks; gameplay/state/RNG work remains in the one-shot producers, while only formatting participates in fallback. Raw newline appends and the English event suffix use `AppendRawLiteral`, preserving raw-`strcat` behavior and formatter-hook semantics. The production-linked target compiles the real `Tavern.cpp`, real formatter/resources and narrow headless UI seams; 35 production-linked Package 3D CTest scenarios plus a static source contract are registered. CI #777 only validated the earlier 14-scenario snapshot; see PR #136 for current-head CI.
- **Package 3E — Governor (83):** audit accepted; B14 buffer carry-forward and side-effecting helper ownership remain implementation constraints. G3E-01–G3E-35 are proposed only.
- **Package 3F — VisitMerchant (3), DivideLoot (20), prize panel (10):** exceptional-chain audit accepted; not implemented.
- **Separate residuals (2):** TradeScreen fleet-full and Shipwright PirateHunter/CaptainGrudge refusal are accepted as UTF-8 candidates. Their specific helper/test boundaries are documented; no implementation or tests exist.

Do not repeat these accepted audits without a concrete source discrepancy. Preserve the distinction between static source evidence, upstream reverse-engineering notes, existing CI records and unexecuted test proposals.

### Remaining owner-review and implementation evidence

1. **Refusal translations are deferred.** They are not part of the UTF-8 migration. Do not add Russian rows for the nine shared refusal literals in these formatter PRs; preserve the current English-source fallback unchanged. A later localization task may revisit wording and coverage.
2. **The six formatter-core questions have dispositions.** See [the canonical gap-disposition report](formatter-core-six-gap-disposition.md). A generic legacy/new parity suite and broad hook/legacy-quirk characterization are deferred until language expansion or legacy retirement. Buffer publication is a mandatory test requirement for every migrated consumer. FormatUtf8Literal is restricted to ASCII/no-@ sources; use FormatUtf8(source, {}, output) for non-ASCII source text. A negative invalid-CP1251 list fixture is defensive hardening, not a blocker for the currently checked-in clean text.ini.
3. **Package test evidence is focused, not exhaustive.** Package 3D now has a production-linked Tavern runtime harness with 35 CTest scenarios, in addition to the static source-scope contract. CI #777 passed the earlier 14-scenario snapshot only; the current 35-scenario branch requires green latest-head CTest and package build. The accepted 37-category audit matrix is only partially covered: villain quest/reward branches, the complete barmaid rumour/recruit/traveler matrices, gameplay-state snapshots, broad RNG parity and visual sign-off remain outstanding and must not be described as tested. Package 3E/3F and both residual harnesses remain designs only; no proposed scenario is claimed as existing evidence.

The analytical material is reconciled. The owner has authorized Package 3D only. Package 3E/3F and residuals remain unauthorised; no source/test change for those groups is implied by this roadmap.

## 3. Provisional implementation sequence after approval

The provisional order follows the accepted Package 3 inventory. Once the owner authorizes implementation, adjust sequencing only for a concrete dependency or risk found during implementation review; do not reopen accepted audits without a source discrepancy.

### Stage 3C — TownLeaders + TownGossip

- TownLeaders: 58 operations; all operations migrated through the town-only typed UTF-8 chain adapter.
- TownGossip: 10 operations; all operations migrated with independent typed lookups and preserved helper return/buffer semantics.
- Combined inventory: 68 operations; one coherent implementation PR with production-linked native CTest and static catalogue/source-scope contracts. Linux/Arch CI validation pending.

Detailed TownGossip audit: [formatter-package-3c-towngossip-audit.md](formatter-package-3c-towngossip-audit.md). The implementation was completed and merged in upstream PR #135 after its Linux CI jobs passed. TownLeaders TL-A / TL-B / TL-C remain internal coverage groupings, not separate PRs. The target compiles the real two production TUs with narrow scene/UI/gameplay seams; TownScene and PirateCaptainEncounter renderers remain outside the test.

### Stage 3D — Tavern

- Inventory: 84 original operations; read-only audit accepted at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Full evidence: [formatter-package-3d-tavern-audit.md](formatter-package-3d-tavern-audit.md).
- B1 is closed for unmodified stock-game reachability; no active `MT_NationAttacksTown` `DeliveryMission` producer is established. External edited/modded record semantics remain unknown; OOB is not confirmed.
- The user explicitly authorized implementation. Current branch: `feat/formatter-package3d-tavern`, based on the fork main safely synchronized with upstream after merged PR #135.
- 84/84 original formatter operations are migrated (55 `SetText`, 29 `AppendText`); no direct legacy formatter calls remain in `VisitTavern`. Two additional raw newline appends use `AppendRawLiteral` (typed staging in Modern, original `strcat` in Matching). All 17 `WordWrap` and seven `WordWrapToThreeLines` sites publish atomically through the adapter.
- `DescribeLogEvent`, `DescribeNearbyDeliveryMission` and `CreateRaymondoQuest` use optional text sinks; only their formatter operations are replayable. Event selection, delivery launch/name/rumour mutations, Raymondo ship/quest creation, RNG and log mutations stay outside fallback callbacks. `CommentAboutDaughterOrUpgradeOrGoods` retains its original one-or-two call short-circuit and independent buffer ownership.
- The Linux production-linked target compiles and executes the real `Tavern.cpp`, `TextFormatter`, `WordWrap`, EventLog/delivery producers and real Russian resources through narrow headless seams. Thirty-five production-linked Package 3D CTest scenarios cover typed names/raw separators, event and delivery chains, delivery-type/side-effect behavior, non-Russian replay, actual scene leave, hostile-haven refusal, the four intro variants, five bartender remarks, captain refusal and barmaid apology. CI #777 is historical evidence for the earlier 14-scenario snapshot; read the current CI result on PR #136. No visual parity check or full 37-case matrix is claimed.
- Do not invent a stock `DeliveryMission` fixture or infer a modded field contract. The 37-category matrix remains partial; `docs/testing-baseline.md` maps every audit ID to existing evidence and remaining gaps. Keep the Draft PR open for review rather than claiming complete visual/gameplay parity.

### Stage 3E — Governor

- Inventory: 83 operations; read-only audit accepted at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Full evidence: [formatter-package-3e-governor-audit.md](formatter-package-3e-governor-audit.md).
- The shared B1 producer question is resolved for stock-game reachability; preserve defensive behavior for nonstandard edited/modded records without inventing a value domain. B14's conditional overwrite/unconditional consumer and buffer carry-forward must be preserved.
- DescribeNearbyDeliveryMission, CreateMendozaQuest and ReceiveGiftFromDaughter owner chains remain legacy until a one-shot action / pure replay boundary exists.
- G3E-01–G3E-35 are proposals only; no production-linked test, build or runtime check is claimed. Acceptance does not authorize implementation.

### Separately scoped residuals

The two raw residual operations are not silently folded into 3C/3D/3E/3F. Both have accepted read-only UTF-8 candidate dispositions: TradeScreen fleet-full warning using the existing literal helper and Shipwright's dynamic PirateHunter/CaptainGrudge refusal using the Russian literal path with a legacy pirate-day guard. Their focused audits and test requirements are linked above. No source or tests are implemented. Refusal translations are deferred outside this migration; current English fallback remains. Implementation still requires explicit owner approval.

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

**Implementation authorization is task-scoped.** Package 3C is complete and merged in PR #135. Package 3D's 84-call migration and 35-scenario harness are implemented on `feat/formatter-package3d-tavern`; CI #837 exposed a compile blocker now corrected in the squashed feature head, and Draft PR #136 still awaits full CI and formal review. This does not authorize Package 3E/3F or residual groups. Refusal translations remain deferred; preserve the English-source fallback. The six formatter-core gaps retain their individual dispositions. Do not merge Package 3D until review and all required checks are green; the broader 37-case matrix/visual sign-off remains separately outstanding.

## 7. Related records

- docs/formatter-package-3-inventory.md — line-level 325-operation inventory and current package status.
- docs/formatter-analytical-closure.md — owner-review synthesis of all Package 3 audits, residual dispositions, shared invariants, test evidence and remaining decisions.
- docs/utf8-migration-audit.md — consolidated UTF-8 migration findings and invariants.
- docs/testing-baseline.md — existing production-linked test coverage and CI evidence.
- docs/formatter-compatibility-audit.md — legacy/modern formatter compatibility gaps.
