"""Compares two frames saved by tools/test/wine_play.sh (8-bit RGB PNGs, filter 0 rows).

Usage: python3 -I framecmp.py A.png B.png [X Y]
A is cropped at X, Y to B's size (e.g. a window frame against a full-screen frame: X, Y = where
the window's picture starts). Prints how many pixels differ, and how many of those are in the
3D view (the top 328 rows of the game's picture).
"""
import struct
import sys
import zlib


def load(path):
    """(width, height, rows of RGB bytes)."""
    data = open(path, "rb").read()
    pos, idat = 8, b""
    while pos < len(data):
        n, tag = struct.unpack(">I4s", data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + n]
        if tag == b"IHDR":
            w, h = struct.unpack(">II", body[:8])
        elif tag == b"IDAT":
            idat += body
        pos += 12 + n
    raw = zlib.decompress(idat)
    stride = w * 3 + 1
    return w, h, [raw[y * stride + 1:(y + 1) * stride] for y in range(h)]


_, _, a = load(sys.argv[1])
bw, bh, b = load(sys.argv[2])
x0, y0 = (int(sys.argv[3]), int(sys.argv[4])) if len(sys.argv) > 4 else (0, 0)
diff = view = 0
for y in range(bh):
    ra, rb = a[y0 + y][x0 * 3:(x0 + bw) * 3], b[y]
    for x in range(bw):
        if ra[x * 3:x * 3 + 3] != rb[x * 3:x * 3 + 3]:
            diff += 1
            view += y < 328
print("differing pixels: %d of %d (in the 3D view: %d)" % (diff, bw * bh, view))
