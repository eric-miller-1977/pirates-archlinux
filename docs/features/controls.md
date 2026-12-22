# A WASD (numpadless) control scheme, toggleable

Status: implemented 2026-11-13, map scroll / zoom added the same day, not yet run (`checks/lanes/controls.md` has
what is verified, the deviations from this proposal and the first-run checklist). The key facts were read from `src/` (an input sweep over every screen;
file:line below).

## What the original does

- **One input path.**
  - `GetRawInput` returns a typed character, 0x100 + a virtual key (V+), 0x200 + a click-region id, or 0x80 + a gamepad
    channel. A letter key yields two events: V+'A' on WM_KEYDOWN, then 'a' on WM_CHAR. Numpad keys yield only V+.
  - `GetInput(type)` (`input/Input.h`) maps the event through KeyMap.ini's `[type]` section (`g_inputMap1`). The lookup
    is exact and case-sensitive. A binding *moves* a key: unbound keys pass through, so the numpad stays live under any
    map.
  - Held reads (`GetInputAxis`) look up the bound key of the four arrows only (`g_inputMap2`, one key each).
- **The numpad is the arrow block.** The game forces Num Lock off (`input/Input.cpp` FilterInputMessage, SetNumLock), so
  Num8/2/4/6 arrive as VK_UP/DOWN/LEFT/RIGHT and Num7/9/1/3 as Home/PgUp/End/PgDn (`s_numpadKeys`, Input.cpp:81). **The
  arrow keys and Home/End/PgUp/PgDn already work as the numpad today.** Only Num5 (VK_CLEAR) has no other key. A
  tenkeyless keyboard can play vanilla; a laptop cannot comfortably (Home/End sit behind Fn).
- **KeyMap.ini**: copied from the language's `KeyMap<lang>.ini` into the user folder on first run (`LoadKeyMaps`). The
  shipped sections are Battle, Dance, Duel, Fight, Menu (empty), Sail, Shell (empty) and Sneak. `Run_Shift = Shift` does
  not parse, so the line is dropped. "Shell" is never passed by any caller. "Map" is passed (`ui/MapScreen.cpp` 1333) but
  no section is shipped.

**Keys per screen** (numpad uses; Vn = the numpad key; the sites are the `GetInput` switches):

| Screen (type) | Numpad today | Letters / other |
|---|---|---|
| Sailing ("Sail", SailingLoop.cpp 575-838) | 8 full sails, 2 battle sails, 4/6 rudder **held** (MoveShip.cpp:167), 7 pause, 9 close view, 1 Fleet page, 3 Map page, 5 return to ship (ashore) / attack (at sea) | Tab next flagship, Space bombard the nearest town, a attack, r return, s toggles GF_Unknown15 (also right click), t treasure maps, v view, h keypad, +/- zoom, Shift+A arrival load, Shift+L quick load, Shift+S quick save, F1-F10 pause pages |
| Ship battle ("Battle", ShipBattleCore.cpp 1478-1617) | 8/2 sails, 4/6 helm **held** (BattleCannon.cpp:95), 5 fire, 7 chain, 1 grape, 3 round, 9 chase view | Space fire, c/g/r shot, q/Q/Enter shot cycle, / sails, v, h |
| Land battle ("Fight", LandBattleLoop.cpp 196-335) | all eight directions move; Shift + numpad is a second layer (hold, retreat, centre, grid, next unit, view, target); Ctrl + direction turns (LandBattleScene.cpp:70) | f fire, Tab target, Space hold, a advance, c centre, g grid, n next, v view, Shift+Q retreat |
| Duel ("Duel", Duel.cpp 1651-1718) | 7 chop (high), 4 thrust (mid), 1 slash (low), 8 jump, 5 parry, 2 duck, 6 taunt; 9 and 3 unused | h keypad, P pause |
| Dance ("Dance", Dance.cpp 1147-1166) | 8/2/4/6 steps; 7 and 3 turn left, 9 and 1 turn right; 5 unused | |
| Sneak ("Sneak", SneakSupport.cpp 401-506) | 8/2 walk, 4/6 turn, all **held** | Shift run (hardwired, :404); 'd' is a leftover debug key (SneakAroundTown.cpp:113) |
| Map ("Map") | 9 zoom in, 7 zoom out, arrows scroll | +/- zoom |
| Menus, pages, town ("Menu") | 8/2 or arrows move, 5 = Enter in message boxes, 1/3 page back / forward | letters jump to an option; **name entry reads "Menu"**, so nothing may be bound there |

**Reads that bypass KeyMap**: only modifier state, read through GetAsyncKeyState:
- Shift: the land-battle layer, sneak run, the pedia history;
- Ctrl: the land-battle turn and its right-click hint;
- and `GetRawInput(NULL)` skip loops, which take Esc, Space, Enter or a click.

No screen reads a numpad key directly. **PEMF's "raw sailing key table" does not exist in our source**: those cases
switch on `GetInput("Sail")`. Space bombards a town; it does not dock (PEMF's KeyMap_WASD.ini:18-26 is wrong on both
counts).

**The nine gamepad maps** (`input/Input.cpp` 343-704), Firaxis's own numpadless design:
- **Sail**: the left stick steers (axis); d-pad up/down are sails; A bombards; X attacks; Y next flagship (r ashore);
  B / Black / White are pages; the right stick moves the cursor; the triggers zoom.
- **Battle**: A fires, B/X cycle the shot, Y the sails, the stick is the helm.
- **Fight**: **A + the stick's octant** gives one of the eight directions; X fires, Y holds.
- **Duel**: **A / B / X are the numpad's three columns** (attack, defence, taunt) and stick up/down picks the row (high,
  mid, low).
- **Dance**: the face buttons are the four steps; the triggers turn.
- **Sneak**: the stick walks, a trigger runs.
- **Menu / Map / Shell**: the d-pad and stick are arrows, A is Enter, B is Esc, the triggers page.

**Prior projects**:
- PEMF `content/PEMF/KeyMap_WASD.ini`: w/s/a/d for sails and helm (36-39, 91-94), Dance wasd + q/e (46-51), Duel
  q chop / a thrust / e slash / w jump / s duck / d taunt / Space parry (57-63), Fight wasd with the diagonals left on the
  numpad (69-76), attack on f (90), quick load / save on F9 / F5 (95-96).
  - F5 and F9 open pause pages in sailing (PauseMenu.cpp 538, 550), and 'S' still saves: the map moves keys, it does not
    remove them.
- Unbound `launcher/Controls.cs:94-109`: a per-section preset, W/S/A/D, Q/E for the up-diagonals and circles, Z/C for the
  down-diagonals, attack on Space (which takes Space off bombard), F5/F9, and the duel left to the user (:95).

## Proposal

**The rule:**
- W/A/S/D are the numpad's 8/4/2/6 everywhere.
- Q/E/Z/C are its corners 7/9/1/3 on the screens where the corners are moves (land battle, duel, dance). Elsewhere the
  corners already have vanilla letters, which are kept.
- Num5 gets a key only in the duel (Space = parry); everywhere else it has a vanilla letter.
- Letters the scheme takes over are moved to free letters.
- Uppercase letters and Ctrl+letter are bound too. Shift+W is then the numpad's Shift+8, so the land-battle Shift and Ctrl
  layers work, and Shift+S / Shift+A in sailing cannot quick-save or load the arrival save by accident.
- The arrows keep working as the numpad.

| Screen | Action (numpad today) | WASD scheme |
|---|---|---|
| Sail | full / battle sails (8/2) | W / S |
| Sail | rudder (4/6, held) | A / D |
| Sail | attack (a, 5) | **F** |
| Sail | GF_Unknown15 toggle (s) | **X** (right click unchanged) |
| Sail | quick save (Shift+S) / arrival load (Shift+A) | **Shift+K** / **Shift+R** (quick load stays Shift+L) |
| Sail | everything else | unchanged (Tab, Space, r, t, v, h, P, +/-, F1-F10) |
| Battle | sails (8/2), helm (4/6, held) | W / S, A / D |
| Battle | fire, shots, view | unchanged: Space, c/g/r, q/Q, v |
| Fight | move (8 4 6 2 7 9 1 3) | W A D S Q E Z C |
| Fight | Shift layer, Ctrl turn | Shift / Ctrl + those letters (bound in every case) |
| Fight | advance (a), centre camera (c) | **R**, **X** |
| Duel | chop / thrust / slash (7/4/1) | Q / A / Z: the attack column |
| Duel | jump / parry / duck (8/5/2) | W / **Space** / S |
| Duel | taunt (6) | D |
| Dance | steps (8/4/6/2) | W / A / D / S |
| Dance | turn left (7, 3), turn right (9, 1) | Q and C, E and Z |
| Sneak | walk / back / turn (held) | W / S / A / D (the 'd' debug key goes with it) |
| Map | scroll (arrows), zoom in / out (9/7) | W A S D, **E** / **Q** (a `[Map]` group; the map page applies it itself, see below) |
| Menus | | no bindings (arrows; name entry must stay typable) |

I considered and rejected two alternatives:
- The QWE/ASD/ZXC grid (S = Num5) is geometrically exact, but it breaks "S = back" on four screens.
- Firaxis's duel scheme (column button plus height direction) is a chord, slower on a keyboard than one key per move.

**Mechanism: a second map file and almost no game-code change.** The scheme is the shipped map's line names with new
values: no screen needs its input code changed, because nothing reads the numpad directly. It needs:
1. `input/Input.cpp` LoadKeyMaps: read `KeyMap_WASD.ini` instead of `KeyMap.ini` when the scheme is on. As built: the
   user folder's (My Games) copy when there is one, else the release's copy beside the exe, read in place and never
   copied (a user who wants to edit it copies it to My Games).
2. `input/Input.cpp` GetInputAxis: also accept the unbound arrow and numpad key besides the bound one. Today a bound
   letter *replaces* the numpad for held steering; with this, arrows and numpad keep working in both schemes.
3. `platform/WinMain.cpp` LoadConfigFile / WriteConfigFile: `ControlScheme = 0` (numpad, the default) or `1` (WASD).
4. `menu/OptionsMenu.cpp`: a "Controls: Numpad / WASD" row that reloads the maps (delete `g_inputMap1/2`, then
   LoadKeyMaps).
5. The keypad hint (`sailing/SailingLoop.cpp` kKeypad, used by sail, battle, duel, dance and land battle).
   - It draws a face picture per mode and two lines of action text per key (`@NAVKEYHELP`… from text.ini). It draws no
     key names, and `g_keypadModels` is loaded but never drawn.
   - In WASD mode, each key also gets its bound letter, taken from `g_inputMap2` so a user's edits show. The hint stays a
     3×3 picture, and the letters fill it as Q W E / A ␣ D / Z S C.
   - The face textures (`keypad_nav.tga` and the seven others) **do** have the digit painted in each key's top left
     corner. As built (2026-11-13, the user: "ship an alternate set of 'clean' buttons"): the release ships the eight
     faces with the digits taken out (`pirates64_assets\keypad_*_wasd.tga`, made by `tools/assets/clean_keypad.py`
     from the player's own files' art), drawn in the WASD scheme instead of the originals; the bound key is drawn
     where the digit was as a picture in the digits' own look (`pirates64_assets\labels\`, made by
     `tools/assets/keypad_labels.py`: Crimson Text SemiBold glyphs in the gold and bevel learned from the
     painted digits, with their shadow; `sailing/SailingLoop.cpp` DrawKeypadKeyLabel). The user had rejected flat
     text: "first [the original digits] reads gold (3d letters, shiny) second [ours] reads mustard with a shadow".
     "Space" and the F keys are set smaller. A face whose file is missing falls back to the original, a label with no
     picture to gold text in the HUD font. Where the scheme leaves a numpad key unbound, the
     label is the original's letter or F key for the same job (sail 7 P, 9 V, 5 F, 1 F2, 3 F6; battle 7 C, 9 V,
     5 Space, 1 G, 3 R).

6. The map (added 2026-11-13): the map scrolls and zooms only as a pause-menu page, whose input is
   `GetPauseMenuInput`, i.e. the "Menu" bindings, which must stay empty. So `ui/MapScreen.cpp` ShowMap, in the
   WASD scheme only, passes the page's input through `KeyMap_WASD.ini`'s `[Map]` group itself, after the pause
   menu has had the key (its page keys are F1-F12, End and PgDn only). Leaving the page leaves the "Menu" reading
   untouched. The standalone maps (routes, tavern news) read "Map" directly and do not scroll, so the group does
   nothing there.

That is 6 places, all under `PIRATES_MODERN`. Gamepads are unaffected.

## Default and switch

The default is the numpad (vanilla). `ControlScheme` in Config.ini, plus the options row. The WASD file is plain
KeyMap.ini syntax, so anything in it can be rebound.

## What dismisses what (added 2026-11-13)

The user: "Enter should close appropriate dialogs yes." The whole inventory, per screen, is
`checks/dismiss_keys.tsv`.

- **Message boxes** (every dialogue, news, promotions, SNAP pictures, divide the plunder): Enter, Space or numpad 5
  accept; Escape cancels. The map pages also close on Enter / Space / Escape, the cutscenes skip on Escape / Space /
  Enter / a click, and a few pictures take any key. Unchanged.
- **The rule**: a screen whose only action is to leave it also takes the message boxes' keys (Enter, numpad Enter,
  Space, numpad 5, the gamepad's A), besides its own (Escape, its Exit / Continue button, the pause menu's tabs).
  Screens where Enter already does something (fleet page, pedia, options, files, menus, name entry, the tavern's
  choice of person, the merchant, the shipwright, land battle placement) are not changed.
- **Changed** (`PIRATES_MODERN`): the villain summary, a treasure map piece received, the pause menu's status, log,
  player, treasure maps and top ten pages, the Hall of Champions, the retirement screen.
- **Mechanism**: `DismissKeys` (`input/Input.h`), one object per showing; each site maps an accepted key to its
  own Escape right after its input read, so the rest of the screen's code runs as the original's. Only a fresh press
  counts: not an auto-repeat (WM_KEYDOWN's previous-state bit), and not a key pressed before the screen's first frame.
  An Enter held down from the box before, or pressed while the screen was still loading, cannot close it unseen.
  (The message boxes do not do that
  themselves: they throw away what is queued when they open, but a held Enter's auto-repeat goes through one box
  after another, in the original too.)
- **Both control schemes**: the set is the same. The WASD map's `[Menu]` group is empty, so Enter and Space are
  Enter and Space, and the number pad (numpad 5) stays live in either scheme.

## Open questions

Answered 2026-11-13: (1) Shift+K / Shift+R accepted (DECISIONS.md); (2) yes, digits are painted in (see 5 above);
(3) a new row, "Controls: Numpad / WASD", in the main options list after the sails and flags row. `ControlScheme`
is in Config.ini's `[Modern]` group.

1. The two moved sailing saves (Shift+K quick save, Shift+R arrival load): fine, or would you rather have F-keys? F1-F10
   are all pause pages in sailing, so it would have to be F11/F12.
2. Do the keypad face textures carry digits? That needs a look at the art; it is your lane.
3. The options row: the page has unused console rows 22..27 (OptionsMenu). Reuse one, or add a row to the layout?


## Vim-like keyboard scheme (ControlScheme = 2)

The third option in the settings cycles **Numpad → WASD → Vim**. The Vim scheme uses the same key-map
parser and game actions as the existing WASD scheme; it does not change the original NumPad map or gamepad maps.

The movement cluster is arranged around the home row:

```text
      Y  K  U
      H     L
      B  J  N
```

- **H / J / K / L** map to left / down / up / right (Num4 / Num2 / Num8 / Num6).
- **Y / U / B / N** map to the four diagonals (Num7 / Num9 / Num1 / Num3).
- In land battles, Shift plus the same movement keys keeps the original secondary command layer; Ctrl plus them
  keeps directional facing. Space still holds a unit.
- In duels, Y / H / B are the high / middle / low attacks, K jumps, Space parries, J ducks and L taunts.
- In dances, H / J / K / L are the four steps; Y / U / B / N are the four turning steps.
- On the map page, H / J / K / L scroll and Q / E zoom out / in.
- At sea, K / J set full / battle sails and H / L steer. F attacks; X opens the spyglass. Shift+I quick-loads,
  Shift+O quick-saves, and Shift+R loads the arrival save.
- **?** opens the on-screen keypad in scenes where H did so before; H is now the left-direction key. In land battles,
  **M** replaces N for the separate "next unit" command, because N is now down-right movement.
- The pause-menu/name-entry maps remain empty, so letters can still be typed. The arrow keys and physical number pad
  remain usable in all custom schemes. The digit-free keypad faces and their dynamic labels are reused; the labels
  read the active key map, so Vim keys appear on the existing keypad hints.

As with WASD, the map binds typed characters rather than physical key positions. On a non-QWERTY layout, edit
`KeyMap_Vim.ini` in the user's game folder to match the letters produced by that layout. Physical scancode-based
bindings are a separate future improvement.
