# Project worklog

Chronological record of accepted, durable project knowledge. This is a milestone ledger, not a transcript; meaningful session details and corrections are in SESSION_LOG.md.

## 2026-12-25

### Formatter Package 3C — TownLeaders accepted
- Read-only audit accepted: 58 operations across TL-A / TL-B / TL-C groups (17 / 21 / 20).
- Four literal-only calls at TownLeaders.cpp lines 173, 175, 322 and 452 belong in the UTF-8 candidate set through FormatUtf8Literal.
- All 58 are migration candidates. Implementation has not started.
- Session-derived audit record: [formatter-package-3c-townleaders.md](audits/formatter-package-3c-townleaders.md).

### Formatter Package 3C — TownGossip accepted
- Read-only audit accepted: 10 raw operations across two helpers.
- Russian catalogue coverage: 87 applicable keys; 86 preserve source order; exactly one benign placeholder reorder exists, 306D04D1.
- D17701D0 is an order-preserving branch-B control. FEMALE CITYNAME index 1 is starting/observed city; MALE CITYNAME index 2 is destination city.
- FormatUtf8 placeholder resolution is index-based. Runtime acceptance of duplicated/missing valid placeholders differs from static catalogue-contract requirements.
- Proposed target town_gossip_utf8_check and CTest namespace game.formatter_package_3c.town_gossip.* are proposals, not implemented tests.
- Detailed report: [docs/formatter-package-3c-towngossip-audit.md](../docs/formatter-package-3c-towngossip-audit.md).

### Formatter Package 3C — cross-cutting dependencies accepted
- Accepted the read-only cross-cutting dependency and proposed test-matrix report at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Recorded all nine refusal-literal hashes and their TownLeaders, TownMenu::VisitMerchant, Shipwright and Tavern consumer paths; the Spanish heretic fallback is separately identified.
- Consolidated token producer/consumer contracts, UTF-8/legacy fallback boundaries, WordWrap/MessageBox behavior and proposed L1–L7, M1–M5 and W1 scenarios.
- Final corrections distinguish baseline facts from harness choices and the Russian-catalogue product decision. Remaining TOP10 producer bounds and any unproven UPGRADE alignment stay open.
- The TownLeaders and TownGossip operation-level audits remain closed. The cross-cutting record adds no implementation authorization and no tests are claimed executed.
- Durable record: [formatter-package-3c-cross-cutting.md](audits/formatter-package-3c-cross-cutting.md).

### Formatter consumer work merged
- PR #131 merged TownMenu::VisitTown, 20 operations; merge SHA 85e92e20597d7266fa0edb57574692ca4df85c02.
- PR #132 merged six IntroScene narrative captions; merge SHA a5cf424d6045f2dbe7f4e2105e65862afdd22f42.
- PR #133 merged TradeScreen / Shipwright Package 3A, 35 operations; main baseline e5c2cc66c9fa67a8c6df719efb137b207a1d45a5.

### Audit corpus and workspace consolidation
- Created a central audit register at [audits/INDEX.md](audits/INDEX.md), mapping the known historical and current audits to their canonical report paths, baselines, statuses and remaining scope.
- Added the standalone TownLeaders note because its accepted result previously existed only in session analysis and shared inventory context.
- Added an audit template and SESSION_LOG.md. Future material findings, corrections and accepted decisions must be recorded rather than left only in conversation history.
- Detailed long-form reports remain canonical under docs/ to avoid divergent duplicate copies.
- PR #134 remains the single documentation PR for this workstream. This update is Markdown-only and does not authorize implementation.

### Formatter Package 3D — Tavern audit accepted; B1 later resolved for stock gameplay
- Accepted read-only `VisitTavern` audit at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`: 84 operations (55 `SetText`, 29 `AppendText`).
- Full chain/state-machine, helper producer, token/name, buffer/wrap, gameplay side-effect and proposed test analysis: [full report](../docs/formatter-package-3d-tavern-audit.md); compact digest: [formatter-package-3d-tavern.md](audits/formatter-package-3d-tavern.md).
- Initial B1 correction withdrew the unsupported claim that `DeliveryMission::ship` is proven to be a ship-slot index. A later provenance follow-up establishes that stock invasion creates a `Mission`, not a `DeliveryMission`; see [the follow-up](../docs/deliverymission-provenance-audit.md). External edited/modded records remain unknown; OOB is not confirmed.
- New-game reset and whole-array save/load are established; `LaunchDeliveryShip()` only assigns `ship` for selected existing delivery types and is not used by the `MT_NationAttacksTown` gossip case.
- Proposed 37-scenario production-linked test matrix is not executed. No implementation task was issued. At that point B1, Package 3E and the project-wide analytical gate remained open; Package 3F and its two separate residuals were subsequently reviewed. The project-wide analytical gate remains open.

## 2026-12-25 — Formatter Package 3F accepted

- Accepted the corrected read-only Package 3F audit at baseline e5c2cc66c9fa67a8c6df719efb137b207a1d45a5.
- Scope: TownMenu::VisitMerchant (3 operations), TownMenu::DivideLoot (20), TradeScreen prize-ship panel (10); total 33 operations. Not implemented.
- Fleet prefix invariant is confirmed for normal gameplay by tracing initialization, CaptureShip, removal/compaction callers, MakeFlagship and the separate NPC ship-slot range. LoadOrSaveGameCore does not repair malformed saves; the conclusion is scoped to штатные состояния and valid saves.
- Corrected the Sail Damage byte sequence and retained only the proper ASCII bytes and manual hash 3410C5D8.
- Canonical full report: [docs/formatter-package-3f-exceptional-dialogues-audit.md](../docs/formatter-package-3f-exceptional-dialogues-audit.md); digest: [formatter-package-3f-exceptional-dialogues.md](audits/formatter-package-3f-exceptional-dialogues.md).
- No runtime formatter check, game run or tests were executed. Proposed scenarios are not evidence of execution.
- Remaining separately scoped residuals: TradeScreen "Your fleet is full" (1) and Shipwright refusal (1). Package 3E is now accepted analytically; the overall implementation gate remains closed.


### Formatter Package 3E — Governor audit accepted

- Accepted the corrected read-only Governor audit at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`: exactly 83 operations (45 SetText + 38 AppendText).
- Full report: [docs/formatter-package-3e-governor-audit.md](../docs/formatter-package-3e-governor-audit.md); digest: [formatter-package-3e-governor.md](audits/formatter-package-3e-governor.md).
- Corrected O01–O83 inventory and C01–C13 chain map are recorded. C12/C13 are alternative new mission chains; O75/O76 are separate active-mission notices.
- Pleased-event told semantics and event-loop bounds are exact. At the time of initial Governor report acceptance, B1 was still described as unproven; that status is superseded by the later shared-helper provenance follow-up. daughterBeauty's & 3 expression is preserved and its raw-save uncertainty is explicit.
- Accepted supplemental B14: O75/O76 conditionally overwrite g_strBuffer, but active-mission consumer calls remain unconditional. With another detailedType, prior/helper text can reach the consumer. ShowMessageBox preserves/restores the buffer.
- DescribeNearbyDeliveryMission, CreateMendozaQuest and ReceiveGiftFromDaughter must not be repeated for formatting fallback; retain owner chains legacy until cached pure replay data exists.
- G3E-01–G3E-35 are proposals only; no tests, build, game run or visual parity execution occurred.
- Package 3E acceptance closes this audit only. Package 3D B1, two residual operation dispositions, cross-package test/dependency review and explicit owner implementation authorization remain outstanding.


### 2026-12-25 — DeliveryMission historical provenance accepted
- Accepted the read-only follow-up [DeliveryMission provenance audit](../docs/deliverymission-provenance-audit.md) at Arch baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`, using upstream reconstruction snapshot `cf50b1ac9003b4e1660f061cb8e7bd763b317902`.
- B1 is closed for unmodified stock-game reachability in both Package 3D Tavern and Package 3E Governor: `MT_NationAttacksTown` is created as a `Mission` in `g_missions`; no corresponding active `DeliveryMission` producer is established. Upstream notes an original-image scan, but the scratch script is untracked and the scan was not independently rerun.
- Arbitrary editor/mod-created records remain outside the established `DeliveryMission::ship` contract. Preserve existing behavior defensively; do not invent a typed index or alter the `SF_Rumoured` postlude.
- No source/tests/assets/save formats/runtime behavior changed. No build, tests or game run were performed. Implementation remains unauthorized pending the overall analytical gate.


### Formatter Package 3C — `@TOP10` producer bounds resolved
- Completed the focused read-only source audit at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Independently traced TownGossip's valid top-pirate `VillainQuest::villain`, TownMenu::VisitTown's `pirateHere`, and Tavern's villain-quest, barmaid-rumour and buried-treasure producers. Each normal stock-game path supplies a rival-pirate index in `[1, TOP_PIRATE_COUNT)` (1..9).
- Recorded the important limit: quest consumers do not enforce a lower bound, and `AddVillainQuest` stores its enum argument directly. Malformed/edited quest or map records are not proven safe and remain outside this normal-path conclusion; no clamp or behavior change is proposed.
- Full evidence: [docs/formatter-package-3c-top10-bounds-audit.md](../docs/formatter-package-3c-top10-bounds-audit.md); cross-cutting status: [formatter-package-3c-cross-cutting.md](audits/formatter-package-3c-cross-cutting.md).
- Static source analysis only. No build, tests or game run; no source or test files changed.
- Remaining separate Package 3C items after this entry: harness choices and the owner/product decision on Russian refusal-catalogue coverage.


### Formatter Package 3C — `@UPGRADE` / `@UPGRADED` alignment resolved
- Completed a focused read-only source/catalogue audit at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Confirmed the eight enum bit positions 0..7 match the order of both Russian token lists: each `@UPGRADE` name is paired with its matching `@UPGRADED` effect. TownGossip and Shipwright pass the same index to both; TownMenu::VisitShipwright supplies the zero-based Shipwright index.
- Found and added `src/quest/VillainQuests.cpp` as an additional `@UPGRADE` consumer. It derives the index from the first set upgrade bit and uses a separate 0..7 loop for the summary.
- Important runtime contract: reciprocal `Link` values in `text.ini` are not read/enforced by `TextFormatter::LoadTokens()`; order is the actual pairing contract. The typed UTF-8 formatter checks each list index against its own list, while legacy expansion does not bounds-check.
- Recorded a malformed high-bit-only ship-upgrade mask edge in `GetVillainQuestInfo()`: it could fall through its 0..7 scan with index 8. This is not a valid `eShipUpgrades` mask and is not confirmed in ordinary stock gameplay; no behavior change is proposed here.
- Full evidence: [docs/formatter-package-3c-upgrade-token-alignment-audit.md](../docs/formatter-package-3c-upgrade-token-alignment-audit.md); updated [cross-cutting record](audits/formatter-package-3c-cross-cutting.md).
- Static source/catalogue analysis only; no tests, build or game run. No code or test files changed. After the separate scene-helper and Shipwright refusal harness decisions below, only Russian refusal-catalogue coverage remains an owner/product decision.


### Formatter Package 3C — TownLeaders scene-helper harness decision
- Completed a focused read-only harness analysis at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Decision: compile real `TownLeaders.cpp`, but stub `Begin/Update/EndLeaderScene` and `Begin/Draw/EndPirateCaptainScene`; do not compile the full `TownScene.cpp` or `PirateCaptainEncounter.cpp` into the formatter-only target.
- Critical L4/L5 dependency: `PirateCaptainSays()` dereferences `g_spPirateCaptain` for animation duration before MessageBox. A no-op Begin stub would crash. The test stub needs a non-null default-constructed `SceneModel`, deterministic `SceneModel::GetAnimation()`, the associated globals and cleanup; a no-op Draw callback is sufficient because visual animation is excluded.
- The real MessageBox test boundary should capture the buffer at entry after explicit `WordWrap`, return scripted choices, and record balanced scene begin/end calls. Do not claim scene/render/audio parity.
- This matches existing focused-target precedent: TownMenu and Package 3A compile their real consumer TUs and use narrow headless support with section garbage collection.
- Full decision and source evidence: [docs/formatter-package-3c-scene-helper-harness-audit.md](../docs/formatter-package-3c-scene-helper-harness-audit.md); cross-cutting table, project state and index updated.
- This is a design decision only. No test CMake target/stub was written, compiled or executed. No runtime verification is claimed. The separate non-Headless Shipwright target remains unimplemented; its harness design is recorded below.


### Formatter Package 3C — non-Headless Shipwright refusal harness
- Completed a separate read-only harness analysis at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Confirmed that the existing Package 3A target sets `PIRATES_FORMATTER_PACKAGE_3A_TEST`, which makes `FormatterPackage3A::Headless == true` and compiles the pirate-haven refusal out.
- Simply removing that macro is unsafe: the non-Headless constructor creates FX widgets / interface state, calls `Open()`, loads and attaches multiple scene models, changes water/screen/time/light state, then calls `Run()`. `Run()` allocates a ship-icon model before the refusal branch and enters the interactive loop if there is no refusal.
- Recommended design: extract the refusal into a small production helper taking `cityIndex` and a MessageBox scene callback. Production `Run()` calls it under the existing non-Headless compile-time guard and returns when shown. A dedicated target, with `PIRATES_MODERN` and Headless=false, calls the same helper through a test-only wrapper, passing a null/no-op callback; it never constructs `Shipwright` or runs the interactive screen.
- Use real `Challenge.cpp` for the PirateHunter/CaptainGrudge literals, pirate-haven flag and `HasHavenCaptainGrudge()`; real formatter, catalogue and WordWrap sources; a narrow MessageBox capture stub. `--gc-sections` should keep unused scene/setup functions out of the final link, but the actual target link closure must still be proven by a later build.
- Full decision: [docs/formatter-package-3c-shipwright-refusal-harness-audit.md](../docs/formatter-package-3c-shipwright-refusal-harness-audit.md); cross-cutting record, project state and index updated.
- Design only: no helper/wrapper/CMake target was implemented or compiled; no tests or runtime were run. Russian refusal-catalogue coverage remains an owner/product decision.


### Formatter Package residual — TradeScreen `Your fleet is full.`
- Completed the focused read-only audit at source baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Confirmed the message appears only when `g_player.nShips == FLEET_SIZE && !m_prizeOffered`; merchant mode returns before this final HUD warning. The warning is outside the Headless compile-time guard and remains exercisable in the existing Package 3A test target.
- Confirmed the Russian static catalogue entry `E4D7E39C`: `Your fleet is full.` → `Во флоте нет места для новых кораблей.`. ASCII hash matches the legacy key.
- Recommended migration through the existing `TryPackage3ASetLiteral()` helper, which publishes UTF-8 into `g_strBuffer` as required by `MeasureTextScaled` and `DrawHudText`. Preserve all existing HUD measurement/draw parameters.
- Recorded the conditional `OnTextFormatted` edge: if the Russian catalogue row is missing while Talk-Like-a-Pirate-Day is active, the old source fallback would be changed (`Your` → `Yer`, `is` → `be`), whereas the UTF-8 literal API treats the source fallback as successful and skips the legacy hook. The checked-in RU row exists, so current normal Russian output is unaffected.
- Existing DrawHudText test support is a no-op; a small capture is needed to assert the final HUD draw, alongside positive/negative fleet/prize/mode conditions.
- Full evidence: [docs/formatter-package-3-trade-fleet-full-audit.md](../docs/formatter-package-3-trade-fleet-full-audit.md); project state, next steps, inventory, roadmap and audit index updated.
- Static analysis only; no build/test/game run and no source or tests changed. The separate Shipwright refusal residual remains.


### Formatter Package residual — Shipwright PirateHunter / CaptainGrudge refusal
- Completed the focused read-only consumer audit at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Traced the PirateHunter priority and CaptainGrudge fallback in the non-Headless `Shipwright::Run()` branch. `HasHavenCaptainGrudge()` is a read-only scan of rival pirate slots 1..9; no gameplay side effect or RNG replay risk is present.
- Confirmed both global literals are ASCII source strings in `Challenge.cpp`; exact hashes `EC07CDB5` and `14F2B6ED` are absent from both RU TSV catalogues. The current RU formatter therefore falls back to the English source. A superficially similar `FC316DB7` row is unrelated and must not be reused by guess.
- Accepted as a UTF-8 literal candidate: for Russian when `g_bTalkLikeAPirateDay == false`, use `TryFormatUtf8LiteralToBuffer()` to publish the complete selected literal to `g_strBuffer`; on failure use legacy `SetText(refusal)`. Retain legacy formatting for non-Russian languages and when pirate-day mode is true.
- The guard is grounded in `SelectDefaultLanguage()`: pirate-day transformation is only enabled for English; Canadian suffix is English-Canada only; Russian default selection returns before those modes. The explicit global guard preserves compatibility for a stale/unusual state.
- Preserve the existing `WordWrap(48, 0)`, MessageBox options, `DrawShipwrightScene` callback and immediate return. The dedicated Headless=false refusal-helper test seam remains designed but unimplemented.
- Full report: [docs/formatter-package-3-shipwright-refusal-audit.md](../docs/formatter-package-3-shipwright-refusal-audit.md); inventory, cross-cutting map, roadmap, project state, next steps and index updated.
- No Russian translation was authored; translation scope for the nine shared refusal literals remains an owner/product decision. No source/test/build/runtime change or validation was performed.


### Formatter Package 3 — consolidated analytical closeout
- Completed the consolidated read-only closeout at source baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`, retaining the original 325-operation inventory baseline `d25baaae555ede05294f90f3c19cca7d2d2b918a`.
- Reconciled 325 raw formatter operations: 55 migrated/merged in PRs #131 and #133; all 270 remaining raw operations have accepted package audits or separately scoped residual dispositions. This is an inventory disposition, not a claim that all 270 should be migrated.
- Updated the authoritative UTF-8 ledger (§20/§23), Package 3 inventory addendum, testing baseline, compatibility audit, project state, next steps, audit index and roadmap. Corrected stale Package 3D B1 wording: closed for unmodified stock-game reachability; edited/modded DeliveryMission records remain outside the established contract.
- Added [docs/formatter-analytical-closure.md](../docs/formatter-analytical-closure.md) as the owner-review synthesis, covering accepted package findings, residual candidates, source-backed migration invariants, existing versus proposed test evidence, and remaining risks.
- Remaining owner/product decision: whether to author Russian translations for the nine shared refusal literals or preserve the English-source fallback. No translation was invented or added.
- Six general formatter-core compatibility gaps remain open in `docs/formatter-compatibility-audit.md`; consumer audits do not close them. Owner review should decide whether to close these before implementation or explicitly defer them with accepted risk.
- No production code, tests, CMake or assets changed. No new build, CTest, game or visual validation was run. Proposed Package 3C–3F/residual harnesses remain unimplemented.
- Implementation gate remains closed pending explicit owner acceptance of the consolidated analysis and authorization.

### Formatter compatibility gaps — individual dispositions

- Added the canonical [six-gap disposition](../docs/formatter-core-six-gap-disposition.md) after reviewing TextFormat.cpp, Cp1251.h and existing UTF-8 formatter tests at baseline e5c2cc66c9fa67a8c6df719efb137b207a1d45a5.
- Per-consumer buffer publication and full-chain fallback remain mandatory. Literal-path rule: FormatUtf8Literal only for ASCII/no-@; FormatUtf8(source, {}, output) for non-ASCII source. Reusable global parity, broad OnTextFormatted/legacy-quirk characterization and CP1251 0x98 __VAR fixture are deferred to their stated gates.
- UTF-8 work excludes translation updates for the nine shared refusal literals. No catalogue rows added; preserve the current English-source fallback. Review localization separately after technical migration.
- Docs-only update. No source/test/CMake/asset changes and no build/CTest/runtime verification. PR #134 remains open and unmerged; implementation still requires explicit owner approval.


## 2026-12-26 — Formatter Package 3C implementation

- Implemented all accepted TownLeaders (58) and TownGossip (10) operations on \`feat/formatter-package3c-townleaders-towngossip\`, based on upstream \`main\` after PR #134 (\`db945a6713508994d1a7ddaccb57c8e2bacd58e5\`).
- Added \`TownUtf8Chain\` with typed UTF-8 fragment formatting, chain-owned wrapping, atomic publication and complete legacy callback replay. RNG, mission creation and gameplay/scene side effects are outside replay.
- Added native \`formatter_package_3c_check\` with real production TownLeaders/TownGossip and formatter/text stack, Russian resources, narrow headless scene/UI/gameplay stubs, L1–L7 plus TownGossip branch cases.
- Added distinct static catalogue/source-scope CTest contracts: 87 catalogue keys, 86 ordered, 306D04D1 benign reorder, D17701D0 order-preserving; exact upgrade list alignment; 68 source operations with legacy replay callbacks.
- Updated migration ledger, Package 3 inventory, testing baseline, project state, session log, next steps, roadmap and audit index. No translations or unrelated resources are changed.
- Build/CTest not yet executed locally; CI validation pending. Do not report the task as complete until Linux/Arch build and relevant native tests pass. Do not merge the PR.


### Package 3C review follow-up

- Preserved the original no-cooldown explanation for PirateHunter/HavenPlunder refusals: only an accepted raid consumes the haven's cooldown.
- Removed the duplicated `ListNearbyColonies` comment.
- Added a source-identifying remark when a Russian UTF-8 chain falls back to the complete legacy sequence; non-Russian legacy selection remains silent.
- Kept the matching oracle supported: `TownUtf8Chain.h` gates C++11/17 facilities and modern-only chain calls behind `PIRATES_MODERN`; non-modern `ListNearbyColonies` retains its original signature and direct legacy formatter calls remain in source order. Registered the new header in `pirates.vcxproj`. `CLAUDE.md` already describes the matching oracle; `STYLE.md` now explicitly requires C++03 compatibility outside `PIRATES_MODERN`.
- Matching compiler execution is not available in the Linux/Arch CI job; a static source contract checks that chain operations are immediately guarded and the matching helper branch is free of modern-only language/library facilities. This is not a substitute for actually running cl 13.10. Linux CI must still pass before merge.


## 2026-12-26 — Formatter Package 3D Tavern implementation (initial)

- Confirmed upstream PR #135 (Package 3C) was merged at `ff830672b1e2988d59877897e33fae28cdc47935`. Safely synchronized the user's fork `main` by merging upstream `main` through fork PR #3 (merge commit `ec15e0279dabf8720ac09e6dfc79330aa77548ab`); no force push and no fork-only history was dropped.
- Created `feat/formatter-package3d-tavern` from the synchronized fork `main`.
- Added `TavernUtf8Chain.h` with C++03-facing direct legacy overloads and a `PIRATES_MODERN` typed adapter. Token kinds/indices are validated; direct player/city/player-fleet names prefer the authoritative UTF-8 name store and preserve gender/plural metadata.
- Extended `TownUtf8Chain` with vector token arguments, `WordWrapToThreeLines` staging/replay and explicit reset after publication.
- Migrated all 84 original Tavern formatter operations: 55 `SetText` + 29 `AppendText`; no direct legacy formatter calls remain in `VisitTavern`. Two additional raw newline appends now use `AppendRawLiteral`: typed staging in Modern and original raw `strcat` in Matching, without invoking formatter hooks. 17 `WordWrap` and seven `WordWrapToThreeLines` sites publish at their original boundaries.
- Added optional text-sink overloads for `DescribeLogEvent` (73 text fragments), `DescribeNearbyDeliveryMission` (9 branches) and `CreateRaymondoQuest` (1 Set + 4 Append). The helper operations that mutate event/mission/ship/quest/RNG state remain in their one-shot producer calls, not fallback callbacks. `CommentAboutDaughterOrUpgradeOrGoods` preserves the original one-or-two short-circuit calls and its independent output ownership.
- Added `tests/test_formatter_package_3d_source_contract.py` and registered `game.formatter_package_3d.source_contract`; registered `TavernUtf8Chain.h` in `pirates.vcxproj`. Updated the testing baseline, roadmap, project state and next steps.
- The accepted 37-scenario production-linked Tavern runtime matrix remains unimplemented; the static source contract is supplementary. Current-head Python/tool/localization/catalogue CI passed; Linux build/native CTest are pending. No local build, runtime or visual execution is claimed.


> Historical snapshot: this entry records the original 14-scenario Package 3D state; it was superseded by the 2026-12-27 review follow-up below.\n\n## 2026-12-26 — Formatter Package 3D Tavern: production-linked tests green

- Fixed wrapped-text assertions to normalize layout whitespace while preserving semantic phrase checks; fixed the English intro expectation to retain the legacy city-name path and the farewell assertion to use the Tavern UI capture seam.
- Expanded the production-linked native target to compile and execute the real `Tavern.cpp`, real formatter/WordWrap/EventLog/Missions code and RU resources through narrow headless seams. Added actual scene-level checks for leave, hostile pirate-haven refusal, four intro variants, five bartender city remarks, bartender captain refusal and barmaid apology.
- Registered 14 focused Package 3D native scenarios plus the static source contract. CI #777 at code/test commit `5376e21d373841d26494d94367f7b275d1e9c3b1` passed Python/tool, localization, Russian catalogue, Linux/Arch build, 88/88 native CTest tests and package build.
- Review check: PR #136 has no current issue comments, inline review threads or submitted reviews. It remains Draft while its body/docs record the exact coverage limits.
- The full 37-category audit matrix is not complete: villain/quest/reward/daughter, all barmaid rumour/retry, traveller/recruit/map/item/news/family branches, gameplay-state snapshots, broad RNG parity and visual sign-off remain outside current tests. Do not claim these as covered; do not fabricate the stock-unreachable edited DeliveryMission fixture.

## 2026-12-27 — Formatter Package 3D review follow-up

- Reconciled the active testing baseline and project-state docs with the **35 production-linked Package 3D CTest scenarios**, plus the separate static source-contract test. `docs/testing-baseline.md` now maps every accepted 3D-01…3D-37 audit category to current evidence and remaining limits.
- CMake names and runner dispatch are verified one-to-one. The matrix includes all stock-reachable delivery types, A–Z criminal initials, 12 villain-kind/travel-state combinations, daughter/prison and captain outcomes, traveler map/item/news/family choices, all barmaid rumor categories and recruit bands.
- CI #777 remains historical evidence for the old 14-scenario snapshot. CI #824/#828 passed Linux build but had three failing CTest fixture expectations. Historical note: those expectations were revised on a later head; CI #834 is no longer current. See the 2026-12-27 #837–#839 follow-up below for the actual latest validation state.
- Remaining limitations: complete quest/reward permutations, exhaustive gossip-helper content, all rumour retry orders, full state/RNG parity and in-game visual sign-off are not claimed.


## 2026-12-27 — CI #837 production compile fix and PR hygiene

- Confirmed CI #837: Python/tool, localization and Russian catalogue steps passed; Linux build failed at \`Tavern.cpp:1143\` with \`expected 'while' in do/while loop\`. Follow-on scope diagnostics affected \`questToShow\`, \`waitedForKey\` and the final close brace. CTest/package build were skipped.
- Removed the extra close brace before \`text.PublishAndReset()\`, keeping publication inside the do-body and the loop close at \`while (g_strBuffer[0] == '\\0')\`.
- Extended the Python source contract with lexical brace-depth validation at the publication point, ignoring strings and comments, so it checks actual nesting rather than simple token presence.
- Reconciled current status docs to mark #777 historical and #837 failed; the corrected squashed head needs a new complete CI. Do not claim CTest or package success until those jobs execute.
- PR #136 remains Draft with no formal review submissions, requested reviewers or inline threads. A human review is still required.
- Consolidated the 348-commit feature history into one commit relative to merge-base \`ff830672\`, preserving the existing 26-file PR change set plus this fix. Only the feature branch ref is rewritten; main branches are untouched.


## 2026-12-27 — CI #838 source-contract regex fix

- Python/tool tests failed only while importing `test_formatter_package_3d_source_contract.py`: the newly added final regex expected a doubled backslash for the C++ `'\\0'` literal. The brace-depth check had passed.
- Replaced the regex with a direct assertion against compacted source: `text.PublishAndReset(); } while (g_strBuffer[0] == '\\0');`.
- CI #838 did not execute localization/catalogue, Linux/Arch build, CTest or package build. A fresh complete run on the amended squashed commit is still required.


## 2026-12-27 — CI #839 CTest fixture fixes

- CI #839 passed Python/tool, localization, Russian catalogue validation and Linux/Arch build. Native CTest reported **106/109 passed**; package build was skipped.
- Fixed the gossip-helper matrix fixture to clear `g_talkedToInTavern` before each subcase so previous iterations do not suppress a new bartender visit.
- Fixed traveler fixture mission slots to use the real free-slot sentinel `BMT_Invalid = -1` rather than zero-filled records. Updated the `AddVillainQuest` seam to initialize the returned `VillainQuest` fields just as the real helper does.
- Updated the Top Pirate docked-report expectation from English `holed up` to the actual existing Russian catalogue wording `удерживают`; no localization rows changed.
- All three fixes are confined to tests/test support. A fresh complete CI on the amended single squash commit must pass CTest and package build before merge.


## 2026-12-27 — CI #841 isolate traveler family-offer mismatch

- CI #841 on `2ba385d` passed Python/tool, localization, Russian catalogue and Linux/Arch build; native CTest was **108/109**, with only `traveler_family_offer_accept` failing. Package build was skipped.
- The source `'\\x01'` literal contains one backslash and is valid C++; the double-escape diagnosis was incorrect. The single compound assertion masked which condition was false.
- Updated the CTest to report the presence of the fixed price, byte 0x01 and `Tell me more` independently, with control bytes escaped in any captured-offer failure output.
- PR #136 remains Draft and still requires a clean latest-head full CI and formal human review.
