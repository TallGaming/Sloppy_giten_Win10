#include <rva.h>
#include <Gfx/DisplayConfig.h>
#include <Gfx/Texture.h>
#include <Giten/Resource.h>
#include <Platform/Com.h>
#include <Platform/GameApi.h>
#include <Platform/Ime.h>
#include <Platform/InputSound.h>
#include <Platform/Joystick.h>
#include <Platform/Mesh.h>
#include <Platform/Scene3D.h>
#include <Platform/WindowsX.h>
#include <Platform/WinMain.h>
#include <Platform/WinMainInternal.h>
#include <Platform/WinMM.h>
#include <Sound/MidiStream.h>
#include <Text/TextAttr.h>
#ifdef GITEN_WIN10
#include <mbctype.h> // _setmbcp (D154)
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Game/Clock.h>

#include <Game/GameMainShared.h>

HWND g_mainWindow;

RECT g_windowRect;

static i32 s_markedHotspot = HOTSPOT_NONE;

MapScreenOffset g_mapScreenOffsets[MAP_SCREEN_COUNT] = {
    {-112, -36},
    {176, -36},
    {464, -36},
    {-112, 164},
    {176, 164},
    {464, 164},
};

static BOOL (*s_moveSteps[16])(D3DVALUE* progress) = {
    NoMoveStep,
    SlideForward,
    SlideBack,
    SlideLeft,
    SlideRight,
    TurnLeftStep,
    TurnRightStep,
    TurnAroundStep,
    NoMoveStep,
    NoMoveStep,
    NoMoveStep,
    NoMoveStep,
    NoMoveStep,
    NoMoveStep,
    NoMoveStep,
    NoMoveStep,
};

static i32 s_movePadButtons[8] = {
    PAD_NONE,
    PAD_FORWARD,
    PAD_BACK,
    PAD_LEFT,
    PAD_RIGHT,
    PAD_LEFT,
    PAD_RIGHT,
    PAD_BACK,
};

static i32 s_doorCorners[4][4][2] = {
    {{-1, 1}, {1, 1}, {1, 1}, {-1, 1}},
    {{1, 1}, {1, -1}, {1, -1}, {1, 1}},
    {{1, -1}, {-1, -1}, {-1, -1}, {1, -1}},
    {{-1, -1}, {-1, 1}, {-1, 1}, {-1, -1}},
};

static i32 s_doorWidths[16] = {
    120,
    113,
    105,
    98,
    90,
    83,
    75,
    68,
    60,
    53,
    45,
    38,
    30,
    23,
    15,
    8,
};

static D3DVALUE s_doorEdgeU[16] = {
    0.2f,
    0.1875f,
    0.175f,
    0.1625f,
    0.15f,
    0.1375f,
    0.125f,
    0.1125f,
    0.1f,
    0.0875f,
    0.075f,
    0.0625f,
    0.05f,
    0.0375f,
    0.025f,
    0.0125f,
};

static D3DVALUE s_boxUV[4][4][2] = {
    {{0.01f, 0.01f}, {0.49f, 0.01f}, {0.49f, 0.49f}, {0.01f, 0.49f}},
    {{0.51f, 0.01f}, {0.99f, 0.01f}, {0.99f, 0.49f}, {0.51f, 0.49f}},
    {{0.01f, 0.51f}, {0.49f, 0.51f}, {0.49f, 0.99f}, {0.01f, 0.99f}},
    {{0.51f, 0.51f}, {0.99f, 0.51f}, {0.99f, 0.99f}, {0.51f, 0.99f}},
};

static i32 s_enemySizes[8][2] = {
    {128, 232},
    {128, 184},
    {128, 136},
    {128, 88},
    {112, 40},
    {80, 64},
    {48, 128},
    {16, 256},
};

static i16 s_turnImageCodesRight[8] = {2, -1, 0, 1, -1, -1, 0, 0};

static i16 s_turnImageCodesLeft[8] = {0, 1, 2, -1, 1, 1, 0, 0};

#ifdef GITEN_AUTOPLAY
extern "C" void n64p_fatal(const char* format, ...); // TEST-ONLY(I-025 trap), RenderEnemy
#endif

static void (*s_renderModes[16])(BOOL draw) = {
    RenderEventMode,
    RenderViewMode,
    RenderSceneMode,
    RenderFieldView,
    RenderPictureMode,
    RenderPanelMode,
    RenderFieldMode,
    RenderBlankMode,
    RenderStatusMode,
    RenderLayersMode,
    RenderNothing,
    RenderNothing,
    RenderNothing,
    RenderNothing,
    RenderNothing,
    RenderNothing,
};

static i32 s_cameraOffsets[4][2] = {{0, -160}, {-160, 0}, {0, 160}, {160, 0}};

static D3DVALUE s_billboardAxes[4][2] = {{-1.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 0.0f}, {0.0f, -1.0f}};

static i32 s_pressedLayer = SCREEN_LAYER_NONE;

static i32 s_rightPressedLayer = SCREEN_LAYER_NONE;

Hotspot g_hotspots[64];

i16 g_spriteOrder[SPRITE_SLOT_COUNT];

POINT g_dragOffset;

u32 g_hotspotCount;

CIme g_ime;

static b32 s_dragMoved = false;

static i32 s_busyFrame = 0;

static b32 s_doorOpening = false;

static i32 s_doorFrame = 0;

static u32 s_markedCount = 0;

static i32 s_markFrame = 0;

static i32 s_keypadHighlightFrames = 0;

static i32 s_clickedButton = 0;

static char s_directXErrorCaption[] = "";

static char s_loadErrorCaption[] = "";

void GetSavePath(char* path, i16 slot) {
    char name[64];

#ifdef GITEN_WIN10
    // D155: saves go beside DDS.EXE. The original writes them into the Windows folder, which
    // Windows 10 silently redirects to %LOCALAPPDATA%\VirtualStore (lost when the game runs as
    // administrator, and hard to find). The callers' buffers hold 256 bytes.
    GetModuleFileName(NULL, path, 256);
    if (strrchr(path, '\\') != NULL) {
        *strrchr(path, '\\') = '\0'; // keep the folder, drop "DDS.EXE"
    }
#else
    GetWindowsDirectory(path, 256);
#endif
    sprintf(name, "\\save%.4x.dds", slot);
    strcat(path, name);
}

void WaitMilliseconds(DWORD ms) {
    DWORD end = timeGetTime() + ms;

    do {
    } while (timeGetTime() < end);
}

RECT g_savedClipRect;

void ConfineCursor(void) {
    if (!GetClipCursor(&g_savedClipRect)) {
        if (!GetWindowRect(GetDesktopWindow(), &g_savedClipRect)) {
            ZeroMemory(&g_savedClipRect, sizeof(g_savedClipRect));
            return;
        }
    }
    if (!ClipCursor(&g_windowRect)) {
        ZeroMemory(&g_savedClipRect, sizeof(g_savedClipRect));
    }
}

void RestoreCursorClip(RECT* rect) {
    if (rect->right != 0) {
        ClipCursor(rect);
    }
}

#ifdef GITEN_WIN10
// D157: a DirectDraw wrapper (dxwrapper) can show the game in a movable, bordered window that
// may be bigger than 640x480 (the picture stretched). The game reads the mouse as a screen
// position (GetCursorPos) and clips it to the screen's top-left 640x480, which only fits
// fullscreen. In fullscreen the client area is 640x480 at 0,0, so both functions below change
// nothing there.

// A screen position -> the game's pixels (0..639, 0..479). The picture is taken as the largest
// 4:3 box centred in the client area (a wrapper that keeps the aspect ratio draws black bars
// beside it). Returns false when the point is outside the picture; it is then clamped to the
// picture's edge, where the fullscreen clip kept the cursor.
static b32 ScreenToGame(POINT* point) {
    RECT client;
    LONG w;
    LONG h;
    b32 inside;

    if (!GetClientRect(g_mainWindow, &client) || client.right <= 0 || client.bottom <= 0
        || !ScreenToClient(g_mainWindow, point)) {
        return true; // no window yet: keep the screen position, as the original
    }
    w = client.right;
    h = client.bottom;
    if (w * 3 > h * 4) {
        w = h * 4 / 3; // wider than 4:3: bars left and right
    } else {
        h = w * 3 / 4; // taller: bars above and below
    }
    point->x -= (client.right - w) / 2;
    point->y -= (client.bottom - h) / 2;
    inside = point->x >= 0 && point->y >= 0 && point->x < w && point->y < h;
    point->x = point->x * SCREEN_WIDTH / w;
    point->y = point->y * SCREEN_HEIGHT / h;
    if (point->x < 0) {
        point->x = 0;
    }
    if (point->y < 0) {
        point->y = 0;
    }
    if (point->x > SCREEN_WIDTH - 1) {
        point->x = SCREEN_WIDTH - 1;
    }
    if (point->y > SCREEN_HEIGHT - 1) {
        point->y = SCREEN_HEIGHT - 1;
    }
    return inside;
}

// Where the original clips the cursor to 0,0-640,480: a window with a title bar gets no clip
// (the user's own clip back), so the title bar and other windows can be reached; a window
// without one (fullscreen, borderless) is clipped to its client area, 0,0-640,480 in fullscreen.
static void ClipCursorToGame(void) {
    RECT clip = g_windowRect;
    RECT client;
    POINT origin = {0, 0};

    if (GetWindowLong(g_mainWindow, GWL_STYLE) & (WS_CAPTION | WS_THICKFRAME)) {
        RestoreCursorClip(&g_savedClipRect);
        return;
    }
    if (GetClientRect(g_mainWindow, &client) && client.right > 0 && client.bottom > 0
        && ClientToScreen(g_mainWindow, &origin)) {
        clip = client;
        OffsetRect(&clip, origin.x, origin.y);
    }
    RestoreCursorClip(&clip);
}
#endif

void DrawMouseCursor(void) {
    POINT position;
    RECT source;

    source = g_cursorPicture.rect;
    GetCursorPos(&position);
#ifdef GITEN_WIN10
    ScreenToGame(&position); // D157: window coordinates, scaled to the picture
#endif
    position.x -= 3;
    position.y -= 3;
    if (position.x < 0) {
        position.x = 0;
    }
    if (position.y < 0) {
        position.y = 0;
    }
    if (position.x > 608) {
        source.right = 640 - position.x;
    }
    if (position.y > 448) {
        source.bottom = 480 - position.y;
    }
    if (!s_cursorArmed) {
        s_cursorArmed = true;
        return;
    }
    if (!s_busyCursor) {
        g_renderTarget->BltFast(
            position.x,
            position.y,
            g_cursorPicture.surface,
            &source,
            DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT
        );
        return;
    }
    if (s_busyFrame > 7) {
        g_renderTarget->BltFast(
            position.x,
            position.y,
            g_busyCursorPicture.surface,
            &source,
            DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT
        );
    }
    s_busyFrame = (s_busyFrame + 1) & 15;
}

void DrawDebugText(const char* text, i32 x, i32 y) {
    HDC dc;

    g_renderTarget->GetDC(&dc);
    SetBkColor(dc, 0);
    SetTextColor(dc, RGB(0, 255, 0));
    TextOut(dc, x, y, text, strlen(text));
    g_renderTarget->ReleaseDC(dc);
}

static D3DVALUE s_moveProgress;
#ifdef GITEN_N64
// Whether this tick draws a picture: set by RenderFrame before the render mode runs.
static BOOL s_drawingThisTick;
// Marks the room and wall draws whose cut grids render3d.c may keep (n64p.h).
extern "C" void n64p_3d_static_draw(int call);
// The automap prepared during a step (treasurebox.c).
extern "C" void PrepareAutomap(void);
extern "C" b32 TakePreparedAutomap(void);

// Called by n64/src/emu_ddraw.cpp when the saved view (g_viewCachePicture) had to be dropped
// because no memory could be found for it: the next picture draws the view again.
extern "C" void PlatformSavedViewLost(void) {
    s_viewDirty = true;
}
#endif

static u32 s_lastMoveState;

static BOOL s_appActive;

void PumpMessages(void) {
    MSG message;

    for (;;) {
        if (PeekMessage(&message, NULL, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT) {
                exit(0);
            }
            TranslateMessage(&message);
            DispatchMessage(&message);
        } else if (s_appActive) {
            return;
        } else {
            WaitMessage();
        }
    }
}

b32 AnimateMove(void) {
    b32 moving = false;

    if (g_moveState & MOVE_STATE_KIND) {
        if (s_lastMoveState != g_moveState) {
            s_moveProgress = 0.0f;
        }
#ifdef GITEN_N64
        // At the step's fourth camera update (of nine), build the room around the square the
        // party is stepping into, so that the step's last update need not (PrepareNextRoom).
        // In a later update of a tick without a picture, draw the automap around that square
        // too (PrepareAutomap in treasurebox.c); a tick with a picture has no time to spare.
        if ((g_moveState & MOVE_STATE_KIND) >= MOVE_STATE_STEP
            && (g_moveState & MOVE_STATE_KIND) <= MOVE_STATE_RIGHT) {
            if (s_moveProgress == 3 * STEP_SLIDE) {
                PrepareNextRoom();
            } else if (s_moveProgress >= 4 * STEP_SLIDE && s_moveProgress <= 7 * STEP_SLIDE
                       && !s_drawingThisTick) {
                PrepareAutomap();
            }
        }
#endif
        if (s_moveSteps[g_moveState & MOVE_STATE_KIND](&s_moveProgress)) {
            PressPadButton(s_movePadButtons[g_moveState & 7], false);
#ifdef GITEN_N64
            if (!TakePreparedAutomap()) {
                DrawFieldView();
            }
#else
            DrawFieldView();
#endif
            g_moveState = MOVE_STATE_NONE;
            s_doorOpening = false;
            g_selectedHotspot = HOTSPOT_NONE;
            MapPosition* position = GetMapPosition();
            reinterpret_cast<void (*)(i32, i32, i32)>(RedrawFieldAt)(
                position->x,
                position->y,
                position->direction
            );
        }
        SetViewMatrix(g_viewMatrix, g_cameraFrom, g_cameraAt);
        g_d3dDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &g_viewMatrix);
        moving = true;
    }
    s_lastMoveState = g_moveState;
    return moving;
}

i32 AnimateDoor(Mesh* mesh) {
    i32 result;
    i32 direction;
    i32 i;
    D3DVALUE swap;

    result = g_moveState;
    switch (g_moveState) {
        case MOVE_STATE_DOOR_AHEAD:
        case MOVE_STATE_DOOR_BACK:
            direction = g_viewDirection;
            break;
        case MOVE_STATE_DOOR_LEFT:
            direction = (g_viewDirection - 1) & 3;
            break;
        default:
            direction = (g_viewDirection + 1) & 3;
            break;
    }
    if (s_doorFrame == 0) {
        s_doorFrame = 16;
        for (i = 0; i < 4; i++) {
            mesh->vertices[i].sx = s_doorCorners[direction][i][0] * 160;
            mesh->vertices[i].sz = s_doorCorners[direction][i][1] * 160;
            mesh->vertices[i + 20].sx = s_doorCorners[direction][i][0] * 158;
            mesh->vertices[i + 20].sz = s_doorCorners[direction][i][1] * 158;
            mesh->vertices[i + 24].sx = s_doorCorners[direction][i][0] * 160;
            mesh->vertices[i + 24].sz = s_doorCorners[direction][i][1] * 160;
            mesh->vertices[i + 44].sx = s_doorCorners[direction][i][0] * 162;
            mesh->vertices[i + 44].sz = s_doorCorners[direction][i][1] * 162;
        }
        mesh->vertices[4].sx = mesh->vertices[7].sx = mesh->vertices[12].sx =
            mesh->vertices[15].sx = mesh->vertices[0].sx - s_doorCorners[direction][0][0];
        mesh->vertices[4].sz = mesh->vertices[7].sz = mesh->vertices[12].sz =
            mesh->vertices[15].sz = mesh->vertices[0].sz - s_doorCorners[direction][0][1];
        mesh->vertices[9].sx = mesh->vertices[10].sx = mesh->vertices[17].sx =
            mesh->vertices[18].sx = mesh->vertices[1].sx - s_doorCorners[direction][1][0];
        mesh->vertices[9].sz = mesh->vertices[10].sz = mesh->vertices[17].sz =
            mesh->vertices[18].sz = mesh->vertices[1].sz - s_doorCorners[direction][1][1];
        mesh->vertices[28].sx = mesh->vertices[31].sx = mesh->vertices[36].sx =
            mesh->vertices[39].sx = mesh->vertices[24].sx + s_doorCorners[direction][0][0];
        mesh->vertices[28].sz = mesh->vertices[31].sz = mesh->vertices[36].sz =
            mesh->vertices[39].sz = mesh->vertices[24].sz + s_doorCorners[direction][0][1];
        mesh->vertices[33].sx = mesh->vertices[34].sx = mesh->vertices[41].sx =
            mesh->vertices[42].sx = mesh->vertices[25].sx + s_doorCorners[direction][1][0];
        mesh->vertices[33].sz = mesh->vertices[34].sz = mesh->vertices[41].sz =
            mesh->vertices[42].sz = mesh->vertices[25].sz + s_doorCorners[direction][1][1];
        if (direction & 1) {
            mesh->vertices[11].sz = 0.0f;
            mesh->vertices[8].sz = 0.0f;
            mesh->vertices[6].sz = 0.0f;
            mesh->vertices[5].sz = 0.0f;
            mesh->vertices[35].sz = 0.0f;
            mesh->vertices[32].sz = 0.0f;
            mesh->vertices[30].sz = 0.0f;
            mesh->vertices[29].sz = 0.0f;
            mesh->vertices[13].sz = mesh->vertices[14].sz =
                s_doorWidths[0] * s_doorCorners[direction][0][1];
            mesh->vertices[16].sz = mesh->vertices[19].sz =
                s_doorWidths[0] * s_doorCorners[direction][1][1];
            mesh->vertices[37].sz = mesh->vertices[38].sz =
                s_doorWidths[0] * s_doorCorners[direction][0][1];
            mesh->vertices[40].sz = mesh->vertices[43].sz =
                s_doorWidths[0] * s_doorCorners[direction][1][1];
            mesh->vertices[5].sx = mesh->vertices[6].sx = mesh->vertices[8].sx =
                mesh->vertices[11].sx = mesh->vertices[13].sx = mesh->vertices[14].sx =
                    mesh->vertices[16].sx = mesh->vertices[19].sx =
                        s_doorCorners[direction][0][0] * 158;
            mesh->vertices[29].sx = mesh->vertices[30].sx = mesh->vertices[32].sx =
                mesh->vertices[35].sx = mesh->vertices[37].sx = mesh->vertices[38].sx =
                    mesh->vertices[40].sx = mesh->vertices[43].sx =
                        s_doorCorners[direction][0][0] * 162;
        } else {
            mesh->vertices[11].sx = 0.0f;
            mesh->vertices[8].sx = 0.0f;
            mesh->vertices[6].sx = 0.0f;
            mesh->vertices[5].sx = 0.0f;
            mesh->vertices[35].sx = 0.0f;
            mesh->vertices[32].sx = 0.0f;
            mesh->vertices[30].sx = 0.0f;
            mesh->vertices[29].sx = 0.0f;
            mesh->vertices[13].sx = mesh->vertices[14].sx =
                s_doorWidths[0] * s_doorCorners[direction][0][0];
            mesh->vertices[16].sx = mesh->vertices[19].sx =
                s_doorWidths[0] * s_doorCorners[direction][1][0];
            mesh->vertices[37].sx = mesh->vertices[38].sx =
                s_doorWidths[0] * s_doorCorners[direction][0][0];
            mesh->vertices[40].sx = mesh->vertices[43].sx =
                s_doorWidths[0] * s_doorCorners[direction][1][0];
            mesh->vertices[5].sz = mesh->vertices[6].sz = mesh->vertices[8].sz =
                mesh->vertices[11].sz = mesh->vertices[13].sz = mesh->vertices[14].sz =
                    mesh->vertices[16].sz = mesh->vertices[19].sz =
                        s_doorCorners[direction][0][1] * 158;
            mesh->vertices[29].sz = mesh->vertices[30].sz = mesh->vertices[32].sz =
                mesh->vertices[35].sz = mesh->vertices[37].sz = mesh->vertices[38].sz =
                    mesh->vertices[40].sz = mesh->vertices[43].sz =
                        s_doorCorners[direction][0][1] * 162;
        }
        mesh->vertices[4].tu = mesh->vertices[7].tu = 0.01f;
        mesh->vertices[10].tu = 0.49f;
        mesh->vertices[9].tu = 0.49f;
        mesh->vertices[31].tu = 0.01f;
        mesh->vertices[28].tu = 0.01f;
        mesh->vertices[34].tu = 0.49f;
        mesh->vertices[33].tu = 0.49f;
    } else {
        s_doorFrame--;
        mesh->vertices[4].tu = mesh->vertices[7].tu = s_doorEdgeU[s_doorFrame];
        mesh->vertices[9].tu = mesh->vertices[10].tu = 0.49f - s_doorEdgeU[s_doorFrame];
        mesh->vertices[28].tu = mesh->vertices[31].tu = s_doorEdgeU[s_doorFrame];
        mesh->vertices[33].tu = mesh->vertices[34].tu = 0.49f - s_doorEdgeU[s_doorFrame];
        if (direction & 1) {
            mesh->vertices[5].sz = mesh->vertices[6].sz =
                (s_doorWidths[s_doorFrame] - 2) * s_doorCorners[direction][0][1];
            mesh->vertices[8].sz = mesh->vertices[11].sz =
                (s_doorWidths[s_doorFrame] - 2) * s_doorCorners[direction][1][1];
            mesh->vertices[29].sz = mesh->vertices[30].sz =
                (s_doorWidths[s_doorFrame] + 2) * s_doorCorners[direction][0][1];
            mesh->vertices[32].sz = mesh->vertices[35].sz =
                (s_doorWidths[s_doorFrame] + 2) * s_doorCorners[direction][1][1];
        } else {
            mesh->vertices[5].sx = mesh->vertices[6].sx =
                (s_doorWidths[s_doorFrame] - 2) * s_doorCorners[direction][0][0];
            mesh->vertices[8].sx = mesh->vertices[11].sx =
                (s_doorWidths[s_doorFrame] - 2) * s_doorCorners[direction][1][0];
            mesh->vertices[29].sx = mesh->vertices[30].sx =
                (s_doorWidths[s_doorFrame] + 2) * s_doorCorners[direction][0][0];
            mesh->vertices[32].sx = mesh->vertices[35].sx =
                (s_doorWidths[s_doorFrame] + 2) * s_doorCorners[direction][1][0];
        }
        if (s_doorFrame == 0) {
            switch (g_moveState) {
                case MOVE_STATE_DOOR_AHEAD:
                    result = 1;
                    break;
                case MOVE_STATE_DOOR_BACK:
                    result = 2;
                    break;
                default:
                    result = (g_moveState != MOVE_STATE_DOOR_LEFT) + 3;
                    break;
            }
            FinishDoorStep();
        }
    }
    for (i = 24; i < 48; i += 2) {
        swap = mesh->vertices[i].sx;
        mesh->vertices[i].sx = mesh->vertices[i + 1].sx;
        mesh->vertices[i + 1].sx = swap;
        swap = mesh->vertices[i].sz;
        mesh->vertices[i].sz = mesh->vertices[i + 1].sz;
        mesh->vertices[i + 1].sz = swap;
    }
    g_d3dDevice->DrawIndexedPrimitive(
        D3DPT_TRIANGLELIST,
        D3DVT_LVERTEX,
        g_doorMesh.vertices,
        g_doorMesh.vertexCount,
        g_doorMesh.indices,
        g_doorMesh.indexCount,
        D3DDP_DONOTUPDATEEXTENTS
    );
    return result;
}

void DrawDragOutline(void) {
    static D3DTLVERTEX s_outline[5] = {
        D3DTLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 1.0f, 0xffffffff, 0, 0.0f, 0.0f),
        D3DTLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 1.0f, 0xffffffff, 0, 0.0f, 0.0f),
        D3DTLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 1.0f, 0xffffffff, 0, 0.0f, 0.0f),
        D3DTLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 1.0f, 0xffffffff, 0, 0.0f, 0.0f),
        D3DTLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 1.0f, 0xffffffff, 0, 0.0f, 0.0f),
    };

    s_outline[0].sx = s_outline[3].sx = s_outline[4].sx = D3DVAL(g_dragRect.left);
    s_outline[0].sy = s_outline[1].sy = s_outline[4].sy = D3DVAL(g_dragRect.top);
    s_outline[1].sx = s_outline[2].sx = D3DVAL(g_dragRect.right);
    s_outline[2].sy = s_outline[3].sy = D3DVAL(g_dragRect.bottom);
    g_screenDevice->BeginScene();
    g_screenDevice
        ->DrawPrimitive(D3DPT_LINESTRIP, D3DVT_TLVERTEX, s_outline, 5, D3DDP_DONOTUPDATEEXTENTS);
    g_screenDevice->EndScene();
}

void DrawScreenFade(void) {
    static D3DTLVERTEX s_quad[4] = {
        D3DTLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 1.0f, 0, 0, 0.0f, 0.0f),
        D3DTLVERTEX(D3DVECTOR(640.0f, 0.0f, 0.0f), 1.0f, 0, 0, 0.0f, 0.0f),
        D3DTLVERTEX(D3DVECTOR(640.0f, 480.0f, 0.0f), 1.0f, 0, 0, 0.0f, 0.0f),
        D3DTLVERTEX(D3DVECTOR(0.0f, 480.0f, 0.0f), 1.0f, 0, 0, 0.0f, 0.0f),
    };
    int i;

    for (i = 0; i < 4; i++) {
        s_quad[i].color = g_fadeColor;
    }
    if (g_screenDevice == NULL) {
        g_d3dDevice->BeginScene();
#ifdef GITEN_WIN10
        ReapplyViewViewport(); // D157: the 3D view's own 640x328 viewport, for dxwrapper
#endif
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, 0);
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, false);
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, false);
        DrawScreenQuad(g_d3dDevice, s_quad);
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, true);
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, true);
        g_d3dDevice->EndScene();
    } else {
        g_screenDevice->BeginScene();
        DrawScreenQuad(g_screenDevice, s_quad);
        g_screenDevice->EndScene();
    }
}

void RenderTBox(void) {
    static D3DLVERTEX s_box[4] = {
        D3DLVERTEX(D3DVECTOR(0.0f, 80.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 0.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 80.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 0.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 0.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 0.0f),
    };
    TreasureBox* box;
    const MapPosition* position;
    i16 partyX;
    i16 partyY;
    BOOL textureSet;
    BOOL facing;
    i16 cellX;
    i16 cellY;
    int frame;
    i16 dx;
    i16 dz;
    int i;
    double distance;
    D3DVALUE light;
    HRESULT result;

    box = GetMapTreasureBoxes();
    if (box == NULL) {
        return;
    }
    position = GetMapPosition();
    partyX = position->x;
    partyY = position->y;
    textureSet = false;
    for (; box->head.x != TREASURE_BOX_END; box++) {
        facing = false;
        cellX = box->head.x;
        cellY = box->head.y;
        if (cellX < partyX - 3 || cellX > partyX + 3 || cellY < partyY - 3 || cellY > partyY + 3) {
            continue;
        }
        switch (g_viewDirection) {
            case VIEW_NORTH:
                if (cellX == partyX && cellY == partyY - 1) {
                    facing = true;
                }
                break;
            case VIEW_EAST:
                if (cellY == partyY && cellX == partyX + 1) {
                    facing = true;
                }
                break;
            case VIEW_SOUTH:
                if (cellX == partyX && cellY == partyY + 1) {
                    facing = true;
                }
                break;
            case VIEW_WEST:
                if (cellY == partyY && cellX == partyX - 1) {
                    facing = true;
                }
                break;
        }
        if (g_bilinearFiltering) {
            SetTextureFiltering(D3DFILTER_NEAREST);
        }
        if (!textureSet) {
            g_d3dDevice->SetRenderState(
                D3DRENDERSTATE_TEXTUREHANDLE,
                GetTextureHandle(&g_textBoxTexture)
            );
            textureSet = true;
        }
        frame = IsEventFlagSet(box->flagBank, box->flagIndex) != false;
        if (!frame && g_boxOpening && g_openingBox == box) {
            frame = 1;
        }
        if (box->head.code == CELL_TREASURE_BOX_LOWER_TEXTURE_HALF) {
            frame = (frame - 2) & 3;
        }
        dx = (cellX - partyX) * 320;
        dz = (partyY - cellY) * 320;
        switch (g_viewDirection) {
            case VIEW_NORTH:
                dz -= 40;
                break;
            case VIEW_EAST:
                dx -= 40;
                break;
            case VIEW_SOUTH:
                dz += 40;
                break;
            case VIEW_WEST:
                dx += 40;
                break;
        }
        s_box[0].x = g_billboardX * 40.0;
        s_box[3].x = g_billboardX * 40.0;
        s_box[1].x = -g_billboardX * 40.0;
        s_box[2].x = -g_billboardX * 40.0;
        s_box[0].z = g_billboardZ * 40.0;
        s_box[3].z = g_billboardZ * 40.0;
        s_box[1].z = -g_billboardZ * 40.0;
        s_box[2].z = -g_billboardZ * 40.0;
        for (i = 0; i < 4; i++) {
            s_box[i].x += dx;
            s_box[i].z += dz;
            s_box[i].tu = s_boxUV[frame][i][0];
            s_box[i].tv = s_boxUV[frame][i][1];
        }
        if (g_deviceType != D3D_DEVICE_RAMP) {
            if (!g_fixedLighting) {
                MakeBillboardCameraRelative(dx, dz);
                distance = GetBillboardDistance(dx, dz);
                SetDistanceLight(light, distance);
                SetQuadColor(s_box, D3DRGB(light, light, light));
            }
        }
        if (g_deviceType == D3D_DEVICE_RAMP) {
            result = g_d3dDevice->SetLightState(
                D3DLIGHTSTATE_MATERIAL,
                GetTextureMaterialHandle(&g_textBoxTexture, TEXTURE_SHADE_NORMAL)
            );
            if (result != D3D_OK) {
                TraceD3DCallError("lpD3DDev->SetLightState()@RenderTBox() returns ", result);
            }
        }
        DrawLitQuad(s_box);
        if (g_bilinearFiltering) {
            SetTextureFiltering(D3DFILTER_LINEAR);
        }
        if (IsCellInViewCone(partyX, partyY, box->head.x, box->head.y) && facing) {
            if (g_hotspotCount >= 64) {
                return;
            }
            Hotspot* hotspot = GetHotspot(g_hotspotCount);
            D3DVECTOR corner;
            D3DVECTOR screen;
            ProjectBillboardRect(hotspot->rect, s_box, corner, screen);
            hotspot->kind = HOTSPOT_BOX;
            hotspot->texture = &g_textBoxTexture;
            hotspot->data = box;
            g_hotspotCount++;
        }
    }
    g_boxOpening = false;
}

void RenderNPC(BOOL ownCellOnly) {
    static D3DLVERTEX s_npc[4] = {
        D3DLVERTEX(D3DVECTOR(0.0f, 256.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 0.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 256.0f, 0.0f), 0xffffffff, 0xff000000, 1.0f, 0.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 0xffffffff, 0xff000000, 1.0f, 1.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 1.0f),
    };
    const MapPosition* position;
    i16 partyX;
    i16 partyY;
    i16 count;
    i16 npc;
    GZ_ENUM_LOCAL(UiHotspotKind, u32) kind;
    const i16* cell;
    i16 cellX;
    i16 cellY;
    i32 offsetX;
    i32 offsetZ;
    i16 dx;
    i16 dz;
    double distance;
    D3DVALUE light;
    i16 textureSlot;
    Texture* texture;
    D3DVALUE bottomMargin;
    HRESULT result;
    u16 i;

    position = GetMapPosition();
    partyX = position->x;
    partyY = position->y;
    count = GetAreaNpcCount();
    for (npc = 0; npc < count; npc++) {
        kind = HOTSPOT_NPC;
        if (IsAreaNpcGone(npc)) {
            continue;
        }
        cell = GetAreaNpcCell(npc);
        cellX = cell[0];
        cellY = cell[1];
        if (cellX < partyX - 3 || cellX > partyX + 3 || cellY < partyY - 3 || cellY > partyY + 3) {
            continue;
        }
        switch (g_viewDirection) {
            case VIEW_NORTH:
                if (cellX == partyX && cellY == partyY - 1) {
                    kind = HOTSPOT_NPC_AHEAD;
                }
                break;
            case VIEW_EAST:
                if (cellY == partyY && cellX == partyX + 1) {
                    kind = HOTSPOT_NPC_AHEAD;
                }
                break;
            case VIEW_SOUTH:
                if (cellX == partyX && cellY == partyY + 1) {
                    kind = HOTSPOT_NPC_AHEAD;
                }
                break;
            case VIEW_WEST:
                if (cellY == partyY && cellX == partyX - 1) {
                    kind = HOTSPOT_NPC_AHEAD;
                }
                break;
        }
        offsetX = 0;
        offsetZ = 0;
        if (cellX == partyX && cellY == partyY) {
            switch (g_viewDirection) {
                case VIEW_NORTH:
                    offsetZ = 1;
                    break;
                case VIEW_EAST:
                    offsetX = 1;
                    break;
                case VIEW_SOUTH:
                    offsetZ = -1;
                    break;
                case VIEW_WEST:
                    offsetX = -1;
                    break;
            }
            kind = HOTSPOT_NPC_HERE;
        } else if (ownCellOnly) {
            continue;
        }
        if (g_moveState == MOVE_STATE_STEP && kind == HOTSPOT_NPC_HERE) {
            continue;
        }
        dx = (cellX - partyX) * 320 + offsetX;
        dz = (partyY - cellY) * 320 + offsetZ;
        s_npc[1].x = -g_billboardX * 128.0;
        s_npc[1].z = -g_billboardZ * 128.0;
        s_npc[2].x = -g_billboardX * 128.0;
        s_npc[2].z = -g_billboardZ * 128.0;
        s_npc[0].x = g_billboardX * 128.0;
        s_npc[0].z = g_billboardZ * 128.0;
        s_npc[3].x = g_billboardX * 128.0;
        s_npc[3].z = g_billboardZ * 128.0;
        TranslateBillboard(s_npc, dx, dz);
        if (g_deviceType != D3D_DEVICE_RAMP && !g_fixedLighting) {
            MakeBillboardCameraRelative(dx, dz);
            distance = GetBillboardDistance(dx, dz);
            SetDistanceLight(light, distance);
            SetQuadColor(s_npc, D3DRGB(light, light, light));
        }
        textureSlot = GetAreaNpcTextureSlot(npc);
        SelectNpcBillboardTexture(texture, textureSlot);
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, GetTextureHandle(texture));
        bottomMargin = GetTextureBottomMargin(texture);
        if (g_deviceType == D3D_DEVICE_RAMP) {
            result = g_d3dDevice->SetLightState(
                D3DLIGHTSTATE_MATERIAL,
                GetTextureMaterialHandle(texture, TEXTURE_SHADE_NORMAL)
            );
            if (result != D3D_OK) {
                TraceD3DCallError("lpD3DDev->SetLightState()@RenderNPC() returns ", result);
            }
        }
        s_npc[0].y = s_npc[1].y = 256.0f - bottomMargin;
        s_npc[2].y = s_npc[3].y = -bottomMargin;
        DrawLitQuad(s_npc);
        if (IsCellInViewCone(partyX, partyY, cell[0], cell[1]) && kind != 0) {
            if (g_hotspotCount >= 64) {
                continue;
            }
            Hotspot* hotspot = GetHotspot(g_hotspotCount);
            D3DVECTOR corner;
            D3DVECTOR screen;
            ProjectBillboardRect(hotspot->rect, s_npc, corner, screen);
            hotspot->kind = kind;
            SelectNpcBillboardTexture(hotspot->texture, textureSlot);
            hotspot->data = GetAreaNpc(npc);
            cell = GetAreaNpcCell(npc);
            hotspot->targetX = cell[0];
            hotspot->targetY = cell[1];
            g_hotspotCount++;
        }
    }
    if (g_hotspotCount > 1 && GetHotspot(g_hotspotCount - 1)->kind > 3
        && GetHotspot(g_hotspotCount - 2)->kind > 3
        && GetHotspot(g_hotspotCount - 1)->kind > GetHotspot(g_hotspotCount - 2)->kind) {
        Hotspot swap = *GetHotspot(g_hotspotCount - 1);

        *GetHotspot(g_hotspotCount - 1) = *GetHotspot(g_hotspotCount - 2);
        *GetHotspot(g_hotspotCount - 2) = swap;
    }
    for (i = 0; i < g_hotspotCount; i++) {
        if (GetHotspot(i)->kind > 3) {
            GetHotspot(i)->kind = HOTSPOT_NPC;
        }
    }
}

void RenderEnemy(BOOL shade, BOOL anyCell, BOOL byDistance) {
    static D3DLVERTEX s_enemy[4] = {
        D3DLVERTEX(D3DVECTOR(0.0f, 256.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 0.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 256.0f, 0.0f), 0xffffffff, 0xff000000, 1.0f, 0.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 0xffffffff, 0xff000000, 1.0f, 1.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 1.0f),
    };
    MapPosition* position;
    i16 partyX;
    i16 partyY;
    i16 x;
    i16 y;
    i16 i;
    i16 found;
    i16 n;
    i16 objects[16];
    i16 visible;
    i16 index;
    i16 imageCode;
    BOOL lit;
    i32 offsetX;
    i32 offsetZ;
    i32 spread;
    D3DVALUE lift;
    i16 dx;
    i16 dz;
    i32 anim;
    i32 width;
    i32 height;
    i16 layer;
    i32 level;
    double distance;
    D3DVALUE light;
    HRESULT result;
    RECT rect;
    MapCoord* coord;
    BITMAPINFOHEADER* info;

    if (GetObjectsFrozen()) {
        return;
    }
    CheckAllObjects();
    position = GetMapPosition();
    partyX = position->x;
    partyY = position->y;
    if (g_moveState == MOVE_STATE_NONE) {
        UpdateViewCells(partyX, partyY);
    }
    for (x = partyX - 3; x <= partyX + 3; x++) {
        for (y = partyY - 3; y <= partyY + 3; y++) {
            found = 0;
            for (i = 0; i < 16; i++) {
                if (GetObjectLifeStateAt(i) == 0) {
                    continue;
                }
                if (!anyCell) {
                    visible = IsCellInViewCone(partyX, partyY, x, y);
                    if (!visible) {
                        continue;
                    }
                }
                coord = GetObjectCoordPtr(i);
                if (x == coord->x && y == coord->y) {
                    objects[found++] = i;
                }
            }
            for (n = found - 1; n >= 0; n--) {
                index = objects[n];
                imageCode = GetObjectFacingImageCode(index);
                lit = IsFieldObjectImageLit(imageCode);
                if (lit) {
                    imageCode &= FIELD_OBJECT_IMAGE_INDEX_MASK;
                }
                if (g_moveState >= MOVE_STATE_TURN_FIRST && g_moveState <= MOVE_STATE_TURN_LAST
                    && g_turnStep > 15) {
                    if (g_moveState == MOVE_STATE_TURN_LEFT) {
                        imageCode = s_turnImageCodesLeft[imageCode + 1];
                    } else {
                        imageCode = s_turnImageCodesRight[imageCode + 1];
                    }
                }
                if (imageCode < 0) {
                    s_enemy[3].tu = 1.0f;
                    s_enemy[0].tu = 1.0f;
                    s_enemy[2].tu = 0.0f;
                    s_enemy[1].tu = 0.0f;
                    imageCode = -imageCode;
                } else {
                    s_enemy[3].tu = 0.0f;
                    s_enemy[0].tu = 0.0f;
                    s_enemy[2].tu = 1.0f;
                    s_enemy[1].tu = 1.0f;
                }
#ifdef GITEN_AUTOPLAY
                // TEST-ONLY(I-025 trap, docs/TEST_ONLY_CODE.md): an arena soak read enemy
                // texture [1][15]; stop here with the object's state instead.
                if (imageCode > FIELD_OBJECT_IMAGE_REACTION) {
                    n64p_fatal("I-025: object %d image code %d (facing %d, image %d, anim %d, "
                               "layer %d, lit %d, move %d, turn step %d)",
                               index, imageCode, GetObjectFacingImageCode(index),
                               GetObjectImageCode(index), GetObjectAnim(index),
                               GetObjectLayer(index), lit, g_moveState, g_turnStep);
                }
#endif
                offsetX = 0;
                offsetZ = 0;
                lift = 0.0f;
                if (x == partyX && y == partyY) {
                    if (g_renderMode == RENDER_MODE_VIEW_FRAME) {
                        switch (g_viewDirection) {
                            case VIEW_NORTH:
                                offsetZ = 30;
                                partyY++;
                                break;
                            case VIEW_EAST:
                                offsetX = -30;
                                partyX--;
                                break;
                            case VIEW_SOUTH:
                                offsetZ = -30;
                                partyY--;
                                break;
                            case VIEW_WEST:
                                offsetX = 30;
                                partyX++;
                                break;
                        }
                    } else {
                        lift = 30.0f;
                        switch (g_viewDirection) {
                            case VIEW_NORTH:
                                offsetZ = 40;
                                break;
                            case VIEW_EAST:
                                offsetX = 40;
                                break;
                            case VIEW_SOUTH:
                                offsetZ = -40;
                                break;
                            case VIEW_WEST:
                                offsetX = -40;
                                break;
                        }
                    }
                } else {
                    switch (g_viewDirection) {
                        case VIEW_NORTH:
                            offsetZ = -30;
                            break;
                        case VIEW_EAST:
                            offsetX = -30;
                            break;
                        case VIEW_SOUTH:
                            offsetZ = 30;
                            break;
                        case VIEW_WEST:
                            offsetX = 30;
                            break;
                    }
                }
                dx = (x - partyX) * 320 + offsetX;
                dz = (partyY - y) * 320 + offsetZ;
                spread = 0;
                if (found == CELL_PAIR) {
                    spread = 40;
                    if (n == 0) {
                        spread = -40;
                    }
                } else if (found > 2 && n % SPREAD_SLOTS != 0) {
                    spread = 40;
                    if (n % SPREAD_SLOTS == SPREAD_SLOT_LEFT) {
                        spread = -40;
                    }
                }
                switch (g_viewDirection) {
                    case VIEW_NORTH:
                        dx += spread;
                        break;
                    case VIEW_EAST:
                        dz -= spread;
                        break;
                    case VIEW_SOUTH:
                        dx -= spread;
                        break;
                    case VIEW_WEST:
                        dz += spread;
                        break;
                }
                if (lit) {
                    anim = GetObjectAnim(index);
                    width = s_enemySizes[anim - 1][0];
                    height = s_enemySizes[anim - 1][1];
                    light = D3DVAL(anim) * 0.125f;
                    level = static_cast<int>(light * 255.0f);
                    SetQuadSpecular(s_enemy, RGBA_MAKE(level, level, level, 0xff));
                } else {
                    width = 128;
                    height = 256;
                    SetQuadSpecular(s_enemy, 0xff000000);
                }
                const double billboardWidth = width;
                const double farLeftX = -g_billboardX * billboardWidth;
                const double farRightX = g_billboardX * billboardWidth;
                const double farRightZ = g_billboardZ * billboardWidth;
                const double farLeftZ = -g_billboardZ * billboardWidth;
                s_enemy[3].x = farRightX;
                s_enemy[3].z = farRightZ;
                s_enemy[2].x = farLeftX;
                s_enemy[2].z = farLeftZ;
                s_enemy[1].x = s_enemy[2].x;
                s_enemy[0].x = s_enemy[3].x;
                s_enemy[0].z = s_enemy[3].z;
                s_enemy[1].z = s_enemy[2].z;
                layer = GetObjectLayer(index) & 1;
                s_enemy[2].y = s_enemy[3].y =
                    lift - GetTextureBottomMargin(&g_enemyTextures[layer][0]);
                s_enemy[1].y = s_enemy[2].y + height;
                s_enemy[0].y = s_enemy[1].y;
                TranslateBillboard(s_enemy, dx, dz);
                if (g_deviceType != D3D_DEVICE_RAMP && shade && !g_fixedLighting) {
                    MakeBillboardCameraRelative(dx, dz);
                    if (byDistance) {
                        distance = GetBillboardDistance(dx, dz);
                        SetDistanceLight(light, distance);
                    } else {
                        light = 1.0f;
                    }
                    level = static_cast<int>(light * 255.0f);
                    SetQuadColor(s_enemy, RGBA_MAKE(level, level, level, 0xff));
                } else {
                    SetQuadColor(s_enemy, 0xffffffff);
                }
                g_d3dDevice->SetRenderState(
                    D3DRENDERSTATE_TEXTUREHANDLE,
                    GetTextureHandle(&g_enemyTextures[layer][imageCode])
                );
                if (g_deviceType == D3D_DEVICE_RAMP) {
                    if (!lit) {
                        result = g_d3dDevice->SetLightState(
                            D3DLIGHTSTATE_MATERIAL,
                            GetTextureMaterialHandle(
                                &g_enemyTextures[layer][imageCode],
                                TEXTURE_SHADE_NORMAL
                            )
                        );
                    } else {
                        result = g_d3dDevice->SetLightState(
                            D3DLIGHTSTATE_MATERIAL,
                            GetTextureMaterialHandle(
                                &g_enemyTextures[layer][imageCode],
                                TEXTURE_SHADE_LIT
                            )
                        );
                    }
                    if (result != D3D_OK) {
                        TraceD3DCallError(
                            "lpD3DDev->SetLightState()@RenderEnemy() returns ",
                            result
                        );
                    }
                } else if (lit) {
                    g_d3dDevice->SetRenderState(D3DRENDERSTATE_SPECULARENABLE, true);
                }
                info = &g_enemyTextures[layer][imageCode].image->info;
                if (info->biWidth > 256) {
                    for (i = 0; i < 4; i++) {
                        s_enemy[i].x *= 2.0f;
                    }
                }
                if (info->biWidth > 256 && !HasTextureHandle(&g_enemyTextures[layer][imageCode])) {
                    if (!lit) {
                        rect.left = 128;
                        rect.top = 100;
                        rect.right = 512;
                        rect.bottom = 292;
                        g_renderTarget->Blt(
                            &rect,
                            g_enemyPictures[imageCode].surface,
                            &g_enemyPictures[imageCode].rect,
                            DDBLT_KEYSRC | DDBLT_WAIT,
                            NULL
                        );
                    } else {
                        rect.left = 256 - s_enemySizes[anim][0];
                        rect.top = 214 - s_enemySizes[anim][1] / 2;
                        rect.right = 640 - rect.left;
                        rect.bottom = s_enemySizes[anim][1] / 2 + 178;
                        g_renderTarget->Blt(
                            &rect,
                            g_enemyPictures[ENEMY_PICTURE_BIG].surface,
                            &g_enemyPictures[ENEMY_PICTURE_BIG].rect,
                            DDBLT_KEYSRC | DDBLT_WAIT,
                            NULL
                        );
                    }
                } else {
                    DrawLitQuad(s_enemy);
                }
                if (lit) {
                    g_d3dDevice->SetRenderState(D3DRENDERSTATE_SPECULARENABLE, false);
                }
                if (visible) {
                    if (g_hotspotCount >= 64) {
                        break;
                    }
                    Hotspot* hotspot = GetHotspot(g_hotspotCount);
                    D3DVECTOR corner;
                    D3DVECTOR screen;
                    ProjectBillboardRect(hotspot->rect, s_enemy, corner, screen);
                    hotspot->kind = HOTSPOT_TARGET;
                    hotspot->texture = &g_enemyTextures[layer][imageCode];
                    hotspot->value = GetObjectSlot(index);
                    coord = GetObjectCoordPtr(index);
                    hotspot->targetX = coord->x;
                    hotspot->targetY = coord->y;
                    hotspot->data = NULL;
                    g_hotspotCount++;
                }
            }
        }
    }
}

static u32 s_markX;

static u32 s_markY;

void DrawHotspotMarks(void) {
    RECT source;
    i32 i;
    u8 anyTarget;
    u32 x;
    u32 y;

    if (g_selectedHotspot == HOTSPOT_NONE || s_markedCount != g_hotspotCount) {
        anyTarget = true;
        s_markedCount = g_hotspotCount;
        if (AnyObjectInReach()) {
            anyTarget = false;
        }
        for (i = g_hotspotCount - 1; i >= 0; i--) {
            if (GetHotspot(i)->kind == HOTSPOT_TARGET
                && GetPartyView(GetHotspot(i)->targetX, GetHotspot(i)->targetY)
                && (anyTarget || IsPartyAt(GetHotspot(i)->targetX, GetHotspot(i)->targetY))) {
                s_markedHotspot = HOTSPOT_NONE;
                g_selectedHotspot = i;
                break;
            }
        }
    }
    if (g_selectedHotspot == HOTSPOT_NONE) {
        return;
    }
    if (s_markedHotspot != g_selectedHotspot) {
        s_markedHotspot = g_selectedHotspot;
        s_markedCount = g_hotspotCount;
        s_markFrame = 0;
        s_markX =
            (GetHotspot(g_selectedHotspot)->rect.right - GetHotspot(g_selectedHotspot)->rect.left)
                / 2
            + GetHotspot(g_selectedHotspot)->rect.left;
        if (s_markX > MARK_RIGHT) {
            s_markX = MARK_RIGHT;
        } else if (s_markX < MARK_HALF) {
            s_markX = MARK_HALF;
        }
        if (IsPartyAt(
                GetHotspot(g_selectedHotspot)->targetX,
                GetHotspot(g_selectedHotspot)->targetY
            )) {
            s_markY = MARK_BOTTOM;
        } else {
            s_markY = (GetHotspot(g_selectedHotspot)->rect.bottom
                       - GetHotspot(g_selectedHotspot)->rect.top)
                          / 2
                      + GetHotspot(g_selectedHotspot)->rect.top;
            if (s_markY > MARK_BOTTOM) {
                s_markY = MARK_BOTTOM;
            } else if (s_markY < MARK_HALF) {
                s_markY = MARK_HALF;
            }
        }
        g_hotspotObject = GetHotspot(g_selectedHotspot)->value;
        g_hotspotCellX = GetHotspot(g_selectedHotspot)->targetX;
        g_hotspotCellY = GetHotspot(g_selectedHotspot)->targetY;
    }
    if (s_markFrame < MARK_STEPS) {
        source.top = 0;
        source.left = 0;
        source.bottom = MARK_HALF;
        source.right = MARK_HALF;
        g_renderTarget->BltFast(
            s_markX / MARK_STEPS * s_markFrame,
            s_markY / MARK_STEPS * s_markFrame,
            g_targetPicture.surface,
            &source,
            DDBLTFAST_SRCCOLORKEY
        );
        source.top = 0;
        source.left = MARK_HALF;
        source.right = MARK_SIZE;
        source.bottom = MARK_HALF;
        g_renderTarget->BltFast(
            MARK_RIGHT - (MARK_RIGHT - s_markX) / MARK_STEPS * s_markFrame,
            s_markY / MARK_STEPS * s_markFrame,
            g_targetPicture.surface,
            &source,
            DDBLTFAST_SRCCOLORKEY
        );
        source.top = MARK_HALF;
        source.left = MARK_HALF;
        source.bottom = MARK_SIZE;
        source.right = MARK_SIZE;
        g_renderTarget->BltFast(
            MARK_RIGHT - (MARK_RIGHT - s_markX) / MARK_STEPS * s_markFrame,
            MARK_BOTTOM - (MARK_BOTTOM - s_markY) / MARK_STEPS * s_markFrame,
            g_targetPicture.surface,
            &source,
            DDBLTFAST_SRCCOLORKEY
        );
        source.left = 0;
        source.top = MARK_HALF;
        source.right = MARK_HALF;
        source.bottom = MARK_SIZE;
        g_renderTarget->BltFast(
            s_markX / MARK_STEPS * s_markFrame,
            MARK_BOTTOM - (MARK_BOTTOM - s_markY) / MARK_STEPS * s_markFrame,
            g_targetPicture.surface,
            &source,
            DDBLTFAST_SRCCOLORKEY
        );
        s_markFrame++;
    } else {
        x = max(s_markX - MARK_HALF, 0);
        y = max(s_markY - MARK_HALF, 0);
        source.top = 0;
        source.left = 0;
        source.bottom = MARK_SIZE;
        source.right = MARK_SIZE;
        g_renderTarget->BltFast(x, y, g_targetPicture.surface, &source, DDBLTFAST_SRCCOLORKEY);
    }
}

void BlitFieldBackground(void) {
    i16 state = GetGameState();
    if (state == GAME_STATE_SHOT || state == GAME_STATE_CLOSING_EFFECT) {
        RECT source;
        source.top = 0;
        source.left = 0;
        source.right = SCREEN_WIDTH;
        source.bottom = VIEW_HEIGHT;
#ifdef GITEN_N64
        (void)source;
        DrawEffectOverlay(g_renderTarget); // the overlay is a sprite list (bitmapio.cpp, D65)
#else
        g_renderTarget->BltFast(0, 0, g_backdropPicture.surface, &source, DDBLTFAST_SRCCOLORKEY);
#endif
    }
}

void DrawStairs(void) {
    static D3DLVERTEX s_stairs[4] = {
        D3DLVERTEX(D3DVECTOR(0.0f, 320.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 0.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 320.0f, 0.0f), 0xffffffff, 0xff000000, 1.0f, 0.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 0xffffffff, 0xff000000, 1.0f, 1.0f),
        D3DLVERTEX(D3DVECTOR(0.0f, 0.0f, 0.0f), 0xffffffff, 0xff000000, 0.0f, 1.0f),
    };
    i32 dx = 0;
    i32 dy = 0;
    i32 depth = STAIRS_FAR;
    i32 x0;
    i32 x1;
    i32 z0;
    i32 z1;
    i16 code;
    Texture* texture;
    HRESULT result;

    switch (g_viewDirection) {
        case VIEW_NORTH:
            dy = -1;
            break;
        case VIEW_EAST:
            dx = 1;
            break;
        case VIEW_SOUTH:
            dy = 1;
            break;
        case VIEW_WEST:
            dx = -1;
            break;
    }
    code = GetCellAtOffset(dx, dy);
    if (code & CELL_STAIRS_NEAR) {
        code &= 0xff & ~CELL_STAIRS_NEAR;
        depth = STAIRS_HALF_WIDTH;
    }
    switch (g_viewDirection) {
        case VIEW_NORTH:
            x0 = -STAIRS_HALF_WIDTH;
            x1 = STAIRS_HALF_WIDTH;
            z1 = depth;
            z0 = depth;
            break;
        case VIEW_EAST:
            z0 = STAIRS_HALF_WIDTH;
            z1 = -STAIRS_HALF_WIDTH;
            x1 = depth;
            x0 = depth;
            break;
        case VIEW_SOUTH:
            x0 = STAIRS_HALF_WIDTH;
            x1 = -STAIRS_HALF_WIDTH;
            z1 = -depth;
            z0 = -depth;
            break;
        case VIEW_WEST:
            z0 = -STAIRS_HALF_WIDTH;
            z1 = STAIRS_HALF_WIDTH;
            x1 = -depth;
            x0 = -depth;
            break;
    }
    if (code == CELL_STAIRS_UP || code == CELL_STAIRS_DOWN || code == CELL_STEPS_UP
        || code == CELL_STEPS_DOWN) {
        s_stairs[0].x = s_stairs[3].x = static_cast<D3DVALUE>(x0);
        s_stairs[1].x = s_stairs[2].x = static_cast<D3DVALUE>(x1);
        s_stairs[0].z = s_stairs[3].z = static_cast<D3DVALUE>(z0);
        s_stairs[1].z = s_stairs[2].z = static_cast<D3DVALUE>(z1);
        texture = code & 1 ? &g_stairsDownTexture : &g_stairsUpTexture;
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, GetTextureHandle(texture));
        if (g_deviceType == D3D_DEVICE_RAMP) {
            result = g_d3dDevice->SetLightState(
                D3DLIGHTSTATE_MATERIAL,
                GetTextureMaterialHandle(texture, TEXTURE_SHADE_NORMAL)
            );
            if (result != D3D_OK) {
                TraceD3DCallError("lpD3DDev->SetLightState()@DispStayer() returns ", result);
            }
        }
        DrawLitQuad(s_stairs);
    }
}

i32 DrawSprites(void) {
    i32 count = 0;
    i32 order;
    i16 slot;
    i16 group;
    i16 frame;
    RECT rect;
    RECT dest;
    u32 top;
    u32 image;
    if (s_screenSaved) {
        return 0;
    }
    for (order = 0; order < SPRITE_SLOT_COUNT; order++) {
        slot = g_spriteOrder[order];
        if (slot == SPRITE_UNPLACED) {
            continue;
        }
        frame = GetSpriteSlotFrame(GetSpriteSlot(slot));
        if (frame == SPRITE_UNPLACED) {
            continue;
        }
        group = GetSpriteSlotGroup(GetSpriteSlot(slot));
        if (IsSpriteFrameIndexOutOfRange(group, frame)) {
            continue;
        }
        if (GetSpriteFramePicture(group, frame)->surface == NULL) {
            continue;
        }
        rect = GetSpriteFramePicture(group, frame)->rect;
        count++;
        image = GetSpriteFramePicture(group, frame)->id;
        if (image == SPRITE_IMAGE_CACHED_BACKDROP || image == SPRITE_IMAGE_CACHED_OVERLAY) {
            if (g_spritePicture.id != image) {
                g_spritePicture.rect = GetSpriteFramePicture(group, frame)->rect;
                g_spritePicture.surface->BltFast(
                    0,
                    0,
                    GetSpriteFramePicture(group, frame)->surface,
                    &rect,
                    DDBLTFAST_WAIT
                );
                g_spritePicture.id = image;
            }
        } else if (image == SPRITE_IMAGE_CLEAR_BACKDROP && frame == 0) {
            if (g_spritePicture.id) {
                ClearDisplaySurface(g_spritePicture.surface, &rect);
                g_spritePicture.id = 0;
            }
        } else if (image < SPRITE_IMAGE_INSET_END && image > SPRITE_IMAGE_INSET_EXCLUSIVE_BEGIN) {
            BlitPicture(g_renderTarget, 0, 0, &g_spritePicture, DDBLTFAST_SRCCOLORKEY);
        }
        if (image < SPRITE_IMAGE_INSET_END && image > SPRITE_IMAGE_INSET_EXCLUSIVE_BEGIN) {
            if (g_spritePicture.id == SPRITE_IMAGE_CACHED_BACKDROP) {
                g_renderTarget->BltFast(
                    240,
                    176,
                    GetSpriteFramePicture(group, frame)->surface,
                    &rect,
                    DDBLTFAST_SRCCOLORKEY
                );
            }
        } else if (image == SPRITE_IMAGE_CLEAR_BACKDROP) {
            g_renderTarget->BltFast(
                0,
                0,
                GetSpriteFramePicture(group, frame)->surface,
                &rect,
                DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY
            );
            g_scenePicture.visible = false;
            BlitPicture(g_renderTarget, 204, 112, &g_spritePicture, DDBLTFAST_SRCCOLORKEY);
        } else if (image == SPRITE_IMAGE_CACHED_OVERLAY) {
            g_scenePicture.visible = false;
            g_renderTarget->BltFast(
                204,
                112,
                GetSpriteFramePicture(group, frame)->surface,
                &rect,
                DDBLTFAST_SRCCOLORKEY
            );
        } else {
            if (image != SPRITE_IMAGE_CACHED_BACKDROP) {
                g_scenePicture.visible = true;
                if (g_spritePicture.id) {
                    ClearDisplaySurface(g_spritePicture.surface, &rect);
                    g_spritePicture.id = 0;
                }
            }
            if (GetSpriteSlotY(GetSpriteSlot(slot)) != 0
                && GetPictureSurfaceWidth(GetSpriteFramePicture(group, frame)) != SCREEN_WIDTH) {
                top = GetSpriteSlotY(GetSpriteSlot(slot)) - rect.bottom / 2;
                if (top > 28) {
                    top -= 28;
                } else {
                    top = 0;
                }
            } else {
                top = 0;
            }
            if (GetPictureSurfaceWidth(GetSpriteFramePicture(group, frame)) != SCREEN_WIDTH) {
                i32 width = rect.right - rect.left;
                i32 height = rect.bottom - rect.top;
                dest.left = GetSpriteSlotX(GetSpriteSlot(slot)) - width * 3 / 8;
                dest.top = top + height / 8;
                dest.right = dest.left + width * 3 / 4;
                dest.bottom = top + height * 7 / 8;
                g_renderTarget->Blt(
                    &dest,
                    GetSpriteFramePicture(group, frame)->surface,
                    &rect,
                    DDBLT_KEYSRC,
                    NULL
                );
            } else {
                g_renderTarget->BltFast(
                    0,
                    top,
                    GetSpriteFramePicture(group, frame)->surface,
                    &rect,
                    DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY
                );
            }
        }
    }
    return count;
}

void DrawSceneSprites(void) {
    if (s_screenSaved) {
        return;
    }
    for (i32 i = SPRITE_SLOT_COUNT - 1; i >= 0; i--) {
        const SpriteSlot* slot = GetSpriteSlot(i);
        LPDIRECTDRAWSURFACE surface;
        RECT dest;
        RECT source;
        i32 x;
        i32 y;
        i32 lift;

        if (GetSpriteSlotFrame(slot) == SPRITE_UNPLACED) {
            continue;
        }
        if (IsSpriteFrameIndexOutOfRange(GetSpriteSlotGroup(slot), GetSpriteSlotFrame(slot))) {
            continue;
        }
        surface = GetSpriteSlotPicture(slot)->surface;
        if (surface == NULL) {
            continue;
        }
        dest = GetSpriteSlotPicture(slot)->rect;
        x = GetSpriteSlotX(slot) - dest.right / 2;
        y = GetSpriteSlotY(slot);
        lift = dest.bottom * 3 / 4;
        if (y > lift) {
            y -= lift;
        } else {
            y = 0;
        }
        dest.left += x;
        dest.right += x;
        dest.top += y;
        dest.bottom += y;
        source.left = 0;
        source.top = 0;
        source.right = GetPictureSurfaceWidth(GetSpriteSlotPicture(slot));
        source.bottom = GetPictureSurfaceHeight(GetSpriteSlotPicture(slot));
        g_renderTarget->Blt(&dest, surface, &source, DDBLT_KEYSRC, NULL);
    }
}

i32 BlitTextPlanes(i32 first, i32 last, u32 skip) {
    RECT rows;
    i32 blitted = 0;
    i32 plane;

    for (plane = first; plane < last; plane++) {
        if (!(skip & (1 << plane)) && GetTextPlane(plane)->kind != TEXT_PLANE_FREE
            && GetTextPlane(plane)->visible) {
            g_renderTarget->BltFast(
                GetTextPlane(plane)->left,
                GetTextPlane(plane)->top,
                GetTextPlane(plane)->surface,
                &GetTextPlane(plane)->sourceRect,
                DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT
            );
            g_renderTarget->BltFast(
                GetTextPlane(plane)->left,
                GetTextPlane(plane)->top,
                GetTextPlane(plane)->glyphSurface,
                &GetTextPlane(plane)->sourceRect,
                DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT
            );
            blitted++;
            if (GetTextPlane(plane)->kind == TEXT_PLANE_KIND_KEYPAD
                && s_keypadHighlightFrames++ > 3) {
                s_keypadHighlightFrames = 0;
                rows.left = 0;
                rows.top = 32;
                rows.right = 134;
                rows.bottom = 160;
                GetTextPlane(plane)
                    ->glyphSurface->Blt(&rows, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
            }
        }
    }
    return blitted;
}

static BOOL s_fogEnabled;

#if defined(GITEN_N64) && defined(GITEN_REPLAY)
// TEST-ONLY(REPLAY), docs/TEST_ONLY_CODE.md (D130): the culling's check mode, test ROMs only.
extern Mesh g_culledMesh;
extern "C" int n64p_room_cull_check(void);
extern "C" void n64p_room_cull_drawn(void);
extern "C" int n64p_room_cull_stale(void);

// Check mode of the N64's hidden-square culling (n64/src/roomcull.c, DECISIONS.md D45):
// draws the quads it left out in magenta after everything else, with depth testing and
// without depth writes. They are pushed 2% farther from the camera, which keeps each point
// where it was on screen but stops them tying in depth with a wall just in front. If any
// magenta shows, a square was hidden that the camera could see.
static void DrawCulledSquares(void) {
    static D3DTLVERTEX* s_pushed;
    static i32 s_size;
    if (!n64p_room_cull_check() || g_culledMesh.indexCount == 0) {
        return;
    }
    if (s_size < g_culledMesh.vertexCount) {
        delete[] s_pushed;
        s_size = g_culledMesh.vertexCount;
        s_pushed = new D3DTLVERTEX[s_size];
    }
    for (i32 i = 0; i < g_culledMesh.vertexCount; i++) {
        s_pushed[i] = g_culledMesh.vertices[i];
        s_pushed[i].sx = g_cameraFrom.x + (s_pushed[i].sx - g_cameraFrom.x) * 1.02f;
        s_pushed[i].sy = g_cameraFrom.y + (s_pushed[i].sy - g_cameraFrom.y) * 1.02f;
        s_pushed[i].sz = g_cameraFrom.z + (s_pushed[i].sz - g_cameraFrom.z) * 1.02f;
    }
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, 0);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
    if (s_fogEnabled) {
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);
        s_fogEnabled = false; // turned back on by the next view that needs it
    }
    g_d3dDevice->DrawIndexedPrimitive(
        D3DPT_TRIANGLELIST,
        D3DVT_LVERTEX,
        s_pushed,
        g_culledMesh.vertexCount,
        g_culledMesh.indices,
        g_culledMesh.indexCount,
        D3DDP_DONOTUPDATEEXTENTS
    );
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
    n64p_room_cull_drawn();
}
#endif

void RenderViewMode(BOOL draw) {
    b32 moved = false;
    Texture* texture;
    HRESULT result;
    MapPosition* position;

#if defined(GITEN_N64) && defined(GITEN_REPLAY)
    // TEST-ONLY(REPLAY), docs/TEST_ONLY_CODE.md (D130)
    if (n64p_room_cull_stale()) {
        BuildRoomGeometry(); // a culling switch changed through GDB (test ROM only)
    }
#endif
    if (AnimateMove()) {
        moved = true;
    }
    if (g_scenePicture.visible) {
        BlitPicture(g_renderTarget, 0, 0, &g_scenePicture, DDBLTFAST_WAIT);
    }
    if (!draw) {
        if ((g_moveState == MOVE_STATE_DOOR_AHEAD || g_moveState == MOVE_STATE_DOOR_LEFT
             || g_moveState == MOVE_STATE_DOOR_RIGHT)
            && s_doorFrame > 1) {
            s_doorFrame--;
        }
        return;
    }
    g_viewport->Clear(1, &g_viewClearRect, D3DCLEAR_ZBUFFER);
    if (s_viewDirty) {
        if (!g_fixedLighting) {
            g_renderTarget->Blt(NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &g_clearBltFx);
        } else {
            BlitPicture(g_renderTarget, 0, 0, &g_whitePicture, DDBLTFAST_WAIT);
        }
#ifdef GITEN_N64
        // Only the floor and ceiling squares culling keeps (gamemain.cpp, CullRoomGeometry).
        Mesh& roomMesh = g_roomDrawMesh.vertices != NULL ? g_roomDrawMesh : g_roomMesh;
        ShadeMesh(&roomMesh);
#else
        ShadeMesh(&g_roomMesh);
#endif
        ShadeMesh(&g_wallMesh);
        g_d3dDevice->BeginScene();
#ifdef GITEN_WIN10
        ReapplyViewViewport(); // D157: the 3D view's own 640x328 viewport, for dxwrapper
#endif
        if (g_deviceType != D3D_DEVICE_MMX) {
            g_d3dDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
        }
        if (g_moveState == MOVE_STATE_STEP && s_moveProgress > CAMERA_DISTANCE) {
            texture = GetViewPaletteMode() ? &g_darkWallTexture : &g_roomTexture;
        } else {
            texture = GetAreaPaletteMode() ? &g_darkWallTexture : &g_roomTexture;
        }
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, texture->handle);
        if (g_deviceType == D3D_DEVICE_RAMP) {
            result = g_d3dDevice->SetLightState(
                D3DLIGHTSTATE_MATERIAL,
                GetTextureMaterialHandle(texture, TEXTURE_SHADE_NORMAL)
            );
            if (result != D3D_OK) {
                TraceD3DCallError("lpD3DDev->SetLightState()@Rend3D()-1 returns ", result);
            }
        }
        if (s_fogEnabled != g_fixedLighting) {
            g_d3dDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, g_fixedLighting);
            s_fogEnabled = g_fixedLighting;
        }
#ifdef GITEN_N64
        // The room and its walls are fixed geometry, so the N64 renderer keeps their quads'
        // cut into texture pieces from frame to frame (render3d.c).
        n64p_3d_static_draw(0);
        g_d3dDevice->DrawIndexedPrimitive(
            D3DPT_TRIANGLELIST,
            D3DVT_LVERTEX,
            roomMesh.vertices,
            roomMesh.vertexCount,
            roomMesh.indices,
            roomMesh.indexCount,
            D3DDP_DONOTUPDATEEXTENTS
        );
        n64p_3d_static_draw(1);
#else
        g_d3dDevice->DrawIndexedPrimitive(
            D3DPT_TRIANGLELIST,
            D3DVT_LVERTEX,
            g_roomMesh.vertices,
            g_roomMesh.vertexCount,
            g_roomMesh.indices,
            g_roomMesh.indexCount,
            D3DDP_DONOTUPDATEEXTENTS
        );
#endif
        g_d3dDevice->DrawIndexedPrimitive(
            D3DPT_TRIANGLELIST,
            D3DVT_LVERTEX,
            g_wallMesh.vertices,
            g_wallMesh.vertexCount,
            g_wallMesh.indices,
            g_wallMesh.indexCount,
            D3DDP_DONOTUPDATEEXTENTS
        );
#ifdef GITEN_N64
        n64p_3d_static_draw(-1);
#endif
        if (s_doorOpening && (g_moveState == MOVE_STATE_STEP || g_moveState == MOVE_STATE_LEFT)) {
            if (g_bilinearFiltering) {
                g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_NEAREST);
                g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_NEAREST);
            }
            if (g_moveState == MOVE_STATE_STEP || g_moveState == MOVE_STATE_LEFT
                || g_moveState == MOVE_STATE_RIGHT) {
                g_d3dDevice->DrawIndexedPrimitive(
                    D3DPT_TRIANGLELIST,
                    D3DVT_LVERTEX,
                    g_doorMesh.vertices,
                    g_doorMesh.vertexCount,
                    g_doorMesh.indices,
                    g_doorMesh.indexCount,
                    D3DDP_DONOTUPDATEEXTENTS
                );
            }
            if (g_bilinearFiltering) {
                g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_LINEAR);
                g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_LINEAR);
            }
        }
        DrawStairs();
        if (g_deviceType != D3D_DEVICE_MMX) {
            g_d3dDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
        }
        g_hotspotCount = 0;
        memset(g_hotspots, 0, sizeof(g_hotspots));
        RenderTBox();
        RenderNPC(false);
        RenderEnemy(true, false, true);
#if defined(GITEN_N64) && defined(GITEN_REPLAY)
        DrawCulledSquares(); // TEST-ONLY(REPLAY), D130
#endif
        if (!moved) {
            g_viewCachePicture.surface->BltFast(0, 0, g_renderTarget, &g_viewCachePicture.rect, 0);
            s_viewDirty = false;
        }
    } else {
        BlitPicture(g_renderTarget, 0, 0, &g_viewCachePicture, 0);
        g_d3dDevice->BeginScene();
#ifdef GITEN_WIN10
        ReapplyViewViewport(); // D157: the 3D view's own 640x328 viewport, for dxwrapper
#endif
        texture = GetAreaPaletteMode() ? &g_darkWallTexture : &g_roomTexture;
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, texture->handle);
        if (g_deviceType == D3D_DEVICE_RAMP) {
            result = g_d3dDevice->SetLightState(
                D3DLIGHTSTATE_MATERIAL,
                GetTextureMaterialHandle(texture, TEXTURE_SHADE_NORMAL)
            );
            if (result != D3D_OK) {
                TraceD3DCallError("lpD3DDev->SetLightState()@Rend3D()-2 returns ", result);
            }
        }
        if (g_moveState >= MOVE_STATE_DOOR_FIRST) {
            if (g_bilinearFiltering) {
                g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_NEAREST);
                g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_NEAREST);
            }
            if (g_moveState == MOVE_STATE_DOOR_AHEAD) {
                g_moveState = static_cast<u32>(AnimateDoor(&g_doorMesh));
                if (g_moveState == MOVE_STATE_STEP) {
                    s_doorFrame = 0;
                    s_doorOpening = true;
                    s_viewDirty = true;
                }
            } else if (g_moveState == MOVE_STATE_DOOR_BACK) {
                g_moveState = MOVE_STATE_BACK;
            } else if (g_moveState == MOVE_STATE_DOOR_LEFT) {
                g_moveState = static_cast<u32>(AnimateDoor(&g_doorMesh));
                if (g_moveState == MOVE_STATE_LEFT) {
                    s_doorFrame = 0;
                    s_doorOpening = true;
                    s_viewDirty = true;
                }
            } else if (g_moveState == MOVE_STATE_DOOR_RIGHT) {
                g_moveState = static_cast<u32>(AnimateDoor(&g_doorMesh));
                if (g_moveState == MOVE_STATE_RIGHT) {
                    s_doorFrame = 0;
                    s_doorOpening = true;
                    s_viewDirty = true;
                }
            }
            if (g_bilinearFiltering) {
                g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_LINEAR);
                g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_LINEAR);
            }
            RenderNPC(true);
        }
        if (moved) {
            s_viewDirty = true;
        }
        BlitFieldBackground();
        DrawHotspotMarks();
        if (g_moveState == MOVE_STATE_NONE) {
            position = GetMapPosition();
            UpdateFieldHud(position->x, position->y, position->direction);
        }
    }
    g_d3dDevice->EndScene();
    DrawSprites();
    BlitScreenLayers(0, SCREEN_LAYER_COUNT, 0);
    BlitTextPlanes(0, TEXT_PLANE_COUNT, 0);
    if (s_layerDragging) {
        DrawDragOutline();
    }
    if (!s_viewDirty && GetFieldBattleActive()) {
        BlitPicture(g_renderTarget, 208, 0, &g_fightBannerPicture, DDBLTFAST_SRCCOLORKEY);
    }
}

void RenderFieldView(BOOL draw) {
    static D3DTLVERTEX s_backdrop[4] = {
        D3DTLVERTEX(D3DVECTOR(160.0f, 4.0f, 0.0f), 1.0f, 0xffffffff, 0xff000000, 0.0f, 0.0f),
        D3DTLVERTEX(D3DVECTOR(480.0f, 4.0f, 0.0f), 1.0f, 0xffffffff, 0xff000000, 1.0f, 0.0f),
        D3DTLVERTEX(D3DVECTOR(160.0f, 324.0f, 0.0f), 1.0f, 0xffffffff, 0xff000000, 0.0f, 1.0f),
        D3DTLVERTEX(D3DVECTOR(480.0f, 324.0f, 0.0f), 1.0f, 0xffffffff, 0xff000000, 1.0f, 1.0f),
    };
    int level;
    D3DVALUE light;
    D3DCOLOR specular;

    if (!draw) {
        return;
    }
    BlitPicture(g_renderTarget, 0, 0, &g_scenePicture, DDBLTFAST_WAIT);
    if (IsFieldObjectImageLit(GetObjectImageCode(0))) {
        level = GetObjectAnim(0);
        if (level > 8) {
            level = 7;
        }
        light = D3DVAL(level) * 0.125f;
        specular = D3DRGB(light, light, light);
        s_backdrop[0].specular = s_backdrop[1].specular = s_backdrop[2].specular =
            s_backdrop[3].specular = specular;
    } else {
        s_backdrop[0].specular = s_backdrop[1].specular = s_backdrop[2].specular =
            s_backdrop[3].specular = 0xff000000;
    }
    g_viewport->Clear(1, &g_viewClearRect, D3DCLEAR_ZBUFFER);
    g_d3dDevice->BeginScene();
#ifdef GITEN_WIN10
    ReapplyViewViewport(); // D157: the 3D view's own 640x328 viewport, for dxwrapper
#endif
    memset(g_hotspots, 0, sizeof(g_hotspots));
    g_hotspotCount = 0;
    RenderEnemy(true, false, true);
    g_d3dDevice->EndScene();
    BlitFieldBackground();
    DrawHotspotMarks();
    BlitScreenLayers(0, 15, 0);
    BlitTextPlanes(0, 37, 0);
    if (GetFieldBattleActive()) {
        BlitPicture(g_renderTarget, 208, 0, &g_fightBannerPicture, DDBLTFAST_SRCCOLORKEY);
    }
}

void RenderPanelMode(BOOL draw) {
    i16 x;
    i16 y;
    i16 screen;

    if (draw) {
        if (g_scenePicture.visible) {
            g_renderTarget->BltFast(0, 0, g_scenePicture.surface, &g_windowRect, DDBLTFAST_WAIT);
        } else {
            ClearDisplaySurface(g_renderTarget, NULL);
        }
        screen = GetWorldMapMarker(&x, &y);
        if (screen >= 0 && screen < MAP_SCREEN_COUNT) {
            x += g_mapScreenOffsets[screen].x;
            y += g_mapScreenOffsets[screen].y;
            if (x < 0) {
                x = 0;
            } else if (x >= MAP_MARKER_MAX_X) {
                x = MAP_MARKER_MAX_X;
            }
            if (y < 0) {
                y = 0;
            } else if (y >= MAP_MARKER_MAX_Y) {
                y = MAP_MARKER_MAX_Y;
            }
        }
        if (g_scenePicture.visible) {
            if (IsOddMapLayer()) {
                BlitPicture(
                    g_renderTarget,
                    0,
                    0,
                    &g_viewCachePicture,
                    DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT
                );
                if (screen >= 0 && screen < MAP_SCREEN_COUNT) {
                    BlitPicture(g_renderTarget, x, y, &g_mapMarkerPicture, DDBLTFAST_SRCCOLORKEY);
                }
            } else {
                if (screen >= 0 && screen < MAP_SCREEN_COUNT) {
                    BlitPicture(g_renderTarget, x, y, &g_mapMarkerPicture, DDBLTFAST_SRCCOLORKEY);
                }
                BlitPicture(
                    g_renderTarget,
                    0,
                    0,
                    &g_viewCachePicture,
                    DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT
                );
            }
        }
        DrawSprites();
        BlitScreenLayers(0, SCREEN_LAYER_COUNT, 0);
        BlitTextPlanes(0, TEXT_PLANE_COUNT, 0);
        if (s_layerDragging) {
            DrawDragOutline();
        }
    }
}

void RenderFieldMode(BOOL draw) {
    if (draw) {
        BlitPicture(g_renderTarget, 0, 0, &g_scenePicture, DDBLTFAST_WAIT);
        g_viewport->Clear(1, &g_viewClearRect, D3DCLEAR_ZBUFFER);
        g_d3dDevice->BeginScene();
#ifdef GITEN_WIN10
        ReapplyViewViewport(); // D157: the 3D view's own 640x328 viewport, for dxwrapper
#endif
        if (g_deviceType != D3D_DEVICE_MMX) {
            g_d3dDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
        }
        memset(g_hotspots, 0, sizeof(g_hotspots));
        g_hotspotCount = 0;
        RenderEnemy(true, false, false);
        g_d3dDevice->EndScene();
        BlitFieldBackground();
        DrawHotspotMarks();
        BlitScreenLayers(0, SCREEN_LAYER_COUNT, 0);
        BlitTextPlanes(0, TEXT_PLANE_COUNT, 0);
        if (GetFieldBattleActive()) {
            BlitPicture(g_renderTarget, 208, 0, &g_fightBannerPicture, DDBLTFAST_SRCCOLORKEY);
        }
    }
}

static DWORD s_lastDrawTime;

static BOOL s_frameClockStarted;

static DWORD s_frameClockStart;

static DWORD s_frameClockCount;

static void WaitForFrame(void) {
    DWORD now;
    LONG ahead;

    if (!s_frameClockStarted) {
        timeBeginPeriod(1);
        s_frameClockStarted = true;
    }
    now = timeGetTime();
    if (s_frameClockCount == REFRESH_RATE) {
        s_frameClockStart += 1000;
        s_frameClockCount = 0;
    }
    ahead = static_cast<LONG>(s_frameClockStart + s_frameClockCount * 1000 / REFRESH_RATE - now);
    if (ahead > FRAME_PERIOD || ahead < -FRAME_MAX_LAG) {
        s_frameClockStart = now;
        s_frameClockCount = 0;
    } else if (ahead > 0) {
        Sleep(ahead);
    }
    s_frameClockCount++;
}

#ifdef GITEN_N64
// Game ticks since the last picture was drawn.
static int s_ticksSinceDraw;
// Whether the last picture was drawn while a turn was being animated (D55).
static BOOL s_drewWhileTurning;

static BOOL IsTurning(u32 moveState) {
    int kind = moveState & MOVE_STATE_KIND;
    return kind >= MOVE_STATE_TURN_FIRST && kind <= MOVE_STATE_TURN_LAST;
}

// Whether a picture is due at this tick (DECISIONS.md D48). Windows compares milliseconds
// with FRAME_INTERVAL, but a picture can only be drawn on a tick, and ticks are 16 or 17 ms
// apart: a draw that began a millisecond late made the next one wait a whole extra tick.
// Here the interval is counted in ticks instead (33 ms is two), and a due picture is put off
// while this tick started more than g_drawLateLimit ms after its time on the tick clock
// (WaitForFrame), so that the late ticks catch up without drawing and the game keeps its
// speed. A picture is drawn after g_drawMaxTicks ticks however late the clock is.
static BOOL TimeToDraw(DWORD now) {
    // While a turn is animated, pictures come every g_turnInterval: every second tick by
    // default (the locked 30 of D59), or every tick when it is set to 16 (D55).
    // The move is set during this tick's update, after this test, so a turn that follows
    // another counts from the last picture's move.
    int interval = IsTurning(g_moveState) || s_drewWhileTurning ? g_turnInterval : FRAME_INTERVAL;
    int ticks = (interval * REFRESH_RATE + 500) / 1000;
    if (s_ticksSinceDraw >= g_drawMaxTicks) {
        return true;
    }
    if (s_ticksSinceDraw < ticks) {
        return false;
    }
    // A turn is 10 camera steps and then one tick in which the next move has not started
    // yet, so every other turn a picture falls on that tick. The owner chose a locked 30
    // (D59): pictures stay every second tick, and the game's own one-tick pause between turns
    // shows as it is. (D49's wait for the next move, off since D59, was removed by D116.)
    if (!s_frameClockStarted || s_frameClockCount == 0) {
        return true;
    }
    // WaitForFrame woke this tick at (or after) this time.
    DWORD due = s_frameClockStart + (s_frameClockCount - 1) * 1000 / REFRESH_RATE;
    return static_cast<LONG>(now - due) <= g_drawLateLimit;
}
#endif

#ifdef GITEN_N64
// Texture residency (n64/src/emu_d3d.cpp, DECISIONS.md D62). Each tick in the dungeon view,
// the textures that may be drawn soon are marked: the room's walls always; an NPC's texture
// and the treasure boxes' within WANT_OBJECT_SQUARES (RenderNPC and RenderTBox draw them within
// 3 squares, so a mark comes at least two steps before a draw); the dark wall while a dark
// square is within WANT_DARK_SQUARES or a dark palette is on (the view switches to it on and
// just before dark squares); the stairs' within WANT_STAIRS_SQUARES (DrawStairs draws the
// square ahead). Textures not marked for a while give their pixels back, and marked ones get
// them back in quiet ticks. The marks change only when the party moves, so they are worked out
// again only then (or every second), and repeated from a short list in between.
extern "C" void PlatformWantTexture(DWORD handle);
extern "C" void PlatformTextureTick(int inView, int quiet);
extern "C" void PlatformBattleStarted(void); // render3d.c, D68
static void RestartToTitle(void);            // below WinMain's helpers, I-014
// Ticks left in the window an enemy's approach or attack opens (fieldobj.c, D68).
extern "C" {
int g_n64EnemyEngagedTicks;
}
static const i16 WANT_OBJECT_SQUARES = 5;
static const i16 WANT_DARK_SQUARES = 3;
static const i16 WANT_STAIRS_SQUARES = 2;
// A tick is quiet, with time to load or free one texture, when no picture was drawn and it is
// no more than this many milliseconds past its start (the step-end work runs in such ticks).
static const DWORD QUIET_TICK_MS = 5;
static DWORD s_wanted[OBJECT_TEXTURE_COUNT + 6];
static int s_wantedCount;
static i32 s_wantedKey = -1;
static int s_wantedAge;

static bool Near(i16 x, i16 y, i16 px, i16 py, i16 squares) {
    return x >= px - squares && x <= px + squares && y >= py - squares && y <= py + squares;
}

static void AddWanted(const Texture* texture) {
    if (texture->handle == 0) {
        return;
    }
    for (int i = 0; i < s_wantedCount; i++) {
        if (s_wanted[i] == texture->handle) {
            return;
        }
    }
    if (s_wantedCount < (int)(sizeof(s_wanted) / sizeof(s_wanted[0]))) {
        s_wanted[s_wantedCount++] = texture->handle;
    }
}

static void FindWantedTextures(i16 px, i16 py) {
    s_wantedCount = 0;
    AddWanted(&g_roomTexture);
    for (i16 npc = 0; npc < GetAreaNpcCount(); npc++) {
        const i16* cell = GetAreaNpcCell(npc);
        if (!IsAreaNpcGone(npc) && Near(cell[0], cell[1], px, py, WANT_OBJECT_SQUARES)) {
            Texture* texture;
            SelectNpcBillboardTexture(texture, GetAreaNpcTextureSlot(npc));
            AddWanted(texture);
        }
    }
    for (TreasureBox* box = GetMapTreasureBoxes(); box != NULL && box->head.x != TREASURE_BOX_END;
         box++) {
        if (Near(box->head.x, box->head.y, px, py, WANT_OBJECT_SQUARES)) {
            AddWanted(&g_textBoxTexture);
            break;
        }
    }
    bool dark = GetAreaPaletteMode() != CELL_PALETTE_NORMAL
                || GetViewPaletteMode() != CELL_PALETTE_NORMAL;
    for (i16 dy = -WANT_DARK_SQUARES; dy <= WANT_DARK_SQUARES && !dark; dy++) {
        for (i16 dx = -WANT_DARK_SQUARES; dx <= WANT_DARK_SQUARES && !dark; dx++) {
            dark = IsDarkCell(px + dx, py + dy) != false;
        }
    }
    if (dark) {
        AddWanted(&g_darkWallTexture);
    }
    for (i16 dy = -WANT_STAIRS_SQUARES; dy <= WANT_STAIRS_SQUARES; dy++) {
        for (i16 dx = -WANT_STAIRS_SQUARES; dx <= WANT_STAIRS_SQUARES; dx++) {
            i16 code = GetCellAtOffset(dx, dy) & 0xff & ~CELL_STAIRS_NEAR;
            if (code == CELL_STAIRS_UP || code == CELL_STAIRS_DOWN || code == CELL_STEPS_UP
                || code == CELL_STEPS_DOWN) {
                AddWanted(code & 1 ? &g_stairsDownTexture : &g_stairsUpTexture);
            }
        }
    }
}

extern "C" i16 g_fieldBattleActive; // Game/Field.h (partyaction.c): a battle is on

static void MarkWantedTextures(void) {
    if (g_renderMode != RENDER_MODE_VIEW) {
        s_wantedKey = -1;
        return;
    }
    const MapPosition* position = GetMapPosition();
    i32 key = (((position->area * 64 + position->level) * 64 + position->x) * 64 + position->y) * 4
              + (GetAreaPaletteMode() != CELL_PALETTE_NORMAL) * 2
              + (GetViewPaletteMode() != CELL_PALETTE_NORMAL);
    if (key != s_wantedKey || ++s_wantedAge >= REFRESH_RATE) {
        FindWantedTextures(position->x, position->y);
        s_wantedKey = key;
        s_wantedAge = 0;
    }
    for (int i = 0; i < s_wantedCount; i++) {
        PlatformWantTexture(s_wanted[i]);
    }
    // D111: during a battle every enemy frame is wanted, drawn or not. An animation frame
    // unused for two seconds (an attack, a hit) was otherwise given back mid-battle and
    // decoded again at once when it next showed. After the battle they go (D105).
    if (g_fieldBattleActive) {
        for (int layer = 0; layer < 2; layer++) {
            for (int frame = 0; frame < ENEMY_TEXTURE_FRAMES; frame++) {
                if (g_enemyTextures[layer][frame].handle != 0) {
                    PlatformWantTexture(g_enemyTextures[layer][frame].handle);
                }
            }
        }
    }
}

// Whether this tick is no more than QUIET_TICK_MS past its start on the tick clock.
static bool EarlyInTick(DWORD now) {
    if (!s_frameClockStarted || s_frameClockCount == 0) {
        return false;
    }
    DWORD due = s_frameClockStart + (s_frameClockCount - 1) * 1000 / REFRESH_RATE;
    return static_cast<LONG>(now - due) <= static_cast<LONG>(QUIET_TICK_MS);
}
#endif

void RenderFrame(void) {
    BOOL draw = true;
    DWORD now;
    HRESULT result;

    if (s_directXReady && s_appActive) {
#ifdef GITEN_WIN10
        // D155: after alt-tab the textures are restored only once, in WM_ACTIVATEAPP, which can
        // come before Windows 10 has the display mode back; a failed Restore was never retried
        // (blank walls). Retry every frame once the screen surfaces are back: RestoreTexture
        // does nothing for a texture that is not lost.
        if (RestoreSurfaces(true)) {
            RestoreTextures();
        }
#else
        RestoreSurfaces(true);
#endif
        StepScreenFade();
        now = timeGetTime();
#ifdef GITEN_N64
        s_ticksSinceDraw++;
        if ((g_renderMode & RENDER_MODE_MASK) && !TimeToDraw(now) && !s_viewChanged) {
            draw = false;
        } else {
            s_lastDrawTime = now;
            s_ticksSinceDraw = 0;
            s_drewWhileTurning = IsTurning(g_moveState);
        }
        s_drawingThisTick = draw;
#else
        if ((g_renderMode & RENDER_MODE_MASK) && now - s_lastDrawTime < FRAME_INTERVAL
            && !s_viewChanged) {
            draw = false;
        } else {
            s_lastDrawTime = now;
        }
#endif
        s_renderModes[g_renderMode & RENDER_MODE_MASK](draw);
        if (draw && (g_fadeMode != SCREEN_FADE_NONE || s_screenCovered)) {
            DrawScreenFade();
        }
        s_viewChanged = false;
#ifdef GITEN_N64
        MarkWantedTextures();
        PlatformTextureTick(g_renderMode == RENDER_MODE_VIEW, !draw && EarlyInTick(timeGetTime()));
        {
            // Battle memory (DECISIONS.md D68, the owner's plan): when a battle starts, the
            // caches kept only for walking speed are given up, so the battle's effects and the
            // scenes after it have room. Each is rebuilt when next needed, after the battle.
            // Enemies attack on sight, before the party picks FIGHT: an enemy closing in or
            // attacking (fieldobj.c RunObjectStep sets g_n64EnemyEngagedTicks) and any attack
            // effect (the shot and closing-effect states) also count as a battle.
            static bool s_inBattle;
            i16 state = GetGameState();
            if (g_n64EnemyEngagedTicks > 0 && GetTickElapsed()) {
                g_n64EnemyEngagedTicks--; // counted in game ticks, not passes of this loop
            }
            bool inBattle = GetFieldBattleActive() != 0 || g_n64EnemyEngagedTicks > 0
                            || state == GAME_STATE_SHOT || state == GAME_STATE_CLOSING_EFFECT;
            if (inBattle && !s_inBattle) {
                PlatformBattleStarted();
            }
            s_inBattle = inBattle;
        }
#endif
        DrawMouseCursor();
        WaitForFrame();
        g_ddraw->WaitForVerticalBlank(DDWAITVB_BLOCKBEGIN, NULL);
        if (draw) {
            if (g_deviceType == D3D_DEVICE_HAL) {
                while ((result = g_primarySurface->Flip(NULL, DDFLIP_WAIT)) != DD_OK) {
                    if (result == DDERR_SURFACELOST && !RestoreSurfaces(s_appActive)) {
                        break;
                    }
                    if (result != DDERR_WASSTILLDRAWING) {
                        break;
                    }
                }
            } else {
                g_primarySurface->BltFast(0, 0, g_renderTarget, &g_windowRect, DDBLTFAST_WAIT);
            }
        }
    }
}

void ResetCamera(void) {
    g_viewDirection = GetMapPosition()->direction;
    g_cameraFrom.x = s_cameraOffsets[g_viewDirection][0];
    g_cameraFrom.z = s_cameraOffsets[g_viewDirection][1];
    g_billboardX = s_billboardAxes[g_viewDirection][0];
    g_billboardZ = s_billboardAxes[g_viewDirection][1];
    SetViewMatrix(g_viewMatrix, g_cameraFrom, g_cameraAt);
    g_d3dDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &g_viewMatrix);
    BlitImage(
        g_screenLayers[SCREEN_LAYER_NAVIGATION]->surface,
        g_compassImages[g_viewDirection],
        32,
        32
    );
}

LRESULT CALLBACK MainWindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
        case WM_DESTROY:
            ReleaseGraphics();
            RestoreCursorClip(&g_savedClipRect);
            PostQuitMessage(0);
            break;
        case WM_ACTIVATEAPP:
            s_appActive = wparam;
            AcquireInput(s_appActive);
            if (s_appActive) {
                if (g_savedClipRect.right != 0) {
#ifdef GITEN_WIN10
                    ClipCursorToGame(); // D157
#else
                    RestoreCursorClip(&g_windowRect);
#endif
                }
                RestoreTextures();
            } else {
                RestoreCursorClip(&g_savedClipRect);
            }
            break;
        case WM_SETCURSOR:
#ifdef GITEN_WIN10
            // D157: hide Windows' cursor only over the picture (the game draws its own); a
            // window's title bar and border keep the normal arrow.
            if (LOWORD(lparam) == HTCLIENT) {
                SetCursor(NULL);
            }
#else
            SetCursor(NULL);
#endif
            break;
#ifdef GITEN_WIN10
        case WM_WINDOWPOSCHANGED:
            // D157: a wrapper restyled, moved or resized the window: clip again where it is now.
            // Not before ConfineCursor has saved the user's own clip (g_savedClipRect).
            if (s_appActive && g_savedClipRect.right != 0) {
                ClipCursorToGame();
            }
            break; // DefWindowProc still sends WM_MOVE and WM_SIZE
#endif
        case WM_KEYDOWN:
            if (wparam == VK_ESCAPE) {
                RestoreCursorClip(&g_savedClipRect);
                ClearScreenSurfaces();
                g_ddraw->FlipToGDISurface();
                if (MessageBox(
                        g_mainWindow,
                        "\217\111\227\271\202\265\202\334\202\267\202\251\201\110" /* 終了しますか？ */
                        ,
                        "DDSWIN",
                        MB_YESNO | MB_DEFBUTTON2 | MB_SYSTEMMODAL
                    )
                    != IDYES) {
#ifdef GITEN_WIN10
                    ClipCursorToGame(); // D157
#else
                    RestoreCursorClip(&g_windowRect);
#endif
                } else {
                    DestroyWindow(window);
                }
            }
            break;
        case WM_SYSCOMMAND:
            if (wparam == SC_SCREENSAVE) {
                return 0;
            }
            if (wparam == SC_KEYMENU) {
                return 0;
            }
            if (wparam == SC_CLOSE) {
                RestoreCursorClip(&g_savedClipRect);
                ClearScreenSurfaces();
                g_ddraw->FlipToGDISurface();
                if (MessageBox(
                        g_mainWindow,
                        "\217\111\227\271\202\265\202\334\202\267\202\251\201\110" /* 終了しますか？ */
                        ,
                        "DDSWIN",
                        MB_YESNO | MB_DEFBUTTON2 | MB_SYSTEMMODAL
                    )
                    != IDYES) {
#ifdef GITEN_WIN10
                    ClipCursorToGame(); // D157
#else
                    RestoreCursorClip(&g_windowRect);
#endif
                    return 0;
                }
            }
            break;
    }
    return DefWindowProc(window, message, wparam, lparam);
}

#ifdef GITEN_WIN10
// D164: a window that stays where it is dragged under dxwrapper (D157).
//
// dxwrapper (v1.9.8700.25) puts its own window procedure in front of MainWindowProc when the
// game asks for exclusive mode. For every WM_WINDOWPOSCHANGING that carries a size (no
// SWP_NOSIZE) it compares the window's outer size with its back buffer (CheckFixWindowPos in
// its IDirectDrawX.cpp), and when they differ it rewrites the message to put the window at the
// screen's top-left corner. With a title bar the outer size is always the back buffer plus the
// border, so they always differ, and Windows' title-bar drag moves the window with such a
// message: the window snapped back to the corner. dxwrapper itself marks a message whose size
// equals the window's present size as SWP_NOSIZE, but only after that check.
//
// The game's procedure below goes in front of dxwrapper's and marks such a pure move
// SWP_NOSIZE first (it is one: the size does not change). dxwrapper then leaves the position
// alone; a real size change still reaches it unchanged. It is installed only when the window
// has a title bar (a wrapper's window): in fullscreen the window is the original captionless
// 640x480 popup, nothing can drag it, and nothing is installed.

// The procedure that was in front before KeepWindowPlaceProc (dxwrapper's), as GetWindowLong
// returns it. Old headers without STRICT declare CallWindowProc with a FARPROC, hence the cast.
static LONG s_wrapperWindowProc;
#ifdef STRICT
#define WRAPPER_WINDOW_PROC ((WNDPROC)s_wrapperWindowProc)
#else
#define WRAPPER_WINDOW_PROC ((FARPROC)s_wrapperWindowProc)
#endif

// Runs before the wrapper's procedure: a position change whose size equals the window's present
// size is marked SWP_NOSIZE, then every message goes on to the wrapper (and through it to
// MainWindowProc) unchanged otherwise.
static LRESULT CALLBACK KeepWindowPlaceProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_WINDOWPOSCHANGING && lparam != 0) {
        WINDOWPOS* pos = (WINDOWPOS*)lparam;
        RECT now;

        if (!(pos->flags & SWP_NOSIZE) && GetWindowRect(window, &now)
            && pos->cx == now.right - now.left && pos->cy == now.bottom - now.top) {
            pos->flags |= SWP_NOSIZE; // a move only: keep the wrapper from resetting the position
        }
    }
    return CallWindowProc(WRAPPER_WINDOW_PROC, window, message, wparam, lparam);
}

// Called once after InitDirectX, when a wrapper has given the window a title bar and put its
// procedure in front: puts KeepWindowPlaceProc in front of it. Does nothing in fullscreen (no
// title bar; Windows' own DirectDraw may also hook the window there), when no procedure was
// put in front of MainWindowProc, or when already done.
static void KeepWindowPlace(void) {
    LONG current = GetWindowLong(g_mainWindow, GWL_WNDPROC);

    if (!(GetWindowLong(g_mainWindow, GWL_STYLE) & WS_CAPTION) || current == 0
        || current == (LONG)MainWindowProc || current == (LONG)KeepWindowPlaceProc) {
        return;
    }
    s_wrapperWindowProc = current;
    SetWindowLong(g_mainWindow, GWL_WNDPROC, (LONG)KeepWindowPlaceProc);
}
#endif

void ResetDisplayGlobals(void) {
    s_directXReady = false;
    s_viewDirty = false;
    g_windowRect.left = 0;
    g_windowRect.top = 0;
    g_viewClearRect.x1 = 0;
    g_viewClearRect.y1 = 0;
    s_appActive = true;
    g_viewClearRect.x2 = g_windowRect.right = 640;
    g_viewClearRect.y2 = g_windowRect.bottom = 480;
    srand(timeGetTime());
    ZeroMemory(&g_clearBltFx, sizeof(g_clearBltFx));
    g_clearBltFx.dwSize = sizeof(g_clearBltFx);
}

b32 CreateMainWindow(HINSTANCE instance) {
    WNDCLASS windowClass;
    LONG width;
    LONG height;

    ResetDisplayGlobals();
    windowClass.style = CS_HREDRAW | CS_VREDRAW;
    windowClass.lpfnWndProc = MainWindowProc;
    windowClass.cbClsExtra = 0;
    windowClass.cbWndExtra = 4;
    windowClass.hInstance = instance;
    windowClass.hIcon = LoadIcon(instance, IDI_APPLICATION);
    windowClass.hCursor = NULL;
    windowClass.hbrBackground = GetStockBrush(BLACK_BRUSH);
    windowClass.lpszMenuName = NULL;
    windowClass.lpszClassName = "CLASSSDDSWIN";
    if (!RegisterClass(&windowClass)) {
        return false;
    }
    width = g_windowRect.right;
    height = g_windowRect.bottom;
    g_mainWindow = CreateWindowEx(
        0,
        "CLASSSDDSWIN",
        "DDSWIN",
        WS_POPUP | WS_VISIBLE | WS_SYSMENU,
        0,
        0,
        width,
        height,
        NULL,
        NULL,
        instance,
        NULL
    );
    if (g_mainWindow == NULL) {
        return false;
    }
    g_ime.Enable(g_mainWindow, false);
    return true;
}

POINT g_cursorPos;

GZ_ENUM_RETURN(MouseButtonBits, u8) PollInput(void) {
    GZ_ENUM_LOCAL(MouseButtonBits, u8) buttons = PollMouseButtons();

    GetCursorPos(&g_cursorPos);
#ifdef GITEN_WIN10
    ScreenToGame(&g_cursorPos); // D157: window coordinates, scaled to the picture
#endif
    reinterpret_cast<void (*)(GZ_ENUM_PARAM(MouseButtonBits, u8), LONG, LONG)>(SetMouseState)(
        buttons,
        g_cursorPos.x,
        g_cursorPos.y
    );
    PollJoystick();
    return buttons;
}

static b32 s_padHeld;

RECT g_dragRect;

static u32 s_heldJoystickBits;

void HandleInput(GZ_ENUM_PARAM(MouseButtonBits, u8) buttons) {
    ScreenLayer* layer;
    b32 busy;
    i32 i;

    if (!s_immediateInput && GetFrameCount() < INPUT_DELAY_FRAMES) {
        return;
    }
    ApplyHeldPanelRelease();
    if (s_layerDragging || !CanHoldBattleInput()) {
        s_heldJoystickBits = 0;
    }
    if (!s_layerDragging && g_renderMode == RENDER_MODE_VIEW
        && !g_screenLayers[SCREEN_LAYER_PANEL]->visible) {
        if (!GetFieldBattleActive() || GetTickElapsed()) {
            if (s_heldJoystickBits != 0 && !(s_joystickBits & JOY_DIRECTIONS)) {
                s_joystickBits = s_heldJoystickBits;
            }
            s_heldJoystickBits = 0;
            if (RunJoystickMove()) {
                return;
            }
        } else if (ClockTickedThisPass()) {
            s_heldJoystickBits = 0;
        } else if (CanHoldBattleInput() && (s_joystickBits & JOY_DIRECTIONS)) {
            s_heldJoystickBits = s_joystickBits;
        }
    }
    busy = false;
    switch (buttons & MOUSE_STATE_MASK) {
        case MOUSE_UP:
            if (s_layerDragging) {
                s_pressedLayer = SCREEN_LAYER_NONE;
                s_layerDragging = false;
            }
            break;
        case MOUSE_HELD:
            if (s_layerDragging) {
                if (s_pressedLayer < SCREEN_LAYER_COUNT) {
                    if (g_dragRect.left != g_cursorPos.x - g_dragOffset.x
                        || g_dragRect.top != g_cursorPos.y - g_dragOffset.y) {
                        s_dragMoved = true;
                    }
                    g_dragRect.left = g_cursorPos.x - g_dragOffset.x;
                    g_dragRect.top = g_cursorPos.y - g_dragOffset.y;
                    layer = g_screenLayers[s_pressedLayer];
                    g_dragRect.right = layer->source.right + g_dragRect.left;
                    g_dragRect.bottom = layer->source.bottom + g_dragRect.top;
                }
            } else if (s_pressedLayer == SCREEN_LAYER_NAVIGATION) {
                s_padHeld = PadButtonAtPoint(g_cursorPos.x, g_cursorPos.y);
                if (s_padHeld) {
                    RepeatPadMove(true);
                }
            }
            return;
        case MOUSE_CLICK:
            if (GetFrameCount() >= INPUT_DELAY_FRAMES) {
#ifdef GITEN_N64
                RestartToTitle(); // back to the title screen (I-014, D69)
#else
                ReleaseGraphics();
                RestoreCursorClip(&g_savedClipRect);
                PostQuitMessage(0);
#endif
                return;
            }
            s_heldPanelRelease = SCREEN_LAYER_NONE;
            s_pressedOutsidePick = GetPickMode() == 0;
            s_dragMoved = false;
            s_layerDragging = false;
            s_pressedLayer = LayerAtPoint(g_cursorPos.x, g_cursorPos.y);
            if (g_screenLayers[SCREEN_LAYER_PANEL]->visible) {
                if (s_pressedLayer == SCREEN_LAYER_PANEL) {
                    s_clickedButton = ClickPanelCommand(g_cursorPos.y);
                    if (s_clickedButton > 0) {
                        g_screenLayers[SCREEN_LAYER_PANEL]->visible = false;
                        ClearPanelLayerSurface();
                    }
                }
                return;
            }
            switch (s_pressedLayer) {
                case SCREEN_LAYER_MENU_BAR:
                    s_clickedButton = ClickMenuBar(g_cursorPos.x, g_cursorPos.y);
                    return;
                case SCREEN_LAYER_PANEL:
                    if (s_clickedButton > 0) {
                        g_screenLayers[SCREEN_LAYER_PANEL]->visible = false;
                        ClearPanelLayerSurface();
                    }
                    return;
                case SCREEN_LAYER_ICON:
                    g_screenLayers[SCREEN_LAYER_MOON_PHASE]->visible =
                        !g_screenLayers[SCREEN_LAYER_MOON_PHASE]->visible;
                    return;
                case SCREEN_LAYER_NAVIGATION:
                    s_dragMoved = false;
                    s_layerDragging = false;
                    RepeatPadMove(true);
                    if (g_heldPadButton != PAD_RELEASED) {
                        s_padHeld = true;
                        return;
                    }
                    g_heldPadButton = PAD_NONE;
                case SCREEN_LAYER_LOCATION:
                case SCREEN_LAYER_CURRENCY:
                case SCREEN_LAYER_AUTOMAP:
                case SCREEN_LAYER_FIRST_PANEL:
                case SCREEN_LAYER_FIRST_PANEL + 1:
                case SCREEN_LAYER_FIRST_PANEL + 2:
                case SCREEN_LAYER_FIRST_PANEL + 3:
                case SCREEN_LAYER_FIRST_PANEL + 4:
                case SCREEN_LAYER_FIRST_PANEL + 5:
                    for (i = 0; i < TEXT_PLANE_COUNT; i++) {
                        busy |= GetTextPlane(i)->visible;
                    }
                    s_dragMoved = false;
                    s_layerDragging = false;
                    if (busy) {
                        return;
                    }
                    layer = g_screenLayers[s_pressedLayer];
                    g_dragRect.left = layer->source.left + layer->x;
                    g_dragRect.top = layer->source.top + layer->y;
                    g_dragRect.right = layer->source.right + layer->x;
                    g_dragRect.bottom = layer->source.bottom + layer->y;
                    g_dragOffset.x = g_cursorPos.x - layer->x;
                    g_dragOffset.y = g_cursorPos.y - layer->y;
                    s_layerDragging = true;
                    return;
                default:
                    ClickHotspotAt(g_cursorPos.x, g_cursorPos.y);
                    return;
            }
        case MOUSE_LET_GO:
            if (s_pressedLayer == SCREEN_LAYER_MENU_BAR) {
                if (s_clickedButton > 0) {
                    BlitImage(
                        g_screenLayers[SCREEN_LAYER_MENU_BAR]->surface,
                        g_menuButtonImages[s_clickedButton - MENU_LAYER_OFFSET].up,
                        g_menuButtonX[s_clickedButton - MENU_LAYER_OFFSET],
                        MENU_BAR_TOP
                    );
                }
            } else if (s_layerDragging && s_pressedLayer < SCREEN_LAYER_COUNT) {
                if (s_pressedLayer > SCREEN_LAYER_NONPARTY_LAST) {
                    ReleasePartyPanelOnTick(s_pressedLayer, s_dragMoved);
                } else {
                    PlaceDraggedLayer(s_pressedLayer);
                }
            }
            s_pressedLayer = SCREEN_LAYER_NONE;
            s_padHeld = false;
            return;
        default:
            return;
    }
    switch (buttons >> MOUSE_RIGHT_SHIFT) {
        case MOUSE_UP:
            s_pendingNonNavigationRightClick = false;
            if (!g_screenLayers[SCREEN_LAYER_PANEL]->visible) {
                if (g_screenLayers[SCREEN_LAYER_MENU_BAR]->visible) {
                    if (g_cursorPos.y > MENU_BAR_HIDE_Y) {
                        g_screenLayers[SCREEN_LAYER_MENU_BAR]->visible = false;
                    }
                } else if (g_cursorPos.y <= 0) {
                    g_screenLayers[SCREEN_LAYER_MENU_BAR]->visible = true;
                }
            }
            break;
        case MOUSE_HELD:
            if (GetFrameCount() >= INPUT_DELAY_FRAMES) {
#ifdef GITEN_N64
                // Holding the right button on an end screen quits on Windows; the N64 build
                // goes back to the title as the left click does (PostQuitMessage stops the
                // game with a fatal message here, D96).
                RestartToTitle();
#else
                ReleaseGraphics();
                RestoreCursorClip(&g_savedClipRect);
                PostQuitMessage(0);
#endif
                return;
            }
            if (!s_dragMoved && s_rightPressedLayer == SCREEN_LAYER_NAVIGATION) {
                s_padHeld = PadButtonAtPoint(g_cursorPos.x, g_cursorPos.y);
                if (s_padHeld) {
                    RepeatPadMove(false);
                }
            }
            break;
        case MOUSE_CLICK:
            s_rightPressedLayer = LayerAtPoint(g_cursorPos.x, g_cursorPos.y);
            if (s_rightPressedLayer == SCREEN_LAYER_NAVIGATION) {
                RepeatPadMove(false);
                if (g_heldPadButton != PAD_RELEASED) {
                    s_padHeld = true;
                }
            } else {
                s_pendingNonNavigationRightClick = true;
            }
            break;
        case MOUSE_LET_GO:
            if (g_screenLayers[SCREEN_LAYER_PANEL]->visible) {
                g_screenLayers[SCREEN_LAYER_PANEL]->visible = false;
                ClearPanelLayerSurface();
            } else {
                s_rightPressedLayer = SCREEN_LAYER_NONE;
                s_padHeld = false;
            }
            break;
    }
    return;
}

D3DRECT g_viewClearRect;

HINSTANCE g_instance;

#ifdef GITEN_N64
extern "C" i16 g_quitRequest;
extern "C" void n64p_fatal(const char* format, ...);
#ifdef GITEN_REPLAY
// TEST-ONLY(REPLAY), docs/TEST_ONLY_CODE.md (D130): true once when g_debugRestart was set
// through the debugger (emu_system.cpp).
extern "C" int PlatformRestartRequested(void);
#endif

// The program never ends on the N64 (ISSUES I-014, DECISIONS.md D69). Where Windows quits (a
// click on the GAME OVER screen, or the game asking to quit), everything is released and then
// set up again exactly as at boot (InitDirectX, then LoadGraphics, which starts the game at its
// title screen through StartGame). InitDirectX begins with ReleaseGraphics itself; calling it
// twice would free the meshes twice (FreeMesh leaves its pointers set).
extern "C" void ForgetScriptFiles(void); // scriptvars.c, D90
extern "C" void ReleaseStartHandles(void); // gameloop.c, D92
extern "C" void UnwindRunningScript(void); // scriptvars.c, D92
static void RestartToTitle(void) {
    UnwindRunningScript(); // the running script's call frames (D92)
    // The script cache and the data tables are loaded again by StartGame (D90, D92). The
    // cache goes first: its blocks are among the handles StartGame recorded.
    ForgetScriptFiles();
    ReleaseStartHandles();
    // The end screens (GAME OVER and the ending) count 60 frames before a click may leave them
    // (RenderEventMode, INPUT_DELAY_FRAMES). Windows quits there, so the count never went back
    // to 0; here it must, or every click after the restart restarts the game again and it
    // never gets past the logo (D96).
    ResetFrameCount();
    if (!InitDirectX() || !LoadGraphics()) {
        n64p_fatal("could not restart the game");
    }
    g_quitRequest = 0;
}
#endif

#if defined(GITEN_REPLAY) && defined(_MSC_VER) // the Windows build only (MSVC)
// TEST-ONLY(WINWARP), docs/TEST_ONLY_CODE.md, DECISIONS.md D140: the Windows build under Wine
// (tools/test/win_start.sh) is put on the same square and facing as an N64 test ROM for
// picture comparisons. Twice a second the game folder is checked for wintest.cmd holding
// "AREA LEVEL X Y DIRECTION"; the file is deleted and the values go to SetReturnPoint
// (fieldmain.c), as a script's warp does: the field loop takes the party there at its next
// step (send one forward step). The N64 side sets the same statics through the debugger.
extern "C" void SetReturnPoint(i16 area, i16 level, i16 x, i16 y, i16 direction);

static void PollWarpCommand(void) {
    static DWORD s_nextCheck;
    int area, level, x, y, direction;
    FILE* fp;
    if (timeGetTime() < s_nextCheck) {
        return;
    }
    s_nextCheck = timeGetTime() + 500;
    fp = fopen("wintest.cmd", "r");
    if (fp == NULL) {
        return;
    }
    if (fscanf(fp, "%d %d %d %d %d", &area, &level, &x, &y, &direction) == 5) {
        SetReturnPoint((i16)area, (i16)level, (i16)x, (i16)y, (i16)direction);
    }
    fclose(fp);
    remove("wintest.cmd");
}
#endif

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command, int show) {
#ifdef GITEN_WIN10
    // D154: the game's text is Shift-JIS (code page 932). The C runtime takes the system's
    // code page at start, so on a non-Japanese Windows (code page 1252) every two-byte
    // character would split in two and script text bytes would run as opcodes. Code page 932
    // ships with every Windows 10, whatever its language.
    _setmbcp(932);
    {
        // D155: tell Windows the game draws at real pixels, so a 125% or 150% desktop does not
        // scale the 640x480 window and shift the cursor (ClipCursor, GetCursorPos). Looked up
        // by name: Windows 98 era headers (MSVC 5) do not declare it.
        typedef BOOL(WINAPI * DpiAwareFn)(void);
        DpiAwareFn setDpiAware =
            (DpiAwareFn)GetProcAddress(GetModuleHandle("user32.dll"), "SetProcessDPIAware");
        if (setDpiAware != NULL) {
            setDpiAware();
        }
    }
#endif
    if (FindWindow("CLASSSDDSWIN", "DDSWIN")) {
        return 0;
    }
    LoadDisplayConfig(&g_displayConfig);
    if (!LoadDeviceSettings(&g_deviceSettings)) {
#ifdef GITEN_WIN10
        // D155: without the disc's CONFIG.EXE run first, the original quits here silently.
        // Use the hardware device with a 16-bit depth buffer, bilinear filtering and alpha
        // blending (index 0 = the HAL device; blend mode 2 = alpha), as the Windows game looks.
        memset(&g_deviceSettings, 0, sizeof(g_deviceSettings));
        g_deviceSettings.caps.hardwareOnly = true;
        g_deviceSettings.caps.zBufferDepth[0] = 16;
        g_deviceSettings.caps.bilinearFiltering[0] = 1;
        g_deviceSettings.caps.blendMode[0] = 2;
#else
        return 0;
#endif
    }
#ifdef GITEN_WIN10
    // D155: the software choice asks for the Ramp rasterizer, which Windows Vista and later do
    // not have ("DirectX init failed"): always use the hardware device.
    g_deviceSettings.caps.hardwareOnly = true;
#endif
    g_deviceType = g_deviceSettings.caps.hardwareOnly == true ? D3D_DEVICE_HAL : D3D_DEVICE_MMX;
    g_instance = instance;
    if (!CreateMainWindow(instance)) {
        return 1;
    }
    ConfineCursor();
    if (!InitDirectX()) {
        ReleaseGraphics();
        MessageBox(
            NULL,
            "\202\143\202\211\202\222\202\205\202\203\202\224\202\167\217\211\212\372\211\273\202"
            "\311\216\270\224\163\202\265\202\334\202\265\202\275\201\102" /* ＤｉｒｅｃｔＸ初期化に失敗しました。 */
            ,
            s_directXErrorCaption,
            MB_ICONEXCLAMATION
        );
        return 2;
    }
#ifdef GITEN_WIN10
    ClipCursorToGame(); // D157: a wrapper may have made the window movable inside InitDirectX
    KeepWindowPlace();  // D164: and a dragged window must stay where it is put
#endif
    if (!LoadGraphics()) {
        ReleaseGraphics();
        MessageBox(
            NULL,
            "\217\211\212\372\211\273\202\311\216\270\224\163\202\265\202\334\202\265\202\275\201"
            "\102" /* 初期化に失敗しました。 */,
            s_loadErrorCaption,
            MB_ICONEXCLAMATION
        );
        return 3;
    }
    DWORD nextTick = 0;
    for (;;) {
        MSG message;
        PumpMessages();
        if (timeGetTime() > nextTick) {
            nextTick = timeGetTime() + 1;
#if defined(GITEN_REPLAY) && defined(_MSC_VER) // the Windows build only (MSVC)
            PollWarpCommand(); // TEST-ONLY(WINWARP), D140
#endif
            if (g_moveState == MOVE_STATE_NONE && g_fadeMode == SCREEN_FADE_NONE) {
                GZ_ENUM_LOCAL(MouseButtonBits, u8) buttons = PollInput();
                if (StepGame()) {
#ifdef GITEN_N64
                    RestartToTitle();
                    continue;
#else
                    ReleaseGraphics();
                    RestoreCursorClip(&g_savedClipRect);
                    PostQuitMessage(0);
#endif
                }
#if defined(GITEN_N64) && defined(GITEN_REPLAY)
                // TEST-ONLY(REPLAY), D130
                if (PlatformRestartRequested()) {
                    RestartToTitle();
                    continue;
                }
#endif
                HandleInput(buttons);
                s_immediateInput = false;
            }
            UpdateLayerPanels();
            RenderFrame();
        }
    }
}
