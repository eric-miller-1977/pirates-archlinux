# Formatter migration roadmap — plan after analytical closure

**Status:** provisional implementation roadmap; implementation is **not authorized yet**.  
**Current planning baseline:** e5c2cc66c9fa67a8c6df719efb137b207a1d45a5  
**Resources submodule:** 9670b872380232611887a65837e1841314b07fe7  
**Platform:** Linux/Arch only.

This document records the intended implementation approach so the decisions and sequencing are not lost. It does not replace the read-only audits, does not declare the remaining consumers ready for migration, and does not authorize code changes. The analytical stage must be completed and explicitly accepted by the project owner before implementation tasks or implementation PRs begin.

## 1. Current inventory and status

Package 3 starts from the historical inventory of **325 raw formatter operations** across seven source files. PRs #131 and #133 have migrated 55 operations:

| Area | Raw operations | Current status |
|---|---:|---|
| Package 3A — TradeScreen + Shipwright labels/prompts | 35 | Complete, PR #133 |
| Package 3B — TownMenu::VisitTown | 20 | Complete, PR #131 |
| Package 3C — TownLeaders | 58 | Read-only audit accepted; not implemented |
| Package 3C — TownGossip | 10 | Read-only audit accepted; not implemented |
| Package 3D — Tavern | 84 | Read-only audit accepted; B1 resolved for stock-game path; external edited/modded records unknown |
| Package 3E — Governor | 83 | Read-only audit accepted; implementation not authorized |
| Package 3F — VisitMerchant + DivideLoot + prize-ship panel | 33 | Read-only audit accepted; not implemented |
| **Separately scoped residuals** | **2** | Both read-only dispositions accepted as UTF-8 candidates; not implemented |

The remaining raw count is **270** (325 − 55). This is an inventory count, not a claim that all 270 calls must be migrated.

Package 3F has an accepted read-only audit for 33 operations: TownMenu::VisitMerchant (3), TownMenu::DivideLoot (20), and the TradeScreen prize-ship panel (10). See [the full Package 3F audit](formatter-package-3f-exceptional-dialogues-audit.md).
The two separately scoped residual operations in the raw inventory both have accepted read-only UTF-8 candidate dispositions:
- separate TradeScreen "Your fleet is full" message: 1 — existing literal helper; [focused consumer audit](formatter-package-3-trade-fleet-full-audit.md);
- Shipwright refusal: 1 — dynamic PirateHunter/CaptainGrudge source literals, UTF-8 literal path for Russian with legacy pirate-day guard; [focused consumer audit](formatter-package-3-shipwright-refusal-audit.md).

The Shipwright non-Headless helper-test design is also documented separately; neither helper nor target is implemented. Russian translations for the nine shared refusal literals are deferred outside the UTF-8 migration; preserve the current English-source fallback. Both residual candidates are analytical dispositions only; the project-wide gate and explicit owner approval still apply.

## 2. Read-only analytical closure and owner review

The Package 3 read-only analysis is now complete and reconciled in [docs/formatter-analytical-closure.md](formatter-analytical-closure.md). That closeout links the canonical reports, reconciles the 325-operation inventory, 55 merged migrations and all 270 remaining raw dispositions, and records the shared migration invariants, test designs and evidence limits.

Accepted analytical inputs include:
- **Package 3C — TownLeaders (58) and TownGossip (10):** both read-only audits accepted; `@TOP10` producer bounds, upgrade-list alignment and test scene boundaries are documented.
- **Package 3D — Tavern (84):** audit accepted; B1 closed for unmodified stock-game reachability. External edited/modded record semantics remain unknown. The 37-scenario test design is proposed only.
- **Package 3E — Governor (83):** audit accepted; B14 buffer carry-forward and side-effecting helper ownership remain implementation constraints. G3E-01–G3E-35 are proposed only.
- **Package 3F — VisitMerchant (3), DivideLoot (20), prize panel (10):** exceptional-chain audit accepted; not implemented.
- **Separate residuals (2):** TradeScreen fleet-full and Shipwright PirateHunter/CaptainGrudge refusal are accepted as UTF-8 candidates. Their specific helper/test boundaries are documented; no implementation or tests exist.

Do not repeat these accepted audits without a concrete source discrepancy. Preserve the distinction between static source evidence, upstream reverse-engineering notes, existing CI records and unexecuted test proposals.

### Remaining owner-review and implementation evidence

1. **Refusal translations are deferred.** They are not part of the UTF-8 migration. Do not add Russian rows for the nine shared refusal literals in these formatter PRs; preserve the current English-source fallback unchanged. A later localization task may revisit wording and coverage.
2. **The six formatter-core questions have dispositions.** See [the canonical gap-disposition report](formatter-core-six-gap-disposition.md). A generic legacy/new parity suite and broad hook/legacy-quirk characterization are deferred until language expansion or legacy retirement. Buffer publication is a mandatory test requirement for every migrated consumer. FormatUtf8Literal is restricted to ASCII/no-@ sources; use FormatUtf8(source, {}, output) for non-ASCII source text. A negative invalid-CP1251 list fixture is defensive hardening, not a blocker for the currently checked-in clean text.ini.
3. **Package test evidence is still absent for unimplemented groups.** Package 3C–3F and both residual harnesses remain designs only. Their production-linked tests must be built and run with each implementation PR; no proposed scenario is claimed as existing evidence.

The analytical material is now reconciled. The remaining project gate is the owner's explicit acceptance of the consolidated analysis and authorization to begin implementation. No source/test change is authorized merely by this roadmap.

## 3. Provisional implementation sequence after approval

The provisional order follows the accepted Package 3 inventory. Once the owner authorizes implementation, adjust sequencing only for a concrete dependency or risk found during implementation review; do not reopen accepted audits without a source discrepancy.

### Stage 3C — TownLeaders + TownGossip

- TownLeaders: 58 operations; all operations migrated through the town-only typed UTF-8 chain adapter.
- TownGossip: 10 operations; all operations migrated with independent typed lookups and preserved helper return/buffer semantics.
- Combined inventory: 68 operations; one coherent implementation PR with production-linked native CTest and static catalogue/source-scope contracts. Linux/Arch CI validation pending.

Detailed TownGossip audit: [formatter-package-3c-towngossip-audit.md](formatter-package-3c-towngossip-audit.md). The user explicitly authorized this implementation task. The source, native tests and directly related docs are delivered as one PR; TownLeaders TL-A / TL-B / TL-C remain internal coverage groupings, not separate PRs. The target compiles the real two production TUs with narrow scene/UI/gameplay seams; TownScene and PirateCaptainEncounter renderers remain outside the test. Do not declare the stage complete until the Linux/Arch build and Package 3C CTest suite pass.

### Stage 3D — Tavern

- Inventory: 84 operations; read-only audit accepted at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Full evidence: [formatter-package-3d-tavern-audit.md](formatter-package-3d-tavern-audit.md).
- B1 is closed for unmodified stock-game reachability; no active `MT_NationAttacksTown` `DeliveryMission` producer is established. External edited/modded record semantics remain unknown; OOB is not confirmed.
- 37-scenario production-linked test matrix is proposed, not executed. No implementation task is authorized. B1 is already resolved for unmodified stock-game reachability; a later migration must preserve defensive behavior without inventing a field contract for external edited/modded records, and must pass the project-wide owner-approval gate.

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

**Implementation authorization is task-scoped.** Package 3C is authorized and implemented on a feature branch; this does not authorize implementation of Package 3D/3E/3F or residual groups. Refusal translations remain deferred; preserve the English-source fallback. The six formatter-core gaps retain their individual dispositions. Keep the PR unmerged until review and required Linux/Arch checks are green.

## 7. Related records

- docs/formatter-package-3-inventory.md — line-level 325-operation inventory and current package status.
- docs/formatter-analytical-closure.md — owner-review synthesis of all Package 3 audits, residual dispositions, shared invariants, test evidence and remaining decisions.
- docs/utf8-migration-audit.md — consolidated UTF-8 migration findings and invariants.
- docs/testing-baseline.md — existing production-linked test coverage and CI evidence.
- docs/formatter-compatibility-audit.md — legacy/modern formatter compatibility gaps.
