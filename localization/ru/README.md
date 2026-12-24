# Russian localization

This directory contains the Russian loose-file overlay. Original GOG game data remains outside this repository.

## Token values and opening subtitles

The UTF-8 translation catalogue is in `catalogue.tsv`. It covers all 636 token values from the GOG `text.ini`
and the subtitles in the two opening sequences. The builder checks every source phrase against the extracted GOG
version before replacing it, so it stops rather than silently applying a translation to a different source file.

From the project root, run:

```bash
python tools/localization/build_overlay.py --unpacked /path/to/fpk/unpacked
```

The `--unpacked` path must contain `Pak1/text.ini` and `lang0/` from the locally extracted GOG assets. The
builder writes runtime files into this directory. Legacy runtime text files are encoded as CP1251; the Pirateopedia is an explicit UTF-8 exception, without a UTF-8 BOM.
Edit `catalogue.tsv` in UTF-8 and rebuild; do not edit generated files by hand. The game expects the original
`_enu` filenames, so those suffixes are intentional.

## Main menu and code-embedded strings

All code-embedded translations, including the imported Russian 1C corpus, live in the UTF-8 TSV file
`strings.tsv`. The game reads this file directly at startup and builds its lookup index in memory. No `.STR`
file is generated or required.

The columns are:

- `hash`: the original 32-bit game hash in hexadecimal.
- `source`: the original phrase when it is known; blank for imported 1C entries that only preserve a hash.
- `translation`: the Russian translation, edited as normal UTF-8 text.
- `source_encoding`: the source encoding used to calculate the hash (`cp1252` by default, `cp1251` for
  source phrases that already contain Russian token values).

Curated entries retain their exact source text, including leading spaces, line breaks, trailing spaces and token
placeholders. Curated translations take precedence over imported 1C rows with the same hash. The merged catalogue
contains 18,397 unique translations.

Validate edits from the project root with:

```bash
python tools/localization/validate_string_catalog.py localization/ru/strings.tsv
```

The runtime converts UTF-8 translations to the game's CP1251 byte representation when loading the catalogue.
When a source phrase is present, validation also checks that its translation preserves every runtime placeholder,
including the token name, gender/number suffix and occurrence count.
The five localized 1C bitmap fonts include dedicated CP1251 glyphs for Ё/ё (`0xA8`/`0xB8`), and the Russian runtime text builders preserve those letters. Typographic em/en dashes remain unsupported by these atlases; use the ordinary hyphen (`-`). The catalogue validator checks translated characters against the glyphs present in the Russian fonts.

## City, village, ship and pirate names

The four Russian name lists are supplied by the companion 1C repository under `Assets/ALLFILES/`. Build them
from the project root with:

```bash
python tools/localization/build_name_lists.py \
  --gog-unpacked /path/to/fpk/unpacked \
  --one-c-source /path/to/pirates-archlinux-rus/Assets/ALLFILES
```

The builder compares the line and section layout against the GOG originals in `fpk/unpacked/lang0/`, including
section labels and entry counts. It validates that the localized lists have valid M/F/N gender markers without
forcing Russian names to keep the grammatical gender of their English originals. It removes the 1C-only
`^U[...]` markup (which the game does not parse in name records), converts the UTF-8 files to CP1251, removes
the UTF-8 BOM and preserves Ё/ё for the dedicated Russian bitmap-font glyphs. It writes these files at the root of
`localization/ru/`, matching the paths requested by the game:

- `CityNames_ENU.txt`
- `Location_Names_ENU.txt`
- `ShipNames_ENU.txt`
- `PirateNames_ENU.txt`

## Pirateopedia and credits

The companion 1C repository supplies the complete Russian `opedia_enu.txt` and `credits_enu.txt` resources
under `Assets/ALLFILES/`. Build them from the project root with:

```bash
python tools/localization/build_long_text.py --one-c-source /path/to/pirates-archlinux-rus/Assets/ALLFILES
```

The builder checks the Pirateopedia's article markers and inline links, as well as the credits formatting
directives consumed by the game. It also localizes the remaining English credit-role labels (CEO, IT manager,
PR and the Civ IV team) while preserving company and personal names. Credits are written as CP1251, with the
UTF-8 BOM removed. Ё/ё are preserved using the dedicated Russian bitmap-font glyphs; unsupported accented Latin
letters in credits are reduced to their base Latin letters. The Pirateopedia is written as UTF-8 without a BOM
and preserves Unicode text, including Ё/ё, for the explicit UTF-8 Pedia loader. The Russian Pirateopedia also
includes the 1C artillery article, which is an additional entry compared with the extracted GOG text.

Both runtime files are placed at the root of `localization/ru/`, not in `lang0/`.

## Current coverage

- 18,397 unique code-embedded translations in the UTF-8 `strings.tsv` catalogue, including the imported Russian 1C corpus and curated runtime strings.
- The curated keys cover the main and system menus, difficulty and era descriptions, town menus and arrival descriptions, the Hall of Champions, player status and career screens, fleet and trade screens, relations, tavern and governor interactions, duels, land battles, stealth scenes and gameplay messages.
- All 636 values in the GOG `text.ini` token groups.
- Russian subtitles for both opening sequences.
- 47 city names, 140 location names, 618 ship names and 82 pirate names.
- The Russian Pirateopedia and credits.

The source review covers the code-defined text paths listed above. A final play-through is still needed to catch text that may be supplied by other game assets or only shown in less common situations.

## Pause menu map background

The Russian pause-menu backdrop is supplied as `pauseMenuBG.dds`, sourced from the companion
`pirates-archlinux-rus/Assets/ALLFILES/pausemenubg.dds` resource. It overrides the original menu background
through the Russian loose-file overlay, including the map's geographic labels.

## Russian bitmap fonts

The five bitmap font pairs in this directory are the matching 1C Russian `.fnt` and `.dds` resources, sourced from
the companion repository's `Assets/ALLFILES/` directory. They override the English GOG font assets only when the
Russian locale is selected. The GOG high-resolution font atlases are not compatible with the 1C glyph maps; the
runtime therefore skips those generic HD atlases for Russian and uses the matching original 1C textures.
Russian-specific HD atlases can later be added under `localization/ru/pirates64_assets/fonts/` without affecting English.


### Dynamic text entries

In addition to `strings.tsv`, the runtime loads the optional `strings-dynamic.tsv` sidecar into the same lookup table. It contains hashes for strings after Russian `text.ini` token values have been expanded (ship types, nationalities, city types, names, ranks, governor dialogue, crew recruitment, sailing prompts, career statistics, retirement summaries, and map labels). Token values are normalized exactly as the runtime overlay normalizes them before hashing. The localization validator checks both files together and rejects duplicate hashes.
