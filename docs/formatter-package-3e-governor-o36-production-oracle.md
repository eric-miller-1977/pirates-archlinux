# Governor O36 — independent production test oracle

**Production baseline:** \`ebd8bb9767d6d44934faae91ae3205a4ab5ef91b\`  
**Audit baseline:** \`e5c2cc66c9fa67a8c6df719efb137b207a1d45a5\`  
**Owner:** \`SpeakToLeader()\`, \`src/town/Governor.cpp\`  
**Related implementation:** upstream PR #180, [feat: migrate Governor O36 allegiance pledge to typed UTF-8](https://github.com/knightofflamingsword-beep/pirates-archlinux/pull/180)

This document records the source-backed contract and test-oracle requirements independently of the implementation. It supplements the focused implementation record in \`docs/formatter-package-3e-governor-pledge.md\`.

## 1. Eligibility contract

O36 is entirely inside \`#ifdef PIRATES_MODERN\`, at the \`nearestEnemy:\` label in \`SpeakToLeader()\`. It is evaluated once per visit only when both predicates are true:

\`\`\`cpp
IsFixEnabled(FIX_AllegiancePledge) && CanPledgeAllegiance(stats.nation)
\`\`\`

\`FIX_AllegiancePledge\` is the Modern gameplay fix named \`AllegiancePledge\` in the \`[Fixes]\` config group. Modern configuration initializes gameplay fixes enabled by default, then applies explicit config overrides.

The production \`CanPledgeAllegiance(int nation)\` helper rejects:

1. Any nation below \`NAT_Spanish\` or above \`NAT_Dutch\`.
2. The player's current \`g_player.allegiance\`.
3. A target whose \`RankWith(nation) == R_None\`.
4. Any other crown whose rank is **strictly greater** than the target rank.
5. Any other crown whose favour is **strictly greater** than the target crown's favour.

The comparison loop is inclusive from Spanish through Dutch and skips only the target nation. Both comparisons use \`>\`, not \`>=\`. Therefore **equal rank and equal favour are allowed**.

The typed formatter must not alter this helper, its loop range, or its invocation count. Tests must reach the helper through the real \`SpeakToLeader()\` path rather than use a test-side copy.

### Reachable rank/favour scenarios

A strict higher-rank case is reachable through the full production path. The promotion/estate section precedes \`nearestEnemy:\`, but it can promote the target by one rank and still leave another crown strictly higher.

For example, start with Spanish Captain (\`R_Captain == 2\`), Spanish favour 1, town favour 5, promotion difficulty 1, and English Duke (\`R_Duke == 9\`). The Modern requirement is:

\[
required = (rank + 1)^2 / 2 + promotions = 3^2 / 2 + 2 = 6
\]

The standing is \`1 - 6 + 5 = 0\`. The real visit therefore reaches the promotion operation rather than taking the negative-standing jump; Spanish is promoted to Major, and \`CompleteGovernorPromotion\` performs its own redress. O36 then sees English Duke strictly above Spanish Major and must not show the pledge. The test must distinguish this earlier promotion/redress from any O36 effect.

A greater-favour case is also reachable: Spanish Captain/favour 1, English Major/favour 2, town favour 5, difficulty 1. Spanish is promoted to Major before O36; ranks then tie, but English favour remains strictly greater, so O36 must be suppressed.

### Exact equality boundary

The positive eligibility fixture should set **all four crowns** to the same rank and the same favour, with the player's current allegiance different from the target. For example, all crowns Duke and favour 54, town favour 5, difficulty 1. At Duke:

\[
required = (9 + 1)^2 / 2 + 9 - R\_Duke = 50
\]

The resulting standing is \`54 - 50 + 5 = 9\` if applying the estate-adjusted Duke requirement. To avoid a positive standing and estate side effects, use a Duke fixture with town favor disabled from promotion discount (\`g_bNoGovernorDiscount = true\`) and favor 50; standing becomes 0. Alternatively choose another source-backed fixture and snapshot its pre-O36 effects explicitly. In either case, set every other crown's rank and favour exactly equal to the target, and assert O36 appears. **This exact all-crown equality boundary is not explicitly covered by the current PR #180 fixture as inspected:** its default positive case uses a Duke target but leaves the other crowns at \`R_None\`/zero favour. Add a dedicated tie case so the two strict comparisons are actually exercised at equality.

Do not pass \`NAT_None\` to the full \`SpeakToLeader()\` path: the function uses nation-indexed game arrays before O36. Its lower-bound helper rejection belongs in source-contract coverage. \`NAT_Pirate\` is handled by the earlier leader dispatch and does not enter the colonial Governor path.

## 2. Original message and formatter contract

The exact source literal is:

\`\`\`cpp
"@RANK @PCNAME, your deeds have not gone unnoticed at court. Would you swear your "
"allegiance to the @NATIONALITY crown?\\n I would be honored.\\n Perhaps another time.\\n"
\`\`\`

The argument order is fixed:

| Position | Token | Typed kind | Domain |
|---:|---|---|---|
| 1 | \`RANK\` | \`ListIndex\` | RANK list indexes 0–9; valid O36 ranks are 1–9 |
| 2 | \`PCNAME\` | \`Name\` | \`NameRecord\` with gender/plural metadata |
| 3 | \`NATIONALITY\` | \`ListIndex\` | NATIONALITY list indexes 0–7; O36 crown indexes are 0–3 |

\`PCNAME\` must be converted through \`Utf8FormatName::TryCreate\`; it is not an ordinary UTF-8 string argument. The \`NameRecord\` must have a non-null text pointer, supported gender (\`NG_MALE\`, \`NG_FEMALE\`, or \`NG_NEUTER\`), a plural flag of 0 or 1, and legacy bytes decodable under \`PIRATES_LEGACY_CODEPAGE\`. Preserve the source record's grammatical metadata. The token is \`__MALE\`, but the name bridge still validates and retains the record metadata.

RANK and NATIONALITY must use the existing bounded Governor argument helpers before constructing unsigned \`ListIndex\` arguments. Do not silently cast invalid signed values into large unsigned indexes.

After formatting, the message uses \`WordWrap(48, 0)\`. The unchanged Governor box call is:

\`\`\`cpp
ShowGovernorBox(g_hudWidth / 12, g_hudHeight / 16, MESSAGE_BOX_NO_TIMEOUT)
\`\`\`

### Russian catalogue behavior

At the production baseline, \`localization/ru/strings.tsv\` has no matching O36 source key. The Russian UTF-8 result therefore retains the English source sentence while replacing RANK, PCNAME, and NATIONALITY with the localized typed values. The test oracle must assert the real formatter result; it must not invent a fully translated Russian pledge sentence.

## 3. Presentation and gameplay contract

After the complete text has been formatted and wrapped, O36 performs:

1. \`PlayTownSceneAnimation(GOVERNOR_ANIM_AT_PEACE)\` — animation value 1090.
2. \`g_pendingScreenFlash = s_governorBoxAnchor\` — \`-0.5f\`.
3. Exactly one no-timeout message box at \`(g_hudWidth / 12, g_hudHeight / 16)\`.
4. If the returned choice equals \`PLEDGE_CHOICE_YES == 0\`:
   - \`g_player.allegiance = stats.nation\`
   - \`RedressTownScenePlayer(cityIndex, -1)\`
5. \`StopTownDialogSounds()\`, regardless of the choice.

The audio helper releases \`g_governorSpeech\`, \`g_daughterSpeech\`, and \`g_sceneSpeech\`, in that order. Accept must perform one O36 allegiance write and one O36 redress. Decline must perform neither. The O36 formatting fallback must not replay any of these actions.

For ineligible fixtures that undergo an ordinary promotion before O36, assert the pre-O36 promotion/redress separately. A total redress count of one in such a scenario is not evidence that the pledge was shown or accepted.

## 4. Locale and fallback contract

- Modern Russian, \`!g_bTalkLikeAPirateDay\`: use one typed UTF-8 \`TownUtf8Chain\`, with arguments RANK / PCNAME / NATIONALITY, then wrap at 48 columns and publish.
- Other Modern locales: retain synchronous legacy \`SetText\` and \`WordWrap(48, 0)\`.
- Russian Pirate Day: retain the legacy path so the existing pirate-speech formatting hook remains authoritative.
- Non-Modern builds: O36 and \`CanPledgeAllegiance\` remain absent under the existing Modern compile guard.

A typed formatting error must discard the complete staged value and replay only the original full-message legacy \`SetText\` and wrap. It must not re-evaluate the feature/eligibility gate, show a second box, mutate allegiance, redress, replay animation/flash, or repeat audio cleanup.

A useful injected failure is a mismatched typed kind for RANK (pass \`Number\` instead of \`ListIndex\`) while retaining the original legacy callback arguments. Assert exact complete legacy output at the real Governor box and exactly one fallback diagnostic.

## 5. Production-linked test matrix

The C++ test target must call the actual \`SpeakToLeader()\`. It must not use a test-side \`CanPledgeAllegiance\` implementation or a formatter-only dispatcher as proof of integration.

| Scenario | Expected result |
|---|---|
| Russian accept | Real production path, typed UTF-8 output, one box, allegiance changes, one O36 redress |
| Russian decline | Same eligibility/text/presentation; allegiance and O36 redress unchanged |
| Non-Russian | Exact synchronous legacy text and wrap; no fallback diagnostic |
| Russian Pirate Day | Exact synchronous legacy text and wrap; no fallback diagnostic |
| Fix disabled | No O36 formatter, wrap, box, peace animation, or allegiance change |
| Existing allegiance | Target crown is rejected |
| \`R_None\` target | No O36 prompt after the real preceding Governor logic reaches \`nearestEnemy:\` |
| Other crown rank strictly higher | Real preceding promotion may still happen; O36 is then rejected |
| Other crown favour strictly higher | Real preceding promotion may still happen; O36 is then rejected |
| Exact rank/favour tie | All four crowns have identical rank and favour; O36 is allowed |
| Typed formatting failure | Exact whole-message legacy fallback; no repeated gameplay/presentation/audio side effects |

The existing upstream implementation PR #180 registers production-linked scenarios under these names:

- \`g3e_o36_russian_accept\`
- \`g3e_o36_russian_decline\`
- \`g3e_o36_non_russian_legacy\`
- \`g3e_o36_pirate_day_legacy\`
- \`g3e_o36_feature_disabled\`
- \`g3e_o36_current_allegiance_ineligible\`
- \`g3e_o36_no_rank_ineligible\`
- \`g3e_o36_higher_rank_ineligible\`
- \`g3e_o36_higher_favor_ineligible\`
- \`g3e_o36_whole_message_fallback\`

The independent equality-boundary scenario described above should be added to that matrix.

### Required observations

For eligible paths, capture the pledge box text, coordinates, timeout, flash, choice, allegiance before/after, redress arguments/count, peace-animation count, and the three dialog-sound releases in source order. The fallback run must match the successful run's scene/gameplay/presentation snapshot except for the formatter diagnostic and the expected legacy bytes.

For ineligible paths, distinguish the O36 counters from earlier Governor behavior. In particular, ordinary promotion may change rank/favour and call redress before the pledge condition is evaluated.

## 6. Verification record

This document is an independent source-backed test oracle, not a claim that the CI has passed. The focused runtime tests belong to upstream PR #180. CI and merge status must be checked on that PR's final head; no local build result is asserted here.

Suggested Linux/Arch focused command after the implementation branch is available in the checkout:

\`\`\`sh
ctest --test-dir build/linux -R 'game\\.formatter_package_3e\\.governor\\.g3e_o36_' --output-on-failure --timeout 60
\`\`\`

The accepted audit baseline remains immutable. Update this oracle if the eligibility logic, message source, typed argument domains, presentation order, or fallback ownership changes.
