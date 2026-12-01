"""Saves an X display dump (xwd -root) as a PNG, for tools/test/wine_play.sh.

Usage: python3 -I grab.py DUMP.xwd OUT.png [WIDTH HEIGHT]
WIDTH and HEIGHT crop to the top-left corner (640 480: Wine's full-screen desktop).
The dump is a ZPixmap with 24 or 32 bits a pixel, blue first; its header fields are 32-bit
big-endian words. The PNG is 8-bit RGB with filter 0 rows (framecmp.py reads it).
"""
import struct
import sys
import zlib

data = open(sys.argv[1], "rb").read()
h = struct.unpack(">25I", data[:100])
header, width, height, bpp, bpl, ncolors = h[0], h[4], h[5], h[11], h[12], h[19]
if len(sys.argv) > 4:
    width, height = min(width, int(sys.argv[3])), min(height, int(sys.argv[4]))
offset = header + ncolors * 12  # the pixels follow the header and the colour table
n = bpp // 8
rows = []
for y in range(height):
    row = data[offset + y * bpl:offset + (y + 1) * bpl]
    px = bytearray()
    for x in range(width):
        b, g, r = row[x * n], row[x * n + 1], row[x * n + 2]
        px += bytes((r, g, b))
    rows.append(b"\0" + bytes(px))


def chunk(tag, body):
    return struct.pack(">I", len(body)) + tag + body + struct.pack(">I", zlib.crc32(tag + body) & 0xFFFFFFFF)


open(sys.argv[2], "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
                              + chunk(b"IDAT", zlib.compress(b"".join(rows), 6)) + chunk(b"IEND", b""))
