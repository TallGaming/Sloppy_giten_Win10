#!/bin/bash
# build_english.sh: builds the English Windows version of Giten Megami Tensei: Tokyo Mokushiroku
# from YOUR OWN copy of the Windows disc, and makes a folder you can play from.
#
# usage: ./build_english.sh --image DISC_IMAGE --toolchain DIR [--out DIR]
#                           [--dxwrapper DIR | --get-dxwrapper] [--prefix WINEPREFIX]
#   --image      the Windows disc image (a CloneCD .img with 2352-byte sectors, or a plain
#                2048-byte .iso); read only, never changed
#   --toolchain  Visual C++ 5.0 SP3 and the DirectX 6.1 SDK, laid out as msvc/{bin,include,lib}
#                and dx/{Include,Lib} (README.md, "The compiler"); default $GITEN_TOOLCHAIN
#   --out        the folder to make (default build/Giten-English-Windows)
#   --dxwrapper  an unpacked dxwrapper release, for the windowed mode (README.md)
#   --get-dxwrapper  download dxwrapper v1.9.8700.25 from its GitHub releases page and check it
#   --prefix     the Wine prefix the compiler runs in (default build/wineprefix)
#
# Everything is written under build/ (ignored by git) and to --out. Those hold files made from
# your disc: never commit or share them.
#
# Steps:
#   1. Copy the game's files out of the disc image (tools/disc/extract_tree.py) and the original
#      DDS.EXE (its pictures and sounds are linked into the new EXE).
#   2. Dump the disc's Japanese text (tools/text/giten_text.py) and put it back beside the
#      published English (tools/text/en_tables.py): the repository holds no game text.
#   3. Put the English into the script and data files (giten_insert.py, giten_names.py) and into
#      a copy of the source (giten_code_en.py).
#   4. Compile that source with Visual C++ 5.0 under Wine (build.py), with GITEN_ENGLISH (the
#      English text code) and GITEN_WIN10 (the Windows 10 fixes).
#   5. Apply the English picture patches to the disc's pictures (giten_picture_patch.py).
#   6. Assemble --out: the disc's data folders, the English files over them, the EXE, a README,
#      and dxwrapper's files when given.
set -euo pipefail

usage() { sed -n '2,16p' "$0" | sed 's/^# \{0,1\}//'; exit 2; }
IMAGE= TOOLCHAIN=${GITEN_TOOLCHAIN:-} OUT= DXW= GETDXW= PREFIX=
while [ $# -gt 0 ]; do
  case "$1" in
    --image) IMAGE=$2; shift 2 ;;
    --toolchain) TOOLCHAIN=$2; shift 2 ;;
    --out) OUT=$2; shift 2 ;;
    --dxwrapper) DXW=$2; shift 2 ;;
    --get-dxwrapper) GETDXW=1; shift ;;
    --prefix) PREFIX=$2; shift 2 ;;
    -h|--help) usage ;;
    *) echo "unknown option: $1" >&2; usage ;;
  esac
done
[ -n "$IMAGE" ] && [ -n "$TOOLCHAIN" ] || usage
REPO=$(cd "$(dirname "$(readlink -f "$0")")" && pwd)
# Paths as given, made absolute before the script moves into the repository
IMAGE=$(realpath -m "$IMAGE"); TOOLCHAIN=$(realpath -m "$TOOLCHAIN")
OUT=$(realpath -m "${OUT:-$REPO/build/Giten-English-Windows}")
PREFIX=$(realpath -m "${PREFIX:-$REPO/build/wineprefix}")
[ -n "$DXW" ] && DXW=$(realpath -m "$DXW")
cd "$REPO"
W=build/work
[ -f "$IMAGE" ] || { echo "no disc image at $IMAGE" >&2; exit 1; }
[ -d "$TOOLCHAIN/msvc/bin" ] && [ -d "$TOOLCHAIN/dx/Include" ] || {
  echo "$TOOLCHAIN does not hold msvc/bin and dx/Include (README.md, \"The compiler\")" >&2; exit 1; }
# Ubuntu's 32-bit Wine keeps wineserver outside PATH
[ -d /usr/lib/i386-linux-gnu/wine ] && export PATH=/usr/lib/i386-linux-gnu/wine:$PATH
for p in python3 wine wineboot wineserver; do
  command -v $p >/dev/null || { echo "$p not found: see README.md, \"What you need\"" >&2; exit 1; }
done
RETAIL_EXE_SHA256=9b8105300b90931540a7e14372426747046c8423cec72dab8a2d6fe74a9b7a80
DXW_VERSION=v1.9.8700.25
DXW_SHA256=e6aa4fc685115c8f73dee4ea2d446b6a1f8b57dd04db9889d2c6d1b6d7b8c825

# --- 1. The disc's files -------------------------------------------------------------------------
# A CloneCD image has 2352-byte sectors: its ISO 9660 volume descriptor (sector 16) starts 16 bytes
# into the sector; in a plain ISO it is at 16 * 2048.
RAWFLAG=$(python3 -I - "$IMAGE" <<'PY'
import sys
f = open(sys.argv[1], "rb")
f.seek(16 * 2048); iso = f.read(6)[1:6] == b"CD001"
f.seek(16 * 2352 + 16); raw = f.read(6)[1:6] == b"CD001"
print("raw" if raw and not iso else ("" if iso else "unknown"))
PY
)
[ "$RAWFLAG" = unknown ] && { echo "$IMAGE: no ISO 9660 volume found (not a disc image?)" >&2; exit 1; }
if [ ! -d $W/disc/FC ]; then
  echo "== copying the game's files from the disc image"
  rm -rf $W/disc
  python3 -I tools/disc/extract_tree.py "$IMAGE" DDSWIN $W/disc $RAWFLAG >/dev/null
fi
mkdir -p $W/retail
[ -f $W/retail/DDS.EXE ] || python3 -I tools/disc/extract.py "$IMAGE" DDSWIN/DDS.EXE $W/retail/DDS.EXE $RAWFLAG >/dev/null
echo "$RETAIL_EXE_SHA256  $W/retail/DDS.EXE" | sha256sum -c --quiet - || {
  echo "the disc's DDS.EXE is not the version this translation was made for" >&2; exit 1; }
# The text tools read the data files with small-letter names
rm -rf $W/raw
for d in ET M P S; do
  l=$(echo $d | tr A-Z a-z); mkdir -p $W/raw/$l
  for f in $W/disc/$d/*; do cp "$f" $W/raw/$l/$(basename "$f" | tr A-Z a-z); done
done

# --- 2. The translation tables, with the disc's Japanese put back --------------------------------
echo "== reading the disc's text"
python3 -I tools/text/giten_text.py --raw $W/raw --out $W/source >/dev/null
python3 -I tools/text/en_tables.py translation/en $W/source $W/en

# --- 3. English into the data files and the source -----------------------------------------------
echo "== putting the English in"
rm -rf $W/text; mkdir -p $W/text/raw $W/gen
python3 -I tools/text/giten_insert.py --raw $W/raw --out $W/text/raw \
  $(ls $W/en/ms*.tsv $W/en/id*.tsv) $W/en/bank.tsv $W/en/bank_code.tsv
python3 -I tools/text/giten_names.py --raw $W/raw --out $W/text/raw --names $W/en/names.tsv \
  --full-names $W/gen/full_names.inc
python3 -I tools/text/giten_code_en.py --codes $W/en/code.tsv --tree $W/tree --wholes $W/gen/whole_texts.inc

# --- 4. The EXE ----------------------------------------------------------------------------------
# The tree's build.py is a link into the repository; build.py compiles the sources beside itself,
# so a real copy inside the tree compiles the English copy of the source.
echo "== compiling (Visual C++ 5.0 under Wine; a few minutes)"
rm -f $W/tree/build.py; cp build.py $W/tree/build.py
(cd $W/tree && python3 build.py --toolchain "$TOOLCHAIN" --exe "$REPO/$W/retail/DDS.EXE" \
  --out "$REPO/$W/exe" --prefix "$PREFIX" --define GITEN_ENGLISH --define GITEN_WIN10 \
  --include "$REPO/$W/gen" -j "$(nproc)") > $W/compile.log 2>&1 || { tail -30 $W/compile.log >&2; exit 1; }
tail -1 $W/compile.log

# --- 5. The English pictures ---------------------------------------------------------------------
echo "== English pictures"
rm -rf $W/fc
python3 -I tools/text/giten_picture_patch.py apply patches/pictures $W/disc/FC $W/fc | grep -c pixels \
  | sed 's/$/ pictures patched/'

# --- 6. The play folder --------------------------------------------------------------------------
echo "== making $OUT"
mkdir -p "$OUT"
for d in ET FC M P S W; do mkdir -p "$OUT/$d"; cp -r $W/disc/$d/. "$OUT/$d/"; done
for d in m et p; do
  U=$(echo $d | tr a-z A-Z)
  for f in $W/text/raw/$d/*; do cp "$f" "$OUT/$U/$(basename "$f" | tr a-z A-Z)"; done
done
cp $W/fc/*.BIN "$OUT/FC/"
cp $W/exe/DDS.EXE "$OUT/DDS.EXE"

# dxwrapper, for the window (optional)
if [ -n "$GETDXW" ]; then
  DXW=build/dxwrapper/$DXW_VERSION
  if [ ! -f $DXW/dxwrapper.dll ]; then
    echo "== downloading dxwrapper $DXW_VERSION from github.com/elishacloud/dxwrapper"
    mkdir -p build/dxwrapper/download
    curl -fsSL -o build/dxwrapper/download/dxwrapper.zip \
      https://github.com/elishacloud/dxwrapper/releases/download/$DXW_VERSION/dxwrapper.zip
    echo "$DXW_SHA256  build/dxwrapper/download/dxwrapper.zip" | sha256sum -c --quiet - || {
      echo "the downloaded dxwrapper.zip does not match its checksum" >&2; exit 1; }
    python3 -I -c 'import sys, zipfile; zipfile.ZipFile(sys.argv[1]).extractall(sys.argv[2])' \
      build/dxwrapper/download/dxwrapper.zip $DXW
  fi
fi
if [ -n "$DXW" ]; then
  [ -f "$DXW/dxwrapper.dll" ] && [ -f "$DXW/Stub/ddraw.dll" ] || {
    echo "$DXW is not an unpacked dxwrapper release (dxwrapper.dll, Stub/ddraw.dll)" >&2; exit 1; }
  cp "$DXW/Stub/ddraw.dll" "$DXW/dxwrapper.dll" "$OUT/"
  cp "$DXW/License.txt" "$OUT/dxwrapper-License.txt"
  # The release's ini with: DirectDraw and Direct3D through Direct3D 9, a window with a title
  # bar, vsync, the game's 16-bit mode on a 32-bit desktop, and the window twice the game's
  # size (whole-number scaling, aspect ratio kept)
  sed -e 's/^\(Dd7to9 *=\).*/\1 1/' -e 's/^\(EnableWindowMode *=\).*/\1 1/' \
      -e 's/^\(WindowModeBorder *=\).*/\1 1/' -e 's/^\(EnableVSync *=\).*/\1 1/' \
      -e 's/^\(DdrawOverrideBitMode *=\).*/\1 16/' \
      -e 's/^\(DdrawOverrideWidth *=\).*/\1 1280/' -e 's/^\(DdrawOverrideHeight *=\).*/\1 960/' \
      -e 's/^\(DdrawIntegerScalingClamp *=\).*/\1 1/' -e 's/^\(DdrawMaintainAspectRatio *=\).*/\1 1/' \
      "$DXW/dxwrapper.ini" > "$OUT/dxwrapper.ini"
  MODE=window
else
  rm -f "$OUT/ddraw.dll" "$OUT/dxwrapper.dll" "$OUT/dxwrapper.ini"
  MODE=fullscreen
fi
sed 's/$/\r/' tools/PLAY_README.txt > "$OUT/README.txt"
echo "done: $OUT ($MODE). Copy that folder to Windows and run DDS.EXE."
