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

## Production-linked gameplay test coverage

The runtime test seam no longer duplicates any production branch or calls the formatter helpers directly. It installs only a failure code and output-observation flag, then calls the real SpeakToLeader(cityIndex).

The rescued-daughter scenarios execute the production RP_Rescued path through O01, conditional C01, conditional O05, the real farewell branch and EndTownScene. The ordinary scenario executes the real O06 greeting and sound cleanup, then takes a narrowly gated test-only goto to the same production farewell path; this avoids running unrelated diplomacy, mission and daughter state machines after O06.

The harness uses narrow observation stubs only at external engine/UI/service boundaries: mansion audio start/stop, scene begin/end/text, message-box consumer, sound handles, animation consumer and the external GiveMapPiece request. EventLog::AddLogEvent remains the real production implementation.

The production-linked scenarios capture at every ShowGovernorBox boundary: text, coordinates, timeout, flash, romance progress, town favor, dance score, lost-city count, GF_InTownScene/GF_Married and event-log count. They also capture animation order, all three sound releases per StopTownDialogSounds, the actual rescued-daughter event payload, GiveMapPiece arguments and scene teardown.

Coverage includes:

- O01 exact Russian output and box boundary.
- C01 exact O02/O03/O04 ordering for list indices 0 and 3, count 3 below the four-map limit, and count 4 at the limit.
- O05 married/unmarried selection on the real rescued branch.
- O06 ordinary greeting on the real non-rescued branch.
- Whole-visit success/fallback comparisons for O01, C01 first/middle/last, O05 and O06. Every box, animation, sound release, rescue event, map-piece request, state mutation and scene action must match between success and fallback.
- Non-Russian and Pirate-Day legacy behavior on both rescued and ordinary production branches.
- Exactly-once score, romance, town favor, event log, map-piece request, animations, message boxes and sound cleanup.

The supplementary Python source contract protects exact source fragments, typed argument ownership, separate failure identifiers, the production-path runner and original branch/side-effect ordering.

## Coordination and scope

Documentation PR #173 was open on the implementation base and changes five existing ledger/audit Markdown files. This task does not edit any of those files or update projected merged-main counts. This implementation record is isolated at this path.

No CompleteGovernorPromotion/C06 or O34/O35 implementation, unrelated Governor chain, CMake infrastructure outside the existing native test target, save/P64X format, global String/WideString semantics, gameplay rules, catalogue wording or resources were changed.

## Validation evidence

The earlier CI run tested the pre-review formatter-only seam and does not validate this integration-test correction. Final PR-head CI results will be recorded after the full production-path scenarios and required validation complete. Any skipped Actions steps will be reported as skipped, not passed.
