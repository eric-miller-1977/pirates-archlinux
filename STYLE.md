# Source style

The written rules for everything under `src/`. They are the as2 project's matching-phase rules
(`D:\vault\as2\STYLE.md`, from "What the source is for" down), adapted to what differs here: the oracle is
behaviour and structure, not bytes, and the starting vocabulary is Adam Milazzo's.

## What the source is for

Plausible, readable C++ that behaves as the original does and that we will patch. Not a transcript of the
decompiler: inventing structure and names is fine where the result is what a programmer would have written.

- A shape that makes cl 13.10 produce the original's instructions is evidence of what was written and stays, even
  when a little odd (two locals for one value, a `goto`, a clamp spelled as `if / else if`).
- Do not "clean-code" working, plausible code, and do not rewrite from scratch what already passes the gate.
  Fixups are targeted edits.
- Not allowed: pointer casts to reach a member, `friend` for one call site, raw offsets (`*(int*)(p + 0x44)`),
  decompiler names (`iVar3`, `param_1`, `DAT_...`, `FUN_...`) and decompiler idioms (`(x + (x >> 0x1f & 3U)) >> 2`
  is `x / 4`).

## Where things go

- `src/<subsystem>/<File>.cpp` and `.h`. The original's 161 source files are not recoverable (LEDGER, Open 10), so
  files follow subsystems: a file holds one class, or one coherent group of functions (the ship table, the mission
  generator, the duel), and is named after it. Subsystem directories are made as their first file lands, not ahead
  of time.
- One class or small family per header, named after it. Each file includes what it uses.
- Every new `.cpp` gets a `<ClCompile>` line in `pirates.vcxproj` and every new `.h` a `<ClInclude>` line, so the
  solution shows the whole tree.
- `checks/units.tsv` says which file each address range of the original goes to. Every unit has a header from the
  start (`tools/plan/headers.py` seeds it from the prototypes on record, marked "Provisional"), so a file calls
  into another unit by including its header, like any other tree. `game/GameTypes.h` and `game/GameGlobals.h` hold
  the shared data structs and globals and are changed by the lead only.
- A placeholder name (`FUN_004600d0`) is allowed in exactly one place: a provisional header, for a function nobody
  has named yet, and in calls to it from other units until its unit is written. It is not a name; it goes away
  when the unit lands.
- **No addresses or offsets in `src/`.** Which original function a symbol is: `checks/claims/<File>.tsv`. Layout facts:
  `static_assert`-style size and offset checks under `checks/layout/`. Evidence and reasoning: `NOTES.md`.

## Done, for a function

A function is done when it has a row in `checks/claims/<File>.tsv` and `tools/gate/tucheck.py` reports it `identical` or
`match`, or it is listed in `checks/known_different.tsv` with a category and a reason. Anything else is open.
`python tools/gate/progress.py` counts. The whole game is done when the `/GL` build of the tree runs and compares
with the original; that comparison does not exist yet.
In addition, `python tools/gate/strict.py <file>` reports no `high` or `medium` row for it, or each one is explained
(compiler freedom, or a row in `checks/strict_findings.tsv`): tucheck does not see strings, floats or argument order.

## Bugs in the original, and changes

A bug is reproduced as the original has it. A fix sits beside it under `PIRATES_BUGFIX`; new behaviour (widescreen,
options, features) goes under `PIRATES_MODERN`. The modern build defines both; the matching build and the gate
never do, so the faithful code is always what they see. Keep syntax and standard-library dependencies outside
`PIRATES_MODERN` compatible with the matching compiler (cl 13.10, C++03): modern-only lambdas, `std::optional`,
`std::string_view` and similar facilities need a faithful matching branch.

```cpp
#ifdef PIRATES_BUGFIX
    // the fix, with the why
#else
    // the original
#endif
```

Keep the conditional as small as the fix allows. Each one gets a dated `NOTES.md` entry with the evidence. Harmless
oddities (dead stores, redundant checks) are not bugs; leave them.

A fix belongs to one of three classes (user, 2026-11-13), which decide how it is written:

1. **Invisible** (a crash, an out-of-bounds read or write, a leak, a wrong `delete`): always on, `PIRATES_BUGFIX`
   as above. Where the original reads memory it does not own, its "behaviour" is that memory's contents, which the
   modern build does not reproduce anyway.
2. **Only what is seen or heard** (a texture, an animation, a message, a sound, a key on a UI page): always on,
   `PIRATES_BUGFIX` as above.
3. **How the game plays** (movement, AI, combat, generation, outcomes, anything that consumes or shifts `rand()`):
   on by default and switchable off, one key per fix in `Config.ini`'s `[Fixes]` group (`<Key> = 0` gives the
   original's behaviour back at that one place). The fix gets an `eGameplayFix` enumerator (`game/GameGlobals.h`)
   and an entry (its key and its options-page label) in `s_fixOptions` (`platform/WinMain.cpp`); the site tests it at run time, under `PIRATES_MODERN`
   because the original has no such option:

```cpp
#ifdef PIRATES_MODERN
    // Gameplay fix: what the original does; what the fix does.
    if (IsFixEnabled(FIX_CrewOverflow)) {
        // the fix
    } else {
        // the original
    }
#else
    // the original
#endif
```

When in doubt whether a fix changes play, it does. A one-expression difference can be a `?:` on
`IsFixEnabled(...)`. Every fix in classes 2 and 3 gets a `changelog.txt` bullet (`/changelog`); class 1 is counted
in one line.

## Formatting

- Attached (Java-style) braces everywhere, 4 spaces, 120 columns, `T* p` / `const T& r`.
- Always braces, also around single-statement `if` / `else` / `for` / `while` bodies.
- Case labels at the level of their `switch`; a case with locals gets its own `{ }` block.
- One blank line between functions; no runs of blank lines.
- Includes: the file's own header first, then the rest sorted, root-relative (`"ships/ShipTable.h"`).

## Comments

- Only the why, an invariant, a unit, a range, an ownership rule, and only when proven. Never what the next line
  does, never a restatement of a name.
- Nothing about the matching (addresses, "the exe does X"): that is `NOTES.md`.
- A guess is not a comment. Adam's comments are his reading of the code: carry one over when the code you
  transcribed agrees with it, not because it was there.

## Names

- The starting vocabulary is the IDA database's: functions `PascalCase`, globals `g_name`, enumerators with their
  enum's prefix (`SF_`, `MS_`). They are one person's inventions, usually good; a name the code contradicts is
  replaced.
- Types: the database's struct names are lower case (`ship`, `mission`); in `src/` types are `PascalCase` (`Ship`,
  `Mission`). A class the image names itself (a Gamebryo RTTI string, a file path such as `FLandscape.cpp`) takes
  that name.
- Members `m_name` in classes with behaviour; plain names in plain data structs. File statics `s_name`, unique
  across the tree (the modern build is a unity build). Locals and parameters `camelCase`.
- **The finished source has no placeholder names (user, 2026-11-13: "proper names, structure and source quality.
  Proper constants, no unknown crap").** No `FUN_xxxxxxxx`, `Unk...`, `g_unk...`, `m_unk...`, `unkNN`,
  `field_NN`, `GF_Unknown14`, `g_struct1`, `kTick`-style database leftovers, no forwarders, no lower-case database
  struct names. Every function, global, field, enumerator and constant has a real name in the one convention above,
  taken from what the code does with it. This is a requirement on the deliverable, not a nicety: a file is not
  finished while it has one. What is NOT wanted is restructuring: functions keep the original's boundaries and
  size (no splitting a long function into pieces for its own sake); the quality is in the names, the types and the
  constants.
- A name that rests on thin evidence (one body, one caller) is still a real name; it is listed in
  `checks/provisional_names.tsv` so a later reader of more code can correct it. Something provably never read
  (written by a constructor and nothing else in the image) is named as that (`m_unused28`): a fact, not a guess.
- Types are right, so casts are rare: a flags field is its flags type and is combined without casts (give the
  enum `operator|` once, do not cast at every use); `-1` sentinels are named enumerators (`MT_None`), not
  `(eMissionType)-1`.
- Name magic numbers. An enum holds every value the game uses for it and is either an enumeration or a set of
  flags, not both in one list. A value that follows from another is written as the expression
  (`sizeof(Ship)`, `SHIP_COUNT - 1`).
- Integer widths are facts: `short` where the member is 16 bits, and so on. Sizes that are addresses or counts of
  memory are `size_t` / pointers, never `int`, so the x64 build widens exactly what should widen.

## Structure

- Helpers, enums and macros where they remove real duplication or name a concept; no splitting into tiny
  functions for its own sake.
- `goto` is fine where it reads better than the alternative.
- The game's functions take arguments in registers in the original because the whole program was optimised
  together. That is the compiler's doing, not the source's: write ordinary signatures.
