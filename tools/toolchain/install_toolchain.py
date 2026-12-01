"""Verify and lay out the Windows decomp's era toolchain in this folder.

This folder mirrors the decomp's ignored `build/local/` tree:
    DDS.EXE                  retail executable (already extracted from the disc)
    runtime/msvcrt.dll       disc-root MSVCRT.DLL (already extracted)
    lib/dxguid.lib           DirectX 6.1 SDK library
    toolchain/msvc/{bin,include,lib}   MSVC 5.0 SP3
    toolchain/dx/{Include,Lib}         DirectX 6.1 SDK headers and libraries

Usage (Windows Python, run with -I):
    python -I install_toolchain.py --dx61 PATH\\dx61sdkimage.exe
    python -I install_toolchain.py --vc5 PATH\\TO\\INSTALLED\\DevStudio

Nothing from the inputs is executed: the DirectX image is unpacked with 7-Zip
into a new, empty folder, and the MSVC tree is copied. Pinned hashes come from
the decomp's config/retail/link_libraries.tsv and link_runtime.toml.
"""
import argparse
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
SEVEN_ZIP = r"C:\Program Files\7-Zip\7z.exe"

DX61_PACKAGE_SIZE = 75224112
DX61_PACKAGE_SHA256 = "4ce3b6737683cb2ee4a59edd1fbc25f73691acdaa3d5b80d7135d2c0b5dd39b1"
DXGUID_SHA256 = "92944ec5d1d68779f907d9c95557a2e70d01bb32220c79aefb8b780174ebd492"
LINK_SHA256 = "04c892989f4cc8076ef45e033215eb7aefbdf1459cbee9b13a81f8ddb718b579"
LINK_DEPENDENCIES = {
    "msdis100.dll": "c54d1bf7bc7bf321ad8a903f083f34b0f12ec984761c0280ff9a72190798c0cb",
    "mspdb50.dll": "06aaaca9c928bdef790259c9c30328529e10d1ec2f77da09c4ff74de7734fe69",
    "msvcp50.dll": "91cd76f9fa3b25008decb12c005c194bdf66c8d6526a954de7051bec9aae462a",
}


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def find_dir(root, name):
    """First directory under root whose name matches case-insensitively."""
    for dirpath, dirnames, _ in os.walk(root):
        for d in dirnames:
            if d.lower() == name.lower():
                return os.path.join(dirpath, d)
    return None


def find_files(root, name):
    hits = []
    for dirpath, _, filenames in os.walk(root):
        hits += [os.path.join(dirpath, f) for f in filenames if f.lower() == name.lower()]
    return hits


def copy_tree(src, dst):
    if os.path.exists(dst):
        sys.exit(f"{dst} already exists; remove it first to reinstall")
    shutil.copytree(src, dst)
    print(f"copied {src} -> {dst}")


def install_dx61(package):
    size = os.path.getsize(package)
    digest = sha256(package)
    if size != DX61_PACKAGE_SIZE or digest != DX61_PACKAGE_SHA256:
        sys.exit(f"dx61sdkimage.exe does not match the decomp's pin (size {size}, sha256 {digest})")
    work = tempfile.mkdtemp(prefix="dx61-", dir=HERE)
    result = subprocess.run([SEVEN_ZIP, "x", "-y", f"-o{work}", package], capture_output=True, text=True)
    if result.returncode != 0:
        sys.exit(f"7-Zip could not unpack the image:\n{result.stdout}\n{result.stderr}")
    guid = [p for p in find_files(work, "dxguid.lib") if sha256(p) == DXGUID_SHA256]
    if not guid:
        sys.exit(f"no dxguid.lib with the pinned hash inside the image; unpacked to {work} for inspection")
    lib_dir = os.path.dirname(guid[0])
    include_dir = find_dir(os.path.dirname(lib_dir), "include")
    if not include_dir:
        sys.exit(f"found {guid[0]} but no Include folder beside it; unpacked to {work}")
    os.makedirs(os.path.join(HERE, "lib"), exist_ok=True)
    target = os.path.join(HERE, "lib", "dxguid.lib")
    if not os.path.exists(target):
        shutil.copy2(guid[0], target)
        print(f"dxguid.lib verified -> {target}")
    copy_tree(include_dir, os.path.join(HERE, "toolchain", "dx", "Include"))
    copy_tree(lib_dir, os.path.join(HERE, "toolchain", "dx", "Lib"))
    shutil.rmtree(work)


def install_vc5(root):
    cl = find_files(root, "cl.exe")
    if not cl:
        sys.exit(f"no cl.exe under {root}")
    vc = os.path.dirname(os.path.dirname(cl[0]))
    msvc = os.path.join(HERE, "toolchain", "msvc")
    for sub in ("bin", "include", "lib"):
        src = find_dir(vc, sub) if os.path.basename(vc).lower() != sub else vc
        if not src:
            sys.exit(f"no {sub} folder under {vc}")
        copy_tree(src, os.path.join(msvc, sub))
    bin_dir = os.path.join(msvc, "bin")
    problems = []
    for name, want in LINK_DEPENDENCIES.items():
        dst = os.path.join(bin_dir, name)
        if not os.path.exists(dst):
            matches = [p for p in find_files(root, name) if sha256(p) == want]
            if matches:
                shutil.copy2(matches[0], dst)
        if not os.path.exists(dst) or sha256(dst) != want:
            problems.append(f"{name}: missing or not the pinned build")
    link = os.path.join(bin_dir, "link.exe")
    if not os.path.exists(link) or sha256(link) != LINK_SHA256:
        problems.append("link.exe: missing or not the pinned 5.10.7303 (SP3) linker")
    if problems:
        print("installed, but these do not match the decomp's pins:\n  " + "\n  ".join(problems))
    else:
        print("MSVC 5.0 SP3 verified: link.exe and its three DLLs match the pins")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dx61", help="path to dx61sdkimage.exe")
    ap.add_argument("--vc5", help="folder holding an installed MSVC 5.0 SP3 (contains VC\\BIN\\cl.exe)")
    args = ap.parse_args()
    if not (args.dx61 or args.vc5):
        ap.error("give --dx61 and/or --vc5")
    if args.dx61:
        install_dx61(args.dx61)
    if args.vc5:
        install_vc5(args.vc5)


main()
