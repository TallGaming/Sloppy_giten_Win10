"""The full translation tables, rebuilt on the builder's machine (DECISIONS.md D161).

The published translation (translation/en/*.tsv, written by en_export.py) holds only ids and
English: the game's Japanese is never published. The text tools (giten_insert.py,
giten_names.py, giten_code_en.py) still want a few Japanese columns: giten_insert compares an
English made only of spaces with the Japanese, and giten_code_en finds each program string in
the source by its Japanese. This tool puts those columns back:
  script tables (ms*, id*)  jp        from the dump of the builder's own disc (script.tsv)
  names.tsv                 japanese  from the dump (names.tsv; not read by the tools, kept
                                      for the format)
  bank.tsv, bank_code.tsv   japanese  from the dump (bank.tsv; likewise)
  code.tsv                  jp        from the program's source (giten_text.literals, by id)
The dump is written by `giten_text.py --raw RAW --out DUMP` from the disc's own files.

Usage: python3 -I tools/text/en_tables.py EN_DIR DUMP_DIR OUT_DIR
  EN_DIR    the English-only tables (translation/en)
  DUMP_DIR  giten_text.py's dump of the builder's disc
  OUT_DIR   where the full tables go (a build folder; they hold game text: never commit them)
"""
import csv
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))  # python3 -I leaves the script's folder out
import giten_text  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def read(path):
    """(header, rows as dicts) of a TSV with a header row and no quoting."""
    with open(path, encoding="utf-8", newline="") as f:
        reader = csv.reader(f, delimiter="\t", quoting=csv.QUOTE_NONE)
        header = next(reader)
        rows = [dict(zip(header, row + [""] * (len(header) - len(row)))) for row in reader if row]
    return header, rows


def japanese(dump, name):
    """{id: Japanese} from one of the dump's tables (its column `japanese`)."""
    path = dump / name
    return {r["id"]: r["japanese"] for r in read(path)[1]} if path.exists() else {}


def write(path, header, rows):
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\t".join(header) + "\n")
        for row in rows:
            f.write("\t".join(row.get(name, "") for name in header) + "\n")


def main(argv):
    if len(argv) != 4:
        print(__doc__)
        return 2
    en, dump, out = Path(argv[1]), Path(argv[2]), Path(argv[3])
    out.mkdir(parents=True, exist_ok=True)
    script = japanese(dump, "script.tsv")
    names = japanese(dump, "names.tsv")
    bank = japanese(dump, "bank.tsv")
    # The program strings as the dump shows them (tabs as spaces, new lines as {n}), by id
    code = {ident: text.replace("\t", " ").replace("\n", "{n}")
            for ident, _kind, text, _hex in giten_text.literals(ROOT)}
    missing = 0
    for path in sorted(en.glob("*.tsv")):
        _, rows = read(path)
        if path.name == "code.tsv":
            table, column, header = code, "jp", ["id", "jp", "english", "fit", "status"]
        elif path.name == "names.tsv":
            table, column, header = names, "japanese", ["id", "japanese", "english", "fit"]
        elif path.name in ("bank.tsv", "bank_code.tsv"):
            table, column, header = bank, "japanese", ["id", "japanese", "english"]
        else:
            table, column, header = script, "jp", ["id", "jp", "english", "fit", "status"]
        for row in rows:
            row[column] = table.get(row["id"], "")
            # A code row must find its literal; a script row only needs it for space-only English
            if row["id"] not in table and path.name == "code.tsv":
                print("problem: %s: no such program string in src/" % row["id"])
                missing += 1
        write(out / path.name, header, rows)
    print("wrote %s (%d tables)" % (out, len(list(en.glob("*.tsv")))))
    return 1 if missing else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
