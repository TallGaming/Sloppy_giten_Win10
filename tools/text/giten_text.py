"""Text extractor for the Windows version's player-visible Japanese text (D132).

Reads the disc's data files where the asset build left them (build/assets/work/raw, the bytes as
on the disc) and the string literals in the decomp's source, and writes one TSV file per kind of
text into an ignored folder (default translation/source/). Game text is never committed
(AGENTS.md section 4): the dump stays local, for the translator.

Every line gets a stable ID, so a translation can be matched back to its place later:
  script   S:<file>:<block>:<k>:<offset>       a line of text: entry k of the block (in file
                                               order; the entry's number is its own column),
                                               starting <offset> bytes into it (D133, exact)
           A:<file>:<block>:<k>:<offset>       the same, approximate, in the few blocks the
                                               walker cannot read yet: not insertable
  bank     B:<bank>:<entry>                    a dictionary word (ms7f00-ms7f07)
  names    N:<table>:<index>                   a name or description from a data table
  source   C:<path>:<line>:<n>                 a Shift-JIS literal compiled into the program

Formats (docs/TRANSLATION_MERGE_NOTES.md, "Text formats"):
  * XOR record: u16 length (plain), then the bytes, each XORed with the previous cipher byte; the
    key starts as (length >> 8) ^ length (src/File/datafile.c).
  * Script block: u16 size seeds the key; u16 entry count; per entry u8 number, u16 length (or
    0xFFFF, u8 flag bank, u8 flag index, u16 length), then the code (src/Script/scriptvars.c).
  * Script code: a printable code page 932 character is text; any other byte is an opcode.
    0x01-0x08 + one byte call a dictionary entry of ms7f00-ms7f07; 0x0A is a new line;
    0x1D/0x1E/0x1F + one byte are extended opcodes (src/Script/scriptvm.c, scriptctx.c).

Script lines come from the exact walker (tools/text/giten_script.py, D133): a line is a stretch of
characters, new lines, dictionary calls and text-only opcodes, split where a jump lands. In the
blocks the walker cannot read yet, runs() below guesses them (A: IDs): the longest stretch of
printable characters with a full-width character or two half-width katakana. Speakers are not
known to the script format and are left for the translator.

Usage: python3 -I tools/text/giten_text.py [--raw DIR] [--out DIR]
"""
import argparse
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))  # python3 -I leaves the script's folder out
import giten_bank  # noqa: E402
import giten_script  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]

# Extended opcodes (prefix 0x1F, then this byte) that take no operand and only change how text
# is shown, so they can sit inside a run (include/Script/Opcode.h, scriptvm.c).
INLINE_OPS = {
    (0x1F, 0x36): "{half-off}", (0x1F, 0x37): "{half-on}",
    (0x1F, 0xD0): "{alt}", (0x1F, 0xD1): "{/alt}", (0x1F, 0xD2): "{fast}", (0x1F, 0xD3): "{/fast}",
    (0x1F, 0xFA): "{delay-on}", (0x1F, 0xFB): "{delay-off}", (0x1F, 0xB2): "{choice}",
}


class Crypt:
    """One XOR-encrypted stream: the key carries on from read to read (datafile.c)."""

    def __init__(self, data, pos=0):
        self.data, self.pos, self.key = data, pos, 0

    def seed(self, value):
        self.key = ((value >> 8) ^ value) & 0xFF

    def plain16(self):
        value = struct.unpack_from("<H", self.data, self.pos)[0]
        self.pos += 2
        return value

    def read(self, count):
        out = bytearray()
        for cipher in self.data[self.pos:self.pos + count]:
            out.append(cipher ^ self.key)
            self.key = cipher
        if len(out) != count:
            raise ValueError("record runs past the end of the file")
        self.pos += count
        return bytes(out)

    def byte(self):
        return self.read(1)[0]

    def word(self):
        return struct.unpack("<H", self.read(2))[0]

    def record(self):
        """A whole XOR record: plain u16 length, then that many encrypted bytes."""
        length = self.plain16()
        self.seed(length)
        return self.read(length)


def is_lead(c):
    return 0x81 <= c <= 0x9F or 0xE0 <= c <= 0xFC


def is_single(c):
    return 0x20 <= c <= 0x7E or 0xA1 <= c <= 0xDF


def text_char(code, i):
    """Length of the printable character at code[i] (IsScriptTextChar, scriptctx.c), or 0."""
    c = code[i]
    if is_lead(c):
        if i + 1 < len(code) and 0x40 <= code[i + 1] <= 0xFC and code[i + 1] != 0x7F:
            return 2
        return 0
    return 1 if is_single(c) else 0


def sjis(raw):
    return raw.decode("cp932", "replace")


def script_blocks(data):
    """All script blocks of one file (several back to back in ms6xxx and id files)."""
    blocks, pos = [], 0
    while pos + 2 <= len(data):
        stream = Crypt(data, pos)
        size = stream.plain16()
        if size == 0:
            break
        stream.seed(size)
        entries = []
        for _ in range(stream.word()):
            number, length, flag = stream.byte(), stream.word(), None
            if length == 0xFFFF:
                flag = (stream.byte(), stream.byte())
                length = stream.word()
            entries.append((number, flag, stream.read(length)))
        blocks.append(entries)
        pos = stream.pos
    return blocks, pos


def runs(code, word=None, needed=2):
    """The text runs of one script entry: (offset, raw bytes, display text, opcode after it).

    Display text spells out new lines as {n} and dictionary calls as {dN:E=word} (word(key) gives
    a dictionary word's text, or None), so the translator reads whole sentences. A run counts as
    text when its full-width characters plus spelled-out words reach `needed`, or it has that many
    half-width katakana; other stretches (most likely operand bytes) come back with display text
    None, for the report. A lone half-width character at the start of a run, before full-width
    text, is taken as the previous opcode's operand and left out."""
    out, i = [], 0
    while i < len(code):
        start, parts, wide, kana = i, [], 0, 0
        while i < len(code):
            c = code[i]
            n = text_char(code, i)
            if n:
                wide += n == 2
                kana += n == 1 and 0xA1 <= c <= 0xDF
                parts.append((sjis(code[i:i + n]), n))
                i += n
            elif c == 0x0A:
                parts.append(("{n}", 0))
                i += 1
            elif 0x01 <= c <= 0x08 and i + 1 < len(code):
                text = word((c - 1, code[i + 1])) if word else None
                parts.append(("{d%d:%d%s}" % (c - 1, code[i + 1], "=" + text if text else ""), 0))
                wide += 1 if text else 0
                i += 2
            elif c == 0x1F and i + 1 < len(code) and (c, code[i + 1]) in INLINE_OPS:
                parts.append((INLINE_OPS[(c, code[i + 1])], 0))
                i += 2
            else:
                break
        if len(parts) > 1 and parts[0][1] == 1 and parts[1][1] != 1:
            kana -= 0xA1 <= code[start] <= 0xDF
            parts.pop(0)
            start += 1
        if i > start:
            raw = code[start:i]
            counts = wide >= needed or kana >= needed
            parts = [p[0] for p in parts]
            after = code[i] if i < len(code) else None
            if after in (0x1D, 0x1E, 0x1F) and i + 1 < len(code):
                after = {0x1F: 0x100, 0x1E: 0x200, 0x1D: 0x300}[after] + code[i + 1]
            out.append((start, raw, "".join(parts) if counts else None, after))
        else:
            i += 1  # an opcode byte (its operands, if any, are skipped one byte at a time)
    return out


def read_bank(raw):
    """Dictionary words of ms7f00-ms7f07 (giten_bank.py): returns word(key) -> a plain reading
    for (bank, entry), with calls inside a word spelled out too (words call other words), for
    the =word of a call in the script dump; and the rows for bank.tsv, each entry in the bank
    notation ({ally:target}A{else}B{/ally}, {name:actor}...), kind `bank` (insertable) or
    `bank-code` (other jumps: for reading only). Banks are found by entry number, as the game
    finds them (ScriptCode ranges)."""
    walker = giten_script.Walker(giten_script.load_grammar())
    notation = {}
    for n in range(8):
        path = raw / "m" / ("ms7f%02x.bin" % n)
        if path.exists():
            blocks, _ = script_blocks(path.read_bytes())
            for number, flag, code in blocks[0]:
                notation[(n, number)] = giten_bank.render(code, walker) + (code,)
    cache = {}
    call = re.compile(r"\{d(\d+):(\d+)\}")

    def word(key):
        if key not in cache:
            cache[key] = None  # stops a word that calls itself
            if key in notation:
                text = call.sub(lambda m: word((int(m.group(1)), int(m.group(2)))) or "",
                                notation[key][1])
                cache[key] = giten_bank.reading(text) or None
        return cache[key]

    rows = [("B:%d:%d" % key, kind, text, code.hex()) for key, (kind, text, code) in notation.items()]
    return word, rows


def name_table(handle):
    """u16 count, u16 offsets[count], then NUL-terminated strings (fieldobj.c)."""
    count = struct.unpack_from("<H", handle)[0]
    offsets = struct.unpack_from("<%dH" % count, handle, 2)
    return [handle[o:handle.index(0, o)] for o in offsets]


# Bytes of an item record's header after its i32 price and u8 kind, by kind: the sum of the
# fields DecodeItemRecord (src/Game/itemrecord.c) reads before the name.
ITEM_HEADER = {1: 16, 2: 8, 3: 11, 4: 18, 5: 12, 6: 8, 7: 8, 8: 7, 9: 24, 10: 7, 11: 27, 12: 18,
               13: 9, 14: 13, 15: 13, 16: 13, 17: 13, 18: 13, 19: 11}


def record_table(handle, header):
    """u16 count, u16 offsets[count]; each record is a header, then name\\0 description\\0
    (skills: a 20-byte header, recordcache.c; items: header=None, by kind, ITEM_HEADER).
    Returns (name, description) pairs."""
    count = struct.unpack_from("<H", handle)[0]
    offsets = struct.unpack_from("<%dH" % count, handle, 2)
    pairs = []
    for off in offsets:
        start = off + header if header is not None else off + 5 + ITEM_HEADER.get(handle[off + 4], 0)
        end = handle.index(0, start)
        pairs.append((handle[start:end], handle[end + 1:handle.index(0, end + 1)]))
    return pairs


def names(raw):
    rows = []

    def add(ident, kind, text):
        if text:
            rows.append((ident, kind, sjis(text), text.hex()))

    et0 = Crypt((raw / "et" / "et0000.bin").read_bytes())
    handles = [et0.record() for _ in range(6)]
    for index, kind in ((2, "race"), (3, "pantheon"), (4, "human-title"), (5, "demon-class")):
        for k, text in enumerate(name_table(handles[index])):
            add("N:%s:%d" % (kind, k), kind, text)
    for kind, file, header in (("item", "et0001.bin", None), ("skill", "et0004.bin", 20)):
        handle = Crypt((raw / "et" / file).read_bytes()).record()
        for k, (name, desc) in enumerate(record_table(handle, header)):
            add("N:%s:%d" % (kind, k), kind, name)
            add("N:%s-desc:%d" % (kind, k), kind + "-desc", desc)
    places = Crypt((raw / "et" / "et000d.bin").read_bytes())
    place_handles = [places.record() for _ in range(2)]  # grid, names (worldtravel.c)
    for k, text in enumerate(name_table(place_handles[1])):
        add("N:place:%d" % k, "place", text)
    labels = Crypt((raw / "et" / "et0101.bin").read_bytes()).record()
    count = struct.unpack_from("<H", labels)[0]
    for k, off in enumerate(struct.unpack_from("<%dH" % count, labels, 2)):
        add("N:cell-label:%d" % k, "cell-label", labels[off + 1:labels.index(0, off + 1)])
    for path in sorted((raw / "m").glob("m[0-9a-f][0-9a-f][0-9a-f][0-9a-f].bin")):
        record = Crypt(path.read_bytes()).record()
        off = struct.unpack_from("<H", record, 2)[0]
        add("N:area:%s" % path.stem, "area", record[off:record.index(0, off)])
    for path in sorted((raw / "p").glob("p*.bin")):
        record = Crypt(path.read_bytes()).record()
        add("N:object:%s" % path.stem, "object", record[54:54 + 17].split(b"\0")[0])
    return rows


LITERAL = re.compile(rb'"((?:[^"\\\n]|\\.)*)"')


def c_string(body):
    """The bytes of a C string literal's body (octal, hex and simple escapes)."""
    out, i = bytearray(), 0
    simple = {b"n"[0]: 10, b"t"[0]: 9, b"r"[0]: 13, b"0"[0]: 0, b"\\"[0]: 92, b'"'[0]: 34, b"'"[0]: 39}
    while i < len(body):
        c = body[i]
        if c != 0x5C:
            out.append(c)
            i += 1
            continue
        nxt = body[i + 1]
        m = re.match(rb"[0-7]{1,3}", body[i + 1:i + 4])
        if m:
            out.append(int(m.group(), 8) & 0xFF)
            i += 1 + len(m.group())
        elif nxt == 0x78:
            m = re.match(rb"[0-9a-fA-F]+", body[i + 2:])
            out.append(int(m.group(), 16) & 0xFF)
            i += 2 + len(m.group())
        else:
            out.append(simple.get(nxt, nxt))
            i += 2
    return bytes(out)


# Source files and calls whose Japanese is never shown to the player.
NOT_SHOWN_FILES = ("src/Game/debugmenu.c", "src/Ui/windowtext.c")


def source_strings(data):
    """The string literals of one C file, outside comments, with adjacent literals joined as the
    compiler joins them ("ab" "cd", also across lines): (line, offset, body bytes, end) each, end
    being the offset just after the last closing quote (giten_code_en.py replaces that span)."""
    out, i, n = [], 0, len(data)
    while i < n:
        c = data[i]
        if data.startswith(b"//", i):
            i = data.find(b"\n", i)
            i = n if i < 0 else i
        elif data.startswith(b"/*", i):
            i = data.find(b"*/", i + 2)
            i = n if i < 0 else i + 2
        elif c == 0x27:  # character literal: skip, it may hold a quote
            m = re.match(rb"'(?:[^'\\\n]|\\.)*'", data[i:])
            i += len(m.group()) if m else 1
        elif c == 0x22:
            start, body = i, b""
            while True:
                m = LITERAL.match(data, i)
                body += m.group(1)
                i = m.end()
                gap = re.match(rb"\s*", data[i:]).end()
                if i + gap < n and data[i + gap] == 0x22:
                    i += gap
                    continue
                break
            out.append((data.count(b"\n", 0, start) + 1, start, body, i))
        else:
            i += 1
    return out


def literals(root):
    """Shift-JIS literals compiled into the program. A literal in a DebugTrace call or in a file
    the player never sees is marked code-hidden."""
    rows = []
    for path in sorted(list((root / "src").rglob("*.c")) + list((root / "src").rglob("*.cpp"))):
        rel = path.relative_to(root).as_posix()
        data = path.read_bytes()
        for k, (line, start, body, _end) in enumerate(source_strings(data)):
            text = c_string(body)
            if not any(b >= 0x80 for b in text):
                continue
            statement = data[max(data.rfind(b";", 0, start), data.rfind(b"{", 0, start),
                                 data.rfind(b"}", 0, start)) + 1:start]
            shown = rel not in NOT_SHOWN_FILES and b"DebugTrace" not in statement
            rows.append(("C:%s:%d:%d" % (rel, line, k), "code" if shown else "code-hidden",
                         sjis(text), text.hex()))
    return rows


def write(out, name, header, rows):
    with open(out / name, "w", encoding="utf-8", newline="\n") as f:
        f.write("\t".join(header) + "\n")
        for row in rows:
            f.write("\t".join(str(x).replace("\t", " ").replace("\n", "{n}") for x in row) + "\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--raw", default=str(ROOT / "build/assets/work/raw"))
    parser.add_argument("--out", default=str(ROOT / "translation/source"))
    args = parser.parse_args()
    raw, out = Path(args.raw), Path(args.out)
    out.mkdir(parents=True, exist_ok=True)

    word, bank_rows = read_bank(raw)
    walker = giten_script.Walker(giten_script.load_grammar())
    script_rows, report = [], {"files": 0, "blocks": 0, "entries": 0, "runs": 0, "text_bytes": 0,
                               "code_bytes": 0, "approximate_runs": 0, "approximate_blocks": [],
                               "left_over": {}}
    files = sorted((raw / "m").glob("ms*.bin")) + sorted((raw / "et").glob("id*.bin"))
    for path in files:
        if path.stem.startswith("ms7f"):
            continue
        data = path.read_bytes()
        blocks, used = script_blocks(data)
        if used != len(data):
            report["left_over"][path.name] = len(data) - used
        report["files"] += 1
        report["blocks"] += len(blocks)
        for b, entries in enumerate(blocks):
            block = giten_script.Block(walker, entries)
            try:
                if entries:
                    block.view(0)
                exact = True
            except giten_script.WalkError:
                exact = False  # this block does not walk yet: approximate lines, not insertable
                report["approximate_blocks"].append("%s:%d" % (path.stem, b))
            for k, (number, flag, code) in enumerate(entries):
                report["entries"] += 1
                report["code_bytes"] += len(code)
                condition = "flag %d:%d" % flag if flag else ""
                if exact:
                    for start, end in block.view(k)[2]:
                        report["runs"] += 1
                        report["text_bytes"] += end - start
                        script_rows.append(("S:%s:%d:%d:%d" % (path.stem, b, k, start), number, condition,
                                            giten_script.render(code[start:end], word),
                                            code[start:end].hex()))
                    continue
                for off, raw_text, display, after in runs(code, word):
                    if display is not None:
                        report["approximate_runs"] += 1
                        script_rows.append(("A:%s:%d:%d:%d" % (path.stem, b, k, off), number, condition,
                                            display, raw_text.hex()))
    name_rows = names(raw)
    code_rows = literals(ROOT)
    write(out, "script.tsv", ("id", "entry", "condition", "japanese", "bytes"), script_rows)
    write(out, "bank.tsv", ("id", "kind", "japanese", "bytes"), bank_rows)
    write(out, "names.tsv", ("id", "kind", "japanese", "bytes"), name_rows)
    write(out, "code.tsv", ("id", "kind", "japanese", "bytes"), code_rows)
    report["names"] = len(name_rows)
    report["code_literals"] = sum(1 for r in code_rows if r[1] == "code")
    report["code_hidden"] = sum(1 for r in code_rows if r[1] == "code-hidden")
    (out / "report.json").write_text(json.dumps(report, indent=1), encoding="utf-8")
    print(json.dumps({k: (len(v) if isinstance(v, (list, dict)) else v) for k, v in report.items()}))


if __name__ == "__main__":
    main()
