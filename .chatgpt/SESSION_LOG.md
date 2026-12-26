# Project session log

This file records meaningful project outcomes from ChatGPT-assisted work. It is intentionally not a verbatim conversation archive and never stores hidden chain-of-thought.

Each entry should answer: what changed in durable project knowledge, what baseline or PR it relates to, what was accepted or left pending, and where the canonical evidence lives.

## 2026-12-25 — Workspace and Package 3C consolidation

### Formatter Package 3C accepted analytical scope
- TownLeaders: 58 operations accepted, split TL-A 17 / TL-B 21 / TL-C 20. Four literal-only calls (lines 173, 175, 322, 452) are included through FormatUtf8Literal. Not implemented.
- TownGossip: 10 operations accepted. The 87-key placeholder census is 86 source-order matches and one benign reorder, 306D04D1.
- D17701D0 remains an order-preserving branch-B control. CITYNAME FEMALE index 1 is starting/observed city; CITYNAME MALE index 2 is destination.
- FormatUtf8 runtime behavior for invalid indices differs from static source-catalogue contract checks for duplicate or missing placeholders.
- Detailed record: [TownGossip audit](../docs/formatter-package-3c-towngossip-audit.md); TownLeaders session-derived record: [TownLeaders audit note](audits/formatter-package-3c-townleaders.md).

### Merged formatter consumer work reflected in the records
- PR #131 merged TownMenu::VisitTown, 20 operations; merge commit 85e92e20597d7266fa0edb57574692ca4df85c02.
- PR #132 merged six IntroScene narrative captions; merge commit a5cf424d6045f2dbe7f4e2105e65862afdd22f42.
- PR #133 merged TradeScreen / Shipwright Package 3A, 35 operations; main baseline e5c2cc66c9fa67a8c6df719efb137b207a1d45a5.

### Audit corpus and workspace policy
- PR #134 is the active Markdown-only documentation PR for this workstream. Its head before this consolidation was 216e759bae70b429c056e1d0233dd7a23014a359.
- The existing detailed audits remain canonical under docs/. This workspace now has a single audit register under audits/ that maps every known report, session-derived accepted outcome, baseline, status and pending area.
- Added an audit template and a concise project session log. Future meaningful audit results and corrections must be registered in the same PR as the detailed report whenever practical.
- The workspace stores durable facts and evidence, not private reasoning. It does not auto-sync with ChatGPT memory; read it from the repository when resuming.
- No code, tests, runtime behavior, assets, resources, or configuration were changed. Package 3D and the 35 residual operations remain in read-only analysis; Package 3E was subsequently accepted and is now recorded below.


### 2026-12-25 — Thematic audit digests added
- Added compact digests for text/localization, fonts/rendering/input, names/persistence, formatter consumer packages, testing/compatibility, and architecture/content/engine research.
- Each digest states its status, preserves important compatibility constraints, and links to its detailed canonical report under docs/.
- The audit index now links all thematic digests. Full reports remain in docs/ as the source of truth; no large duplicate copies were created.

### 2026-12-25 — Package 3C cross-cutting dependency audit accepted
- Accepted the final corrected read-only report at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`; durable record: [Package 3C cross-cutting dependencies](audits/formatter-package-3c-cross-cutting.md).
- The record maps the nine refusal literals across TownLeaders, TownMenu::VisitMerchant, Shipwright and Tavern, separately identifies the Spanish heretic fallback, and consolidates token, formatter fallback, wrapping and MessageBox dependencies.
- Proposed test coverage is recorded as TownLeaders L1–L7, TownMenu M1–M5 and isolated WordWrap W1, with explicit TU/stub boundaries. No test execution is claimed.
- Final corrections resolved CITY_COUNT, PCNAME type, ITEM type/observed producer range and scene-helper definition locations. Remaining TOP10 producer bounds, any unproven UPGRADE alignment, harness linkage, Shipwright non-Headless setup and Russian catalogue intent remain open.
- Previously accepted TownLeaders and TownGossip operation audits remain closed. Overall Package 3 analysis and the implementation gate remain open; no code or test implementation was authorized.



### 2026-12-25 — Package 3D Tavern audit accepted; B1 corrected
- Accepted corrected read-only Package 3D audit at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`: `VisitTavern` has 84 direct formatter operations (55 `SetText`, 29 `AppendText`).
- Canonical report: [docs/formatter-package-3d-tavern-audit.md](../docs/formatter-package-3d-tavern-audit.md); digest: [formatter-package-3d-tavern.md](audits/formatter-package-3d-tavern.md).
- The previous `MT_NationAttacksTown` ship-index/OOB conclusion was withdrawn. `SpawnDeliveryMission()` and `MarkDeliveryMissionShip()` operate on `Mission`; `LaunchDeliveryShip()` assigns `DeliveryMission::ship` only for selected other types. New-game initialization resets `g_deliveryMissions`; save/load persists the array. Historical producer/value domain for an `MT_NationAttacksTown` delivery record remains unresolved. No OOB is confirmed.
- Section 10 implementation assignment was removed. The 37-scenario matrix remains proposed only; no tests, game run or visual validation were executed.
- Overall analytical gate remains open: B1 provenance, Package 3E, 35 residuals and consolidated dependency/test review remain outstanding.

### 2026-12-25 — Formatter Package 3F accepted; corrections closed

- Accepted corrected read-only Package 3F at baseline e5c2cc66c9fa67a8c6df719efb137b207a1d45a5: VisitMerchant (3), DivideLoot (20), TradeScreen prize-ship panel (10), 33 operations total.
- The final slot-invariant follow-up proves the normal-play prefix layout through new-game initialization, capture, compaction/removal paths, MakeFlagship and separation of NPC ship slots. The save loader does not normalize malformed saves; this caveat is explicit in the report.
- Corrected the Sail Damage 1% ASCII byte sequence; hash 3410C5D8 is a manual computation, not runtime formatter evidence.
- Full report: [docs/formatter-package-3f-exceptional-dialogues-audit.md](../docs/formatter-package-3f-exceptional-dialogues-audit.md); digest: [formatter-package-3f-exceptional-dialogues.md](audits/formatter-package-3f-exceptional-dialogues.md).
- No code/tests/assets/configuration/runtime changed; no tests or game run were performed. Package 3F acceptance does not authorize implementation.
- The remaining separately scoped residuals are only TradeScreen Your fleet is full (1) and Shipwright refusal (1). Package 3E Governor has since been accepted and recorded below; the project-wide analytical gate remains open.


## 2026-12-25 — Formatter Package 3E Governor accepted

- Accepted the corrected read-only audit at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`: Governor.cpp / SpeakToLeader contains 83 operations (45 SetText + 38 AppendText).
- Canonical report: [docs/formatter-package-3e-governor-audit.md](../../docs/formatter-package-3e-governor-audit.md); digest: [formatter-package-3e-governor.md](formatter-package-3e-governor.md).
- Corrected C12/C13 boundaries, exact pleased-event told semantics, side-effect-safe helper policy, token contracts, immutable gameplay requirements and proposed G3E-01–G3E-35 test matrix are durable.
- The final O75/O76 supplement closed B14: conditional SetText replacements feed an unconditional active-mission consumer. For another detailedType, g_strBuffer is retained; it can carry helper text or a previous chain. ShowMessageBox saves/restores it.
- B1 remains untyped/legacy: delivery.ship is passed to NATIONALITY, but the historical producer/value domain for MT_NationAttacksTown is not proven. daughterBeauty & 3 is preserved; raw saved values are not field-validated in the inspected load path.
- Side-effecting helper chains remain legacy until a cached pure replay boundary exists. No tests, build, game run or visual verification were executed.
- This acceptance closes Package 3E analysis only. Package 3D B1, two residual operations, cross-package reconciliation and explicit implementation approval remain outstanding.


## 2026-12-25 — DeliveryMission provenance follow-up accepted
- Accepted the read-only [DeliveryMission provenance audit](../docs/deliverymission-provenance-audit.md) at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`, cross-checked against upstream snapshot `cf50b1ac9003b4e1660f061cb8e7bd763b317902`.
- The stock invasion path creates a `Mission` in `g_missions`; it does not create an active `DeliveryMission` in `g_deliveryMissions`. Upstream records an original-image scan showing no active `type/targetCity` writes in either examined compile. The referenced scratch script is not tracked, so the scan itself could not be independently rerun.
- This closes the shared Package 3D / Package 3E B1 reachability dependency for unmodified stock gameplay. Edited/modded records remain outside the established field contract; do not infer `ship` semantics or change the shared postlude.
- Updated the full 3D and 3E reports, compact digests, audit index, project state, next steps and roadmap. No source, tests, runtime, assets, saves or configuration changed; no test/build/game run is claimed.
- Package 3D/3E remain unimplemented. The project-wide analytical gate remains open for the two separately scoped residual operations and final cross-package reconciliation.


### Formatter Package 3C — `@TOP10` producer bounds resolved
- Completed the focused read-only producer-bound audit at source baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- TownGossip's top-pirate quest enum, TownMenu::VisitTown's `pirateHere`, and Tavern's three producer families (villain quests, barmaid rumour, buried-treasure map selection) independently resolve to `[1, TOP_PIRATE_COUNT)`, i.e. 1..9, for ordinary stock-game state.
- The quest-enum consumers have no lower-bound guard; the conclusion depends on valid producer-created quest state. Edited/malformed records are not covered. No clamp, source change or behavior change was recommended.
- Canonical evidence: [focused `@TOP10` bounds report](../docs/formatter-package-3c-top10-bounds-audit.md); updated cross-cutting dependency record and audit register.
- No runtime tests, build or game run were performed. No production code or tests changed.
- `@UPGRADE` / `@UPGRADED` alignment is now resolved in a separate focused audit; the harness questions are resolved as source-based designs below; Russian refusal-catalogue coverage remains an owner/product decision.


### Formatter Package 3C — `@UPGRADE` / `@UPGRADED` alignment resolved
- Completed the focused source/catalogue trace at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`: the eight `eShipUpgrades` bit positions 0..7 match the eight ordered Russian `UPGRADE` and `UPGRADED` values semantically.
- Traced TownGossip's paired fragments, TownMenu::VisitShipwright → Shipwright's repeated `m_upgrade` argument and list/button uses, and VillainQuests' first-set-bit selection and summary loop. Added the previously omitted VillainQuests consumer to the cross-cutting map.
- Established that `Link` is not enforced by `LoadTokens()`; the order of the eight `Value` entries is the runtime pairing contract. Typed UTF-8 list lookup has a per-list bounds check; legacy list expansion does not.
- Recorded, but did not change, the malformed high-bit-only upgrade-mask case in `GetVillainQuestInfo()` that could produce list index 8. This is outside the defined eight-bit `eShipUpgrades` mask and is not a confirmed stock-game path.
- Canonical evidence: [focused upgrade token alignment report](../docs/formatter-package-3c-upgrade-token-alignment-audit.md); cross-cutting record updated.
- No runtime test, build or game run; no source or test files changed. Following the separate scene-helper and Shipwright harness decisions below, only Russian refusal-catalogue intent remains an owner/product decision.


### Formatter Package 3C — TownLeaders scene-helper harness decision
- Completed a separate source/test-harness trace at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Recommended boundary: link the real `TownLeaders.cpp` consumer and stub the leader and pirate-captain scene entry/update/draw/exit functions rather than compiling `TownScene.cpp` or `PirateCaptainEncounter.cpp` into a formatter-only test.
- Crucial exception to a no-op stub: L4/L5 call `PirateCaptainSays()`, which dereferences `g_spPirateCaptain` before MessageBox. The test Begin stub must provide a non-null default-constructed test `SceneModel`, a deterministic `GetAnimation()` stub and the expected animation globals; Draw may be a no-op because visual animation is out of scope.
- The MessageBox test stub captures the buffer at entry (after explicit WordWrap) and returns scripted choices. Scene begin/end call balance can be checked, but screen, camera, lighting, assets, rendering and audio are not covered.
- Canonical record: [scene-helper harness audit](../docs/formatter-package-3c-scene-helper-harness-audit.md); cross-cutting record updated.
- This remains a source-based design decision only. No CMake target/stub was created or built, and no test/runtime claim is made. The separate non-Headless Shipwright target remains unimplemented; its source-based design is recorded below.


### Formatter Package 3C — non-Headless Shipwright refusal harness
- Read-only harness analysis complete at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- The current Package 3A test macro makes `FormatterPackage3A::Headless == true`, so it removes the refusal branch at compile time. Omitting the macro yields Headless=false but also causes the constructor to open the full shipyard scene and invoke the interactive `Run()`; this is not suitable for a focused formatter test.
- Recommended narrow seam: extract the refusal selection, formatting, wrapping and MessageBox call to a production helper taking a city index and scene callback. Keep the production non-Headless Run callsite and early return; expose a test-only wrapper to call the same helper with a null callback.
- Dedicated test target compiles real `Shipwright.cpp` with `PIRATES_MODERN` and without `PIRATES_FORMATTER_PACKAGE_3A_TEST`; it calls the helper wrapper directly and never constructs Shipwright. Use real `Challenge.cpp`, formatter/catalogue/WordWrap; stub only MessageBox and unrelated boundaries. Function/data sections plus linker GC are proposed to discard uncalled scene code, subject to a real build.
- Canonical report: [non-Headless Shipwright refusal harness](../docs/formatter-package-3c-shipwright-refusal-harness-audit.md); cross-cutting dependency record and audit index updated.
- No helper, wrapper or CMake target was created; no compilation, tests or runtime checks were performed. This remains a source-based design, not proven link closure.
- Russian refusal-catalogue coverage remains a separate owner/product decision.


### Formatter Package residual — TradeScreen `Your fleet is full.`
- Focused read-only consumer audit complete at baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Normal display predicate: `g_player.nShips == FLEET_SIZE && !m_prizeOffered`; merchant screen returns before this code. The branch is outside the Headless guard, so existing `formatter_package_3a_check` can exercise it.
- Current RU catalogue contains hash `E4D7E39C`, source `Your fleet is full.`, translation `Во флоте нет места для новых кораблей.`. The existing `TryPackage3ASetLiteral()` is the correct candidate path; it copies to `g_strBuffer`, which is consumed by both measurement and HUD draw.
- The test target needs a small recording `DrawHudText` stub. Cover full/non-full fleet, prize-offered/no-prize, and merchant mode; assert exact Russian output, size, coordinates and centered draw.
- Caveat: a missing Russian catalogue row combined with pirate day would bypass legacy `OnTextFormatted` source substitutions under `FormatUtf8Literal`. The current row exists; this conditional fallback edge is explicitly recorded.
- Canonical evidence: [TradeScreen fleet-full residual audit](../docs/formatter-package-3-trade-fleet-full-audit.md). No code/test/build/runtime changes or checks were performed. Shipwright refusal remains a separate residual.


### Formatter Package residual — Shipwright PirateHunter / CaptainGrudge refusal
- Focused read-only consumer audit complete at source baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`.
- Verified PirateHunter wins below favour -1; otherwise a Pirate city with `HasHavenCaptainGrudge()` selects CaptainGrudge. The helper only reads the last qualifying top pirate's treasure flag.
- Both globals are ASCII literals in `Challenge.cpp`; hashes `EC07CDB5` / `14F2B6ED` have no exact rows in static or dynamic Russian TSV. The current RU output is English fallback; an unrelated source-less `FC316DB7` translation must not be treated as equivalent.
- UTF-8 candidate: on Russian and with `g_bTalkLikeAPirateDay == false`, format the selected dynamic literal using `TryFormatUtf8LiteralToBuffer()` into `g_strBuffer`; on formatting/copy failure replay legacy SetText. Keep legacy for non-Russian and pirate-day mode. The standard Russian selection path does not enable pirate-day or Canadian hooks, but the explicit guard preserves unusual/stale global state.
- Preserve WordWrap 48, MessageBox contract, scene callback and immediate return. Separate Headless=false helper-test design remains unimplemented.
- Canonical report: [Shipwright refusal consumer audit](../docs/formatter-package-3-shipwright-refusal-audit.md). Russian translation scope remains owner/product decision.
- No source/test/build/runtime changes or checks performed; overall analytical exit gate remains closed pending full consolidation and owner approval.


### Formatter Package 3 — consolidated analytical closeout
- Consolidated the accepted read-only Package 3 audits at source baseline `e5c2cc66c9fa67a8c6df719efb137b207a1d45a5`; original inventory baseline remains `d25baaae555ede05294f90f3c19cca7d2d2b918a`.
- Reconciled 325 raw operations: 55 merged through #131/#133; all remaining 270 have accepted package audits or separate residual dispositions. None of those 270 is implemented by this work.
- Added the canonical owner-review synthesis [docs/formatter-analytical-closure.md](../docs/formatter-analytical-closure.md), and aligned the current UTF-8 ledger, inventory, test baseline, compatibility audit, project state, next steps, index and roadmap. The stale Package 3D B1 status was corrected to stock-game-unreachable on the established producer path, with edited/modded record semantics explicitly unknown.
- Both residuals are accepted as UTF-8 candidates: TradeScreen fleet-full via existing literal helper; Shipwright PirateHunter/CaptainGrudge via Russian literal path with legacy pirate-day guard. The latter needs the separate Headless=false helper harness; neither is implemented.
- Remaining decisions: Russian translation coverage for the nine shared refusal literals; owner disposition of six general formatter-core compatibility gaps; explicit acceptance of the consolidated analysis before any implementation.
- No source, test, CMake or asset changes; no fresh build, CTest, game or visual run. Overall implementation gate remains closed.

## 2026-12-25 — Formatter compatibility-gap dispositions and UTF-8 scope

- Reviewed the six historical formatter-core gaps against the production formatter and existing test harnesses at source baseline e5c2cc66c9fa67a8c6df719efb137b207a1d45a5.
- Added [the six-gap disposition report](../docs/formatter-core-six-gap-disposition.md). The six questions are not a blanket blocker: buffer publication and atomic whole-chain fallback remain mandatory per consumer; FormatUtf8Literal is ASCII/no-@ only; use FormatUtf8 with an empty argument list for non-ASCII source text. Global parity, broad hook/legacy-quirk characterization and the invalid CP1251 0x98 list fixture are deferred to their relevant expansion/retirement/input-domain gates.
- Clarified that Russian translation of the nine shared refusal literals is outside the UTF-8 migration. No RU catalogue entries are added; the current English-source fallback remains unchanged. Translation review is a separate future localization task, not a technical migration dependency.
- Reconciled the compatibility audit, analytical closeout, roadmap, Shipwright refusal audit, project state, next steps, decision ledger and audit index. No production source, tests, CMake, resources or configuration were changed.
- No build, CTest, game run or visual verification was performed. PR #134 remains documentation-only and unmerged; the project owner must still explicitly authorize implementation.


## 2026-12-26 — Formatter Package 3C implementation

- User supplied the complete implementation task for TownLeaders (58) + TownGossip (10) on the feature branch based on upstream main after PR #134, \`db945a6713508994d1a7ddaccb57c8e2bacd58e5\`.
- Migrated all 68 formatter operations through \`TownUtf8Chain\`. Each source SetText/AppendText lookup remains independent; each has a corresponding full-chain legacy callback. WordWrap, intermediate publish points, output ownership and side-effect boundaries were retained.
- Added production-linked \`formatter_package_3c_check\`: actual TownLeaders.cpp and TownGossip.cpp, production formatter/StringTable/UTF-8/Name/WordWrap stack, real RU token and static catalogue data, narrow scene/audio/MessageBox/gameplay stubs. TownScene.cpp and PirateCaptainEncounter.cpp remain out of target; the fake captain SceneModel and deterministic GetAnimation stub satisfy the pre-MessageBox duration read.
- Added L1–L7 scenarios per the accepted cross-cutting audit (three Indian refusals, PirateHunter, HavenPlunder, active-captain treasure-grudge control, AbbotNoHelp), plus additional leader paths and TownGossip branch/return/buffer/RNG/upgrade/goods/daughter checks.
- Added static 87-key catalogue contract and source-scope contract as distinct CTest entries. The static contract explicitly checks 306D04D1 as the sole allowed reorder, D17701D0 as order-preserving, token index domains and exact eight-entry UPGRADE/UPGRADED alignment.
- Updated the UTF-8 migration ledger, Package 3 inventory addendum, testing baseline, project state, next steps, roadmap, audit index and session/work logs. No Russian translation, asset, font, save/P64X, String/WideString semantic or unrelated consumer change is part of the task.
- Validation is not yet claimed: no local checkout/Arch build was available in the execution environment. The feature PR's Linux/Arch workflow must run \`./build.sh\`, the new CTest target, and the relevant native CTest suite. Any workflow skips must be reported separately. PR remains unmerged.
