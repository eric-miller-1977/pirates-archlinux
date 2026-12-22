# Controls lane: the WASD scheme (2026-11-13)

Design: `docs/features/controls.md` (accepted, `docs/features/DECISIONS.md`). Built, not run: the game did not start
yet when this was written.

## What was built (all `#ifdef PIRATES_MODERN`; the numpad scheme is the default and is the original's code path)

1. `dist/KeyMap_WASD.ini`: the second key map, every group of the shipped `keymap_enu.ini` (Battle, Dance, Duel, Fight,
   Menu, Sail, Shell, Sneak), same line names, syntax, comments and encoding (UTF-16LE with BOM, CRLF), plus a [Map]
   group (none is shipped): w a s d scroll (the numpad's 8 4 2 6, i.e. the arrows), e / q zoom in / out (numpad 9 / 7,
   i.e. PgUp / Home), upper case the same. `build/scratch/controls/KeyMap_WASD.txt` is stale (no [Map]); edit the
   UTF-16 file in place with a script that decodes and re-encodes it (`build/scratch/mapopts/addmap.py` did the
   [Map] group). `build/scratch/controls/simkeymap.py <file>` parses a key map the way LoadKeyMapFile does and
   prints every group's bindings and the lines it drops.
2. `input/Input.cpp` LoadKeyMaps: with `g_controlScheme == CTRL_SCHEME_Wasd`, reads `<My Games>\KeyMap_WASD.ini` when
   it exists, else `KeyMap_WASD.ini` beside the exe (GetModuleFileName), in place, never copied (coordinator's
   choice). No file at all: empty maps, so the game plays as with the numpad. `ReloadKeyMaps` deletes both maps and
   loads again; `GetBoundKeyLabel` names a bound key for the hints.
3. `input/Input.cpp` GetInputAxis: in the WASD scheme the four arrow keys (and so the number pad, Num Lock being
   forced off) are read besides the bound letter, after it, in the original's order (right before left, up before
   down). Covers every held read: sailing rudder, landing party walk / turn, ship battle helm, sneak, and
   MoveShip's IsInputActive checks.
4. `platform/WinMain.cpp`: `ControlScheme` (0 numpad, 1 WASD; default 0; other values ignored) in Config.ini's
   `[Modern]` group, read and written in LoadModernOptions / WriteModernOptions; a file without it gets it written.
5. `menu/OptionsMenu.cpp` / `.h`: row `OPT_ControlScheme` in the main list after the sails and flags row, labelled
   "Controls: Numpad" / "Controls: WASD"; a click or Enter toggles, reloads the key maps at once, plays the check
   box click; Config.ini is written when the page closes, as for every other row.
6. Keypad hints, `sailing/SailingLoop.cpp` DrawKeypadKeyLabel (called from DrawKeypad in WASD mode only): every face
   texture (`keypad_nav`, `_landparty`, `_shipbattles`, `_duel`, `_dance`, `_landbattle_a/_b/_c`; the game loads
   the `.tga`, the `.dds` of the same names are an older, unused layout) has the numpad digit painted in each key's
   top left corner. As built (2026-11-13, replacing the outlined label of the same day):
   - **Clean faces**: `dist/pirates64_assets/keypad_<face>_wasd.tga`, the eight faces with the digits and their
     shadows taken out, same size and TGA layout (header and footer copied). Made by `tools/assets/clean_keypad.py`
     (reads `unpacked/`; `--check` writes `build/keypad_clean/*`, `build/keypad_compare_1/2[_highlight].png` and
     `build/keypad_compare_cases.png`, the 6x sheet of every digit-over-icon key; it fails if any pixel outside the
     digits' areas changed). Where a digit sits exactly as the clean template (most faces), everything under it but
     its opaque core is recovered exactly by undoing the "over"; the core and the rest come from mirror-image donors
     (the arrows, hands, hourglass) or a two-layer fill. The per-key icon textures (`keypad_<name>_normal.dds`) are
     an older coin design and the `.dds` faces an older layout: no use as donors.
   - **Loading**: `LoadKeypadFacesWasd` (from LoadGameModels, after the originals) loads each file that exists into
     `g_keypadFacesWasd` (game/GameGlobals.h, by eKeypadMode), by its relative path `pirates64_assets\...`: a path
     with a folder is opened on disk first (AssetStream::Open), relative to the exe's folder (WinMain sets it as the
     current directory). Not under `Assets\`: the original exe in the same folder indexes everything there by file
     name. A missing file is skipped (CreateTgaTexture would read through a NULL image). DrawKeypad draws the clean
     face when `g_controlScheme == CTRL_SCHEME_Wasd` and it is loaded, else the original: the options toggle takes
     effect on the next frame.
   - **Labels**: pictures in the digits' look, centred on each key's digit centre (`s_keypadDigitCentre`, measured on
     the faces). The user rejected flat gold text with a shadow ("reads mustard with a shadow"); the game's gold
     Capt Kidd font is another face and another, paler gold (build/keypad_digits_vs_captkidd.png).
     `tools/assets/keypad_labels.py`: glyphs from Crimson Text SemiBold (artifacts/fonts/crimsontext, URL and hash in
     SOURCE.txt; with Calisto MT Bold the closest of the open fonts fetched and the installed Windows serifs,
     build/keypad_font_overlay.png, build/keypad_label_font_candidates.png), scaled to
     the painted figures' height (17.1 face pixels); colour per pixel from the painted digits' opaque pixels nearest
     in outline slope, depth from the edge and height in the glyph (k nearest neighbours), which carries their bevel
     and highlights; their shadow model baked under it. Test: build/keypad_labels_digits.png (generated 1-9 beside
     the painted ones, 6x, plain and highlighted key). A-Z, 0-9, "Space" (at 50 %), F1-F12 (at 90 %), each at 1, 2
     and 4 times the face pixel size (`dist/pirates64_assets/labels/<name>_<k>x.tga`, 147 files):
     `LoadKeypadFacesWasd` loads those present into `g_keypadLabelPictures`; DrawKeypadLabelPicture draws the
     smallest scale at least the screen's size per face pixel (the HUD's quads are bilinear without mipmaps). No
     picture (file missing, or a key bound to punctuation): gold text in the HUD font as before (size 60, gold
     0xffe0b41c, three black copies at alpha 0x38 for the shadow; "Space" / "F10" shrunk to 14 units, down to 36).
   - Read from the active key map (a user's edits show). Where the scheme leaves a numpad key unbound the label is the
     original's key for the same job; keys with no job in a mode get no label (and on a clean face no digit either).
     `LoadKeypadModels` / `g_keypadModels` needed nothing: loaded, never drawn. The duel's and dance's hints are this
     same DrawKeypad (KPM_Duel, KPM_Dance).
   - **Run folders**: the faces must be in `<run folder>\pirates64_assets\` (like `KeyMap_WASD.ini` beside the exe),
     else the WASD scheme shows the original faces with labels over the digits. `build/run64_keypad` has them.

7. `ui/MapScreen.cpp` ShowMap (added later the same day): on the pause menu's map page the input is
   GetPauseMenuInput's, i.e. GetInput("Menu"), and "Menu" must stay empty. In the WASD scheme the page's input is
   then looked up in the "Map" group as GetInput does (`Map_%03X`), after GetPauseMenuInput's HandleKey has had the
   raw key (it reacts to F1-F12, End and PgDn only, so no letter can switch a tab). Every other page and every other
   "Menu" reader is untouched; the standalone maps already read "Map" (no scrolling there, inPauseMenu false, so the
   group changes nothing). Held keys: the page scrolls one step per key event, so a held letter repeats at the
   keyboard's auto-repeat rate exactly as a held arrow does (each repeat brings V+'W', ignored, and 'w', mapped); no
   GetInputAxis change was needed.

Not changed: SailingRender's "Press keypad '5' to attack ..." text is formatted and then overwritten before anything
draws it (the debug line's SetText follows), so it never shows in either scheme.

## The key table as implemented

| Screen | WASD scheme (lower case; upper case is bound the same unless said) |
|---|---|
| Sail | W full sails, S battle sails, A / D rudder (held), F attack, X spyglass (right click too), Shift+K quick save, Shift+R arrival load, Shift+L quick load; unchanged: Tab, Space, r, t, v, h, P, +/-, F1-F10; numpad 7 / 9 / 1 / 3 / 5 have no letter beyond the original's P, V, F2, F6, F (R ashore) |
| Ship battle | W / S sails, A / D helm (held); unchanged: Space fire, c / g / r shot, q / Q / Enter cycle, / sails, v, h, P |
| Land battle | Q W E / A D / Z S C the eight moves; Shift + those = the numpad's Shift layer (Q next unit, W hold, E view, A grid, D next target, C retreat) and Shift+X centre; Ctrl + those turn; R advance, X centre; unchanged: f fire, Tab, Space hold, g, n, v, h, P |
| Duel | Q chop, A thrust, Z slash, W jump, Space parry, S duck, D taunt; unchanged: h, P |
| Dance | W / A / S / D steps, Q and C turn left, E and Z turn right; unchanged: h, P |
| Sneak | W / S walk, A / D turn (held), Shift runs; unchanged: P |
| Map page | W A S D scroll, E zoom in, Q zoom out; unchanged: arrows, numpad, +/-, mouse edges, F11 / F12 |
| Menus, Shell | nothing bound (name entry reads "Menu") |

## Checked against the code (each screen's GetInput switch, case by case)

- Sail (SailingLoop.cpp main loop), ship battle (ShipBattleCore.cpp, BIN_* cases), land battle (LandBattleLoop.cpp
  switch and the Shift test), duel (Duel.cpp, DUEL_KEY_*), dance (Dance.cpp), sneak (SneakAroundTown.cpp switch,
  SneakSupport.cpp held reads), map (MapScreen.cpp ShowMap): every key each one compares, after the map. No new
  binding lands on a key the screen already uses for something else, except the ones the design moves on purpose
  (sail a / s / S / A, fight a / c / Q, sneak d).
- Every letter key also arrives as a key-down event (0x100 + its virtual key) before its character; no screen
  compares those codes (VK_ codes 0x41-0x5A appear in no switch), and the dance's `default: key = -1` keeps them
  out of its flourish count.
- Land battle Shift layer: the Shift test (`key != 'P' && key != 'W' && key != 'Q' ...`) runs after the map, so
  Shift+W arrives as numpad 8 and is shifted to hold. That is why 'X' (not 'x') is bound to numpad 5.
- Held reads take the last binding in the file for a game key (SetAt replaces), so the Ctrl (KeyN) lines come before
  the plain letters in [Fight].
- `tools/gate/tucheck.py`: Input.cpp, WinMain.cpp, OptionsMenu.cpp, SailingLoop.cpp verdicts identical before and
  after. `tools/modern/scan.py -p x64`: all four compile.

## Not reachable from the WASD letters (still reachable another way)

- Pause menu page back / forward (numpad 1 / 3 there): F11 / F12, End / PgDn or the tabs.
- Message boxes' numpad 5 (= Enter): Enter.
- Land battle: vanilla Shift+q (retreat) is now Shift+C; Shift+Q is the numpad's Shift+7 (next unit).
- Sneak: the 'd' debug key (patrol costs) is gone, as the design said.

## Known caveats

- Caps Lock: in sailing, Caps Lock + r is Shift+R, the arrival load (vanilla: Caps Lock + a / s loaded / saved); in
  land battle, Caps Lock + x fires (X is numpad 5).
- With DebugKeys = 1, Ctrl+A / C / D / E / S in land battle also toggle the debug displays.
- Bindings are characters, so a non-QWERTY layout gets letters, not positions (AZERTY: edit the file to ZQSD).
- The clean faces are edited art: where a digit covered an icon the covered pixels are reconstructed (exactly where
  possible, else from a mirror image or a fill). The user signs the look off (`build/keypad_compare_cases.png`).
- Firaxis shipped an unused IJKL map, `laptop_enu.ini` (lang0.FPK), with the same line names; nothing loads it.

## First run checklist (pirates64.exe)

General
- [ ] Config.ini gets `ControlScheme = 0` in `[Modern]`; the options page shows "Controls: Numpad".
- [ ] Toggle the row in a running game (sailing, Esc, Options): label flips, keys change without leaving the page;
      Config.ini says 1 after closing. Restart: still WASD.
- [ ] With no `KeyMap_WASD.ini` in My Games the game folder's copy is used; with an edited copy in My Games, that one.
- [ ] Numpad scheme: everything as the original (spot check sailing and a duel).

Sailing (WASD)
- [ ] W / S sails, A / D rudder held, arrows and numpad 4 / 6 also steer; Shift+W / Caps Lock W also work.
- [ ] F attack prompt; X spyglass; Shift+K saves "quick", Shift+L loads it, Shift+R loads "arrival"; Shift+S does
      not save, Shift+A does not load.
- [ ] Landing party: W walks, A / D turn, R returns to ship, Space stops.
- [ ] Keypad labels: P W V / A F D / F2 S F6 where the digits were, on faces without digits; ashore R on 5, no
      label (and no digit) on 2. Switch to Numpad in Options: the digits are back at once, no labels.

Ship battle
- [ ] W / S sails, A / D helm held (arrows too), Space fire, c / g / r shots, q / Q cycle, v view.
- [ ] Labels C W V / A Space D / G S R.

Land battle
- [ ] Q W E A D Z S C move the unit the numpad's way; R advance; X centre; f fire; Tab target.
- [ ] Shift held: Q next unit, W hold, E view, A grid, X centre, D next target, C retreat; labels on face C.
- [ ] Ctrl held: the letters turn the unit; labels on face B.

Duel
- [ ] Q chop, A thrust, Z slash, W jump, Space parry, S duck, D taunt; labels Q W - / A Space D / Z S -.

Dance
- [ ] W A S D steps, Q / C turn left, E / Z turn right, flourish timing unchanged; labels Q W E / A - D / Z S C.

Sneak
- [ ] W walks, Shift+W runs, S backs, A / D turn; arrows too; 'd' no longer shows patrol costs.

Menus
- [ ] New captain's name: w a s d type as letters. Pause menu, map page: arrows, +/-, F11 / F12 still work.

Map page (WASD; sailing, F6 or the Map tab)
- [ ] W A S D scroll, held keys keep scrolling at the arrows' rate; E zooms in, Q zooms out; Shift / Caps Lock too.
- [ ] No letter switches tab or closes the page; F11 / F12 and the tabs still do. Clicking a city, then W A S D:
      nothing (the close-up does not scroll, as with the arrows).
- [ ] Leave for the Log or Player page, or rename a ship on the Fleet page: letters type / act as before.
- [ ] Numpad scheme: W A S D do nothing on the map page (vanilla).


## Vim-like keyboard scheme (2026-12-22)

Added as `ControlScheme = 2`, alongside the original NumPad (0) and WASD (1) schemes.

- `dist/KeyMap_Vim.ini` is the language-independent key map. The home row is H/J/K/L (left/down/up/right);
  Y/U/B/N are the diagonals. The `[Menu]` and `[Shell]` groups remain empty.
- The same custom-map loader now selects `KeyMap_WASD.ini` or `KeyMap_Vim.ini`; the user's copy takes precedence,
  otherwise the file beside the executable is read in place. The original `KeyMap.ini` path remains untouched.
- The arrow-key supplement for held reads and the pause-menu Map-page remapper apply to both custom schemes.
- Keypad hints use the existing digit-free faces and resolve labels from the active map. No new face art is needed.
- Conflicts are reassigned: `?` toggles the keypad where `h` did; `m` selects the next land unit; quick load/save
  are Shift+I / Shift+O so Shift+K and Shift+J remain movement-layer keys.

Validation:
- `tests/test_vim_keymap.py` checks the nine contexts, all directional bindings, the moved keypad / next-unit keys,
  quick-save/load keys, empty menu groups and per-context key uniqueness.
- GitHub Actions on the PR checks the Python suite, localization and native Arch build. A live gameplay check is still
  required for the first run; the project does not have a hosted runtime test for these controls.
