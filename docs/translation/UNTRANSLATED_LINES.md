# Untranslated lines

Every line the English build still shows in Japanese, why, and where its English goes. Generated on 2026-11-30 by `translation/work/make_untranslated.py` (in the ignored `translation/` folder of the port worktree):

```
python3 -I translation/work/make_untranslated.py translation <docs worktree>/docs/UNTRANSLATED_LINES.md
```

Run it again after any change to the tables; every number here comes from the files. This document holds IDs and places only, because game text stays out of git. The same rows with their Japanese are in `translation/work/untranslated_lines.tsv` (columns: id, group, file, place, japanese, japanese_flat, english_goes_to, waiting_on), which is not committed.

## Totals

Script lines: 32,080 exact rows (`S:` IDs), 31,625 of them with English, and 322 approximate ones (`A:` IDs, cut content). Dictionary entries with English: 31 in `translation/en/bank.tsv` (15 of them new).

| Group | Lines | Waiting on | Section |
|---|---|---|---|
| Item and skill descriptions (`N:item-desc`, `N:skill-desc`) without English | 0 | Nothing: all 1,053 are written and in the game (D143) | [1](#1-item-and-skill-descriptions) |
| Script rows left out on purpose (the translator's limit) | 0 | Nothing: they stay Japanese (D149) | [2](#2-script-rows-left-out-on-purpose) |
| Lone dictionary calls that print their bank entry (D145) | 455 | Nothing: menus and dots print `bank.tsv` English, bank-4 calls are code | [3](#3-lone-dictionary-calls-that-print-their-bank-entry) |
| Battle messages (`ms00dc`, `ms00dd`, `ms00de`) without English | 0 | Nothing: all 450 have English (2026-11-25); not yet seen in a battle on screen | [4](#4-battle-messages) |
| Cut content: the 8 blocks that do not walk (D146) | 322 | Nothing: the owner left them out | [5](#5-cut-content-d146) |
| Program strings with no English by design | 74 | Nothing: 69 are never shown, 5 are symbols kept as they are | [6](#6-program-strings-with-no-english-by-design) |

Names (1,936), descriptions (1,053), program strings (200) and the 29 rows of full-width spaces go into the game since D143 (code-side items 4 and 6).

## How to add English

- **A script row with a table (`S:` ID):** in `translation/work/en_data/<file>.txt`, under the line `@entry <block>:<entry>`, add `offset|speaker|speaker_src|listener|english|notes` (the format is at the top of `ms0000.txt`; speakers as in the rows around it). Then, from the `translation/` folder: `python3 -I work/make_script_en.py . <file>` and `python3 -I work/join_widths.py en/<file>.tsv`, and run the re-insert check in `docs/HANDOFF.md`. The row lands in `translation/en/<file>.tsv`, column `english`, and its status is no longer `todo`. Names come from `docs/TRANSLATION_NAMES.md` and the voice from `docs/TRANSLATION_STYLE_GUIDE.md`.
- **A lone dictionary call (D145):** a row like any other; English in the row replaces the call. A row left without English keeps the call, which prints its bank entry: give the entry English in `translation/work/session/bank_en.txt` (`id|english|notes`) and run `python3 -I work/session/make_bank_en.py . work/session/bank_en.txt`, which writes `translation/en/bank.tsv`. A row must hold some text: English made only of `{n}` is not a line to the re-inserter, so write `{d3:38}{n}` (bank 3 entry 38 prints nothing).
- **A battle row:** in `translation/work/en_data/ms00dc.txt`, `ms00dd.txt` or `ms00de.txt`, as above; the grammar and the bank entries it calls are explained at the top of each file and in `docs/TRANSLATION_STYLE_GUIDE.md`.
- **A description:** one line `index|English|note` in `translation/work/names_en/item_desc.txt` or `skill_desc.txt`, then `python3 -I work/build_names.py . <docs worktree>/docs/TRANSLATION_NAMES.md`, which checks the limits and writes the row to `translation/en/names.tsv` with the same ID (descriptions stay out of the name index).

## 1. Item and skill descriptions

None left. All 744 item and 309 skill descriptions have English in `translation/en/names.tsv` (sources: `translation/work/names_en/item_desc.txt` and `skill_desc.txt`), and the game prints them (D143). The rules they follow are in `docs/TRANSLATION_STYLE_GUIDE.md`, "Item and skill descriptions".

## 2. Script rows left out on purpose

The reasons are in `docs/CONTENT_PARITY_MANIFEST.md`, "Text that cannot be translated yet". The rows around these are translated.

| File | Block:entry | Offsets | What it is | Why | English goes to |
|---|---|---|---|---|---|

## 3. Lone dictionary calls that print their bank entry

Since D145 every dictionary call that stands alone between opcodes is a row of its own. Those that make up a sentence with a name have English (207 rows written on 2026-11-25). These 455 stay without English on purpose: the call is kept and prints its dictionary entry, which has English in `translation/en/bank.tsv` (Yes/No, YES/NO, the dots), or is bank-4 code that prints a menu built from those words.

| Kind | Rows | What prints |
|---|---|---|
| menu | 161 | the choices Yes / No (`B:7:38`, `B:7:39`) or YES / NO (`B:0:37`, `B:0:38`) |
| dots | 242 | `...` (`B:1:8`, `B:1:9`, `B:7:114`), with the delay marks around them |
| bank-4 code | 52 | a yes-or-no prompt (`B:4:0`) or other code; no text of its own |

Lone calls inside the left-out passages (section 2) are counted there, not here.

## 4. Battle messages

None left. All 450 rows of `ms00dc`, `ms00dd` and `ms00de` have English (2026-11-25), written with the bank-3 notation of D144: one sentence per case, the same for a party member and an enemy where the Japanese allows, and 15 new bank-3 entries for word orders the Japanese does not have. The rules are in `docs/TRANSLATION_STYLE_GUIDE.md`, "Battle messages". Not yet seen in a battle on screen (code-side item 12).

## 5. Cut content (D146)

The 8 blocks that do not walk cannot run in the original game either; the owner left them out (D146), so their rows need no English. The English already written for `ms0031` and `ms0080` stays in `translation/work/pending/` (135 rows); nothing reads it.

| File | Block:entry | Rows | What it is |
|---|---|---|---|
| `ms0031` | 0:0 | 3 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:1 | 43 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:2 | 2 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:3 | 2 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:4 | 2 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:5 | 1 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:6 | 5 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:7 | 3 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:8 | 5 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:9 | 4 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:10 | 3 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:11 | 9 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:12 | 17 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:13 | 2 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:14 | 6 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:15 | 1 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:16 | 1 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:17 | 2 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:18 | 1 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:19 | 1 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:20 | 4 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:21 | 1 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:22 | 3 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:23 | 2 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:24 | 1 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:25 | 1 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:26 | 9 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0031` | 0:27 | 1 | The developers' placeholder script, never run: early drafts of story scenes |
| `ms0080` | 0:0 | 1 | Shopkeepers closed for the day (5 lines) |
| `ms0080` | 0:1 | 1 | Shopkeepers closed for the day (5 lines) |
| `ms0080` | 0:2 | 1 | Shopkeepers closed for the day (5 lines) |
| `ms0080` | 0:3 | 1 | Shopkeepers closed for the day (5 lines) |
| `ms0080` | 0:4 | 1 | Shopkeepers closed for the day (5 lines) |
| `ms610d` | 0:0 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:1 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:4 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:5 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:8 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:10 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:11 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:12 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:13 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:14 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:15 | 4 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:18 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:19 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:20 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:24 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:28 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:32 | 4 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:33 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:34 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:35 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:36 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:37 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:38 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:39 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:40 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:41 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:42 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:48 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:49 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:50 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:52 | 4 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:53 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:56 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:63 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:64 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:66 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:68 | 4 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:72 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:73 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:74 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:75 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:76 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:77 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:82 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:83 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:85 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:86 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:88 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:89 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:90 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:95 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:102 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:103 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:104 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:105 | 5 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:106 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:114 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:115 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:116 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:121 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:123 | 2 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:126 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:128 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:131 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 0:134 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 3:2 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 3:3 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 3:4 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms610d` | 3:6 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:0 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:1 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:2 | 4 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:3 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:6 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:9 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:10 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:11 | 5 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:16 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:17 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:19 | 4 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:21 | 4 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:24 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:25 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:26 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:27 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:29 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:30 | 3 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:31 | 5 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:37 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6200` | 0:38 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6500` | 0:0 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6500` | 0:1 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6500` | 0:3 | 1 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |
| `ms6500` | 0:5 | 5 | Demon talk menus; the dump's rows are cut wrongly or hold opcodes read as kanji |

## 6. Program strings with no English by design

In `translation/en/code.tsv`. Hidden: developers' notes and debug text that a player never sees. Keep: symbols.

| Status | IDs |
|---|---|
| hidden (69) | `src/Game/debugmenu.c` 41:4, 42:5, 43:6, 45:7, 48:8, 49:9, 50:10, 51:11, 52:12, 53:13, 54:14, 59:15, 60:16, 61:17, 62:18, 63:19, 64:20, 65:21, 66:22, 213:23, 250:24; `src/Game/fieldmain.c` 751:2; `src/Script/scriptactor.c` 652:20, 923:21, 936:22, 944:23, 954:24, 965:25, 990:26, 997:27, 1009:28, 1020:29, 1030:30, 1038:31, 1053:32, 1061:33, 1070:34, 1078:35, 1088:36, 1097:37, 1104:38, 1114:39, 1125:40, 1133:41, 1141:42; `src/Script/scriptvars.c` 164:0, 173:1, 183:2, 215:3, 238:4, 248:5, 266:6, 274:7, 284:8, 294:9, 305:10, 328:11, 343:12, 355:13, 392:14, 427:15, 469:16, 489:17, 501:18, 510:19, 519:20, 530:21, 538:22, 548:23 |
| keep (5) | `src/Game/character.c` 166:0; `src/Game/fieldscreen.c` 1084:15, 1098:16; `src/Text/windowtext.c` 61:0, 67:1 |

## What the translation still needs from the code side

All of it, with what each item is for and its state, is in one document: [`docs/TRANSLATION_CODE_REQUESTS.md`](TRANSLATION_CODE_REQUESTS.md) (generated with this file). All 13 items are done (D143-D151; item 3 closed as cut content); nothing is open.

The owner decided that the 0 rows left out on purpose stay Japanese (D149).
