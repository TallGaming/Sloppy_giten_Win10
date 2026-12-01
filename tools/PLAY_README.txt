Giten Megami Tensei: Tokyo Mokushiroku - English (Windows)
==========================================================

To play: double-click DDS.EXE.

If this folder has ddraw.dll, the game opens in a window twice its original size (1280x960)
with a title bar; drag the title bar to move it. Without ddraw.dll it switches the screen to
640x480 full screen, as the 1999 game did. To switch from the window to full screen, rename
ddraw.dll to ddraw.dll.off (rename it back for the window).

Alt+Tab or clicking another window pauses the game; click it to carry on.
ESC (or the window's X) asks "Quit the game?": press Y to quit, N to go back. In the window
the question may show over a black window.

Window size: in dxwrapper.ini, DdrawOverrideWidth = 1280 and DdrawOverrideHeight = 960. Set
both to 0 for the original 640x480, or 1920 and 1440 for three times (if the screen is big
enough). The window comes from dxwrapper (ddraw.dll, dxwrapper.dll, dxwrapper.ini; free
software, licence in dxwrapper-License.txt, https://github.com/elishacloud/dxwrapper); it writes
a log, dxwrapper-dds.log, next to the game.

Controls are the original game's, mostly the mouse: click the on-screen arrows to walk and
click choices and menu entries.

Saves are kept in this folder (save0000.dds ...).

Needs: Windows 10 (or 7/8/11) with DirectX, and the MS Gothic font, which Windows 10 installs
with "Japanese Supplemental Fonts" (Settings > Apps > Optional features) if it is missing. No
setup program or CONFIG.EXE is needed: the game uses the graphics card's 3D device with
bilinear filtering.

In full screen, if the picture is stretched on a wide screen, set "maintain aspect ratio" (or
"no scaling") in the graphics card's control panel.

This folder holds files made from your own disc. Do not share it.
