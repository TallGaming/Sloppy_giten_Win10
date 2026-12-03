"""Re-inserter: puts translated script lines back into the game's script files (D133).

Reads one or more TSV files of translations (a header row, then rows whose first column is a
script line's ID from tools/text/giten_text.py, S:<file>:<block>:<k>:<offset>, and whose
"english" column is the new text) and writes every script file that changes, re-encrypted, to
--out (default build/text/raw/m and build/text/raw/et, an ignored build output). Lines without a
translation keep their Japanese.

The new text uses the extractor's notation: {n} new line, {dN:E} a dictionary call (a "=word"
after it is ignored), {alt} {/alt} {fast} {/fast} {half-on} {half-off} {delay-on} {delay-off}
{choice} the text-only opcodes, {xHHHH} a raw character code. Other characters are encoded in
code page 932; English letters are its half-width characters (8 pixels wide on screen).

Each changed entry is rebuilt with every jump inside it re-aimed (giten_script.Block.patch), and
the result is walked again: a block that no longer walks the same way is refused, not written.

Usage: python3 -I tools/text/giten_insert.py [--raw DIR] [--out DIR] TRANSLATION.tsv ...
       python3 -I tools/text/giten_insert.py --check    (puts every Japanese line back and checks
                                                         that every file comes out byte-identical)
"""
import argparse
import collections
import csv
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))  # python3 -I leaves the script's folder out
import giten_bank  # noqa: E402
import giten_script  # noqa: E402
import giten_text  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def read_translations(paths, banks=None):
    """{(file, block, k): {offset: text}} from the TSV files; IDs that are not exact script
    lines are counted and skipped. Bank rows (B:<bank>:<entry>, translation/en/bank.tsv) go to
    banks[(bank, entry)] when a dict is given (code-side item 2)."""
    found, skipped = collections.defaultdict(dict), collections.Counter()
    for path in paths:
        with open(path, encoding="utf-8", newline="") as f:
            rows = csv.reader(f, delimiter="\t", quoting=csv.QUOTE_NONE)
            header = next(rows)
            column = header.index("english") if "english" in header else 1
            japanese = header.index("jp") if "jp" in header else None
            for row in rows:
                if not row or len(row) <= column or not row[column]:
                    continue
                # English made only of spaces counts when it differs from the Japanese: a row
                # whose Japanese is a full-width space becomes a half-width one (code-side item 6).
                if not row[column].strip() and (japanese is None or len(row) <= japanese
                                                or row[column] == row[japanese]):
                    continue
                parts = row[0].split(":")
                if parts[0] == "B" and len(parts) == 3 and banks is not None:
                    banks[(int(parts[1]), int(parts[2]))] = row[column]
                    continue
                if parts[0] != "S" or len(parts) != 5:
                    skipped[parts[0]] += 1
                    continue
                found[(parts[1], int(parts[2]), int(parts[3]))][int(parts[4])] = row[column]
    return found, skipped


def bank_entries(walker, bank, entries, wanted, check, stats, problems):
    """Bank `bank`'s entries with the English of `wanted` ({entry number: notation}; with
    check, every insertable entry's own notation) assembled in (giten_bank.assemble). An entry
    is found by its number, as the game finds it; a number the bank lacks is added (up to 255).
    A `bank-code` entry (jumps outside the notation) is put in only when its English keeps the
    entry's code_shape (D151)."""
    out, have = list(entries), {number: i for i, (number, flag, _) in enumerate(entries)}
    if check:
        wanted = {}
        for number, flag, code in entries:
            kind, text = giten_bank.render(code, walker)
            if kind == "bank":
                wanted[number] = text
    for number, text in sorted(wanted.items()):
        if not 0 <= number <= 255:
            problems.append("B:%d:%d: entry numbers go to 255" % (bank, number))
            continue
        kept_code = number in have and giten_bank.render(entries[have[number]][2], walker)[0] != "bank"
        try:
            code = giten_bank.assemble(text)
            walker.walk(code)
        except (giten_bank.BankError, giten_script.WalkError, ValueError, UnicodeEncodeError) as e:
            problems.append("B:%d:%d: %s" % (bank, number, e))
            continue
        if kept_code and not entries[have[number]][2].endswith(b"\x00") and code.endswith(b"\x00"):
            code = code[:-1]  # assemble adds END; a kept-code entry may have none (B:4:7 ends in a RETURN)
        if kept_code and code_shape(walker, entries[have[number]][2]) != code_shape(walker, code):
            problems.append("B:%d:%d: this entry is script code (bank-code); the English must keep "
                            "its opcodes and every jump's landing place (code_shape)" % (bank, number))
            continue
        if number in have:
            i = have[number]
            out[i] = out[i][:2] + (code,)
        else:
            out.append((number, None, code))
            stats["bank_entries_added"] += 1
        stats["bank_entries"] += 1
    return out


def code_shape(walker, code):
    """A bank-code entry's shape (code-side item 13, D151): its opcodes in order, text and
    dictionary calls left out (they may change freely, like a script line's), each opcode
    with its bytes, except that an opcode with jumps keeps only what each jump lands on: an
    opcode (by its place among the shape's opcodes), text, a dictionary call or a text opcode
    such as a new line ("text", giten_bank.RENDERED), or
    the entry's end. A row whose English has the same shape is put in (translation/en/
    bank_code.tsv, the stairs prompt B:4:7): every jump still reaches its own case."""
    tokens = walker.walk(code)
    plain = [t for t in tokens if t[0] == "op" and t[3] not in giten_bank.RENDERED]
    place = {t[1]: i for i, t in enumerate(plain)}
    texts = {t[1] for t in tokens if t[0] == "text" or t[3] in giten_bank.RENDERED}
    shape = []
    for t in plain:
        if t[4]:
            lands = [place.get(target, "text" if target in texts else
                               "end" if target == len(code) else "inside") for _, target in t[4]]
            shape.append((t[3], tuple(lands)))
        else:
            shape.append((t[3], code[t[1]:t[2]]))
    return shape


def same_shape(walker, before, after, k):
    """Entry k walks after the change with the same opcodes outside its lines of text, each jump
    landing on the same opcode (or on a line of text), and as many lines. The new lines, the
    dictionary calls and the text-only opcodes inside a line may change freely."""
    def shape(block):
        a, tokens, runs = block.view(k)
        in_line = {t[1] for t in tokens for s, e in runs if s <= t[1] - a < e}
        kind = {t[1]: ("text" if t[1] in in_line or t[0] == "text" else t[3]) for t in tokens}
        ops = [(t[3], [kind.get(target, "outside") for _, target in t[4]])
               for t in tokens if t[0] == "op" and t[1] not in in_line]
        return ops, len(runs)
    return shape(before) == shape(after)


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("translations", nargs="*")
    parser.add_argument("--raw", default=str(ROOT / "build/assets/work/raw"))
    parser.add_argument("--out", default=str(ROOT / "build/text/raw"))
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    raw, out = Path(args.raw), Path(args.out)
    walker = giten_script.Walker(giten_script.load_grammar())
    banks = {}
    wanted, skipped = read_translations(args.translations, banks)
    files = sorted((raw / "m").glob("ms*.bin")) + sorted((raw / "et").glob("id*.bin"))
    stats, problems = collections.Counter(), []
    for path in files:
        data = path.read_bytes()
        blocks, _ = giten_text.script_blocks(data)
        changed = False
        for b, entries in enumerate(blocks):
            todo = {k: v for (f, bb, k), v in wanted.items() if f == path.stem and bb == b}
            if not entries or not (todo or args.check):
                continue
            block = giten_script.Block(walker, entries)
            try:
                block.view(0)
            except giten_script.WalkError as e:
                if todo:
                    problems.append("%s:%d does not walk (%s): %d lines left in Japanese" % (
                        path.stem, b, e, sum(len(v) for v in todo.values())))
                continue
            new_entries = list(entries)
            if args.check:  # every line back as it was
                todo = {k: {s: giten_script.render(entries[k][2][s:e]) for s, e in block.view(k)[2]}
                        for k in range(len(entries))}
            for k, lines in sorted(todo.items()):
                if k >= len(entries):
                    problems.append("%s:%d:%d: no such entry" % (path.stem, b, k))
                    continue
                try:
                    replace = {offset: giten_script.encode(text) for offset, text in lines.items()}
                    new_entries[k] = entries[k][:2] + (block.patch(k, replace),)
                    stats["lines"] += len(replace)
                except (giten_script.WalkError, ValueError) as e:
                    problems.append("%s:%d:%d: %s" % (path.stem, b, k, e))
            after = giten_script.Block(walker, new_entries)
            try:
                bad = [k for k in todo if k < len(entries) and not same_shape(walker, block, after, k)]
            except giten_script.WalkError as e:
                bad = ["walk: %s" % e]
            if bad:
                problems.append("%s:%d refused, entries changed shape: %s" % (path.stem, b, bad[:5]))
                continue
            # D165: the game's loader (scriptvars.c ResizeScriptEntry, English build) keeps an
            # entry's length and the assembled block (0x400 + one entry per number) in 16 bits;
            # 0xFFFF is also the conditional-entry marker. A block past either stays Japanese.
            longest = {}
            for number, _, code in new_entries:
                longest[number] = max(longest.get(number, 0), len(code))
            total = 0x400 + sum(longest.values())
            if max(longest.values()) >= 0xFFFF or total > 0xFFFF:
                problems.append("%s:%d refused, too big for the game: longest entry %d, block %d bytes" % (
                    path.stem, b, max(longest.values()), total))
                continue
            if new_entries != entries:
                blocks[b] = new_entries
                changed = True
        if path.stem.startswith("ms7f") and blocks:
            bank = int(path.stem[4:], 16)
            todo = {e: t for (n, e), t in banks.items() if n == bank}
            if todo or args.check:
                new_entries = bank_entries(walker, bank, blocks[0], todo, args.check, stats, problems)
                if new_entries != blocks[0]:
                    blocks[0] = new_entries
                    changed = True
        rebuilt = b"".join(giten_script.encode_block(e) for e in blocks)
        if args.check:
            stats["files_identical" if rebuilt == data else "files_different"] += 1
        elif changed:
            target = out / path.parent.name / path.name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(rebuilt)
            stats["files_written"] += 1
    for line in problems:
        print("problem:", line)
    print(dict(stats), "skipped IDs:", dict(skipped))
    return 1 if problems or stats["files_different"] else 0


if __name__ == "__main__":
    sys.exit(main())
