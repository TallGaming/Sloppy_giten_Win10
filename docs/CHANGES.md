# Changes from the decompilation

Every change this repository makes to the game's code, its build and its data. Each entry says where the change is, what it does and why. For how to work on the project, see [HANDOFF.md](HANDOFF.md).

**Starting point.** The code is [TallGaming/sloppy-giten--win-decomp](https://github.com/TallGaming/sloppy-giten--win-decomp) at commit `28988ff`: the 1999 Windows `DDS.EXE`, decompiled to C and C++ that rebuilds it with Visual C++ 5.0. It came here through an N64 port of the same game. That port also changed the shared code, always inside `#ifdef GITEN_N64`, which the Windows build never defines, so those changes are not described here.

**Rule for every change.** Each one sits inside a preprocessor switch, so a build without the switches is the original game:

| Switch | Set by | Means |
|---|---|---|
| `GITEN_ENGLISH` | `build_english.sh` (`build.py --define GITEN_ENGLISH`) | The English text code: line breaks, names, columns. The N64 English build defines it too. |
| `GITEN_WIN10` | `build_english.sh` | The Windows 10 fixes and the windowed mode. Windows only. |
| `GITEN_N64` | The N64 port's Makefile, never here | The N64 port's own code; ignore it. |

Built without these switches, the code compiled the same as the original, function for function (2,685 identical, checked with the N64 port's object compare).

Comments in the code name decision numbers such as `D155`. They refer to the N64 port's decision log, which is not in this repository; this document has the same information. Line numbers below are as of the first commit and will drift, so search for the function name.

## 1. The English text code (`GITEN_ENGLISH`)

The N64 port wrote these blocks for its English build. This project turned the ones that are plain game logic on for Windows too: their guard went from `#if defined(GITEN_N64) && defined(GITEN_ENGLISH)` to `#if defined(GITEN_ENGLISH)`.

| File | Function | What it does | Why |
|---|---|---|---|
| `src/Text/windowtext.c` | `PrintWindowText`, `PutTextChar`, `BreakBeforeWord` (new) | Breaks lines between words: a half-width word that does not fit moves to the next line, and a space that does not fit is dropped. Half-width letters use the whole line, without the 2-cell margin that Japanese line breaking keeps. | The original breaks at any character, which is fine for Japanese and splits English words. The translation is fitted to the full line (76 cells in event windows, 52 in the talk box). |
| `include/Text/WindowText.h` | Declares `BreakBeforeWord` | | |
| `src/Script/scriptctx.c` | `StepScript` | Calls `BreakBeforeWord` for script text, looking ahead in the script's bytes for the rest of the word. | Most of the game's text is printed by the event scripts, one character at a time. |
| `src/Script/scriptvars.c` | `OpPrintNumber` | Prints numbers inside scripts with half-width digits. | The original turns them full-width, which looks wrong in English. |
| `src/Game/character.c` | `WholeText` (new), `GetConditionName` | In battle sentences, a condition name is printed in full ("Poisoned") instead of the short form the status columns use. The table is `whole_texts.inc`, generated at build time. | The short forms fit the columns but read badly in a sentence. |
| `src/Game/character.c` | `FormatFullName` | (1) Whole demon names from `full_names.inc`, generated at build time: the save file's 17-byte name field keeps the short form. (2) A space between a half-width family name and given name ("Katsuragi Ayato"). Includes `<ctype.h>` for `isalnum`. | Japanese names run together, and English names need the space. Many English demon names do not fit 16 letters. |
| `src/Game/character.c` | `WholeText`, `FormatFullName` | Their `for (i16 i = ...)` loops now declare `i` first. | Visual C++ 5.0 compiles C89, which has no declarations inside `for`. |
| `src/Game/character.c` | `FormatStatusLine` (the party list) | The name column is 20 wide instead of 17. | Whole names; this window has room for them. |
| `src/Game/itemrecord.c` | `ReadOptionalCryptHandle`, `DecodeItemRecord`, `LoadItemFiles` | Reads the item descriptions from a second record of `et0001` when the file has one. Guard: `GITEN_N64 \|\| GITEN_ENGLISH`. | The English item table is too big for the record's 16-bit offsets, so the English data puts the descriptions in a table of their own. Without this block Windows shows no item descriptions. |
| `src/Script/scriptvars.c`, `include/Script/ScriptBlock.h` | `ResizeScriptEntry`, `ShiftScriptEntries` (added 2026-12-03) | The entry length is `u16` and the change in size `i32` (they were `i16`). `tools/text/giten_insert.py` refuses a block too big for the game (an entry of 0xFFFF bytes or more, or 0x400 plus the entries past 0xFFFF): that block stays Japanese. | "Use the radio" crashed. The radio opens the shelter terminal, `ms006a`, whose first entry is 34300 bytes in English (28291 in Japanese); as `i16` the length turned negative and the loader wrote past the end of its memory. |
| `src/Game/itemrecord.c` | `DiscardMenuHandler` | The item column is 22 wide instead of 18. | Whole item names; this window has room. |
| `src/Game/fusion.c` | `DrawFusionPreviewCard` | The demon name column is 20 wide instead of 16. | Whole names; this window has room. |
| `src/Game/statuspanel.c` | `DrawStatusName`, `DrawEquipLine`, `SkillListHandler` (3 blocks) | Wider name, item and skill columns (20, 22, 18), with the skill list's heading moved to match. | Whole names; these windows have room. |

**Still N64-only** (guard still `GITEN_N64 && GITEN_ENGLISH`):

- The item lists (`statestack.c`), the skill lists (`skilluse.c`), the two-column equipment lists (`statuspanel.c` near lines 1145 and 1593) and the fusion lists (`fusion.c` near lines 1565 and 1577). These need wider windows (`fontwin32.cpp` `s_englishPlaneWidths` / `WidenEnglishPlanes`) and wider frame pictures (bitmap resources 507, 511 and 517 in `DDS.EXE`). On Windows these lists keep their 1999 widths, so long names are cut (items at 18-20 letters, skills at 16). See HANDOFF.md, "Widening the lists".
- `fontwin32.cpp` near lines 14 and 3166: the N64's own letter shapes, made for a TV picture. Windows keeps the game's original letters.

## 2. The Windows 10 fixes (`GITEN_WIN10`)

| File | Function | What it does | Why |
|---|---|---|---|
| `src/Platform/winmain.cpp` | `WinMain` (start) | `_setmbcp(932)`, plus `#include <mbctype.h>` at the top of the file. | The C runtime takes the system's code page at start. On an English Windows (code page 1252) every two-byte Shift-JIS character split in two, and script text bytes could run as opcodes. |
| `src/Platform/fontwin32.cpp` | `CreateGlyphSurface` | `CreateFontA` asks for `"MS Gothic"` with `SHIFTJIS_CHARSET` instead of an unnamed `DEFAULT_CHARSET` font. | Only a Japanese Windows gives MS Gothic as its default font; elsewhere the default has no Japanese glyphs. |
| `src/Platform/fontwin32.cpp` | `RenderGlyph` | Converts each two-byte code with `MultiByteToWideChar(932, ...)` and calls `GetGlyphOutlineW`. | `GetGlyphOutlineA` reads the code through the system's code page. Under Wine as en-US, full-width spaces drew as "@". English letters were never affected, because half-width characters come from the game's own bitmap table (`s_halfWidthGlyphs`). |
| `src/Platform/winmain.cpp` | `WinMain` (start) | Calls `SetProcessDPIAware`, looked up by name because Visual C++ 5.0's headers predate it. | On a 125% or 150% desktop Windows scaled the 640x480 window and moved the cursor (`ClipCursor`, `GetCursorPos`). |
| `src/Platform/winmain.cpp` | `WinMain`, after `LoadDeviceSettings` | When the registry has no `DevConfig` (written by the disc's CONFIG.EXE), uses built-in settings: the hardware device, a 16-bit depth buffer, bilinear filtering and alpha blending. It always uses the hardware device. | The original quit silently without CONFIG.EXE. Its software choice asks for the Ramp rasterizer, which Windows Vista and later do not have. |
| `src/Platform/winmain.cpp` | `RenderFrame` | Calls `RestoreTextures()` each frame once `RestoreSurfaces` succeeds. | After Alt+Tab the original restored textures once, in `WM_ACTIVATEAPP`, often before Windows 10 had the display mode back, so walls could come back blank. `RestoreTexture` does nothing for a texture that is not lost. |
| `src/Platform/winmain.cpp` | `GetSavePath` | Saves go in the EXE's folder (`GetModuleFileName`) instead of `%WINDIR%`. | Windows 10 silently redirects writes to `%WINDIR%` into VirtualStore. |

### The windowed mode (dxwrapper)

dxwrapper (`ddraw.dll` beside the EXE) draws the game's DirectDraw and Direct3D through Direct3D 9, in a window. These changes let the game work in it. In full screen they change nothing: the picture is 640x480 at 0,0, and the full-screen frames are pixel-identical.

| File | Function | What it does | Why |
|---|---|---|---|
| `src/Platform/winmain.cpp` | `ScreenToGame` (new), used by `DrawMouseCursor` and `PollInput` | Maps `GetCursorPos` from the window to the game's 640x480. The picture is the largest 4:3 box in the client area, so it works for any window size. | The game reads the mouse as a screen position and drew its cursor and hit tests there. |
| `src/Platform/winmain.cpp` | `ClipCursorToGame` (new), used in `WM_ACTIVATEAPP`, the ESC and close prompts, `WM_WINDOWPOSCHANGED` (new case) and after `InitDirectX` | Clips the cursor to the client area, or releases it when the window has a title bar. | The original clipped it to the screen's top-left 640x480, which trapped the cursor and kept the title bar out of reach. |
| `src/Platform/winmain.cpp` | `WM_SETCURSOR` | Hides Windows' cursor only over the client area (`HTCLIENT`). | The title bar and border keep the normal arrow. |
| `src/Platform/d3dapp.cpp` | `ReapplyViewViewport` (new, declared in `include/Platform/D3DApp.h`) | Sets the 3D device's viewport again: 640x328, with the same clip range as `InitDirect3D`. | dxwrapper resets a device's viewport to the whole screen on that device's first ordinary call after the viewport is set, and ignores `SetCurrentViewport` for a viewport that is already current. The 3D view was drawn 480/328 times too tall. On real Direct3D this re-sets identical data. |
| `src/Platform/winmain.cpp` | after each `g_d3dDevice->BeginScene()`: `DrawScreenFade`, `RenderViewMode` (2), `RenderFieldView`, `RenderFieldMode` | Calls `ReapplyViewViewport()`. | As above. |
| `src/Platform/winmain.cpp` | `KeepWindowPlace` and `KeepWindowPlaceProc` (new, added 2026-12-02), called in `WinMain` after `InitDirectX` | When the window has a title bar and a wrapper has put its own window procedure in front of `MainWindowProc`, puts `KeepWindowPlaceProc` in front of that. It marks a `WM_WINDOWPOSCHANGING` whose size equals the window's present size as `SWP_NOSIZE` (a move only), then passes every message on. Not installed in full screen. | The window could not be moved: dragging or clicking the title bar threw it back to the screen's top-left corner, title bar off screen. dxwrapper (v1.9.8700.25, `CheckFixWindowPos` in its `IDirectDrawX.cpp`) answers every position change that carries a size, in exclusive mode, by comparing the window's outer size with its back buffer; with a title bar they always differ, so it moves the window to the corner. A title-bar drag sends such a change. dxwrapper skips messages marked `SWP_NOSIZE`. |

What was tried and dropped:

- Moving the viewport's clip range into the projection matrix: no effect.
- `SetCurrentViewport` after each `BeginScene`: no effect, for the reason above.
- Resizing the window from the game: dxwrapper resized it back (the same `CheckFixWindowPos` as above).

dxwrapper settings are written by `build_english.sh`: `Dd7to9`, `EnableWindowMode`, `WindowModeBorder`, `EnableVSync`, `DdrawOverrideBitMode = 16`, and `DdrawOverrideWidth/Height = 1280x960` with integer scaling and the aspect ratio kept.

## 3. The build

| File | Change |
|---|---|
| `build.py` | New option `--include DIR`: an extra header folder (the generated `full_names.inc` and `whole_texts.inc`). Its existing `--define` sets the switches. |
| `build_english.sh` | New. One command from disc image to play folder; it is commented step by step. Because `build.py` compiles the sources beside itself, the script copies `build.py` into the English source tree and runs it there. |
| `.gitattributes` | All text files use LF line ends, and `*.gwp` files are binary. |
| `.gitignore` | Keeps `build/`, executables, DLLs, disc images and archives out of the repository. |

## 4. The text and picture tools (`tools/`)

| Tool | Status | What it does |
|---|---|---|
| `tools/disc/extract_tree.py`, `extract.py` | From the N64 port's `tools/survey/` | Copy files out of an ISO 9660 image, raw 2352-byte or 2048-byte sectors. |
| `tools/text/giten_text.py` | From the N64 port | Dumps every piece of Japanese text with a stable id. Here it dumps the user's disc into `build/work/source`. |
| `tools/text/giten_insert.py`, `giten_script.py`, `giten_bank.py`, `opcodes.json` | From the N64 port | Put English into the event scripts: an exact walker over the script bytecode, with every jump re-aimed. Also the dictionary banks. |
| `tools/text/giten_names.py` | From the N64 port | Names and descriptions into the data files; writes `full_names.inc`. |
| `tools/text/giten_code_en.py` | From the N64 port | A copy of the source tree with the program's strings in English; writes `whole_texts.inc`. It checks printf formats and array sizes. |
| `tools/text/en_tables.py` | New | Rebuilds the full tables the tools above read. It takes the ids and English from `translation/en`, the Japanese from the disc dump, and the program strings' Japanese from `src/`. |
| `tools/text/giten_picture_patch.py` | New | `apply` writes the English pictures from `patches/pictures/*.gwp` into copies of the disc's `FC` files. `make` creates patches. The file format is described at the top of the tool. |
| `tools/toolchain/install_toolchain.py` | From the N64 port | Lays out Visual C++ 5.0 SP3 and the DirectX 6.1 SDK and checks the pinned hashes. Runs on Windows. |
| `tools/test/wine_play.sh`, `grab.py`, `framecmp.py` | New | The Wine test: plays NEW GAME into the first dungeon, in a window or full screen, saves frames and compares them. |
| `tools/PLAY_README.txt` | New | The `README.txt` that goes in the play folder. |

## 5. The data

- **`translation/en/*.tsv`**: one table per script file (`ms*.tsv`, `id*.tsv`), plus `names.tsv`, `code.tsv` (program strings), `bank.tsv` and `bank_code.tsv` (dictionary entries). Columns:
  - script and code tables: `id english fit status`
  - `names.tsv`: `id english fit`
  - the bank tables: `id english`

  Text uses the script notation: `{n}` is a new line, and `{alt}`, `{fast}`, `{choice}`, `{dN:E=word}` and the others are control codes. Ids:
  - `S:file:block:k:offset`: a script line
  - `N:kind:n`: a name
  - `C:src/path:line:n`: a program string, the n-th string literal in that file
  - `B:bank:entry`: a dictionary entry

  A row with no English keeps the Japanese. `fit` is a shorter form for a fixed column. The tables hold only ASCII, with no Japanese.
- **`patches/pictures/*.gwp`**: the 10 English pictures as changed pixels:
  - `01631`: the developers' placeholder card
  - `02055`: the red title card
  - `02203-02204`: the logo over the city
  - `02509-02514`: the title logo appearing (02514 also has the copyright line)

  Each patch names its `FC` file and image, and checks a SHA-256 of the disc picture.
