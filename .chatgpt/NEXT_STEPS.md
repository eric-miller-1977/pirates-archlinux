# Next steps

**Current phase: Package 3C implementation on a feature branch; Linux/Arch validation pending.**

Before starting a task, read PROJECT_STATE.md and audits/INDEX.md. Revalidate the current source baseline and relevant PR head. Reuse accepted Package 3C findings; do not reopen them without a concrete source change or unresolved dependency.

## 0. Formatter Package 3C — implementation in progress

The 68-operation TownLeaders + TownGossip migration is implemented on \`feat/formatter-package3c-townleaders-towngossip\`, based on upstream main after PR #134. The single PR contains the production changes, \`formatter_package_3c_check\`, static catalogue/source-scope contracts and related documentation.

Pending exit gate: run \`./build.sh\`, build the new native target and execute \`ctest --test-dir build/linux --output-on-failure -R '^game\\.formatter_package_3c\\.'\` on Linux/Arch. Report every result and skip. Keep the PR unmerged. Do not claim completion until the required build and CTest checks are green.


## 1. Package 3D — Tavern (84 operations): audit accepted; B1 closed for stock-game reachability

The read-only audit and follow-up are recorded in [the full Tavern report](../docs/formatter-package-3d-tavern-audit.md), [the provenance supplement](../docs/deliverymission-provenance-audit.md) and [digest](audits/formatter-package-3d-tavern.md). B1 is closed for unmodified stock gameplay: invasion creates a `Mission`, not a `DeliveryMission`. Do not fabricate a vanilla fixture or repeat the accepted 84-call inventory. External edited/modded records remain outside the established field contract.
- The 37 test scenarios are proposed only; no production-linked Tavern test has been implemented or executed.


## 2. Package 3E — Governor (83 operations): audit accepted

The full read-only audit and digest are recorded in [the full report](../docs/formatter-package-3e-governor-audit.md) and [digest](audits/formatter-package-3e-governor.md). Do not repeat the O01–O83 inventory or reopen accepted findings without a concrete source discrepancy.

Implementation constraints that must remain visible:
- Shared B1: the MT_NationAttacksTown DeliveryMission case is stock-game-unreachable; preserve it defensively only for nonstandard edited/modded records. The helper's side-effect/replay constraint remains independent.
- B14: retain conditional O75/O76 replacement and unconditional active-mission WordWrap/ShowGovernorBox/route consumer; unknown detailedType can display carried-forward buffer text.
- Keep DescribeNearbyDeliveryMission, CreateMendozaQuest and ReceiveGiftFromDaughter owner chains legacy until one-shot side-effect / pure-text replay boundaries exist.
- G3E-01–G3E-35 are proposed only; no tests, build, runtime or visual validation were executed.
- Acceptance of this audit does not authorize implementation.

## 3. Package 3F — exceptional dialogue chains (33 operations): accepted

The read-only audit is accepted and recorded in [the full report](../docs/formatter-package-3f-exceptional-dialogues-audit.md) and [digest](audits/formatter-package-3f-exceptional-dialogues.md). Do not repeat the 33-operation audit without a concrete discrepancy. It is not implemented and does not authorize implementation.

Two separately scoped residual operations remain in the raw inventory:
- TradeScreen "Your fleet is full" (1): read-only audit complete; accepted as a UTF-8 migration candidate using the existing literal helper. The HUD test belongs in the existing Headless Package 3A target. See [the focused report](../docs/formatter-package-3-trade-fleet-full-audit.md). No implementation has started.
- Shipwright refusal (1): read-only audit accepts a UTF-8 literal candidate with a legacy guard for `g_bTalkLikeAPirateDay`; see [the focused report](../docs/formatter-package-3-shipwright-refusal-audit.md). The separate Headless=false helper-test design is documented, but no helper, target or test is implemented.

Both residuals now have technical candidate dispositions, not implementation authorization. Russian translations for the shared refusal literals are deferred outside the UTF-8 migration; the current English-source fallback remains unchanged. They can be reviewed as a separate localization task after the technical migration.

## 4. UTF-8 migration preparation and implementation gate

The read-only Package 3 work is consolidated in [docs/formatter-analytical-closure.md](../docs/formatter-analytical-closure.md). The 325-operation inventory, 55 merged operations and all 270 remaining raw dispositions are reconciled.

The six historical formatter-core gaps now have individual dispositions in [docs/formatter-core-six-gap-disposition.md](../docs/formatter-core-six-gap-disposition.md):
- Require complete UTF-8 buffer publication, SetText/AppendText semantics, wrapping order and atomic whole-chain fallback in each migrated consumer's production-linked tests.
- Use FormatUtf8Literal only for pure-ASCII source literals without @; use FormatUtf8(source, {}, output) for non-ASCII source text.
- Keep English/non-Russian paths on the legacy formatter until hook and language-table behavior are explicitly addressed.
- Defer reusable global parity, broad hook/legacy-quirk characterization and the CP1251 0x98 negative list fixture until their relevant expansion/retirement/input-domain gates.

Russian translations for the nine shared refusal literals are not part of the UTF-8 migration. Do not add catalogue rows in these formatter tasks; preserve the current English-source fallback. Translation can be reviewed separately after the technical migration.

Package 3D–3F and the two residual groups still need their production-linked tests implemented, built and run with their implementation PRs. Package 3C now has a production-linked target and test matrix on its implementation branch; CI execution is pending and must be recorded before completion.

**Implementation guardrail:** Package 3C is explicitly authorized by the user's implementation task and is proceeding on a feature branch. Do not extend this authorization to Package 3D/3E/3F or separate residuals. Do not commit directly to main or merge the Package 3C PR.
