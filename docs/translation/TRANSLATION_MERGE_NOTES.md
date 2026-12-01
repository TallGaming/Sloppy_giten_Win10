# Translation Merge Notes

Start at `docs/TRANSLATION_INDEX.md` (the overview, status and translator brief); this file is the detailed reference.

# Source translation
- **An original English translation** from the Japanese (owner, 2026-11-23, `DECISIONS.md` D132), done by a separate translator session. It keeps honorifics, each speaker's tone and voice, and one name index for the whole game.
- **Sneikkimies' English patch for the PC-98 version** (romhacking.net 7343, v0.21-v0.3, 2024; `RESEARCH.md` R7) is not used or consulted. Reusing it needs its author's permission, which only the owner can ask for (D15).

## Where the work lives
- **Japanese dump:** `python3 -I tools/text/giten_text.py` writes `translation/source/` from `build/assets/work/raw` (run the asset build first) and the decomp's source. The folder is git-ignored: game text is never committed (`AGENTS.md` section 4).
- **Translation:** `translation/en/` in the same worktree (`~/giten-n64/build/port`), also ignored. The style guide (`docs/TRANSLATION_STYLE_GUIDE.md`) and the name index (`docs/TRANSLATION_NAMES.md`) are the translator's and are committed on branch `translation` (not yet merged into the port).

## Text formats (D132; read from the decomp, checked by the extractor)
- **XOR record** (`src/File/datafile.c`): u16 length, plain; then the bytes, each XORed with the key, which then becomes that cipher byte; the key starts as `(length >> 8) ^ length`. Every text-bearing file is XORed.
- **Script block** (`scriptvars.c` `ReadScriptBlock`): u16 size seeds the key; u16 entry count; per entry u8 number and u16 length (0xFFFF: u8 flag bank, u8 flag index, u16 length, loaded only when the flag matches), then the code. `ms6xxx` and `id` files hold up to 16 blocks. All 209 script files parse with no byte left over.
- **Script code** (`scriptctx.c`, `scriptvm.c`): a printable code page 932 character is drawn; any other byte is an opcode. `00` ends; `01`-`08 e` call entry `e` of the dictionary `ms7f00`-`ms7f07`; `0A` starts a new line; `1D`/`1E`/`1F xx` are extended opcodes. Text-only opcodes: `1F 36`/`37` half-width off/on, `1F D0`-`D3` other colour and fast text, `1F FA`/`FB` delay on/off, `1F B2` next choice, `1F BA` clear the window, `1E 10` wait. Names, numbers and race/item/skill names are printed by `1F 01 k`, `1F 02`, `1E 3E`.
- **The dictionary is compression, not a word list**: its 521 entries are mostly Japanese fragments (って, した, は、) and nest (an entry calls others). English lines must be written out in full; only whole names could still go through it.
- **Speakers** are printed inline as `Name：` at the start of a line, either as text or through a dictionary or name opcode.
- **Tables:** demons' race, pantheon, title and class names (`et0000`), items (`et0001`, 744 names and descriptions, header length by kind), skills (`et0004`, 309), world-map places (`et000d`, 221), field cell labels (`et0101`), area names (`m%04x`, 109), object names (`p*`, 432, 17-byte field).
- **Program strings:** 205 visible Shift-JIS literals in `src/` (stat labels, conditions, menus, units, the quit prompt), 69 hidden (debug).
- **Windows:** event text 76x6 half-width cells (two rows reserved), demon talk 52x4, message box 48x3; a cell is 8x16 px; a full-width character takes two cells. Wrapping is per character, with no word wrap; the English builds add one (N64, D143; Windows, D153).
- **Fonts:** bytes 0x20-0xDF draw from an 8x16 half-width table compiled into `fontwin32.cpp`, on Windows and on the N64 (the English N64 ROM draws its letters, digits and punctuation from `n64/include/en_halfwidth.h` instead, D152); full-width glyphs come from `font.bin` on the N64.

## Extractor output (`translation/source/`)
| File | Rows | IDs |
|---|---|---|
| `script.tsv` | 32,080 exact lines (761 of them a dictionary call standing alone, D145), plus 322 approximate ones in the 8 blocks that do not walk (I-030) | `S:file:block:k:offset` (k = the entry's place in the file, its number in the `entry` column; offset from the entry's start); `A:` for approximate lines. Japanese with `{n}` new lines, `{dN:E=word}` dictionary calls spelled out, `{alt}`, `{fast}`, `{choice}`, `{xHHHH}` for codes cp932 does not assign |
| `bank.tsv` | 521 dictionary entries: 506 `bank`, 15 `bank-code` (D144) | `B:bank:entry`, found by entry number; the `japanese` column in the bank notation (below) |
| `names.tsv` | 2,992 names and descriptions | `N:kind:index` |
| `code.tsv` | 274 program literals (205 shown) | `C:path:line:n` |
| `report.json` | counts and the blocks that do not walk | |

Each row keeps its exact bytes in hex. A line is split where a jump lands, so a sentence can come as two rows; translate each row as its part of the sentence. A dictionary call standing alone between opcodes (a yes-or-no word, slow dots, a particle) is a row of its own (D145, code-side item 5): its English replaces the call.

## Putting the English back (D133)
- **Translation files:** TSV, UTF-8, a header row with `id` first and an `english` column; one row per line, the ID copied from `script.tsv`. A line with no English keeps its Japanese.
- **Notation:** as in the dump. `{n}` starts a new line; `{dN:E}` calls a dictionary word (only for names; write grammar out in full); the `{alt}`... codes and `{xHHHH}` as in the Japanese. English letters are half-width (8 pixels).
- **Command:** `python3 -I tools/text/giten_insert.py translation/en/ms*.tsv translation/en/id*.tsv translation/en/bank*.tsv` (one table per script file, and the dictionary entries; `giten_english.py` runs it) writes the changed script files to `build/text/raw/m/` and `build/text/raw/et/`. `--check` puts every Japanese line back and checks that all 217 files come out byte-identical (passes).
- **How:** `tools/text/giten_script.py` walks each block with the operand table `tools/text/opcodes.json`, the way the game lays it out (`ResizeScriptEntry`: entries in number order, an absent entry one 0 byte). Each changed entry is rebuilt and every jump inside it re-aimed (u16 offset from the byte after it). The block is walked again and refused if any opcode or jump changed. No jump crosses entries in the 1,066 blocks that walk.
- **Checked:** byte-identical round trip of all 217 files; identity patches of 8,871 entries; every line of every walkable block replaced by text of another length keeps every entry's opcodes and jump targets (20,366 entries).

## Dictionary banks (D144, code-side items 1 and 2)
- **What a call is.** `{dN:E}` is CALL_BANK_SCRIPT (opcodes 0x01-0x08, then a byte): the game runs entry E of `ms7f0N` (`scriptvm.c`: file 0x7eff + opcode), found by its **number** (the `B:N:E` ID; up to 256 per bank). The same banks are used in and out of battle; nothing else is loaded in their place.
- **Banks 0-2 and 5-7** hold words (and calls to other words). **Bank 4** is a library of script code. **Bank 3** is the battle messages' grammar: its entries print one text or another by **who is in the party**.
- **The alternative mark** is the opcode `1E 5C` (IF_OBJECT_IS_ALLY, `scriptactor.c` `OpIfObjectIsAlly`) with an object: `EB` the battle **target**, `EC` the battle **actor** (`SCRIPT_REF_BATTLE_TARGET` -21, `SCRIPT_REF_BATTLE_ACTOR` -20). When that object is a **party member** the first text is printed and a JUMP skips the second; when it is an **enemy** the test jumps to the second. `1E 5D` is the inverse (printed only for an enemy). Example: `B:3:10` prints the verb form for *received* when the target is in the party (the party member took the damage) and the one for *dealt* when the target is an enemy; `B:3:9` picks one of two particles the same way. So a battle sentence's grammar follows whether its target (or actor) is one of yours.
- **The notation** (`tools/text/giten_bank.py`), used in `bank.tsv`'s `japanese` column and read back from `english`: `{ally:target}A{else}B{/ally}` (A for a party target, B for an enemy), `{ally:actor}...`, `{enemy:target}A{/enemy}`, `{name:actor}` / `{name:target}` (the full name), `{race:actor}` / `{race:target}` (the race, as an enemy is introduced: race, a full-width space, name), `{action}` (the skill or item being used), `{skill}` (the skill's name), `{op:HEX}` any other opcode as it is, plus the script notation (`{n}`, `{dN:E}`...). Tests nest; the END of an entry is implied.
- **In `script.tsv`** a call's `=word` now reads plainly, without braces: `{d3:10=[target in the party: A | otherwise: B]}`, nested words spelled out flat (D144 changed the displayed Japanese of 9,845 rows; IDs and bytes are unchanged; the dump before D144 is kept in `build/text/source-before-d144`).
- **`bank.tsv` kinds:** `bank` (506 entries) can be translated; `bank-code` (15: bank 3 entries 4, 6 and 26, which pick a name by the party's health, and 12 of bank 4) holds other jumps and is kept as it is.
- **English bank entries:** `translation/en/bank.tsv` (`id japanese english`), read by `giten_insert.py` with the script files (`giten_english.py` includes it). An entry may be of any length; a number the bank does not have yet (up to 255) is added, so English can have entries of its own (for example a whole battle sentence per case, called from the battle lines with `{d3:E}`). A `bank-code` row, an unclosed test or an unknown tag is reported as a `problem:` and left Japanese. `--check` reassembles every `bank` entry byte-identical (506; passes).
- **Not yet seen on screen:** an English bank-3 message in a battle (the field ROM's test fight ends at once; the rule is read from the game code and the round trip).

## Known obstacles
- **Shared data files.** Most game data files are byte-identical on the two discs (`CONTENT_PARITY_MANIFEST.md`, "Data files compared"). Where the patch changes a file that is identical on both discs, its translated version may carry over directly; check which files the patch changes before building the mapping.
- **No one-to-one mapping for changed files.** For files that differ between the versions (7 `ET`, 18 `M`, 41 `MS`, 37 `P`) and for text in the executables, match strings by content, not by position, and log every unmatched or ambiguous string in `CONTENT_PARITY_MANIFEST.md`.
- **Text rendering.** The Windows engine draws text as 16-pixel full-width Shift-JIS glyphs in a fixed character grid (decomp `src/Text/font.cpp`). English needs a half-width text path. Done: English letters are the half-width characters, and the English builds' text path is D143 (word wrap, full line width, half-width numbers).
- **Strings in code.** Some text is compiled into the executable as Shift-JIS literals, not stored in data files. For example the quit prompt 終了しますか？ in `MainWindowProc` (decomp `src/Platform/winmain.cpp`). Done: they are the `C:` rows of `code.tsv`, compiled in English from a generated copy of the source by `tools/text/giten_code_en.py` (D143).
- **Folder name.** `Giten-Megami-Tensei-Tokyo-Mokushiroku_Win_EN_Base-game` holds the Japanese Windows disc image (`DDSWin.img`), not an English version.

## Merge strategy (only if the owner records permission to use the PC-98 patch, D15)
1. Extract translated text from the PC-98 patch.
2. Map it to the Windows script and data formats, and to the string literals in code, using the text extractor/re-inserter.
3. Log any untranslated, unmatched or ambiguous strings in `CONTENT_PARITY_MANIFEST.md` for the owner to review later; this does not block.

## Encoding and insertion
- **Encoding:** Shift-JIS (code page 932) in both the executable and the data files.
- **Data-file text:** stored in framed records. The decomp's `docs/codecs.md` lists the record readers (raw and XOR) and the text-token reader; every text-bearing file is XORed ("Text formats" above).
- **String table format and insertion procedure:** decoded; see "Text formats", "Putting the English back" and "Dictionary banks" above.
- The text extractor is frozen once it has handled every text file; any later change to the mapping gets a `DECISIONS.md` row.
