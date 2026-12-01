"""Name inserter: puts translated names and descriptions back into the game's data files
(code-side item 4 of the translation's requests; the extractor's N: rows, giten_text.names).

Reads translation/en/names.tsv (id japanese english fit) and writes every data file that changes,
re-encrypted, to --out (default build/text/raw, beside the re-inserter's script files; an ignored
build output that must never be committed, D132):

  N:race, N:pantheon, N:human-title, N:demon-class   et0000 records 2-5: name tables (u16 count,
                                                     u16 offsets, NUL-terminated strings)
  N:item, N:item-desc                                et0001: one record per item, its header,
  N:skill, N:skill-desc                              et0004: then name\\0 description\\0
                                                     (English item descriptions: a second
                                                     record of et0001, a table of their own)
  N:place                                            et000d record 1: a name table
  N:cell-label                                       et0101: a table whose entries are one byte,
                                                     then the label
  N:area                                             m????: the record's name, in its slot after
                                                     the header, or when longer after the levels
  N:object                                           p*: the 17-byte name field at byte 54

Each row's text is its `fit` column when that is filled (the short form that fits the narrowest
column the game prints that table in today, item 9), else its `english`; items and skills take
their `english` (WIDE_KINDS: the English build widens their lists, D148). An object name whose
`fit` differs goes in a table of whole names (--full-names) the English build shows. The text uses the
script notation (giten_script.encode): {x8197} becomes the bytes 81 97 (the skill list's split
mark, FilterTextMarks in fieldview.c), other characters code page 932.

Limits checked (a row over one is reported and left Japanese): a name or description fits the
0x100 buffer the game copies it into (itemrecord.c g_itemNameText, recordcache.c
s_skillViewName/s_skillViewDescription), an object name its 17-byte field with the NUL, a table
its u16 offsets, an area record the 0x2800-byte s_areaRecord (clock.c).

Usage: python3 -I tools/text/giten_names.py [--raw DIR] [--out DIR] [--names TSV]
       python3 -I tools/text/giten_names.py --check   (rebuilds every file from its own Japanese
                                                       and checks it comes out byte-identical)
"""
import argparse
import collections
import csv
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))  # python3 -I leaves the script's folder out
import giten_code_en  # noqa: E402  (c_literal)
import giten_script  # noqa: E402
import giten_text  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
TEXT_BUFFER = 0x100     # itemrecord.c, recordcache.c: names and descriptions are copied here
OBJECT_NAME = (54, 17)  # ObjectRecord.name: offset and size in a p* record, NUL included
AREA_RECORD = 0x2800    # clock.c s_areaRecord


# --- Encrypted records (datafile.c ReadCryptRecord, ReadCryptHandle) ----------------------------

def read_records(data):
    """The XOR records of one file, back to back, and any bytes after the last."""
    stream, out = giten_text.Crypt(data), []
    while stream.pos + 2 <= len(data):
        out.append(stream.record())
    return out, data[stream.pos:]


def crypt_record(body):
    """One record as on the disc: plain u16 length, then the bytes, each XORed with the previous
    cipher byte, the key starting as (length >> 8) ^ length."""
    key = ((len(body) >> 8) ^ len(body)) & 0xFF
    out = bytearray(struct.pack("<H", len(body)))
    for plain in body:
        key = plain ^ key
        out.append(key)
    return bytes(out)


def write_records(records, tail=b""):
    return b"".join(crypt_record(r) for r in records) + tail


# --- Tables --------------------------------------------------------------------------------------

def table_entries(handle):
    """u16 count, u16 offsets[count], then the entries back to back (each ends where the next
    starts; the last at the end of the handle). The extractor checked they are packed so."""
    count = struct.unpack_from("<H", handle)[0]
    offsets = list(struct.unpack_from("<%dH" % count, handle, 2))
    ends = offsets[1:] + [len(handle)]
    return [handle[o:e] for o, e in zip(offsets, ends)]


def build_table(entries):
    """The inverse of table_entries: offsets recomputed for entries of any length."""
    first = 2 + 2 * len(entries)
    offsets, pos = [], first
    for entry in entries:
        offsets.append(pos)
        pos += len(entry)
    if pos > 0xFFFF:
        raise ValueError("table of %d bytes is past its u16 offsets" % pos)
    return struct.pack("<H%dH" % len(entries), len(entries), *offsets) + b"".join(entries)


def split_strings(entry, start, count):
    """entry[:start] (a header), then `count` NUL-terminated strings, then what follows them."""
    strings, pos = [], start
    for _ in range(count):
        end = entry.index(0, pos)
        strings.append(entry[pos:end])
        pos = end + 1
    return entry[:start], strings, entry[pos:]


def join_strings(head, strings, rest):
    return head + b"".join(s + b"\0" for s in strings) + rest


# --- The rows ------------------------------------------------------------------------------------

# Tables whose columns the English build widens (item 9, D148): they take the whole `english`
# and leave the `fit` short form unused.
WIDE_KINDS = ("item", "skill")


def read_names(path, full_names=None):
    """{id: (japanese, text)} with text from fit, else english; rows without English left out.
    A WIDE_KINDS row takes its english. With full_names (a dict), an object row whose fit differs
    from its english adds {fit: english} to it: the 17-byte name field keeps the short form and the
    English build shows the whole name (FormatFullName, D148)."""
    rows = {}
    with open(path, encoding="utf-8", newline="") as f:
        reader = csv.reader(f, delimiter="\t", quoting=csv.QUOTE_NONE)
        header = next(reader)
        col = {name: header.index(name) for name in ("id", "japanese", "english", "fit") if name in header}
        for row in reader:
            if not row:
                continue
            get = lambda name: row[col[name]] if name in col and len(row) > col[name] else ""
            text = get("fit") or get("english")
            kind = get("id").split(":")[1] if get("id").count(":") >= 2 else ""
            if kind in WIDE_KINDS and get("english"):
                text = get("english")
            elif (kind == "object" and full_names is not None and get("fit") and get("english")
                  and get("fit") != get("english")):
                full_names.setdefault(get("fit"), set()).add(get("english"))
            if text:
                rows[get("id")] = (get("japanese"), text)
    return rows


class Names:
    """Replaces one table's strings by ID; counts what it did and collects problems."""

    def __init__(self, rows, check):
        self.rows, self.check = rows, check
        self.stats, self.problems = collections.Counter(), []

    def text(self, ident, old, limit):
        """The bytes for one string: in --check the old bytes, else the row's text encoded, or
        the old bytes when there is no row or the text breaks a limit."""
        if self.check or ident not in self.rows:
            return old
        try:
            new = giten_script.encode(self.rows[ident][1])
        except (ValueError, UnicodeEncodeError) as e:
            self.problems.append("%s: %s" % (ident, e))
            return old
        if b"\0" in new or len(new) >= limit:
            self.problems.append("%s: %d bytes, the field holds %d with its NUL" % (ident, len(new), limit))
            return old
        self.stats["strings"] += 1
        return new


def name_table(names, handle, kind, label_byte=False):
    """A table of plain names (et0000, et000d) or of a byte then a label (et0101)."""
    entries = table_entries(handle)
    out = []
    for k, entry in enumerate(entries):
        start = 1 if label_byte else 0
        head, (old,), rest = split_strings(entry, start, 1)
        out.append(join_strings(head, [names.text("N:%s:%d" % (kind, k), old, TEXT_BUFFER)], rest))
    return build_table(out)


def record_table(names, handle, kind, header, split=False):
    """et0001 (items: the header by kind, giten_text.ITEM_HEADER) and et0004 (skills: 20 bytes):
    each record's name and description. With split, the descriptions go to a table of their own
    (returned second) and each record keeps an empty one: the English item table would pass its
    u16 offsets (67,423 bytes against 65,535), so the N64 build reads the descriptions from a
    second record of et0001 when there is one (itemrecord.c LoadItemFiles, D143)."""
    entries = table_entries(handle)
    out, descriptions = [], []
    for k, entry in enumerate(entries):
        start = header if header is not None else 5 + giten_text.ITEM_HEADER.get(entry[4], 0)
        head, (name, desc), rest = split_strings(entry, start, 2)
        name = names.text("N:%s:%d" % (kind, k), name, TEXT_BUFFER)
        desc = names.text("N:%s-desc:%d" % (kind, k), desc, TEXT_BUFFER)
        if split:
            descriptions.append(desc + b"\0")
            desc = b""
        out.append(join_strings(head, [name, desc], rest))
    if split:
        return build_table(out), build_table(descriptions)
    return build_table(out)


def item_records(names, records):
    """et0001: the item table, and in English the descriptions as a second record (D143)."""
    if names.check:
        return [record_table(names, records[0], "item", None)] + records[1:]
    if len(records) != 1:
        raise ValueError("et0001 has %d records; the English layout adds the second" % len(records))
    return list(record_table(names, records[0], "item", None, split=True))


def area_record(names, record, ident):
    """An m???? record: u16, u16 name offset, u16 level count, u16 level offsets[count], the
    name, then the levels (clock.c DecodeAreaMap). The levels' own offsets (walls, warps,
    scripts...) count from the record's start too, so the levels must not move: a name that
    fits its slot is written there (NUL-padded); a longer one goes after the last level, and
    the name offset points there (DecodeAreaMap takes the name wherever it points)."""
    name_off = struct.unpack_from("<H", record, 2)[0]
    end = record.index(0, name_off)
    new = names.text(ident, record[name_off:end], TEXT_BUFFER)
    if len(new) <= end - name_off:
        out = record[:name_off] + new.ljust(end - name_off, b"\0") + record[end:]
    else:
        head = bytearray(record)
        struct.pack_into("<H", head, 2, len(record))
        out = bytes(head) + new + b"\0"
    if len(out) > AREA_RECORD:
        names.problems.append("%s: area record of %d bytes, the buffer holds %d" % (ident, len(out), AREA_RECORD))
        return record
    return out


def object_record(names, record, ident):
    """A p* record: the name is a fixed 17-byte field (16 bytes and a NUL), padded with NULs."""
    at, size = OBJECT_NAME
    field = record[at:at + size]
    old = field.split(b"\0")[0]
    new = names.text(ident, old, size)
    if new == old:
        return record
    return record[:at] + new.ljust(size, b"\0") + record[at + size:]


# --- Files ---------------------------------------------------------------------------------------

def rebuild(names, raw):
    """{relative path: (old bytes, new bytes)} for every file that holds names."""
    files = {}

    def one(rel, change):
        data = (raw / rel).read_bytes()
        records, tail = read_records(data)
        files[rel] = (data, write_records(change(records), tail))

    def et0000(records):
        kinds = {2: "race", 3: "pantheon", 4: "human-title", 5: "demon-class"}
        return [name_table(names, r, kinds[i]) if i in kinds else r for i, r in enumerate(records)]

    one("et/et0000.bin", et0000)
    one("et/et0001.bin", lambda rs: item_records(names, rs))
    one("et/et0004.bin", lambda rs: [record_table(names, rs[0], "skill", 20)] + rs[1:])
    one("et/et000d.bin", lambda rs: rs[:1] + [name_table(names, rs[1], "place")] + rs[2:])
    one("et/et0101.bin", lambda rs: [name_table(names, rs[0], "cell-label", label_byte=True)] + rs[1:])
    for path in sorted((raw / "m").glob("m[0-9a-f][0-9a-f][0-9a-f][0-9a-f].bin")):
        ident = "N:area:%s" % path.stem
        one("m/" + path.name, lambda rs, i=ident: [area_record(names, rs[0], i)] + rs[1:])
    for path in sorted((raw / "p").glob("p*.bin")):
        ident = "N:object:%s" % path.stem
        one("p/" + path.name, lambda rs, i=ident: [object_record(names, rs[0], i)] + rs[1:])
    return files


def write_full_names(path, full_names, problems):
    """The English build's table of whole demon names (character.c FormatFullName, D148): one
    {"short form", "whole name"}, line per object name the 17-byte field cannot hold, sorted. A
    short form with two different whole names is a problem and left out. Always written, empty
    when no name is short, because the English build includes it."""
    lines = []
    for fit in sorted(full_names):
        wholes = sorted(full_names[fit])
        if len(wholes) > 1:
            problems.append("object short form %r stands for %d different names" % (fit, len(wholes)))
            continue
        try:
            short, whole = giten_script.encode(fit), giten_script.encode(wholes[0])
        except (ValueError, UnicodeEncodeError) as e:
            problems.append("object short form %r: %s" % (fit, e))
            continue
        lines.append("{%s, %s},\n" % (giten_code_en.c_literal(short), giten_code_en.c_literal(whole)))
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("".join(lines), encoding="ascii")


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--raw", default=str(ROOT / "build/assets/work/raw"))
    parser.add_argument("--out", default=str(ROOT / "build/text/raw"))
    parser.add_argument("--names", default=str(ROOT / "translation/en/names.tsv"))
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--full-names", default=str(ROOT / "build/text/gen/full_names.inc"),
                        help="the C table of whole demon names the English build includes (D148)")
    args = parser.parse_args()
    full_names = {}
    rows = {} if args.check else read_names(args.names, full_names)
    names = Names(rows, args.check)
    if not args.check:
        write_full_names(Path(args.full_names), full_names, names.problems)
    files = rebuild(names, Path(args.raw))
    out, stats = Path(args.out), names.stats
    for rel, (old, new) in files.items():
        if args.check:
            stats["files_identical" if old == new else "files_different"] += 1
        elif new != old:
            target = out / rel
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(new)
            stats["files_written"] += 1
    if not args.check:
        known = {i for i in rows}
        used_kinds = ("race", "pantheon", "human-title", "demon-class", "item", "item-desc", "skill",
                      "skill-desc", "place", "cell-label", "area", "object")
        stray = [i for i in known if i.split(":")[1] not in used_kinds]
        if stray:
            names.problems.append("rows of unknown kinds: %s" % stray[:5])
    for line in names.problems:
        print("problem:", line)
    print(dict(stats), "rows with English:", len(rows))
    return 1 if names.problems or stats["files_different"] else 0


if __name__ == "__main__":
    sys.exit(main())
