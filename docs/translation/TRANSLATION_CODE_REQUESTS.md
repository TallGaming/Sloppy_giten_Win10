# Code-side requests from the translation

For the coding agent. Generated on 2026-11-30 by `translation/work/make_untranslated.py` together with `docs/UNTRANSLATED_LINES.md`; every number comes from the files. The translator writes the English and does not edit code, tools or the decomp, so everything the English build still needs from the code side is here. The item numbers are stable: other documents refer to them ("code-side item 9").

## Ground rules

- **Where things are.** The code, `tools/text/` and the ignored `translation/` folder are in the port worktree (`~/giten-n64/build/port`, branch `m7-playthrough`). This document and the other translation documents are on branch `translation` (worktree `~/giten-n64/build/translation`) until it is merged.
- **No game text in git.** `translation/` is ignored (D132): never commit anything from it, extracted text, or the re-inserter's output (`build/text/raw/`). Commit messages and documents name rows by ID, not by their text. The limits in `AGENTS.md` section 4 apply as always.
- **The English is the translator's.** Do not edit `translation/en/` or `translation/work/`. If a row has to change for a code reason (a field too small, a mark the engine needs), name its ID and the reason, and the translator changes it.
- **Format and voice rules** are in `docs/TRANSLATION_STYLE_GUIDE.md` (section 8 for widths and names, 8.1 for descriptions) and `docs/TRANSLATION_NAMES.md`; the dump's notation is in `docs/TRANSLATION_MERGE_NOTES.md`.

## The translation's files

| Path (in `translation/`) | What it holds | Columns |
|---|---|---|
| `source/script.tsv`, `bank.tsv`, `names.tsv`, `code.tsv` | The Japanese dump, written by `tools/text/giten_text.py`. Never edited by hand | as written by the extractor |
| `en/<file>.tsv` (`ms*`, `id*`) | The script translation, one row per source row | `id jp speaker speaker_src listener situation english fit status notes`; the re-inserter reads `english` (D133) |
| `en/names.tsv` | Names and descriptions, `N:<kind>:<index>` | `id japanese english fit`. `english` is the full name; `fit` a short form for a narrow column (item 9), empty where the name fits and for every item and skill |
| `en/code.tsv` | Program strings, `C:<path>:<line>:<n>` (Shift-JIS literals in `src/`) | as `en/<file>.tsv`; status `draft`, `hidden` (never shown) or `keep` (symbols); `fit` holds the 6-cell labels |
| `work/pending/en_ms0031.py`, `en_ms0080.py` | English for blocks that do not walk yet (item 3), keyed by the Japanese without the opcode bytes the dump mixes in | Python tables |

Text notation (`tools/text/giten_insert.py`): `{n}` new line, `{dN:E}` a dictionary call (a `=word` after it is ignored), `{alt}` `{/alt}` `{fast}` `{/fast}` `{half-on}` `{half-off}` `{delay-on}` `{delay-off}` `{choice}` the text-only opcodes, `{xHHHH}` a raw character code. Other characters are code page 932; English letters are its half-width characters, 8 pixels wide.

Rows in `en/names.tsv` by kind: `area` 109, `cell-label` 27, `demon-class` 16, `human-title` 7, `item` 744, `item-desc` 744, `object` 432, `pantheon` 23, `place` 221, `race` 51, `skill` 309, `skill-desc` 309.

## The check

From the port worktree:

```
python3 -I tools/text/giten_insert.py --out <scratch folder> translation/en/ms000[0-9a-f].tsv translation/en/ms00[1-9a-f][0-9a-f].tsv translation/en/ms01[0-9a-f][0-9a-f].tsv translation/en/ms6[0-9a-f][0-9a-f][0-9a-f].tsv translation/en/id0[0-9a-f][0-9a-f][0-9a-f].tsv translation/en/code.tsv translation/en/bank.tsv translation/en/bank_code.tsv
```

Last result (2026-11-30): 31,336 lines, 202 files, 32 bank entries (15 of them new, and `B:4:7` from `bank_code.tsv`), no `problem:` line. `giten_english.py` runs clean (exit 0). Read the output in full: a block it refuses prints a `problem:` line and stays Japanese.

## Where the translation stands

| What | Rows | State |
|---|---|---|
| Script rows with English (exact `S:` IDs) | 31,625 of 32,080 | in the game |
| Lone calls left to print their bank entry (D145) | 455 | on purpose: menus and dots, English in `bank.tsv` |
| Dictionary entries (`bank.tsv`) | 31 (15 new) | in the game |
| Kept-code dictionary entries (`bank_code.tsv`) | 1 (`B:4:7`, the stairs prompt) | in the game (D151) |
| Names | 1,936 | in the game; items and skills whole (D148), demon and area names and conditions with short forms where they have one |
| Item and skill descriptions | 1,053 | in the game |
| Program strings | 200 | in the game (69 hidden and 5 kept as they are need nothing) |
| Cut content (D146) | 322 | needs no English |
| Rows left out on purpose | 0 | stay Japanese (D149) |

Each line still without English, with the reason, is in `docs/UNTRANSLATED_LINES.md`.

## Requests

The item numbers are stable. The code side answers in `docs/TRANSLATION_CODE_STATUS.md` (branch `m7-playthrough`); the state of each item is summed up here. No item is open.

1. **Bank 3 as printed in battle.** Done (D144). The battle lines are written in its notation (`translation/work/en_data/ms00dc.txt` to `ms00de.txt`).
2. **Bank entries in the re-inserter.** Done (D144). `translation/en/bank.tsv` holds 31 entries, 15 of them new: bank 3 entries 27 to 39 (whole sentences where English word order differs, a target-side phrase in place of the kept-code entry 3:6, and entry 38, which prints nothing, for lines that must hold no text) and bank 7 entries 145 and 146 (item 13).
3. **I-030, the 8 blocks.** Closed (D146): cut content. Nothing reads `translation/work/pending/` now.
4. **Names, descriptions and program strings.** Done (D143).
5. **Lone dictionary calls as rows.** Done (D145). 207 of the new rows have English; 455 keep their call on purpose (section 3 of `docs/UNTRANSLATED_LINES.md`); those inside the left-out passages are left out with them.
6. **English made only of spaces.** Done (D143).
7. **The English text path.** Done (D143). Still to see on screen: the radio window (66) and the choices (94), and numbers printed by scripts.
8. **An English ROM and a scene jump.** Done (D143).
9. **Room for the full names.** Done for items, skills and the party's demon names (D148). Area names and conditions keep their short forms (the caption is part of the HUD picture; the conditions sit in a grid). The translator has dropped the item and skill short forms (2026-11-26).
10. **Images with text.** Done (D147): 10 pictures redrawn for the English ROM.
11. **The condition name in battle messages.** Done (D150): whole names in sentences, short forms in columns.
12. **A battle seen in English.** Done (D150): `tools/test/en_battle.sh`, frames in `translation/screens/battle/`. Not seen yet: a spell, an item used, spoils.
13. **The stairs prompt, a kept-code dictionary entry (`B:4:7`).** Done (D151): the inserter puts in a `bank-code` row whose English keeps the entry's shape, and `giten_english.py` reads `translation/en/bank_code.tsv`; the prompt reads in English in Shinjuku Underground. What the request was: `B:4:7` is `bank-code`: a `SWITCH_ON_VALUE_JUMP` on the stair cell picks the character for up or down (values 0x42 and 0x90 land on the first, 0x43 and 0x91 on the second, after a `JUMP` of 2), then the rest of the sentence and the yes-or-no prompt `{d4:0}` follow. The inserter refuses the row ("this entry is script code (bank-code), kept as it is"), so it cannot be in `bank.tsv`. The English is ready in `translation/en/bank_code.tsv` (same columns as `bank.tsv`): every opcode copied as it is; the two 2-byte characters the jumps land on replaced by the 2-byte calls `{d7:145}` and `{d7:146}` (in `bank.tsv`: the up and down sentences), so every jump keeps its target; the text after the second character is free (no jump crosses it; `PUSH_RETURN_TARGET` is relative). Assembled with `giten_bank.assemble`, the first 42 bytes keep the original layout. Needed: the inserter takes a `bank-code` row whose English assembles with the same opcodes and every jump landing on the same opcode or text (the script inserter's `same_shape` check, applied to a bank entry), or takes `bank_code.tsv` for this one entry.

## The owner's decisions

- The 0 script rows left out on purpose stay Japanese (D149).
- 9 additional rows (`ms6004` 2:2, `ms6012` 0:1), left out until then, are translated (owner, 2026-11-30), so D149 now covers 0 rows.

## Reporting back

When an item is done, record it as usual (`docs/HANDOFF.md`, `docs/DECISIONS.md`) and name the item number from this document. The translator then reruns `make_untranslated.py` and drops what is no longer needed.
