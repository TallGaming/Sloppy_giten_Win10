"""Copy a whole folder out of a disc image (or list the image's folders).

argv: IMAGE ISO_FOLDER OUT_DIR [raw]   copies every file under ISO_FOLDER (e.g. DDSWIN) into
                                       OUT_DIR, keeping the subfolders; refuses to overwrite.
      IMAGE --list [raw]               prints every folder and file with its size.
Pass `raw` for a CloneCD image with 2352-byte sectors; omit it for a plain 2048-byte ISO.

What it is for: running the Windows build (`build.py`, `build/win/DDS.EXE`) needs the disc's
data files beside it, since the game opens them by relative paths (`src/File/datafile.c`,
`fc\\fc%.4x.bin`, `m\\m%.4x.bin`, ...). It reads the image in place and writes only to OUT_DIR;
keep OUT_DIR outside the repository (game data is never committed). Same ISO 9660 walk as
`extract.py` (primary volume descriptor; version suffixes dropped).
"""
import os
import struct
import sys

IMG = sys.argv[1]
LIST = len(sys.argv) > 2 and sys.argv[2] == "--list"
RAW = sys.argv[-1] == "raw"
f = open(IMG, "rb")


def sector(lba):
    """One 2048-byte user-data sector (mode 1 or mode 2 form 1 in a raw image)."""
    if RAW:
        f.seek(lba * 2352)
        r = f.read(2352)
        return r[16:2064] if r[15] == 1 else r[24:2072]
    f.seek(lba * 2048)
    return f.read(2048)


def read_extent(lba, size):
    out = bytearray()
    for i in range((size + 2047) // 2048):
        out += sector(lba + i)
    return bytes(out[:size])


def walk(lba, size, prefix):
    """Yields (path, is_dir, extent, size) for every record below a directory extent."""
    data = read_extent(lba, size)
    pos = 0
    while pos < len(data):
        rl = data[pos]
        if rl == 0:
            pos = (pos // 2048 + 1) * 2048
            continue
        rec = data[pos:pos + rl]
        pos += rl
        name = rec[33:33 + rec[32]]
        if name in (b"\x00", b"\x01"):
            continue
        path = prefix + name.decode("ascii", "replace").split(";")[0].upper()
        ext = struct.unpack_from("<I", rec, 2)[0]
        sz = struct.unpack_from("<I", rec, 10)[0]
        is_dir = bool(rec[25] & 2)
        yield path, is_dir, ext, sz
        if is_dir:
            yield from walk(ext, sz, path + "/")


root = sector(16)[156:190]
entries = walk(struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0], "")
if LIST:
    for path, is_dir, ext, sz in entries:
        print(("%s/" % path) if is_dir else "%s %d" % (path, sz))
    sys.exit(0)

want, out_dir = sys.argv[2].upper().rstrip("/") + "/", sys.argv[3]
count = total = 0
for path, is_dir, ext, sz in entries:
    if is_dir or not path.startswith(want):
        continue
    dest = os.path.join(out_dir, *path[len(want):].split("/"))
    if os.path.exists(dest):
        sys.exit(f"{dest} already exists")
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    with open(dest, "wb") as o:
        o.write(read_extent(ext, sz))
    count += 1
    total += sz
print(f"{count} files, {total} bytes, into {out_dir}")
