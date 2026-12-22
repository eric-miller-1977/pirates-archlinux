# Localization overlays

Each translated language has its own loose-file overlay under this directory. The runtime selects the folder from
the system language and mounts it ahead of the original game assets. No FPK repacking is required.

The default English text resources remain in `resources/Assets/Pak1/text.ini` and `resources/Assets/lang0/`.
They are stored as UTF-8 (with a BOM). On the native Linux build, `TextFileStream` decodes BOM-marked UTF-8
to Windows-1252 when loading them, because the original English bitmap fonts still use a single-byte character map.
Keep the source files in UTF-8; do not save them back as Windows-1252. Russian overlay files are a separate case:
their editable catalogues are UTF-8, while the current runtime text files remain CP1251 for the supplied Cyrillic fonts.

Supported folder tags:

| Language | Folder |
| --- | --- |
| English (US) | `en` |
| English (UK) | `en-gb` |
| English (Canada) | `en-ca` |
| Russian | `ru` |
| German | `de` |
| French | `fr` |
| Italian | `it` |
| Dutch | `nl` |
| Portuguese | `pt` |
| Brazilian Portuguese | `pt-br` |
| Spanish | `es` |

Mirror the resource's virtual path inside the language folder. For example, put `text.ini` at the locale root and
files requested from `lang0/` inside a matching `lang0/` subdirectory. File and directory names should be lowercase
on Linux.

A locale can start with only text resources. Its compiled string table is optional; when present, use the filename
expected by the game's language ID (Russian: `str_rus.str`). The source translation catalogue and builder are
documented in the locale's README and `tools/localization/`.
