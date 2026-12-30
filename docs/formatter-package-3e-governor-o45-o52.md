# Governor O45–O52 daughter dialogue: typed UTF-8 migration

## Scope and baseline

- Upstream repository: `knightofflamingsword-beep/pirates-archlinux`
- Fork branch: `eric-miller-1977/pirates-archlinux:feat/governor-o45-o52-dance-utf8`
- Implementation baseline: `c9568ddae79097c4c97fe8b5b3691ac368877ffb`
- Scope: Governor daughter invitation and dance-result messages O45–O52 only.

This task does not change translation catalogues, resources, save/P64X data, global formatter APIs, or the dance algorithm. The shared Package 3 ledger is intentionally unchanged.

## Production behavior

The eight original English source literals are owned separately by the O45–O52 formatter helper. The typed formatter path is enabled only for Russian Modern builds outside Pirate Day. Non-Russian locales, Pirate Day, and builds without `PIRATES_MODERN` continue through the original `TextFormatter::SetText` path and `WordWrap`.

Argument order is preserved:

- O45: `BEAUTY`, `PCNAME`, `RANK`.
- O46 and O47: `BEAUTY`.
- O48: the original call continues to pass `BEAUTY` even though O48 has no visible `@BEAUTY` token; the literal replaces the earlier O45/O46/O47 invitation before the single width-48 wrap and choice box.
- O49: no arguments; Apprentice difficulty only.
- O50: `RANK`, `PCNAME`; width 56.
- O51: `BEAUTY`, `RANK`, `PCNAME`; width 40.
- O52: `BEAUTY`; it replaces O51 only when the existing romance condition is greater than `RP_Rescued`.

The invitation selection retains the rank, hat and city-flag gates. The existing ballroom animation, accept/retreat choice, Apprentice lesson placement, dance call, score threshold, gift-level calculation, romance/favor/score updates, gift handoff and repeat-meeting condition remain in their original branches. The formatter callbacks contain only the corresponding legacy text replay; they do not execute gameplay, RNG, animation, audio, message-box, choice, inventory or mission actions.

Each message is wrapped and published at its original boundary. Invitation O45–O48 and lesson O49 retain `WordWrap(48, 0)`; O50 retains `WordWrap(56, 0)`; O51/O52 retain `WordWrap(40, 0)`.

## Production-linked tests

The separate O45–O52 scenarios invoke the real `SpeakToLeader()` entry point through the test seam:

- O45/O46/O47 invitation selection, O48 married-daughter replacement, and the original retreat animation.
- O49 on Apprentice difficulty, with the dance algorithm not entered before the lesson.
- O50 on normal difficulty with a score below `DANCE_PASS_SCORE`.
- The exact `DANCE_PASS_SCORE` boundary, including gift-level and romance/favor/score effects.
- O51 and O52 repeat-meeting selection.
- Non-Russian and Pirate Day legacy paths.
- Independent injected failure for every O45–O52 message, comparing complete legacy text and the observed box, animation, audio-release, romance, favor, dance-score, gift, city-flag, game-flag and event-log effects with the successful UTF-8 path.

The source-contract test separately checks literal ownership, typed argument order, locale gates, callback boundaries, production branch gates and the exact CTest registrations. The new CMake block is placed before the existing O72/O73 registrations; those and the O74 tests remain separate.

## Validation

CI validation is pending for the final PR head. Results will be recorded here after the Python/tool, localization, Russian catalogue, Linux/Arch build, native CTest and Arch package jobs have completed. No CI result is claimed before its associated commit has been tested.
