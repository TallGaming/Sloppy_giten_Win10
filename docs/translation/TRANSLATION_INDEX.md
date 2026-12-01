# Translation index

One place for everything about the English translation: where things are, how to run the tools, what is done and what is left. Start here before any translation or text-tool work. Details live in the documents linked below. This index points at them and does not repeat them.

**Status (2026-11-30):** the owner calls the translation finished. It was written by the translator's session (branch `translation`, not yet merged into the port), and the code side's 13 requests are all done (D143-D151, `docs/TRANSLATION_CODE_STATUS.md`). The English ROM builds with names, descriptions, program strings, dictionary entries, the 10 redrawn pictures and widened lists. The 271 rows once left out are translated and in the ROM (D149); every script row has English except the 455 lone dictionary calls that print their English entry (D145). Not yet seen on screen: skill and fusion lists, a spell, an item used, spoils, the stairs going up, the radio window and choices at full width, numbers in scripts. The tools are on branch `m7-playthrough`.

## The plan in one paragraph
An original English translation from the Japanese (owner, 2026-11-23, `DECISIONS.md` D132). It keeps honorifics, each speaker's tone, the situation, and one name index for the whole game. A separate translator session writes it from the brief below. The code side extracts the Japanese text, puts the English back, and makes the N64 show it. Sneikkimies' PC-98 patch is not used or consulted unless the owner records its author's permission (D15, `RESEARCH.md` R7).

## Documents
| Document | What it holds |
|---|---|
| `docs/TRANSLATION_MERGE_NOTES.md` | The working reference: text formats, extractor output, how to put the English back, the code plan |
| `docs/TRANSLATION_STYLE_GUIDE.md` | The translator's style guide: honorifics, register, voices, conventions (written; branch `translation`) |
| `docs/TRANSLATION_NAMES.md` | The name index, the single source of truth for every name and term (written; branch `translation`) |
| `docs/TRANSLATION_CODE_STATUS.md` | The code side's answer to the translator's 13 requests, item by item |
| `AGENTS.md` §2, "Translation documents and files" | Every translation document and file, wherever it lives |
| `docs/RESEARCH.md` R7 | Research on existing translations: none official; one partial PC-98 fan patch with no licence found |
| `docs/DECISIONS.md` D15, D132, D133, D143-D157, D160, D161 | Permission rule for the PC-98 patch; the original translation and the extractor; the re-inserter; the English ROM and the code side's answers to the translator (D143-D151); the English letters for the TV (D152, and the deflicker ROM on trial, D160); the English Windows version (D153-D157, D161) |
| `docs/ISSUES.md` I-030 | The 8 script blocks that do not walk (closed: cut content, D146) |
| `docs/CONTENT_PARITY_MANIFEST.md` | Where untranslatable, unclear or image-only lines are logged (its section "English translation: text the script dump does not cover" is on branch `translation`) |
| `docs/ASSET_PIPELINE_CONTRACT.md` section 5 | The tools' status in the tools table |

## Folders
| Path (in `~/giten-n64/build/port`) | What | In git? |
|---|---|---|
| `tools/text/` | The text tools (below) | yes |
| `translation/source/` | The Japanese dump, written by the extractor | no (ignored: game text) |
| `translation/en/` | The English translation, as TSV files | no (ignored: game text) |
| `build/text/raw/m/`, `build/text/raw/et/` | Script files with the English put back | no (build output) |
| `build/assets/work/raw/` | The disc's data files, the extractor's input (run the asset build first) | no (build output) |

## Tools (`tools/text/`)
| File | What it does | Run |
|---|---|---|
| `giten_text.py` | Extractor: dumps every player-visible Japanese string with a stable ID to `translation/source/` | `python3 -I tools/text/giten_text.py` |
| `giten_insert.py` | Re-inserter for scripts: reads English TSV files, rebuilds the script files with every jump re-aimed, refuses any block whose structure changes | `python3 -I tools/text/giten_insert.py translation/en/ms*.tsv translation/en/id*.tsv translation/en/bank*.tsv` (run by `giten_english.py`); `--check` for the byte-identical round trip |
| `giten_bank.py` | Dictionary banks (`ms7f00`-`ms7f07`) read and written in the bank notation (D144) | (imported) |
| `giten_names.py` | Names and descriptions from `translation/en/names.tsv`; writes `full_names.inc` (D143, D148) | run by `giten_english.py` |
| `giten_code_en.py` | Program strings from `translation/en/code.tsv` into the source tree `build/text/tree`; writes `whole_texts.inc` (D143, D150) | run by `giten_english.py` |
| `giten_english.py` | Every text tool, then the English assets `build/assets-en` with the pictures and widened frames (D143, D147, D148) | see "The English ROM" below |
| `make_en_font.py` | The English N64 ROM's half-width letters (D152): writes the committed `n64/include/en_halfwidth.h` (steady and plain tables) and its OFL notice from Terminus Font Bold 8x16 | `python3 -I tools/text/make_en_font.py`, only to change the letters |
| `giten_images.py`, `render_text_masks.ps1`, `pngfc.py` | The 10 pictures redrawn in English, and a small PNG reader and writer (D147) | see D147 |
| `win_english.sh` | The English Windows version: the EXE (`build.py`), the pictures and a folder to play from (D153) | see "The English Windows version" below |
| `giten_win_pictures.py` | The 10 English pictures written into copies of the disc's FC files for the Windows build (D156) | run by `win_english.sh` |
| `en_export.py` | The translation tables with only the IDs and English (no Japanese; refuses any non-ASCII cell), program-string IDs re-keyed to the current `src/`, for the public Windows repository (D161) | `python3 -I tools/text/en_export.py OUT_DIR` |
| `en_tables.py` | The full tables rebuilt from the English-only ones, a dump of the builder's own disc and the program's source (D161) | `python3 -I tools/text/en_tables.py EN_DIR DUMP_DIR OUT_DIR` |
| `giten_picture_patch.py` | The English Windows pictures as patches of changed pixels only, each checked against a SHA-256 of the disc picture (D161) | `... make FC_DIR NEW_FC_DIR PATCH_DIR`; `... apply PATCH_DIR FC_DIR OUT_DIR` |
| `giten_script.py` | The library under both: exact script walker, block assembly, text lines, notation encode/decode, block re-encoding, the entry patcher | (imported) |
| `opcodes.json` | Operands of the 496 script opcodes, from the VM's handlers | (data) |

## Dump files (`translation/source/`)
| File | Rows | ID form |
|---|---|---|
| `script.tsv` | 32,080 exact lines (761 of them a lone dictionary call, D145) + 322 approximate | `S:file:block:k:offset`; `A:` = approximate, not insertable |
| `bank.tsv` | 521 dictionary entries | `B:bank:entry` |
| `names.tsv` | 2,992 names and descriptions (races, pantheons, titles, classes, 744 items, 309 skills, 221 places, cell labels, 109 areas, 432 NPCs and objects) | `N:kind:index` |
| `code.tsv` | 274 program strings (205 shown to the player) | `C:path:line:n` |
| `report.json` | Counts and the blocks that do not walk | |

**Notation in the text:** `{n}` new line; `{dN:E=word}` a dictionary call; `{alt}` `{/alt}` `{fast}` `{/fast}` `{half-on}` `{half-off}` `{delay-on}` `{delay-off}` `{choice}` the text-only codes; `{xHHHH}` a raw character code. Speakers appear inline as `Name：`.

**English files:** TSV, UTF-8, a header row with `id` first and an `english` column. A row with no English keeps its Japanese.

## Key facts about the game's text
- Dialogue is script bytecode: printable code page 932 characters are drawn, and every other byte is an opcode. Lines are not stored apart from the code.
- The dictionary (`ms7f00`-`ms7f07`) is compression made of Japanese grammar fragments, not a word list. Write English out in full; use `{dN:E}` only for whole names, if at all.
- A jump is a u16 offset from the byte after it, inside the block. The game assembles a block with its entries in number order. No jump crosses entries.
- Windows: event text 76 half-width cells by 6 rows, demon talk 52x4, message box 48x3. English letters are half-width (8 px) and already drawn by the N64 build; the English N64 ROM draws them in its own font made for 480i, in the same cell (D152). There is no word wrap: lines break at any character (the English builds add one: the N64's, D143, and the Windows one, D153).
- Object names are a 17-byte field. Text scripts built at run time have a 0x400-byte buffer.

## Checks that pass (D133)
- All 217 script files re-encode byte for byte.
- `giten_insert.py --check` puts all 32,637 lines and 506 bank entries back, and every file comes out byte-identical (rerun 2026-11-30).
- With every line replaced by text of another length, all 20,366 entries keep their opcodes and jump targets.
- A 3-line English sample is written.

## The English ROM (D143)
From the repository, after the Japanese assets (`build/assets`) exist:

```
source ~/n64/env.sh                               # first: giten_english.py packs with libdragon's tools
python3 -I tools/text/giten_english.py            # all text tools, then build/assets-en
make -f n64/Makefile -j16 TEXT=en REPLAY=field    # giten-field-en.z64 (test ROM)
make -f n64/Makefile -j16 TEXT=en                 # giten-en.z64
make -f n64/Makefile -j16 TEXT=en EN_FONT=plain   # giten-en-plain.z64: the plain letters (D152)
make -f n64/Makefile -j16 TEXT=en DEFLICKER=1     # giten-en-dfl.z64: the deflicker ROM on trial (D160)
```

Without `~/n64/env.sh`, the text tools still run but packing stops at "N64_INST is not set" with exit status 1, and `build/assets-en` is left without a `filesystem.dfs`. Read the tools' output in full: a `problem:` line leaves those lines Japanese. Everything they write is an ignored build output (`build/text/raw`, `build/text/tree`, `build/assets-en`): English text is never committed (D132). `giten_english.py --skip script|names|code` leaves one kind Japanese, to find which one breaks a build.

To read a scene on screen: `m10_start.ps1 -Instance N -Text en` (the dungeon save), `m4_ready.sh`, then `tools/test/en_scene.sh FILE ENTRY TAG [PAGES]` (FILE: `ms0001` is 1; ENTRY: the dump's `entry` column), which saves a frame per page.

On the N64 English build: half-width words are kept together (a word that does not fit starts the next line, a space at a line's end is dropped), half-width letters use the whole line (the event window's 76 columns; the talk box is 52), script numbers print half-width, full names get a space between half-width family and given names. Item descriptions go to a table of their own (a second record of `et0001`, read when present); a longer area name goes after the area's levels.

## The English Windows version (D153-D157, D161)
The decomp's own Windows DDS.EXE with the English text, for playing on a Windows PC. After the English text build above (`giten_english.py`):

```
tools/text/win_english.sh OUT_DIR            # OUT_DIR outside the repository: it holds game data
```

It builds `build/win-en/DDS.EXE` (`GITEN_ENGLISH`, `GITEN_WIN10`), writes the English pictures into copies of their FC files (`giten_win_pictures.py`), and fills OUT_DIR with the disc's data folders (default from `~/giten-n64/build/win-run`), the English data files, the EXE and a README, and dxwrapper for a window (D157, when its release is unpacked in `~/giten-n64/build/dxwrapper/v1.9.8700.25/x`). To play: run `DDS.EXE` in that folder: a 1280x960 window (dxwrapper), or 640x480 fullscreen with `ddraw.dll` renamed away; no setup program. The owner's copy is `D:\Giten-Megami-Tensei-Tokyo-Mokushiroku_Win_N64_Port\Giten-English-Windows`.

To test under Wine as a non-Japanese Windows, run it without `win_start.sh`'s Japanese locale (that hides the code-page problem D154 fixes): `LANG=en_US.UTF-8`, `wine explorer /desktop=giten,640x480 DDS.EXE` from the folder, on its own Xvfb display, in one `wsl.exe` call (the display ends with the call). For the window add `WINEDLLOVERRIDES=ddraw=n,b` and a desktop bigger than the window; in Wine's virtual desktop `xdotool getwindowgeometry` reports the window at twice its real position (dxwrapper's log, `dxwrapper-dds.log`, has the real one).

Differences from the N64 English ROM: the item, skill and fusion lists keep the Windows widths (long names cut; D156), and the letters are the game's own half-width font (D152 is N64-only).

**The public repository (D161).** At the owner's request the English Windows version is published as github.com/TallGaming/Sloppy_giten_Win10 (commit `0819b39`; its working copy is `~/giten-n64/build/win10-repo`, outside this repository). It holds no game data: the translation as English-only tables (`en_export.py`), the English pictures as pixel patches (`giten_picture_patch.py`), and its own `build_english.sh`, which dumps the builder's disc, rebuilds the full tables (`en_tables.py`) and builds the folder. Agents never push to it (`AGENTS.md` section 4).

## What is left (code side)
Every request is done; the answer for the translator, item by item, is `docs/TRANSLATION_CODE_STATUS.md` (items as numbered in the translation's `docs/TRANSLATION_CODE_REQUESTS.md`, branch `translation`). Left, all on-screen checks in ares with the English test ROM:
1. Skill lists (the dungeon save's hero has none) and the fusion lists, at the widened width (D148).
2. A spell, an item used and the spoils in a battle (`tools/test/en_battle.sh` shows damage, Bind, an enemy skill, a dodge and victory, D150).
3. The stairs prompt going up (the down case was seen, D151).
4. The radio window and the choices at full width; numbers inside scripts.
New requests come from the translator in `docs/TRANSLATION_CODE_REQUESTS.md`. The 271 rows once left out are in the English ROM (D149); ms000c 0:4 was seen in ares through its first two choice menus.

## Brief for the translator session
The brief the translator's session started from (2026-11-23). Its three steps are done: the style guide, the name index and the translation are written. The English of script lines and names is written in `translation/work/en_data/` and `translation/work/names_en/` and generated into `translation/en/` (`AGENTS.md` §2, "Translation documents and files"). A new translator session starts from those documents; the brief stays as the record of the original job:

```text
You are the translator for an N64 port of the 1999 Windows version of 偽典・女神転生 東京黙示録
(Giten Megami Tensei: Tokyo Mokushiroku, published by ASCII). Your job is an original, high-quality
Japanese-to-English translation. You do not write or change code.

Read first: ~/giten-n64/build/port/AGENTS.md (WSL Ubuntu) and follow its hard limits; then
docs/TRANSLATION_INDEX.md and docs/TRANSLATION_MERGE_NOTES.md (formats, IDs, notation).
Do not copy, consult or paraphrase Sneikkimies' PC-98 patch (no permission; D15).

Step 1, research (use the deep-research workflow): Japanese-to-English game localisation standards,
written up as docs/TRANSLATION_STYLE_GUIDE.md with sources. Cover: KEEP honorifics (-san, -kun,
-chan, -sama, -dono, senpai, sensei, nii-san...) and what yobisute signals; keigo and register;
character voice (first-person pronouns, sentence endings, dialect, archaic or demonic speech);
speaker, listener, relationship and situation; Shin Megami Tensei conventions (Atlus's official
English demon names, races, Law/Neutral/Chaos, skills, items); names in brackets, onomatopoeia,
cultural references, profanity, Tokyo place names (Hepburn); glossary practice and change log.
Search with names and short phrases only; never paste game script into a web search or service.

Step 2, the name index: docs/TRANSLATION_NAMES.md, one row per name or term: ID | kind | Japanese |
reading | Hepburn | chosen English | honorific use | speech style | notes | first seen | date.
Every name in the translation comes from it; a change is noted and applied everywhere.

Step 3, translate: from ~/giten-n64/build/port/translation/source/script.tsv (and names.tsv,
bank.tsv, code.tsv), into TSV files in ~/giten-n64/build/port/translation/en/ (same id, an
english column). For every line note the speaker, listener and situation (inferred ones marked).
Keep the notation: {n} new lines, the {alt}/{fast}/{choice} codes; write English out in full, do
not use dictionary calls for grammar. A sentence split over two rows (where a jump lands) is
translated as its two parts. Rows with A: IDs cannot be inserted yet. Log untranslatable or
image-only lines in docs/CONTENT_PARITY_MANIFEST.md. Game text stays out of git; only the style
guide and the name index are committed. Never edit code; never push.

Report in plain, short messages: what you did, what is unsure, what you need from the owner.
```
