# Code-side status for the translator

The code side's answer to `docs/TRANSLATION_CODE_REQUESTS.md` (branch `translation`), item by item, as of 2026-11-30. Item numbers are the request document's. Decisions are in `docs/DECISIONS.md` (D143-D151). No game text is quoted here: rows are named by ID.

## In short

| Item | State | Decision |
|---|---|---|
| 1. Bank 3 as printed in battle | Done: the rule and a notation, below | D144 |
| 2. Bank entries in the re-inserter | Done: `translation/en/bank.tsv` is read | D144 |
| 3. I-030, the 8 blocks | Closed: cut content, left out by the owner | D146 |
| 4. Names, descriptions, program strings | Done, seen in English in ares | D143 |
| 5. Lone dictionary calls as rows | Done: 761 new rows | D145 |
| 6. English made only of spaces | Done | D143 |
| 7. The English text path | Done; two widths not yet seen on screen | D143 |
| 8. An English ROM and a scene jump | Done | D143 |
| 9. Room for the full names | Done for items, skills and demon names; areas and conditions keep their short forms | D148 |
| 10. Images with text | Done: 10 pictures redrawn (English ROM only) | D147 |
| 11. Condition names in battle sentences | Done: the whole name in sentences, the short one in columns | D150 |
| 12. A battle seen in English | Done: `tools/test/en_battle.sh`; frames in `translation/screens/battle/` | D150 |
| 13. The stairs prompt (`B:4:7`, kept code) | Done: `bank_code.tsv` is read; seen in English, Yes goes down | D151 |

## What changed in the dump (`translation/source/`)

`tools/text/giten_text.py` was run again on 2026-11-25. **No existing row's ID or bytes changed.** What did change:

- **761 new `S:` rows** in `script.tsv` (32,080 exact rows now): each dictionary call that stands alone between opcodes (a yes-or-no word, slow dots, a particle) is a line of its own (item 5). Their English replaces the call. Rerun `make_untranslated.py` to list them.
- **The `=word` after a dictionary call reads plainly**, without braces: nested words are spelled out flat, and a bank-3 call shows both cases, `{d3:10=[target in the party: A | otherwise: B]}`. This changed the displayed Japanese of 9,845 rows; the `=word` is still ignored on insertion. The dump before these changes is kept in `build/text/source-before-d144`.
- **`bank.tsv`** has a `kind` column with `bank` (506 entries, can be translated) or `bank-code` (15, kept as they are), and its `japanese` column is in the bank notation below.
- **`code.tsv`**: the line numbers in some `C:` IDs moved, because the code side edited those files. Nothing to do: the inserter finds a literal by its Japanese when the line has moved.

## Items 1 and 2: the battle grammar

**How a call works.** `{dN:E}` runs entry E of `ms7f0N`, found by its number. The same banks are used in and out of battle.

**What bank 3 is.** Most bank-3 entries print one of two texts, chosen by **whether the battle target (or actor) is a party member**:

- when the target is in the party, the first text;
- when the target is an enemy, the second.

For example, `B:3:10` is the verb form for *received* when the target is in the party (your member took the damage) and the one for *dealt* when it is an enemy; `B:3:9` picks one of two particles the same way. So the Japanese battle sentences change their grammar by side. The mark in the bytes is opcode `1E 5C` (or `1E 5D`, the reverse); the full rule is in `docs/TRANSLATION_MERGE_NOTES.md`, "Dictionary banks".

**The notation** (used in `bank.tsv` and read back from your English):

| Write | Means |
|---|---|
| `{ally:target}A{else}B{/ally}` | A when the target is a party member, B when it is an enemy |
| `{ally:actor}A{else}B{/ally}` | the same, by the actor (the one acting) |
| `{ally:target}A{/ally}` | A only for a party target; nothing otherwise |
| `{enemy:target}A{/enemy}` | A only for an enemy target |
| `{name:actor}`, `{name:target}` | the full name |
| `{race:actor}`, `{race:target}` | the race, as an enemy is introduced (race, a full-width space, name) |
| `{action}` | the skill or item being used |
| `{skill}` | the skill's name |
| `{op:HEX}` | another opcode, kept as it is (copy it unchanged) |

Tests can be nested. The script notation (`{n}`, `{dN:E}`, `{alt}`...) works inside them. An entry's END is added for you.

**Writing English bank entries.** Put them in `translation/en/bank.tsv`: a header row with `id` first and an `english` column, one row per entry, ID `B:bank:entry`.

- An entry may be of **any length**.
- **New entry numbers are allowed** (up to 255; bank 3 uses 0-26). English word order differs from Japanese, so you can write a whole sentence per case as a new entry and call it from a battle line with `{d3:E}`, instead of building it from particles.
- Rows of kind `bank-code` (bank 3 entries 4, 6 and 26, which pick a name by the party's health, and 12 entries of bank 4) cannot be changed; the inserter reports them.
- An unclosed `{ally:...}`, a stray `{else}` or an unknown tag is reported as a `problem:` and that entry stays Japanese.
- Check: add `translation/en/bank.tsv` to the files of your usual check command; `--check` re-assembles all 506 `bank` entries byte for byte (passes).

**Not yet seen on screen:** an English bank-3 message in a real battle (the test fight in the field ROM ends too soon to capture). The rule is read from the game's code and the round trip; tell the code side if a battle line reads wrong in game.

## Item 3: the 8 blocks (cut content)

These blocks cannot run in the original Windows game either: its script engine (which the decomp matches exactly) treats opcode `1F 00` as having no operand, so these entries run off into the next entry or jump into the middle of an opcode. Nothing in the game calls `ms0031` or `ms0080`, and starting a shop entry directly shows nothing. The owner's decision (2026-11-25, D146): **cut content, left out**. Their 322 lines need no English in the ROM. The 135 lines already in `translation/work/pending/` can stay there; nothing reads them. The list is in `docs/VISUAL_DIFFERENCES.md`, "Cut content found, left out".

## Item 4: names, descriptions, program strings

- **Names and descriptions** (`translation/en/names.tsv`) go into `et0000`, `et0001`, `et0004`, `et000d`, `et0101`, the `m????` and the `p*` files (`tools/text/giten_names.py`). **The game prints `fit` when it is filled, else `english`**, except items and skills, which print `english` whole since item 9 (D148, below).
- **Limits** the inserter enforces (a row over one is reported and stays Japanese):
  - a name or description fits 255 bytes;
  - an object name fits 16 bytes;
  - an area record fits its buffer.

  All 2,989 rows passed.
- `{x8197}` in a skill description becomes the bytes 81 97, as you asked.
- **Item descriptions** are one line; the game wraps them.
- **Program strings** (`translation/en/code.tsv`) are compiled from a generated copy of the source (`tools/text/giten_code_en.py`):
  - rows with status `hidden` or `keep` are left as they are;
  - the others use `fit` when filled, else `english`;
  - a row whose printf conversions (`%d`, `%-16.16s`...) differ from the Japanese one's is refused. All 200 passed.
- **Full names** get a space between a half-width family name and given name, in the English build only.

## Item 7: English text on the N64

All of this is in the English build only; the Japanese ROMs are unchanged.

- **Word wrap:** a half-width word that does not fit on the line moves to the next one, and a space at the end of a line is dropped. Checked in ares by narrowing the event window to 30 columns: every line broke between words.
- **Full line width:** half-width letters use the whole line. The Japanese engine keeps a 2-cell margin at the right for punctuation, and the English build removes that margin for half-width text, so your widths hold.
- **Measured on screen:** the event window is **76** columns, as you assumed; the talk box is **52**.
- **Not yet checked on screen:** the radio window (66) and the choices (94).
- **Numbers** printed by scripts stay half-width. That is in the code, but not yet seen on screen.

Your own `{n}` breaks are kept; the automatic wrap only acts when a line is longer than the window.

## Item 8: building and reading the English ROM

From the port worktree:

```
source ~/n64/env.sh
python3 -I tools/text/giten_english.py
make -f n64/Makefile -j16 TEXT=en REPLAY=field
```

`~/n64/env.sh` comes first: `giten_english.py` packs the English data with libdragon's tools, and without it packing stops at "N64_INST is not set".

`giten_english.py` runs every inserter (script files, `bank.tsv`, names, program strings) and packs the English data. Read its output in full: every `problem:` line names a row that stayed Japanese and why. Everything it writes is an ignored build output.

To read a scene on screen (the code side's tools, in `tools/test/`):

1. Start the English test ROM: `m10_start.ps1 -Instance N -Text en`.
2. Wait for the dungeon with `m4_ready.sh`.
3. Run `en_scene.sh FILE ENTRY TAG [PAGES]`. FILE is the script file's number (`ms0001` is 1), ENTRY the `entry` column of the dump. It saves a picture per page.

Checked so far, all in English: the dungeon save loads, the location caption, the status page (race, class, stat labels, equipment), and `ms0001` entry 2. The hero's name in that save is still Japanese, because it comes from the save.

## Item 9: whole names

The owner asked to widen the menus (D148). In the English ROM:

- **Items** (`N:item`) and **skills** (`N:skill`): the game prints `english` whole; the lists and their windows were widened (seen in ares: the field item list, the equipment lists, the status page). Their `fit` column is no longer used (the translator dropped those short forms, 2026-11-26).
- **Demon names** (`N:object`): the record holds 16 bytes, so keep the `fit` forms; the game shows `english` wherever it prints a party member's or a fusion demon's name (the 7 names with a short form). The party list was seen in ares; the fusion lists were not.
- **Area names** (`N:area`) and **conditions**: unchanged, keep the short forms. The location caption is part of the HUD picture (a wider caption needs that picture redrawn); the conditions sit in a grid of three per row.

## Item 10: the pictures

The owner asked to try it (D147). `tools/text/giten_images.py` redraws 02509-02514 (the title logo appearing; 02514 also has the copyright line), 02203-02204 (the logo over the city), 02055 (the red title card), 01631 (the developers' placeholder card). The English it draws: the logo as GITEN, a star and MEGAMI TENSEI over TOKYO MOKUSHIROKU; the copyright line in English; the placeholder card as "Background art / in progress!!". The comparison sheets (original above, English below) are `translation/images/compare-*.png` after a run. To change a picture's English, say which and what it should read; the words are in `giten_images.py` (`logo_items`, `title_frames`, `red_card`, `placeholder_card`).

## Items 11 and 12: battle lines

- **Item 11:** the condition token in a sentence now prints the condition's `english` (for example Paralyze); the status columns keep the `fit` form. The table comes from the `fit` and `english` columns of `code.tsv`, so keep both filled for the condition rows.
- **Item 12:** `tools/test/en_battle.sh TAG [FRAMES]` (after `m10_start.ps1 -Instance N -Text en` and `m4_ready.sh`) fights the shelter's VR training battle and saves a frame every few seconds; each battle line stays 4 seconds on screen in that run. Frames from 2026-11-25 are in `translation/screens/battle/` (ignored): damage taken, a condition (Bind), an enemy skill, a dodge, the victory line. Not seen yet: a spell or an item used (the save's hero has neither), spoils, and a condition with a short form (Bind has none).
- **Item 13 (D151):** `translation/en/bank_code.tsv` is read with `bank.tsv`. A kept-code entry is put in when its English keeps the entry's shape: every opcode as it is, and every jump landing on the same opcode, on text, or on the end (text, dictionary calls and new lines are free). Otherwise the row is a `problem:` and the entry stays Japanese. Seen in ares: the prompt for stairs going down; the up case was not seen.

## The owner's decisions

- The 271 rows originally left out on purpose are translated (the owner's approval, 2026-11-30) and built into the English ROM (D149). They were first written into the stale D: copy; the code side copied them into `translation/work/en_data/` and added `{n}` at the end of ms0022 13151 to match its Japanese. Edit the WSL workspace only (`~/giten-n64/build/port/translation`).
- The owner calls the translation finished (2026-11-30).

## What the code side needs from you

Nothing is open. The 761 new rows are done: every one has English except 455 lone calls left to print their bank entry on purpose (D145), and `translation/en/bank.tsv` holds the battle lines' entries (31, 15 of them new), as `docs/TRANSLATION_CODE_REQUESTS.md` (2026-11-30) records. Report anything that reads wrong on screen, by row ID.
