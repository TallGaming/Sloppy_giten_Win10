# Handoff

For the next person or agent who changes this project. It says where things stand, how to build and test, and where to start for each kind of change. What was changed and why is in [CHANGES.md](CHANGES.md); read that first.

**Last updated:** 2026-12-02: the window can be dragged (`KeepWindowPlace`, CHANGES.md section 2).

## Where it stands

| | |
|---|---|
| **Builds** | `./build_english.sh` makes the play folder from a disc image in about a minute. A fresh clone reproduces the tested build file for file; only the EXE's 2-byte link timestamp differs. |
| **Tested in Wine, as an English-language Windows** | Title screen, NEW GAME, the opening mail and questions, the shelter's menus and the first dungeon walk, in a 640x480 window, a 1280x960 window and full screen. In full screen, the walk frame is pixel-identical before and after the Windows 10 changes. |
| **Tested on real Windows 10** | The 1280x960 window on a 250% scaled 4K desktop: it opens, its title bar can be dragged and the window stays put, and clicks reach the game at the new place (NEW GAME into the shelter). Full screen (ddraw.dll renamed) was checked in Wine only. Until 2026-12-02 a drag threw the window to the screen's top-left corner. |
| **Not tested** | Real Windows 10: Alt+Tab, saving and loading, battles, and anything past the first scenes. |
| **Translation** | Every script line is in English. A few hundred lone dictionary words print from the game's English dictionary. The skill and fusion lists have not been seen on screen yet. |
| **Known issues** | In the window, the ESC/close "Quit the game?" box shows over a black window, because dxwrapper has no `FlipToGDISurface`. In the item, skill, equipment and fusion lists, long names are cut short (see "Widening the lists"). |

## The rules

1. **No game files in the repository, ever:**
   - the disc image or anything copied out of it (`ET FC M P S W`, `DDS.EXE`, `CONFIG.EXE`)
   - the Japanese text, including `build/work/source` and `build/work/en`
   - the full pictures
   - the built EXE, which carries the game's resources

   Everything built goes in `build/`, which git ignores.
2. **No Microsoft files:** not the compiler, not the DirectX SDK, not `d3drm.dll`. Do not commit dxwrapper either; the build downloads it.
3. **The translation stays English only.** Columns `id english fit status` (names: `id english fit`; banks: `id english`) and ASCII only. Check before committing:
   ```bash
   LC_ALL=C grep -lP '[^\x00-\x7F]' translation/en/*.tsv
   ```
   It must print nothing.
4. **Pictures go in as `.gwp` patches** (changed pixels only), never as images.
5. **Every code change sits inside a switch:** `#if defined(GITEN_ENGLISH)` for English text logic, `#ifdef GITEN_WIN10` for Windows 10 or window fixes. A build without the switches must stay the original game. Comment each change: what it does and why.
6. **The code compiles with Visual C++ 5.0 (1997).** C files are C89: declare variables at the top of a block, and no `for (int i = ...)`. `//` comments are accepted. The headers predate Windows 2000, so look newer Windows functions up with `GetProcAddress`, as `WinMain` does for `SetProcessDPIAware`.
7. **Keep LF line ends** (`.gitattributes` enforces them). A CRLF `build_english.sh` will not run.

## Build and test

Setup (Ubuntu or WSL):

```bash
sudo dpkg --add-architecture i386 && sudo apt update
sudo apt install -y python3 wine wine32:i386 curl xvfb xdotool x11-apps
```

Build:

```bash
./build_english.sh --image /path/to/DDSWin.img --toolchain /path/to/toolchain --get-dxwrapper
```

Test in Wine (headless, about 2.5 minutes each):

```bash
tools/test/wine_play.sh build/Giten-English-Windows full     # Wine's own DirectDraw, full screen
tools/test/wine_play.sh build/Giten-English-Windows window   # dxwrapper's window
python3 -I tools/test/framecmp.py build/test/full-walk.png OLD-full-walk.png
```

The frames are `build/test/TAG-{title,mail,room,walk}.png`. `wine_play.sh` prints where the window's picture starts.

- **Full screen against an earlier full-screen frame:** must be 0 differing pixels.
- **Window against full screen:** set the window to 640x480 first (`DdrawOverrideWidth` and `DdrawOverrideHeight` 0 in the play folder's `dxwrapper.ini`). On the test's 1600x1200 desktop its picture then starts at 480,373, so compare with `framecmp.py build/test/window-walk.png build/test/full-walk.png 480 373`. The 2D layers match exactly; the 3D view differs only in filtering and fog, by about 36,000 pixels.

Things to know about testing in Wine:

- Under Wine, test as an English-language Windows: `wine_play.sh` sets `LANG=en_US.UTF-8`. With a Japanese locale, code-page bugs stay hidden.
- Wine uses its built-in `ddraw.dll` unless told otherwise. `wine_play.sh window` sets `WINEDLLOVERRIDES=ddraw=n,b` so dxwrapper's is used.
- In Wine's virtual desktop, `xdotool getwindowgeometry` reports a window at twice its real position; the script halves it. dxwrapper's log, `dxwrapper-dds.log` in the play folder, has the real one.
- Run the whole test in one command. The hidden display (`Xvfb`) ends when the shell that started it exits, and a game left without a display only draws black.
- The game reads mouse buttons through DirectInput and misses very short clicks: hold each for about 0.2 s, as `wine_play.sh` does.

## Where to start for each kind of change

### Fixing or changing English text

- **Script lines:** edit the `english` column in `translation/en/msXXXX.tsv` (or `idXXXX.tsv`). To find a line:
  - Search the English.
  - Or, after one build, search the Japanese in `build/work/source/script.tsv` (your disc's dump) and use its `id`.

  Notation: `{n}` is a new line. Keep the control codes (`{alt}`, `{fast}`, `{choice}`, `{dN:E=word}`, …) as they are. An event window line is 76 half-width characters and the talk box 52; words now wrap by themselves, but a `{n}` still forces a break.
- **Names and descriptions:** `translation/en/names.tsv`. `fit` is the short form used where a column is fixed: object names fit 16 characters, area names 20.
- **Program strings** (menus, battle messages): `translation/en/code.tsv`. The id `C:src/path:line:n` is the position of the string in the source. **If you edit a source file so its strings move, those ids break**: `en_tables.py` then prints `problem: ... no such program string` and that string stays Japanese. Fix the id by hand, or re-export from the workspace (see "Where the translation comes from"). `giten_code_en.py` refuses English that changes a `printf` format's conversions, or that is longer than a sized `char[]`.
- **Rebuild** with `build_english.sh` and read its output: any `problem:` line is a line left in Japanese.

### Changing a picture

1. Edit a copy of the disc's `FCxxxx.BIN`. Keep the same size and only colours the picture's palette already has; see `tools/text/giten_picture_patch.py` for the format.
2. Run `python3 -I tools/text/giten_picture_patch.py make build/work/disc/FC EDITED_FC_DIR patches/pictures`. It writes a patch for every image that differs.

The redrawn PNGs and the tool that turned them into FC files (`giten_images.py`, `giten_win_pictures.py`) live in the N64 port's workspace, not here.

### Changing game code

- Find the function (CHANGES.md lists every changed one) and put the change inside the right switch.
- After building, test both modes with `wine_play.sh`. The game's own C runtime, DirectDraw and Direct3D 5-era code run under Wine; dxwrapper's Direct3D 9 conversion runs only in window mode.
- **Platform code** is in `src/Platform/`:
  - `winmain.cpp`: the window, messages, input, the main loop and drawing order.
  - `d3dapp.cpp`: DirectDraw and Direct3D setup and input devices.
  - `fontwin32.cpp`: text drawing and the text windows.
- **Game logic** is in `src/Game`, `src/Script` and `src/Text`.

### Widening the lists (an open item)

On the N64, the item, skill, equipment and fusion lists are wider, so whole English names fit. On Windows they keep the 1999 widths and cut long names. Three parts are needed, and they must go together, or the lists either overflow or show an undrawn strip:

1. **Wider formats:** in `statestack.c` (items), `skilluse.c` (skills, 2 blocks), `statuspanel.c` near lines 1145 and 1593 (equipment) and `fusion.c` near lines 1565 and 1577 (fusion), change the guard from `defined(GITEN_N64) && defined(GITEN_ENGLISH)` to `defined(GITEN_ENGLISH)`.
2. **Wider windows:** in `fontwin32.cpp`, `s_englishPlaneWidths` and `WidenEnglishPlanes` (same guard change). Kind 5 goes from 196 to 212 px, kind 10 from 280 to 304, kind 0x13 from 456 to 472.
3. **Wider frame pictures:** bitmap resources 507, 511 and 517 in `DDS.EXE` must grow to 212, 304 and 472 px. Repeat each row's middle column, as the N64 build does, and update `biWidth` and `biSizeImage`. `build.py`'s `resources()` copies the original EXE's resources into `DDS.res`, so that is the place: widen the three 8-bit DIBs there, only when `GITEN_ENGLISH` is defined.

### dxwrapper settings

`build_english.sh` writes `dxwrapper.ini` from the release's own ini; the exact `sed` changes are near its end. Option reference: https://github.com/elishacloud/dxwrapper/wiki/Configuration. If you raise `DdrawOverrideWidth/Height`, keep 4:3 and whole-number scaling. The mouse mapping (`ScreenToGame`) assumes the picture is the largest 4:3 box in the window.

## Where the translation comes from

The translation was written in the workspace of the N64 port of this game (a separate, private project), where the full tables with the Japanese live. This repository's `translation/en` is exported from there by the port's `tools/text/en_export.py`. That tool keeps only `id english fit status`, refuses non-ASCII, and re-keys the program-string ids to the current source.

The translator's own documents (style guide, name index, untranslated lines, workspace guide, research) are copied into [`translation/`](translation/README.md) beside this file. Follow the style guide and the name index for any English you change here.

- **Small fixes:** edit `translation/en` here directly.
- **New translation work in the workspace:** re-export it over `translation/en`, and check the result with a build and the `grep` in "The rules".

## Next steps, in order

1. **Real Windows 10, window and full screen:** start, NEW GAME, Alt+Tab out and back, save and load, a battle, the status, item and skill screens, and display scaling at 125% and 150%. Fix what breaks inside `GITEN_WIN10`.
2. **The ESC/close question in the window:** replace the GDI `MessageBox` with something visible there, or accept it.
3. **Widening the lists** (above).
4. **Untested screens:** the skill and fusion lists, a spell, an item used, the spoils screen, numbers in scripts. Check them on screen, in both modes.
