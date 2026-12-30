# Governor O72/O73 typed UTF-8 proposal migration

## Scope and baseline
- Repository: `knightofflamingsword-beep/pirates-archlinux`
- Base: `41448b947a73401f153f416a69742d715a08d491`
- Consolidated branch: `integration/governor-o72-o73-consolidated` (replaces PR #189)
- Scope: O72 proposal prompt and O73 accepted-proposal reply only.

No translation catalogue, gameplay rules, resource/save data, global formatter APIs, or unrelated Governor dialogue are changed.

## Production behavior
O72 and O73 have separate source literals, separate UTF-8 chain instances, separate typed argument lookup, and separate publication. Both retain the original argument order (`RANK`, then `PCNAME`) and `WordWrap(48, 0)`.

The typed path is limited to Modern Russian outside Pirate Day. Other locales, Pirate Day, and builds without `PIRATES_MODERN` retain synchronous legacy `SetText` followed by `WordWrap`.

O72 retains the original no-timeout choice box. Only ASK enters O73; decline follows the existing declined-marriage path and never formats O73. O73 retains the original wedding timeout. The existing O74 pronouncement, wedding scene, music, and marriage-state sequence remains after O73 and is outside both fallback callbacks.

## Failure isolation
The O72 and O73 fault-injection points are independent. Each UTF-8 chain's callback contains only its own original `SetText`; the chain's wrap fallback replays the corresponding width-48 wrap once. No callback invokes choice selection, animation, message-box display, audio cleanup, wedding scene, or marriage-state changes.

## Production-linked coverage
CTest exercises the real `SpeakToLeader()` proposal branch:
- Russian Modern ASK: O72 and O73 each publish once.
- Russian Modern decline: O72 runs; O73 does not run.
- Non-Russian legacy and Pirate Day legacy.
- O72-only injected UTF-8 failure.
- O73-only injected UTF-8 failure.

The accepted ASK scenario continues through O74, the wedding-scene boundary, the wedding-music handoff, and the real marriage mutations. The harness captures the O74 text at the PlayWeddingScene boundary and asserts one wedding-scene entry, the wedding-music transition, GF_Married, the romance increment, CF_MarriedDaughter, and exactly one LE_PlayerMarried event. Decline asserts that none of those accepted-path effects occur.

O72 and O73 fallback scenarios each run that same complete accepted path. They compare scene-event and animation traces, all message-box boundaries, audio-release counts, O74 text, wedding-scene/music counts, marriage flags, romance, and event-log payload against the successful baseline. The Python source contract checks independent chains, typed arguments, callback boundaries, branch ordering, full wedding-path coverage, the exact six production CTest registrations, the Python source-contract registration, and preservation of all four O74 production cases and its source contract.

## Validation

The six production scenarios are individually registered with the existing
`formatter_package_3e_governor_check` executable in
`linux/tests/CMakeLists.txt`:

- `game.formatter_package_3e.governor.g3e_o72_o73_russian_ask`
- `game.formatter_package_3e.governor.g3e_o72_o73_decline`
- `game.formatter_package_3e.governor.g3e_o72_o73_non_russian_legacy`
- `game.formatter_package_3e.governor.g3e_o72_o73_pirate_day_legacy`
- `game.formatter_package_3e.governor.g3e_o72_fallback`
- `game.formatter_package_3e.governor.g3e_o73_fallback`

The Python source contract is separately registered as
`game.formatter_package_3e.governor.o72_o73_source_contract`. The pre-existing
O74 CTest registrations are unchanged.

Validation below applies to implementation/test commit
`bb09ced17a7786fa58d00da9b0bb72407df44fba` (the PR head before this
documentation-only correction), not to the earlier `3742c5a` snapshot.
[GitHub Actions run #1159](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52818823008)
was triggered for that exact commit and completed successfully:

- Python/tool suite: 420 tests passed. The Python contract script's success
  message is `Governor O72/O73 typed UTF-8 source and CTest contract: OK`.
- Localization suite: 89 tests passed.
- Russian catalogue validation: passed.
- `linux-build`: completed successfully (job
  [163499875587](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52818823008)).
- Native CTest: 297/297 passed, including all six O72/O73 production scenarios,
  the Python source-contract test, and the existing O74 coverage.
- Arch package build: passed.

The earlier reference to run #1152 / run ID 52813133328 belonged to PR #189
and is not validation for this PR.
