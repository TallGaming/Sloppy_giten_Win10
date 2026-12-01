"""Copy one file out of a disc image and print its SHA-256.

argv: IMAGE ISO_PATH OUT_FILE [raw]. Pass `raw` for a CloneCD image with
2352-byte sectors; omit it for a plain 2048-byte-sector ISO.
"""
import hashlib
import os
import struct
import sys

IMG, WANT, OUT = sys.argv[1], sys.argv[2].upper(), sys.argv[3]
RAW = len(sys.argv) > 4 and sys.argv[4] == "raw"
f = open(IMG, "rb")


def sector(lba):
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


def find(lba, size, prefix):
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
        if rec[25] & 2:
            hit = find(ext, sz, path + "/")
            if hit:
                return hit
        elif path == WANT:
            return ext, sz
    return None


root = sector(16)[156:190]
hit = find(struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0], "")
if not hit:
    sys.exit(f"{WANT} not found")
data = read_extent(*hit)
if os.path.exists(OUT):
    sys.exit(f"{OUT} already exists")
os.makedirs(os.path.dirname(OUT) or ".", exist_ok=True)
with open(OUT, "wb") as o:
    o.write(data)
print(hashlib.sha256(data).hexdigest(), len(data), OUT)
