# Governor O36 — allegiance pledge production contract

**Implementation baseline:** \`ebd8bb9767d6d44934faae91ae3205a4ab5ef91b\`  
**Audit baseline:** \`e5c2cc66c9fa67a8c6df719efb137b207a1d45a5\`  
**Owner:** \`SpeakToLeader()\`, \`src/town/Governor.cpp\`  
**Scope:** O36 only.

## Eligibility contract

O36 is compiled only under \`PIRATES_MODERN\`. The branch is entered once per ordinary colonial Governor visit, at \`nearestEnemy:\`, only when both \`IsFixEnabled(FIX_AllegiancePledge)\` and \`CanPledgeAllegiance(stats.nation)\` are true.

The Modern \`AllegiancePledge\` gameplay fix is in the \`[Fixes]\` config group. The Modern configuration loader turns fixes on by default and then reads per-fix overrides.

\`CanPledgeAllegiance\` rejects a nation outside \`NAT_Spanish..NAT_Dutch\`, the player's current allegiance, and a crown whose \`RankWith(nation)\` is \`R_None\`. It visits every other crown in that inclusive range and rejects if any has a strictly higher rank or strictly greater favour. Both comparisons use \`>\`, not \`>=\`: equal rank and equal favour are allowed. The loop includes Dutch, the upper boundary.

The production equality fixture uses Duke with all four crowns and equal national favour 54. Town favour is 5, promotion difficulty is 1, and the player's allegiance initially differs from the Governor's crown. The Modern standing formula yields \`54 - (50 + 9) + 5 = 0\`, so the visit reaches O36 without further promotion or estate mutation. The fixture sets \`CF_DaughterCameThisVisit\`, has no port and no enemy port, preventing unrelated daughter/map branches.

### Strict rank comparison limitation

A strictly higher competing rank is source-contract coverage rather than a claimed O36 runtime scenario. In the real \`SpeakToLeader\` path, a player below Duke either takes the negative-standing jump past \`nearestEnemy\` or is promoted before reaching it. By the time the pledge can be offered, the target crown has therefore reached Duke or the pledge block was bypassed. The source-contract test locks \`RankWith(other) > RankWith(nation)\` and the inclusive four-crown loop; it does not pretend a lower-rank target can reach O36 through production flow.

A production ineligible \`R_None\` scenario is reachable: use negative favour, town favour leaving standing nonpositive, an active war so the fencing shortcut is not taken, and insufficient gold for the pardon/Letter of Marque offer. The real path then reaches \`nearestEnemy\` while the target rank remains \`R_None\`.

## Original message and formatter contract

The source literal is:

\`\`\`cpp
"@RANK @PCNAME, your deeds have not gone unnoticed at court. Would you swear your "
"allegiance to the @NATIONALITY crown?\\n I would be honored.\\n Perhaps another time.\\n"
\`\`\`

Argument order is fixed:

| Position | Token | Typed kind | Domain |
|---:|---|---|---|
| 1 | \`RANK\` | \`ListIndex\` | RANK list, 0–9; O36 eligible ranks are 1–9 |
| 2 | \`PCNAME\` | \`Name\` | \`NameRecord\`, metadata retained |
| 3 | \`NATIONALITY\` | \`ListIndex\` | NATIONALITY list, 0–7; O36 crowns are 0–3 |

\`PCNAME\` must be built with \`TownUtf8Chain::Argument::Name(g_playerName)\`, which delegates to \`Utf8FormatName::TryCreate\`. The record must have a non-null text pointer, supported gender (\`NG_MALE\`, \`NG_FEMALE\`, or \`NG_NEUTER\`), plural flag 0/1, and bytes decodable under \`PIRATES_LEGACY_CODEPAGE\`. Gender and plural metadata must not be discarded. RANK and NATIONALITY must use the existing bounded helpers before conversion to unsigned \`ListIndex\`.

The text is wrapped at \`WordWrap(48, 0)\`. The real Governor message box remains \`ShowGovernorBox(g_hudWidth / 12, g_hudHeight / 16, MESSAGE_BOX_NO_TIMEOUT)\`.

## Presentation and gameplay contract

The O36 branch performs, in order:

1. Format and wrap the complete pledge.
2. Play \`GOVERNOR_ANIM_AT_PEACE\` (animation 1090).
3. Set \`g_pendingScreenFlash = s_governorBoxAnchor\` (−0.5f).
4. Show exactly one no-timeout Governor box.
5. If and only if choice equals \`PLEDGE_CHOICE_YES == 0\`, set \`g_player.allegiance = stats.nation\` and call \`RedressTownScenePlayer(cityIndex, -1)\` once.
6. Call \`StopTownDialogSounds()\` regardless of choice.

The sound cleanup releases \`g_governorSpeech\`, \`g_daughterSpeech\`, and \`g_sceneSpeech\`, in that order. Decline must not mutate allegiance or call redress. Accept must not grant a promotion, change favour, or grant an estate as a direct consequence of O36.

## Locale and fallback rules

- Modern Russian, \`!g_bTalkLikeAPirateDay\`: stage one typed UTF-8 O36 chain; wrap staged text at 48 columns and publish it.
- Other Modern locales: preserve original \`SetText\` then \`WordWrap(48, 0)\`.
- Russian Pirate Day: preserve the legacy path so the existing formatter hook remains authoritative.
- Non-Modern builds: O36 and \`CanPledgeAllegiance\` remain absent under the existing Modern compile guard.

A typed formatting error discards the entire staged message and replays only the original O36 \`SetText\` callback plus \`WordWrap(48, 0)\`. It must not repeat eligibility evaluation, animation, flash, box display, choice handling, allegiance mutation, redress, or sound cleanup. The failure test deliberately mismatches the RANK token kind to force whole-message fallback.

**Catalogue note:** the baseline Russian \`strings.tsv\` contains no matching O36 translation key. The Russian UTF-8 result therefore retains the English source sentence while replacing RANK, PCNAME and NATIONALITY with the real UTF-8 token/name values. Tests assert this actual baseline behavior; they do not invent a Russian translation.

## Production-linked test matrix

All runtime scenarios call \`GovernorTestRunSpeakToLeaderPledge\`, a test wrapper that invokes the real \`SpeakToLeader(cityIndex)\`. It does not duplicate \`CanPledgeAllegiance\` and does not use a formatter-only dispatcher. Real \`Governor.cpp\`, \`TextFormat.cpp\`, \`StringTable.cpp\`, \`Utf8FormatName.cpp\`, and \`TextWrap.cpp\` remain linked. Only the message-box consumer, scene/audio services, and redress boundary are stubbed.

| CTest scenario | Coverage |
|---|---|
| \`pledge_russian_accept\` | Equal Duke rank/favour, Russian UTF-8 output, choice 0, one allegiance mutation and redress |
| \`pledge_russian_decline\` | Same eligibility and text, nonzero choice, no allegiance/redress mutation |
| \`pledge_non_russian_legacy\` | Exact legacy output for English |
| \`pledge_pirate_day_legacy\` | Exact legacy output for Russian Pirate Day |
| \`pledge_atomic_fallback\` | Injected typed failure, exact legacy text, one diagnostic, unchanged exactly-once side effects |
| \`pledge_ineligible_conditions\` | Fix disabled, current allegiance, other crown favour strictly greater, Dutch upper-bound equality |
| \`pledge_no_rank_and_out_of_range\` | Real \`R_None\` no-prompt path and Pirate/non-crown early dispatch |
| \`o36_source_contract\` | Strict rank/favour comparisons, inclusive crown loop, Modern guard, exact typed argument order and wrap |

The O36-active observation seam exists only while the real O36 presentation/action/cleanup block executes. It records animation, pledge box, redress and each individual speech-handle release in order. The choice seam changes only the result returned by the headless pledge-box consumer. The fault seam changes only a staged typed argument; the legacy callback retains the original source and argument order.

### State snapshot assertions

Accept: allegiance becomes the target crown; exactly one redress call receives \`(cityIndex, -1)\`; O36 events are animation → box → redress → three ordered sound releases.

Decline: allegiance remains unchanged; no redress call; O36 events are animation → box → three ordered sound releases.

Both: exactly one O36 box at source coordinates/timeout, flash −0.5f at box entry, unchanged rank/favour/estate, and no formatting diagnostic on a valid locale path. Fallback: the box receives the exact legacy message, one diagnostic is emitted, and all presentation/gameplay snapshots match the successful formatter path.

The fixture fixes all four crown ranks/favours at the equality boundary and uses no harbour/enemy port or daughter re-entry. This keeps integration assertions attributable to O36 without bypassing the actual Governor visit.

## Required verification

\`\`\`sh
ctest --test-dir build -R 'game\\.formatter_package_3e\\.governor\\.(pledge_|o36_source_contract)' --output-on-failure
\`\`\`

Update this document whenever eligibility, argument domains, presentation order, locale routing, or fallback ownership changes.
