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

All animations, message-box calls, sound cleanup, score/favor/romance changes, event logging, map-piece rewards and screen flashes remain outside formatter callbacks at their original locations in SpeakToLeader.

## Production-linked test coverage

The existing formatter_package_3e_governor_check target compiles the real Governor.cpp, TextFormatter, StringTable, Utf8FormatName, TownUtf8Chain and WordWrap, using the real Russian text.ini and strings.tsv. The test seam captures the text at ShowGovernorBox, the production message consumer.

Focused CTest scenarios cover:

- O01 exact Russian output and wrapping; O06 ordinary greeting.
- C01 exact O02/O03/O04 Russian ordering, index 0 and index 3, count 3 immediately below the four-map limit, and count 4 at the limit.
- O05 married/unmarried selection.
- Whole-message fallback for O01, O05 and O06, and C01 failure at its first, middle and last fragment.
- Non-Russian and Pirate-Day legacy paths for all four message owners.
- No duplicated score, romance, favor, event-log, animation, sound-cleanup, flash or message-box effects from formatter failure.

The Python source contract supplements production-linked runtime scenarios. It verifies exact source fragments, typed argument ownership, locale gates and the original branch/side-effect ordering.

## Coordination and scope

Documentation PR #173 was open on the implementation base and changes five existing ledger/audit Markdown files. This task does not edit any of those files or update projected merged-main counts. This implementation record is isolated at this path.

No CompleteGovernorPromotion/C06 or O34/O35 implementation, unrelated Governor chain, CMake infrastructure outside the existing native test target, save/P64X format, global String/WideString semantics, gameplay rules, catalogue wording or resources were changed.

## Validation evidence

Implementation CI: [run #1064](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52340351774), head `aec1d03657efb692f943680f71e8b6bd8952234b`.

| Required check | Result |
|---|---:|
| Python/tool tests | 414 passed |
| Localization tests | 89 passed |
| Russian catalogue validation | Passed |
| Linux/Arch production build | Passed |
| Full native CTest | 246/246 passed |
| Arch package build | Passed |

All 15 new production-linked O01–O06 runtime scenarios and the supplementary source-contract CTest passed (CTest cases 220–235 of 246). The optional Actions artifact-upload step was skipped; no required test, validation, build or packaging step was skipped.
