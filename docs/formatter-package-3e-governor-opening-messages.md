# Governor Package 3E — opening and rescued-daughter messages O01–O06

**Audit case:** G3E-Opening  
**Audit baseline:** e5c2cc66c9fa67a8c6df719efb137b207a1d45a5  
**Implementation base:** c8aff93cd611e8286e4a974a0c1007eb5355bde3  
**Branch:** feat/governor-opening-messages-o01-o06-utf8

## Operations and source ownership

| Operation | Original owner | Typed arguments | Publication boundary |
|---|---|---|---|
| O01 | Rescued-daughter opening | RANK validated list index, PCNAME validated NameRecord | Independent SetText + WordWrap(48, 0), then daughter message box |
| O02 | Lost-city story opening | None | First fragment of atomic C01 |
| O03 | Lost-city map-piece description | LOSTCITY validated list index | Middle fragment of atomic C01 |
| O04 | Lost-city story ending | None | Final fragment of atomic C01 |
| O05 | Ring-request message | RANK validated list index, PCNAME validated NameRecord | Independent SetText + WordWrap(48, 0), then daughter message box |
| O06 | Ordinary Governor greeting | RANK validated list index, PCNAME validated NameRecord | Independent SetText + WordWrap(48, 0), then Governor message box |

O01, O05 and O06 retain separate source constants and independent helper invocations. Each owns a complete TownUtf8Chain. O02, O03 and O04 remain three distinct source constants and three independent formatter lookups in C01; the single C01 chain applies WordWrap(56, 0) before publication.

The English fragments, punctuation, embedded/trailing spaces and newline escapes are unchanged. No localization or resource file was edited.

## Locale gate and fallback ownership

The typed path is enabled only when the formatter language is LANGUAGE_RUSSIAN and g_bTalkLikeAPirateDay is false. Non-Russian locales and Russian Pirate Day execute the original SetText/AppendText and WordWrap operations directly, preserving OnTextFormatted.

O01, O05 and O06 each capture a value snapshot of rank and NameRecord in their legacy callback. O03 captures the lost-city index by value; the typed list index is validated against the four-entry LOSTCITY domain.

C01's callbacks contain only the original O02/O03/O04 formatter operations. A failure at the first, middle or last fragment discards the entire staged message and replays O02–O04 plus WordWrap(56, 0); it cannot publish a UTF-8 prefix. The single-message helpers likewise fall back as complete message/wrap units. Formatter callbacks do not contain gameplay, RNG, scene or UI actions.

Failure injection identifiers are distinct: O01, C01 first/middle/last, O05 and O06 cannot accidentally trigger another operation's fallback in the same SpeakToLeader visit.

## Review finding B1 — resolved

The original formatter-only test dispatcher was removed. It duplicated the production conditions, called the formatter helper directly and bypassed the rescue/scene actions; therefore its zero-valued gameplay counters could not establish exactly-once behavior on the real path.

The replacement seam, `GovernorTestRunSpeakToLeader`, only installs the failure-injection code and observation flag, calls the real `SpeakToLeader(cityIndex)`, and resets the test state. It contains no copy of the `RP_Rescued`, lost-city-count or `GF_Married` decisions and does not call the formatter helpers itself. The ordinary O06 scenario uses a narrowly gated test-only exit immediately after the real greeting's sound cleanup, then jumps to the existing production farewell label; it does not duplicate the greeting condition or presentation actions and avoids entering unrelated diplomacy/mission branches.

The rescued integration run executes the real `RP_Rescued` path through O01, conditional C01, conditional O05, the original daughter farewell and `EndTownScene`. The ordinary run executes O06, its message box and `StopTownDialogSounds`, then the production farewell and scene teardown.

Observation stubs are confined to external engine/UI/service boundaries. They capture mansion-audio start/stop, scene begin/end/text, animation calls, sound-handle cleanup, the actual `ShowGovernorBox` consumer and the external `GiveMapPiece` request. The real production `EventLog::AddLogEvent` remains linked and is inspected after the visit. Additional stubs for unrelated alternate-leader, map-routing, delivery/mission, dance, wedding, scene-lighting and generic Tavern message-box services increment an unexpected-call counter; every relevant scenario asserts that the counter remains zero.

Each captured production message-box boundary records its text, coordinates, timeout, screen flash, romance progress, town favor, dance score, lost-city count, game flags and event-log count. The run snapshot also records animation/event order, all speech-handle releases, rescue-event type/payload, map-piece request arguments and scene teardown.

Success and fallback runs are compared for side effects and ordering. The text oracle is representation-aware: a successful Russian non-Pirate-Day operation is checked against the UTF-8 output, while a forced formatter failure is checked against the original legacy formatter output. This avoids comparing UTF-8 and CP1251 bytes as though they were the same representation; all non-text gameplay/presentation snapshots must still match exactly.

Failure injection has six distinct identifiers: O01, C01 first fragment, C01 middle fragment, C01 last fragment, O05 and O06. A forced failure in one owner cannot accidentally trigger another operation's fallback during the same production visit.

Coverage includes:

- O01 exact Russian output, wrapping and its original box boundary.
- C01 exact O02/O03/O04 order for LOSTCITY indices 0 and 3, count 3 below the four-map limit, and count 4 at the limit.
- O05 married/unmarried branch selection on the real rescued path.
- O06 ordinary greeting on the real non-rescued path.
- Full `SpeakToLeader` success/fallback parity for O01, C01 first/middle/last, O05 and O06.
- Exactly-once rescue score, romance, town favor, rescue event, map-piece request, animations, message boxes and sound cleanup.
- Non-Russian and Pirate-Day legacy behaviour on both rescued and ordinary production paths.

The four pre-existing O32/O33 chain tests also run with their original Governor message-box capture route; the new generic test-messagebox routing does not replace that consumer.

The supplementary Python source contract now checks that the runner calls `SpeakToLeader`, that the former manual dispatcher is absent, that failure identifiers are distinct, and that original source text, typed argument ownership and gameplay/presentation ordering remain intact.

## Coordination and scope

Documentation PR #173 was open on the implementation base and changes five existing ledger/audit Markdown files. This task does not edit any of those files or update projected merged-main counts. This implementation record is isolated at this path.

No CompleteGovernorPromotion/C06 or O34/O35 implementation, unrelated Governor production chain, save/P64X format, global String/WideString semantics, gameplay rules, catalogue wording or resources were changed. The only additional support file is the existing shared test fixture `linux/tests/utf8_name_lifecycle_stubs.cpp`, where the Package3E test build keeps its original Governor message-box route ahead of the optional Tavern adapter and supplies the external test-only service boundary.

## Validation evidence

Final integration-fix CI: [run #1074](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52349958715), PR head `06cb893a2f3b2cdc6c73b653c4adef53f621f1da).

| Required check | Result |
|---|---:|
| Python/tool tests | 414 passed |
| Localization tests | 89 passed |
| Russian catalogue validation | Passed |
| Linux/Arch production build | Passed |
| Full native CTest | 246/246 passed |
| Arch package build | Passed |

All new production-path scenarios passed: CTest #220–235. The four existing O32/O33 chain scenarios (#142–145) also passed after preserving the original Governor message-box capture route. The optional Actions artifact-upload step was skipped; no required test, validation, production build, native test or package-build step was skipped.

CI #1074 was run after the B1 integration correction and the fallback-oracle/message-box-routing fixes. Earlier CI runs on the pre-review formatter-only seam are superseded by this run.
