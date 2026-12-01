# Sloppy Giten for Windows 10: Giten Megami Tensei in English

An English translation of **Giten Megami Tensei: Tokyo Mokushiroku** (偽典・女神転生 東京黙示録, ASCII, 1999), Windows version, rebuilt from source so it plays well on Windows 10:

- **The game in English:** the script, names, item and skill descriptions, menus and program messages, and the title pictures.
- **Built from source:** the EXE is compiled from the CC0 decompilation [TallGaming/sloppy-giten--win-decomp](https://github.com/TallGaming/sloppy-giten--win-decomp), using the original compiler (Visual C++ 5.0) under Wine.
- **Windows 10 fixes:**
  - Japanese text draws correctly on any Windows language.
  - No CONFIG.EXE setup is needed.
  - The graphics recover after Alt+Tab.
  - Display scaling (125%, 150%) doesn't move the cursor.
  - Saves go in the game's own folder.
- **Window or full screen:** the game plays in a 1280x960 window through [dxwrapper](https://github.com/elishacloud/dxwrapper) (optional), or 640x480 full screen as the 1999 game did.

**This repository holds no game files.** Not the game's data, its pictures, its Japanese script or its EXE (the translator's documents in `docs/translation/` list Japanese names and terms beside their English, never the game's lines). You build the game from **your own copy of the Windows disc**. The translation here is English only, and the English title pictures are stored as patches (the changed pixels only), applied to the pictures on your disc.

## What you need

1. **Your Windows disc of the game** as an image: a CloneCD `.img` (2352-byte sectors) or a plain `.iso`. The build checks that the disc's `DDSWIN\DDS.EXE` is the version this translation was made for. Its SHA-256 is `9b8105300b90931540a7e14372426747046c8423cec72dab8a2d6fe74a9b7a80`; the disc image used was `0463e602f79f61cdd23aec598b8fd43eba8a89d8b2bcd824a7912e6ceabaca27`.
2. **Linux, or WSL on Windows 10/11** (tested on Ubuntu in WSL), with Python 3, 32-bit Wine and curl:
   ```bash
   sudo dpkg --add-architecture i386 && sudo apt update
   sudo apt install -y python3 wine wine32:i386 curl
   ```
3. **The 1998 compiler**: Visual C++ 5.0 with Service Pack 3, and the DirectX 6.1 SDK. These are Microsoft's and are not in this repository; see [The compiler](#the-compiler).
4. **To play:** Windows 10 (or 7, 8, 11) with the MS Gothic font. Windows 10 installs it with the *Japanese Supplemental Fonts* optional feature (Settings > Apps > Optional features) if it is missing. The game still draws a few Japanese characters.

## Build

```bash
git clone https://github.com/TallGaming/Sloppy_giten_Win10.git
cd Sloppy_giten_Win10
./build_english.sh --image /path/to/DDSWin.img --toolchain /path/to/toolchain --get-dxwrapper
```

This takes about a minute and makes `build/Giten-English-Windows`. Copy that folder to Windows and double-click `DDS.EXE`. From WSL, for example:

```bash
cp -r build/Giten-English-Windows /mnt/c/Games/
```

Options:

| Option | What it does |
|---|---|
| `--image FILE` | Your disc image (read only). |
| `--toolchain DIR` | The compiler folder, laid out as `msvc/{bin,include,lib}` and `dx/{Include,Lib}`. The default is `$GITEN_TOOLCHAIN`. |
| `--out DIR` | Where to make the play folder. The default is `build/Giten-English-Windows`. |
| `--get-dxwrapper` | Downloads dxwrapper v1.9.8700.25 from its GitHub releases page, checks its SHA-256 (`e6aa4fc6…c825`), and adds it for the window. |
| `--dxwrapper DIR` | Uses a dxwrapper release you unpacked yourself instead. |
| `--prefix DIR` | The Wine prefix the compiler runs in. The default is `build/wineprefix`, made on first use. |

Without `--get-dxwrapper` or `--dxwrapper`, the folder plays in full screen only.

Everything the build writes goes in `build/`, which git ignores. It holds files made from your disc, so don't commit or share `build/` or the play folder.

## Playing

- **Window:** with dxwrapper, the game opens in a 1280x960 window you can move. To change its size, edit `DdrawOverrideWidth` and `DdrawOverrideHeight` in `dxwrapper.ini` beside the game: 0 and 0 give 640x480, and 1920 and 1440 give three times the size.
- **Full screen:** rename `ddraw.dll` to `ddraw.dll.off`. The game then switches the screen to 640x480 full screen.
- **Pausing and quitting:** Alt+Tab pauses the game. ESC asks whether to quit: press Y to quit or N to go back. In the window, the question may show over a black window.
- **Saves:** they go in the game's folder (`save0000.dds` …).

The play folder has a `README.txt` with the same notes.

## How it works

`build_english.sh` runs these steps; each tool has its own comments.

1. **Disc:** `tools/disc/extract_tree.py` copies the game's `DDSWIN` folder out of the image. `tools/disc/extract.py` takes the original `DDS.EXE`, whose pictures and sounds (its resources) are linked into the new EXE.
2. **Japanese text:**
   - `tools/text/giten_text.py` dumps the disc's Japanese text into `build/`.
   - `tools/text/en_tables.py` puts it back beside the published English. The repository's tables (`translation/en/*.tsv`) hold only ids and English.
   - The Japanese of the program's own strings comes from the source code (`src/`).
3. **English into the game:**
   - `giten_insert.py` rewrites the event scripts and keeps every jump in them pointing at the right place.
   - `giten_names.py` writes the names and descriptions.
   - `giten_code_en.py` makes a copy of the source with the program's strings in English.
4. **EXE:** `build.py` compiles that copy with Visual C++ 5.0 under Wine, with two switches:
   - `GITEN_ENGLISH`: line breaks between words, whole names, item descriptions and wider columns.
   - `GITEN_WIN10`: the Windows 10 fixes and the window support.
5. **Pictures:** `tools/text/giten_picture_patch.py apply` applies `patches/pictures/*.gwp` to the disc's pictures. Each patch checks a SHA-256 of the disc picture it was made for.
6. **Play folder:** the disc's data folders, the English files over them, the EXE, a README, and dxwrapper's files if requested.

The game code changes are all inside `#ifdef GITEN_ENGLISH` or `#ifdef GITEN_WIN10`. Without them, `build.py` builds the original Japanese game. Comments name decisions such as `D155`; those refer to the decision log of the N64 port this work came from, which is not part of this repository.

## The compiler

`build.py` needs Visual C++ 5.0 SP3 and the DirectX 6.1 SDK headers and libraries, in one folder:

```
toolchain/
  msvc/bin, msvc/include, msvc/lib    Visual C++ 5.0 with Service Pack 3
  dx/Include, dx/Lib                  DirectX 6.1 SDK
```

How it was put together:

1. **Base:** Visual C++ 5.0 from *Visual Studio 97 Professional, Disc 3*:
   - `DEVSTUDIO\VC\{BIN,INCLUDE,LIB}`
   - `DEVSTUDIO\SHAREDIDE\BIN\{MSPDB50,MSDIS100,RC,RCDLL}.DLL/.EXE`
   - `DEVSTUDIO\VC\REDIST\MSVCP50.DLL`
2. **Service Pack 3 on top**, from the *Visual Studio 97 Service Pack 3* disc: `ENU\VC\BIN\*`, `ALL\VC\BIN\*`, `ALL\VC\INCLUDE\*` and `ALL\VC\LIB\*` over `msvc/bin`, `msvc/include` and `msvc/lib`. Use the English `ENU` build; its `LINK.EXE` is 5.10.7303, SHA-256 `04c892989f4cc8076ef45e033215eb7aefbdf1459cbee9b13a81f8ddb718b579`.
3. **DirectX 6.1 SDK** (`dx61sdkimage.exe`, 75,224,112 bytes): its `Include` and `Lib` folders go in `dx/`. The image is a self-extracting archive; unpack it with 7-Zip rather than running it.

`tools/toolchain/install_toolchain.py` helps on Windows (with Python and 7-Zip). `--vc5` copies a DevStudio tree you assembled (steps 1 and 2) and checks the linker's pinned hashes. `--dx61` unpacks the SDK image without running it:

```
python -I install_toolchain.py --vc5 PATH\TO\DEVSTUDIO
python -I install_toolchain.py --dx61 PATH\TO\dx61sdkimage.exe
```

It writes `toolchain/` beside itself; pass that folder to `--toolchain`. Never commit these files.

## The translation

- **What's covered:** an original English translation from the Japanese. It keeps the honorifics and each character's voice. Every script line is in English except a few hundred lone dictionary words, which the game prints from its English dictionary.
- **Not yet checked on screen:** some menus, among them the skill and fusion lists.
- **Long names:** a few long item and skill names are cut short in the Windows lists, which keep their 1999 widths.

## Status

| What | Status |
|---|---|
| **Wine (as an English-language Windows)** | Tested from the title screen through NEW GAME, the opening, the shelter's menus and the first dungeon walk, in the 640x480 and 1280x960 windows and in full screen. |
| **Real Windows 10** | Not tested yet: the window, Alt+Tab, saving and loading, and longer play. Please report what you find. |
| **Quit question** | In the window, dxwrapper can't show it over the game's own picture, so it appears over a black window. |

## Working on it

- [`docs/CHANGES.md`](docs/CHANGES.md) lists every change made to the game's code, build and data, with where and why.
- [`docs/HANDOFF.md`](docs/HANDOFF.md) gives the current state, the rules, how to test in Wine (`tools/test/wine_play.sh`), and where to start for each kind of change.
- [`docs/translation/`](docs/translation/README.md) holds the translator's documents: the style guide, the name index, the untranslated lines, the workspace guide, and the research behind them.

## Licence

- **Source code:** CC0 1.0, like the decompilation it comes from. This covers `src/`, `include/`, `build.py`, the tools and the scripts. See `LICENSE`.
- **Translation, translator's documents and picture patches:** `translation/`, `docs/translation/` and `patches/` were made for this project. `translation/` holds only ids and English text. `patches/` holds only the pixels redrawn for the English writing; the rest of each picture comes from your disc.
- **dxwrapper:** by Elisha Riedlinger, under the zlib licence. It is downloaded at build time, not stored here.
- **The game:** © 1995-1999 ATLUS / SHIPS / Aya Nishitani / ASCII Corp. This project is not affiliated with them. You need your own copy of the game.
