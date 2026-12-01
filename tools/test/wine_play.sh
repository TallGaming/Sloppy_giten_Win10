#!/bin/bash
# usage: tools/test/wine_play.sh PLAY_FOLDER [window|full] [TAG]
#
# Runs the built game under Wine on a hidden X display (Xvfb), as an English-language Windows
# would (code page 1252, no game settings in the registry), plays NEW GAME into the first dungeon
# walk by clicking, and saves frames of the whole display as build/test/TAG-*.png. Nothing shows
# on your screen. Needs: wine (32-bit), Xvfb, xdotool, xwd (x11-apps), python3.
#   window  load the folder's dxwrapper ddraw.dll (Wine prefers its own otherwise): the game in a
#           window on a 1600x1200 desktop; clicks are aimed at the window's picture
#   full    Wine's own DirectDraw: 640x480 full screen (the default)
# The game's prefix is build/test/wineprefix (made on first use). Everything runs in this one
# command: the hidden display ends with it.
#
# Frames: TAG-title (the title screen), TAG-mail (the opening mail), TAG-room (the shelter's
# room menu), TAG-walk (the first dungeon corridor). Compare two with tools/test/framecmp.py.
set -u
FOLDER=$(realpath "${1:?usage: wine_play.sh PLAY_FOLDER [window|full] [TAG]}")
MODE=${2:-full}; TAG=${3:-$MODE}
HERE=$(dirname "$(readlink -f "$0")"); REPO=$(cd "$HERE/../.." && pwd)
OUT=$REPO/build/test; mkdir -p "$OUT"
export WINEPREFIX=$OUT/wineprefix WINEDEBUG=-all LANG=en_US.UTF-8 LC_ALL=C.UTF-8 DISPLAY=:91
[ -d /usr/lib/i386-linux-gnu/wine ] && export PATH=/usr/lib/i386-linux-gnu/wine:$PATH
if [ "$MODE" = window ]; then
  export WINEDLLOVERRIDES="ddraw=n,b;mscoree,mshtml="; DESK=1600x1200
else
  export WINEDLLOVERRIDES="ddraw=b;mscoree,mshtml="; DESK=640x480
fi
Xvfb :91 -screen 0 1600x1200x24 -nolisten tcp >/dev/null 2>&1 &
XPID=$!; sleep 2
[ -d "$WINEPREFIX" ] || wineboot -i >/dev/null 2>&1
# MS Gothic for the game's few full-width characters: from Windows when WSL can see it
F=$WINEPREFIX/drive_c/windows/Fonts
[ -f "$F/msgothic.ttc" ] || { [ -f /mnt/c/Windows/Fonts/msgothic.ttc ] && cp /mnt/c/Windows/Fonts/msgothic.ttc "$F/"; } \
  || echo "note: no msgothic.ttc in the prefix; full-width characters will be blank"
wine reg delete 'HKCU\Software\ASCII\GITEN_DDS' /f >/dev/null 2>&1  # as on a PC that never ran it
grab() {  # $1 = name; saves the whole display (window) or the 640x480 desktop (full)
  xwd -root -silent > "$OUT/x.xwd" && python3 -I "$HERE/grab.py" "$OUT/x.xwd" "$OUT/$TAG-$1.png" \
    $([ "$MODE" = full ] && echo 640 480) && echo "saved build/test/$TAG-$1.png"
}
(cd "$FOLDER" && wine explorer /desktop=giten,$DESK DDS.EXE >"$OUT/wine.log" 2>&1 &)
sleep 25
# Where the game's 640x480 picture is. In full screen: at 0,0. In a window: the client area; in
# Wine's virtual desktop xdotool reports a window at twice its real position, so its x and y are
# halved (dxwrapper's own log, dxwrapper-dds.log, has the real rectangle).
OX=0 OY=0 SCALE=1
if [ "$MODE" = window ]; then
  G=$(xdotool search --name DDSWIN | head -1)
  eval "$(xdotool getwindowgeometry --shell "$G")"
  SCALE=$(( (WIDTH - 6) / 640 )); [ $SCALE -lt 1 ] && SCALE=1
  OX=$(( X / 2 + (WIDTH - 640 * SCALE) / 2 )); OY=$(( Y / 2 + HEIGHT - 480 * SCALE - (WIDTH - 640 * SCALE) / 2 ))
  echo "window ${WIDTH}x$HEIGHT, picture at $OX,$OY, scale $SCALE"
fi
# A held click at game pixel (x, y): the game reads the buttons through DirectInput and misses
# very short clicks.
hold() { xdotool mousemove $((OX + $1 * SCALE)) $((OY + $2 * SCALE)); sleep 0.3
         xdotool mousedown 1; sleep 0.2; xdotool mouseup 1; sleep "${3:-1.2}"; }
grab title
for i in 1 2 3; do hold 300 375 3; done; grab mail              # NEW GAME, the opening
for i in $(seq 1 63); do hold 428 131; done                       # mail and questions: first choice
hold 585 116; hold 585 171 2; for i in 1 2 3 4; do hold 300 400; done; grab room  # terminal: 6, OK
hold 455 163 6; xdotool mousemove $((OX + 60 * SCALE)) $((OY + 150 * SCALE)); sleep 1; grab walk  # "Go out"
pgrep -f DDS.EXE >/dev/null && echo "the game is still running" || echo "the game has exited"
wineserver -k; kill $XPID 2>/dev/null
