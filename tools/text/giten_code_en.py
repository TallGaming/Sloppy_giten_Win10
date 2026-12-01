"""Program strings in English: a copy of the source tree for the English build (code-side item 4).

The game's own Shift-JIS string literals (menu labels, condition names, formats; the extractor's
C: rows, giten_text.literals) are compiled into the program. English text must never be
committed (D132), so the English build compiles them from a generated tree instead of src/:
--tree DIR (default build/text/tree, ignored) gets a symbolic link for every top-level entry of
the repository, and under src/ a link for every file except those with an English literal,
which are copied with the literals replaced. The Makefile builds from it with TEXT=en
(SOURCE_DIR, D143).

Reads translation/en/code.tsv (id jp ... english fit status ...). A row is put in when its
status is neither `hidden` (never shown) nor `keep` (left as it is) and it has English; its text
is `fit` when filled (the form that fits a fixed column, item 9), else `english`, in the script
notation ({n} a new line, {xHHHH} raw bytes; giten_script.encode).

A row's ID, C:<path>:<line>:<n>, names the n-th literal of the file (adjacent literals joined)
starting on that line. The literal found there must still be the row's Japanese; when the
source has moved since the dump, the literal is looked up by its Japanese instead (once in the
file). Refused, with a problem line, and left Japanese: a literal not found, a text that does
not encode, a printf format whose conversions differ from the Japanese one's (the program's
arguments must still fit), and a text longer than a sized char array it initialises.

Usage: python3 -I tools/text/giten_code_en.py [--codes TSV] [--tree DIR]
"""
import argparse
import collections
import csv
import os
import re
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))  # python3 -I leaves the script's folder out
import giten_script  # noqa: E402
import giten_text  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
# printf conversions, as the program's formats use them (flags, width, precision, length, kind)
CONVERSION = re.compile(rb"%[-+ #0]*(?:\*|\d+)?(?:\.(?:\*|\d+))?[hlL]?[diouxXcsfeEgGp%]")
SIZED_ARRAY = re.compile(rb"\[\s*(\d+|0x[0-9a-fA-F]+)\s*\]\s*=\s*\{?\s*$")


def c_literal(raw):
    """Bytes as one C string literal: printable ASCII as it is (quote and backslash escaped),
    a new line as \\n, every other byte as a 3-digit octal escape (which, unlike \\x, cannot
    swallow a following digit)."""
    out = []
    for b in raw:
        if b == 0x0A:
            out.append("\\n")
        elif b in (0x22, 0x5C):
            out.append("\\" + chr(b))
        elif 0x20 <= b < 0x7F and b != 0x3F:  # '?' escaped too: no trigraphs
            out.append(chr(b))
        else:
            out.append("\\%03o" % b)
    return '"' + "".join(out) + '"'


def shown(raw):
    """A literal's bytes as the dump shows them (giten_text.write: new lines as {n})."""
    return giten_text.sjis(raw).replace("\t", " ").replace("\n", "{n}")


def read_rows(path, wholes=None):
    """[(id, japanese, text)] for the rows to put in, and how many were left out by status.
    With wholes (a dict), a row put in with a `fit` that differs from its `english` adds
    {fit: english} to it (the whole form, for a sentence: item 11, D150)."""
    rows, left = [], collections.Counter()
    with open(path, encoding="utf-8", newline="") as f:
        reader = csv.reader(f, delimiter="\t", quoting=csv.QUOTE_NONE)
        header = next(reader)
        col = {name: header.index(name) for name in header}
        for row in reader:
            if not row:
                continue
            get = lambda name: row[col[name]] if name in col and len(row) > col[name] else ""
            status = get("status")
            text = get("fit") or get("english")
            if status in ("hidden", "keep") or not text:
                left[status or "no English"] += 1
                continue
            rows.append((get("id"), get("jp"), text))
            if wholes is not None and get("fit") and get("english") and get("fit") != get("english"):
                wholes.setdefault(get("fit"), set()).add(get("english"))
    return rows, left


def find(literals, line, n, japanese, places):
    """The literal of a row: the n-th of the file if it starts on `line` and still holds the
    Japanese, else, of the literals that hold it, the one in the same order as the row among
    the file's rows with that Japanese (places: their n, sorted). Lines and literals added to
    the file since the dump shift places but not that order (D148). None when the file holds
    the Japanese a different number of times than the rows say."""
    if n < len(literals) and literals[n][0] == line and shown(giten_text.c_string(literals[n][2])) == japanese:
        return literals[n]
    same = [lit for lit in literals if shown(giten_text.c_string(lit[2])) == japanese]
    if len(same) == 1:
        return same[0]
    return same[places.index(n)] if len(same) == len(places) else None


def patch_file(data, rows, problems):
    """The file with its rows' literals replaced; rows are (id, line, n, japanese, text)."""
    literals = giten_text.source_strings(data)
    places = collections.defaultdict(list)
    for _, _, n, japanese, _ in rows:
        places[japanese].append(n)
    edits = []
    for ident, line, n, japanese, text in rows:
        lit = find(literals, line, n, japanese, sorted(places[japanese]))
        if lit is None:
            problems.append("%s: literal not found (the source changed since the dump?)" % ident)
            continue
        _, start, body, end = lit
        if any(start == s for s, _, _ in edits):
            problems.append("%s: its literal is another row's too" % ident)
            continue
        old = giten_text.c_string(body)
        try:
            new = giten_script.encode(text)
        except (ValueError, UnicodeEncodeError) as e:
            problems.append("%s: %s" % (ident, e))
            continue
        if CONVERSION.findall(old) != CONVERSION.findall(new):
            problems.append("%s: printf conversions differ from the Japanese (%s against %s)" % (
                ident, b" ".join(CONVERSION.findall(new)).decode(), b" ".join(CONVERSION.findall(old)).decode()))
            continue
        sized = SIZED_ARRAY.search(data[max(0, start - 80):start])
        if sized and len(new) + 1 > int(sized.group(1), 0):
            problems.append("%s: %d bytes for a char[%s]" % (ident, len(new) + 1, sized.group(1).decode()))
            continue
        edits.append((start, end, c_literal(new).encode("ascii")))
    for start, end, literal in sorted(edits, reverse=True):
        data = data[:start] + literal + data[end:]
    return data, len(edits)


def build_tree(tree, patched):
    """tree/<entry> links to the repository's top-level entries; tree/src mirrors src/ with
    links, except the patched files, written as real files."""
    if tree.exists() or tree.is_symlink():
        shutil.rmtree(tree)
    tree.mkdir(parents=True)
    for entry in ROOT.iterdir():
        if entry.name not in ("src", "build", ".git"):
            os.symlink(entry, tree / entry.name)
    for path in (ROOT / "src").rglob("*"):
        if path.is_dir():
            continue
        rel = path.relative_to(ROOT).as_posix()
        target = tree / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        if rel in patched:
            target.write_bytes(patched[rel])
        else:
            os.symlink(path, target)


def write_wholes(path, wholes, problems):
    """{"short", "whole"}, lines sorted by short form: the program strings whose `fit` differs
    from the `english`. The English build looks a condition name up in it when a sentence prints
    one (character.c GetConditionName, item 11, D150); the status columns keep the short form.
    Always written (empty when there is none): the English build includes it."""
    lines = []
    for short in sorted(wholes):
        if len(wholes[short]) > 1:
            problems.append("short form %r stands for %d different texts" % (short, len(wholes[short])))
            continue
        try:
            pair = giten_script.encode(short), giten_script.encode(next(iter(wholes[short])))
        except (ValueError, UnicodeEncodeError) as e:
            problems.append("short form %r: %s" % (short, e))
            continue
        lines.append("{%s, %s},\n" % (c_literal(pair[0]), c_literal(pair[1])))
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("".join(lines), encoding="ascii")


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--codes", default=str(ROOT / "translation/en/code.tsv"))
    parser.add_argument("--tree", default=str(ROOT / "build/text/tree"))
    parser.add_argument("--wholes", default=str(ROOT / "build/text/gen/whole_texts.inc"),
                        help="the C table of whole forms by short form the English build includes (D150)")
    args = parser.parse_args()
    wholes = {}
    rows, left = read_rows(args.codes, wholes)
    by_file, problems = collections.defaultdict(list), []
    write_wholes(Path(args.wholes), wholes, problems)
    for ident, japanese, text in rows:
        parts = ident.split(":")
        if parts[0] != "C" or len(parts) != 4:
            problems.append("%s: not a C: row" % ident)
            continue
        by_file[parts[1]].append((ident, int(parts[2]), int(parts[3]), japanese, text))
    patched, count = {}, 0
    for rel, file_rows in sorted(by_file.items()):
        data = (ROOT / rel).read_bytes()
        new, n = patch_file(data, file_rows, problems)
        count += n
        if new != data:
            patched[rel] = new
    build_tree(Path(args.tree), patched)
    for line in problems:
        print("problem:", line)
    print({"literals": count, "files": len(patched)}, "left as they are:", dict(left))
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
