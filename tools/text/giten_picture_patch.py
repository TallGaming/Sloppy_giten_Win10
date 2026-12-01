"""Picture patches: the English pictures of the Windows build as changed pixels only (DECISIONS.md
D161), so they can be published without the game's art.

The 10 English pictures (D147, D156) are the game's own pictures with their writing redrawn. A
patch holds only the pixels that differ from the disc's picture, as palette indices of that
picture, plus a SHA-256 of the disc picture's pixels; applying it to the builder's own disc
gives the English picture. Pixels the patch does not change come from the disc.

Patch file format (one .gwp file per picture, little-endian):
  4 bytes   magic "GWP1"
  1 byte    length N of the FC file name, then N bytes of it (ASCII, e.g. FC50F1.BIN)
  u16       the image's number in the file's BMP chain
  u32 u32   width, height
  u32       count of changed pixels
  32 bytes  SHA-256 of the disc picture's pixels (top row first, width bytes a row)
  u32 + data   zlib: the change mask, one bit a pixel (top row first, most significant bit first)
  u32 + data   zlib: the new palette index of each changed pixel, in mask order

The FC files are chains of 8-bit uncompressed BMPs (src/Gfx/bitmapio.cpp SeekBitmap); rows are
stored bottom-up, a row as many bytes as the picture is wide (all ten are multiples of 4).

Usage:
  python3 -I tools/text/giten_picture_patch.py apply PATCH_DIR FC_DIR OUT_DIR
      writes the patched FCxxxx.BIN copies to OUT_DIR (FC_DIR: the disc's FC folder)
  python3 -I tools/text/giten_picture_patch.py make FC_DIR NEW_FC_DIR PATCH_DIR
      writes a patch for each picture of giten_win_pictures.PICTURES, comparing the disc's
      FC files with the English copies giten_win_pictures.py wrote to NEW_FC_DIR
"""
import hashlib
import struct
import sys
import zlib
from pathlib import Path

MAGIC = b"GWP1"


def chain_image(data, k):
    """(pixel offset, width, height) of image k of a chain of 8-bit uncompressed BMPs."""
    pos = 0
    for _ in range(k):
        pos += struct.unpack_from("<I", data, pos + 2)[0]  # bfSize: the next BMP follows
    if data[pos:pos + 2] != b"BM":
        raise ValueError("no BMP at image %d" % k)
    offset, = struct.unpack_from("<I", data, pos + 10)
    _, width, height, _, bits, compression = struct.unpack_from("<IiiHHI", data, pos + 14)
    if bits != 8 or compression or width <= 0 or height <= 0:
        raise ValueError("image %d is not an uncompressed 8-bit BMP" % k)
    return pos + offset, width, height


def rows_top_down(data, start, width, height):
    """The picture's pixels, top row first (the file stores the bottom row first)."""
    return b"".join(bytes(data[start + (height - 1 - y) * width:start + (height - y) * width])
                    for y in range(height))


def make_patch(name, k, old_data, new_data):
    """The .gwp bytes for image k of FC file `name`, from the disc's and the English file."""
    start, width, height = chain_image(old_data, k)
    if chain_image(new_data, k) != (start, width, height):
        raise ValueError("%s: the English file's image %d has another layout" % (name, k))
    old = rows_top_down(old_data, start, width, height)
    new = rows_top_down(new_data, start, width, height)
    mask = bytearray((width * height + 7) // 8)
    values = bytearray()
    for i, (a, b) in enumerate(zip(old, new)):
        if a != b:
            mask[i >> 3] |= 0x80 >> (i & 7)
            values.append(b)
    zmask, zvalues = zlib.compress(bytes(mask), 9), zlib.compress(bytes(values), 9)
    return (MAGIC + bytes([len(name)]) + name.encode("ascii") + struct.pack("<HIII", k, width, height, len(values))
            + hashlib.sha256(old).digest() + struct.pack("<I", len(zmask)) + zmask
            + struct.pack("<I", len(zvalues)) + zvalues)


def apply_patch(patch, fc_dir, out_dir):
    """Writes the patched copy of the patch's FC file into out_dir (patching a copy already
    there if two patches share a file). Returns a line for the log; raises on any mismatch."""
    if patch[:4] != MAGIC:
        raise ValueError("not a picture patch")
    n = patch[4]
    name = patch[5:5 + n].decode("ascii")
    pos = 5 + n
    k, width, height, count = struct.unpack_from("<HIII", patch, pos)
    pos += 14
    digest = patch[pos:pos + 32]
    pos += 32
    zlen, = struct.unpack_from("<I", patch, pos)
    mask = zlib.decompress(patch[pos + 4:pos + 4 + zlen])
    pos += 4 + zlen
    vlen, = struct.unpack_from("<I", patch, pos)
    values = zlib.decompress(patch[pos + 4:pos + 4 + vlen])
    source = out_dir / name if (out_dir / name).exists() else fc_dir / name
    if not source.exists():  # the disc names files in capitals; a copy may use small letters
        source = fc_dir / name.lower()
    data = bytearray(source.read_bytes())
    start, w, h = chain_image(data, k)
    if (w, h) != (width, height):
        raise ValueError("%s image %d is %dx%d, the patch is for %dx%d" % (name, k, w, h, width, height))
    old = rows_top_down(data, start, width, height)
    if hashlib.sha256(old).digest() != digest:
        raise ValueError("%s image %d is not the picture the patch was made for (another disc?)" % (name, k))
    pixels = bytearray(old)
    j = 0
    for i in range(width * height):
        if mask[i >> 3] & (0x80 >> (i & 7)):
            pixels[i] = values[j]
            j += 1
    if j != count or j != len(values):
        raise ValueError("%s: the patch's pixel count does not match" % name)
    for y in range(height):  # back into the bottom-up rows
        row = start + (height - 1 - y) * width
        data[row:row + width] = pixels[y * width:(y + 1) * width]
    (out_dir / name).write_bytes(data)
    return "%s image %d: %d pixels" % (name, k, count)


def main(argv):
    if len(argv) == 5 and argv[1] == "apply":
        patches, fc_dir, out_dir = Path(argv[2]), Path(argv[3]), Path(argv[4])
        out_dir.mkdir(parents=True, exist_ok=True)
        failed = 0
        for path in sorted(patches.glob("*.gwp")):
            try:
                print("%s: %s" % (path.name, apply_patch(path.read_bytes(), fc_dir, out_dir)))
            except (ValueError, OSError, zlib.error) as e:
                print("problem: %s: %s" % (path.name, e))
                failed += 1
        return 1 if failed else 0
    if len(argv) == 5 and argv[1] == "make":
        sys.path.insert(0, str(Path(__file__).resolve().parent))  # python3 -I leaves this folder out
        import giten_win_pictures
        fc_dir, new_dir, patches = Path(argv[2]), Path(argv[3]), Path(argv[4])
        patches.mkdir(parents=True, exist_ok=True)
        for sprite, (name, k) in sorted(giten_win_pictures.PICTURES.items()):
            patch = make_patch(name, k, (fc_dir / name).read_bytes(), (new_dir / name).read_bytes())
            (patches / ("%05d.gwp" % sprite)).write_bytes(patch)
            print("%05d.gwp: %s image %d, %d bytes" % (sprite, name, k, len(patch)))
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv))
