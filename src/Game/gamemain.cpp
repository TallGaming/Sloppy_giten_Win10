#include <rva.h>
#include <Platform/ByteOrder.h>
#include <Gfx/DisplayConfig.h>
#include <Gfx/Texture.h>
#include <Giten/Resource.h>
#include <Platform/Com.h>
#include <Platform/GameApi.h>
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
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Game/Clock.h>

#include <Game/GameMainShared.h>

i32 g_selectedHotspot = HOTSPOT_NONE;

u16 g_layerImages[16] = {
    IDB_BITMAP68,
    0,
    0,
    IDB_BITMAP1,
    IDB_BITMAP2,
    IDB_BITMAP3,
    IDB_BITMAP4,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    IDB_BITMAP11,
    0
};

u16 g_panelImages[8] =
    {IDB_BITMAP326, IDB_BITMAP327, IDB_BITMAP329, IDB_BITMAP328, IDB_BITMAP330, 0, 0, 0};

MenuButtonImages g_menuButtonImages[MENU_BUTTON_COUNT] = {
    {IDB_BITMAP72, IDB_BITMAP71},
    {IDB_BITMAP76, IDB_BITMAP75},
    {IDB_BITMAP74, IDB_BITMAP73},
    {IDB_BITMAP78, IDB_BITMAP77},
    {IDB_BITMAP80, IDB_BITMAP79},
    {IDB_BITMAP297, IDB_BITMAP298},
    {IDB_BITMAP70, IDB_BITMAP69},
};

MenuButtonImages g_commandImages[10] = {
    {IDB_BITMAP33, IDB_BITMAP34},
    {IDB_BITMAP35, IDB_BITMAP36},
    {IDB_BITMAP39, IDB_BITMAP40},
    {IDB_BITMAP37, IDB_BITMAP38},
    {IDB_BITMAP31, IDB_BITMAP32},
    {IDB_BITMAP43, IDB_BITMAP44},
    {IDB_BITMAP29, IDB_BITMAP30},
    {IDB_BITMAP41, IDB_BITMAP42},
    {IDB_BITMAP56, IDB_BITMAP57},
    {0, 0},
};

u16 g_iconLayerImages[28] = {
    IDB_BITMAP9,   IDB_BITMAP301, IDB_BITMAP302, IDB_BITMAP303, IDB_BITMAP304, IDB_BITMAP305,
    IDB_BITMAP306, IDB_BITMAP307, IDB_BITMAP308, IDB_BITMAP309, IDB_BITMAP310, IDB_BITMAP311,
    IDB_BITMAP312, IDB_BITMAP313, IDB_BITMAP10,  IDB_BITMAP314, IDB_BITMAP315, IDB_BITMAP316,
    IDB_BITMAP317, IDB_BITMAP318, IDB_BITMAP319, IDB_BITMAP320, IDB_BITMAP321, IDB_BITMAP322,
    IDB_BITMAP323, IDB_BITMAP324, IDB_BITMAP325, IDB_BITMAP300,
};

u16 g_compassImages[4] = {IDB_BITMAP5, IDB_BITMAP7, IDB_BITMAP6, IDB_BITMAP8};

u16 g_padImages[4][2] = {
    {IDB_BITMAP20, IDB_BITMAP19},
    {IDB_BITMAP21, IDB_BITMAP22},
    {IDB_BITMAP25, IDB_BITMAP26},
    {IDB_BITMAP23, IDB_BITMAP24}
};

u16 g_textPlaneImages[40] = {
    IDB_BITMAP12,
    IDB_BITMAP172,
    IDB_BITMAP173,
    IDB_BITMAP174,
    IDB_BITMAP175,
    IDB_BITMAP176,
    IDB_BITMAP177,
    IDB_BITMAP178,
    IDB_BITMAP178,
    IDB_BITMAP179,
    IDB_BITMAP180,
    IDB_BITMAP178,
    IDB_BITMAP346,
    0,
    IDB_BITMAP16,
    IDB_BITMAP17,
    IDB_BITMAP13,
    IDB_BITMAP181,
    IDB_BITMAP182,
    IDB_BITMAP183,
    0,
    IDB_BITMAP184,
    0,
    0,
    0,
    IDB_BITMAP185,
    IDB_BITMAP186,
    0,
    IDB_BITMAP187,
    0,
    IDB_BITMAP18,
    IDB_BITMAP299,
    IDB_BITMAP188,
    IDB_BITMAP189,
    IDB_BITMAP190,
    IDB_BITMAP331,
    IDB_BITMAP191,
    0,
    0,
    0
};

u16 g_statusImages[10] = {
    IDB_BITMAP67,
    IDB_BITMAP62,
    IDB_BITMAP58,
    IDB_BITMAP63,
    IDB_BITMAP59,
    IDB_BITMAP64,
    IDB_BITMAP61,
    IDB_BITMAP66,
    IDB_BITMAP65,
    IDB_BITMAP60
};

u16 g_statBarMarkImages[5] = {IDB_BITMAP47, IDB_BITMAP46, IDB_BITMAP45, IDB_BITMAP49, IDB_BITMAP48};

u16 g_fusionSummaryImages[17][3] = {
    {IDB_BITMAP81, IDB_BITMAP83, IDB_BITMAP82},
    {IDB_BITMAP84, IDB_BITMAP86, IDB_BITMAP85},
    {IDB_BITMAP87, IDB_BITMAP89, IDB_BITMAP88},
    {IDB_BITMAP90, IDB_BITMAP92, IDB_BITMAP91},
    {IDB_BITMAP93, IDB_BITMAP95, IDB_BITMAP94},
    {IDB_BITMAP96, IDB_BITMAP98, IDB_BITMAP97},
    {IDB_BITMAP99, IDB_BITMAP101, IDB_BITMAP100},
    {IDB_BITMAP102, IDB_BITMAP104, IDB_BITMAP103},
    {IDB_BITMAP105, IDB_BITMAP107, IDB_BITMAP106},
    {IDB_BITMAP108, IDB_BITMAP110, IDB_BITMAP109},
    {IDB_BITMAP111, IDB_BITMAP113, IDB_BITMAP112},
    {IDB_BITMAP114, IDB_BITMAP116, IDB_BITMAP115},
    {IDB_BITMAP117, IDB_BITMAP119, IDB_BITMAP118},
    {IDB_BITMAP120, IDB_BITMAP122, IDB_BITMAP121},
    {IDB_BITMAP123, IDB_BITMAP125, IDB_BITMAP124},
    {IDB_BITMAP126, IDB_BITMAP126, IDB_BITMAP126},
    {IDB_BITMAP127, IDB_BITMAP127, IDB_BITMAP127},
};

u16 g_mapTileImages[84] = {
    IDB_BITMAP272,
    IDB_BITMAP193,
    IDB_BITMAP194,
    IDB_BITMAP195,
    IDB_BITMAP196,
    IDB_BITMAP197,
    IDB_BITMAP198,
    IDB_BITMAP199,
    IDB_BITMAP200,
    IDB_BITMAP201,
    IDB_BITMAP202,
    IDB_BITMAP203,
    IDB_BITMAP204,
    IDB_BITMAP205,
    IDB_BITMAP206,
    IDB_BITMAP207,
    IDB_BITMAP208,
    IDB_BITMAP209,
    IDB_BITMAP210,
    IDB_BITMAP211,
    IDB_BITMAP212,
    IDB_BITMAP213,
    IDB_BITMAP214,
    IDB_BITMAP215,
    IDB_BITMAP216,
    IDB_BITMAP217,
    IDB_BITMAP218,
    IDB_BITMAP219,
    IDB_BITMAP220,
    IDB_BITMAP221,
    IDB_BITMAP222,
    IDB_BITMAP223,
    IDB_BITMAP224,
    IDB_BITMAP225,
    IDB_BITMAP226,
    IDB_BITMAP227,
    IDB_BITMAP228,
    IDB_BITMAP229,
    IDB_BITMAP230,
    IDB_BITMAP231,
    IDB_BITMAP232,
    IDB_BITMAP233,
    IDB_BITMAP234,
    IDB_BITMAP235,
    IDB_BITMAP236,
    IDB_BITMAP237,
    IDB_BITMAP238,
    IDB_BITMAP239,
    IDB_BITMAP240,
    IDB_BITMAP241,
    IDB_BITMAP242,
    IDB_BITMAP243,
    IDB_BITMAP244,
    IDB_BITMAP245,
    IDB_BITMAP246,
    IDB_BITMAP247,
    IDB_BITMAP248,
    IDB_BITMAP249,
    IDB_BITMAP250,
    IDB_BITMAP251,
    IDB_BITMAP252,
    IDB_BITMAP253,
    IDB_BITMAP254,
    IDB_BITMAP255,
    IDB_BITMAP256,
    IDB_BITMAP257,
    IDB_BITMAP258,
    IDB_BITMAP259,
    IDB_BITMAP260,
    IDB_BITMAP261,
    IDB_BITMAP262,
    IDB_BITMAP263,
    IDB_BITMAP264,
    IDB_BITMAP265,
    IDB_BITMAP266,
    IDB_BITMAP267,
    IDB_BITMAP268,
    IDB_BITMAP269,
    IDB_BITMAP270,
    IDB_BITMAP271,
    IDB_BITMAP192,
    0,
    0,
    0,
};

u16 g_mapMarkImages[28] = {
    IDB_BITMAP296,
    IDB_BITMAP294,
    IDB_BITMAP295,
    IDB_BITMAP293,
    IDB_BITMAP285,
    IDB_BITMAP279,
    IDB_BITMAP287,
    IDB_BITMAP280,
    IDB_BITMAP291,
    IDB_BITMAP276,
    IDB_BITMAP278,
    IDB_BITMAP284,
    IDB_BITMAP275,
    IDB_BITMAP273,
    IDB_BITMAP281,
    IDB_BITMAP277,
    IDB_BITMAP283,
    IDB_BITMAP282,
    IDB_BITMAP288,
    IDB_BITMAP286,
    IDB_BITMAP292,
    IDB_BITMAP274,
    IDB_BITMAP290,
    IDB_BITMAP289,
    IDB_BITMAP272,
    0,
    0,
    0,
};

u32 g_menuButtonX[MENU_BUTTON_COUNT] = {8, 40, 72, 104, 136, 168, 200};

JoystickKey g_joystickKeys[8] = {
    {JOY_UP, VK_UP},
    {JOY_DOWN, VK_DOWN},
    {JOY_LEFT, VK_LEFT},
    {JOY_RIGHT, VK_RIGHT},
    {1 << JOY_BUTTON_SHIFT, VK_RETURN},
    {2 << JOY_BUTTON_SHIFT, VK_SPACE},
    {4 << JOY_BUTTON_SHIFT, VK_SHIFT},
    {0, 0},
};

static D3DVALUE s_turnSine[32] = {
    0.0f,      0.052336f, 0.104528f, 0.156434f, 0.207912f, 0.258819f, 0.309017f, 0.358368f,
    0.406737f, 0.45399f,  0.5f,      0.544639f, 0.587785f, 0.62932f,  0.669131f, 0.707107f,
    0.743145f, 0.777146f, 0.809017f, 0.838671f, 0.866025f, 0.891007f, 0.913545f, 0.93358f,
    0.951057f, 0.965926f, 0.978148f, 0.987688f, 0.994522f, 0.99863f,  1.0f,      0.0f,
};

static D3DVALUE s_hardwareAtlasUV[4][4][2] = {
    {{0.502f, 0.502f}, {0.998f, 0.502f}, {0.998f, 0.998f}, {0.502f, 0.998f}},
    {{0.002f, 0.002f}, {0.498f, 0.002f}, {0.498f, 0.498f}, {0.002f, 0.498f}},
    {{0.502f, 0.002f}, {0.998f, 0.002f}, {0.502f, 0.498f}, {0.998f, 0.498f}},
    {{0.002f, 0.502f}, {0.498f, 0.502f}, {0.002f, 0.998f}, {0.498f, 0.998f}}
};

static D3DVALUE s_softwareAtlasUV[4][4][2] = {
    {{0.506f, 0.506f}, {0.994f, 0.506f}, {0.994f, 0.994f}, {0.506f, 0.994f}},
    {{0.006f, 0.006f}, {0.494f, 0.006f}, {0.494f, 0.494f}, {0.006f, 0.494f}},
    {{0.506f, 0.006f}, {0.994f, 0.006f}, {0.506f, 0.494f}, {0.994f, 0.494f}},
    {{0.006f, 0.506f}, {0.494f, 0.506f}, {0.006f, 0.994f}, {0.494f, 0.994f}}
};

b32 s_busyCursor = true;

static i16 s_musicTrack = -1;

static const char* s_musicFiles[26] = {
    "s\\sm000.mds", "s\\sm001.mds", "s\\sm002.mds", "s\\sm003.mds", "s\\sm004.mds", "s\\sm005.mds",
    "s\\sm006.mds", "s\\sm007.mds", "s\\sm008.mds", "s\\sm009.mds", "s\\sm00a.mds", "s\\sm00b.mds",
    "s\\sm00c.mds", "s\\sm00d.mds", "s\\sm00e.mds", "s\\sm00f.mds", "s\\sm010.mds", "s\\sm011.mds",
    "s\\bgm00.mds", "s\\bgm01.mds", "s\\bgm02.mds", "s\\bgm03.mds", "s\\bgm04.mds", "s\\bgm05.mds",
    NULL,           NULL,
};

static BOOL (*s_moveCommands[8])(i16 nextPhase) = {
    MoveForwardCommand,
    MoveRightCommand,
    MoveBackCommand,
    MoveLeftCommand,
    TurnRightCommand,
    TurnAroundCommand,
    TurnLeftCommand,
    NoMoveCommand,
};

static i32 s_layerOrder[8] = {
    SCREEN_LAYER_TEXT,
    SCREEN_LAYER_FIRST_PANEL,
    static_cast<i32>(SCREEN_LAYER_FIRST_PANEL + 1),
    static_cast<i32>(SCREEN_LAYER_FIRST_PANEL + 2),
    static_cast<i32>(SCREEN_LAYER_FIRST_PANEL + 3),
    static_cast<i32>(SCREEN_LAYER_FIRST_PANEL + 4),
    static_cast<i32>(SCREEN_LAYER_FIRST_PANEL + 5),
    SCREEN_LAYER_MENU_BAR
};

static i32 s_quadY[24] = {
    320, 320, 0, 0, 320, 320, 0, 0, 320, 320, 0,   0,
    320, 320, 0, 0, 320, 320, 0, 0, 320, 320, 284, 284,
};

static D3DVALUE s_quadUV[24][2] = {
    {0.0f, 0.0f},    {0.0f, 0.0f},      {0.0f, 0.0f},   {0.0f, 0.0f},      {0.0f, 0.505f},
    {0.25f, 0.505f}, {0.25f, 1.0f},     {0.0f, 1.0f},   {0.25f, 0.505f},   {0.5f, 0.505f},
    {0.5f, 1.0f},    {0.25f, 1.0f},     {0.0f, 0.505f}, {0.0625f, 0.505f}, {0.0625f, 1.0f},
    {0.0f, 1.0f},    {0.4375f, 0.505f}, {0.5f, 0.505f}, {0.5f, 1.0f},      {0.4375f, 1.0f},
    {0.0f, 0.505f},  {0.5f, 0.505f},    {0.5f, 0.563f}, {0.0f, 0.563f},
};

static u16 s_quadIndices[6] = {0, 1, 2, 0, 2, 3};

static i32 s_cellCorner[4][2] = {{-160, 160}, {160, 160}, {160, -160}, {-160, -160}};

static u16 s_floorIndices[6] = {0, 1, 2, 0, 2, 3};

static u16 s_ceilingIndices[6] = {0, 3, 2, 0, 2, 1};

static i32 s_wallCorners[8][2] = {
    {-161, 161},
    {161, 161},
    {161, 161},
    {161, -161},
    {161, -161},
    {-161, -161},
    {-161, -161},
    {-161, 161},
};

static u16 s_wallQuadIndices[6] = {0, 1, 3, 0, 3, 2};

Texture g_roomTexture;

Texture g_enemyTextures[2][ENEMY_TEXTURE_FRAMES];

Picture g_spriteImages[SPRITE_GROUP_COUNT][SPRITE_FRAME_COUNT];

Picture g_scenePicture;

SpriteSlot g_spriteSlots[SPRITE_SLOT_COUNT];

Texture g_objectTextures[OBJECT_TEXTURE_COUNT];

ScreenLayer* g_layerStack[SCREEN_LAYER_COUNT];

ScreenLayer* g_screenLayers[SCREEN_LAYER_COUNT];

TextPlane g_textPlanes[TEXT_PLANE_COUNT];

D3DVECTOR g_cameraFrom(0.0f, 160.0f, -160.0f);

D3DVECTOR g_cameraAt(0.0f, 160.0f, 0.0f);

D3DMATRIX g_viewMatrix;

D3DMATRIX g_projectionMatrix;

i32 g_viewDirection;

b32 g_fixedLighting;

b32 s_layerDragging;

static i32 s_blankStep;

static u16 s_savedRenderMode;

i16 g_renderMode;

CMidiStream* g_midiStream;

b32 s_immediateInput;

i32 g_heldPadButton = PAD_NONE;

Picture g_spritePicture = {0};

Picture g_statusPicture = {0};

b32 s_cursorArmed = false;

static i16 s_spriteMode = SPRITE_LAYERS_ALL;

static i16 s_frameCount = 0;

b32 s_screenSaved = false;

static b32 s_halfTurned = false;

void DebugTrace(const char* message) {}

void* ReallocBlock(void* block, u16 size) {
    return realloc(block, size);
}

#ifdef GITEN_N64
// MSVC 6's operator new returned NULL when memory ran out, and the game's checks below expect
// that, but GCC's throws std::bad_alloc, which ended the N64 game through std::terminate with
// no message. Ask for NULL instead, and since most callers would crash on it, stop with the
// size and the state of both heaps, which is what an out-of-memory report needs.
#include <new>
extern "C" void n64p_out_of_memory(const char* what, size_t size);

static u8* NewGameBlock(u32 bytes) {
    u8* block = new (std::nothrow) u8[bytes];
    if (block == NULL) {
        n64p_out_of_memory("a game block", bytes);
    }
    return block;
}
#endif

#if defined(GITEN_N64) && defined(GITEN_AUTOPLAY)
// TEST-ONLY(AUTOPLAY), docs/TEST_ONLY_CODE.md (D124): the caller of the allocation under way,
// read by the small-object area's leak trace in the field test ROM (n64/src/smallheap.c
// g_debugLiveStack, ISSUES.md I-015).
extern "C" void* g_debugAllocCaller;
#endif

void* AllocCleared(u16 count, u16 size) {
    u32 bytes = count * size;
#if defined(GITEN_N64) && defined(GITEN_AUTOPLAY)
    // TEST-ONLY(AUTOPLAY), docs/TEST_ONLY_CODE.md (D124): records the caller for the leak trace.
    g_debugAllocCaller = __builtin_return_address(0);
    void* block = NewGameBlock(bytes);
    g_debugAllocCaller = NULL;
#elif defined(GITEN_N64)
    void* block = NewGameBlock(bytes);
#else
    void* block = new u8[bytes];
#endif

    if (block != NULL) {
        memset(block, 0, bytes);
    }
    return block;
}

void* AllocClearedLong(u16 count, u32 size) {
    u32 bytes = count * size;
#ifdef GITEN_N64
    void* block = NewGameBlock(bytes);
#else
    void* block = new u8[bytes];
#endif

    if (block != NULL) {
        memset(block, 0, bytes);
    }
    return block;
}

void* FreeBlock(void* block) {
    if (block != NULL) {
        delete static_cast<u8*>(block);
    }
    return NULL;
}

void ShowBusyCursor(void) {
    if (!GetFieldBattleActive() && !s_busyCursor) {
        s_busyCursor = true;
    }
}

void HideBusyCursor(void) {
    s_busyCursor = false;
}

void RebuildViewScene(void) {
    BuildRoomGeometry();
    ResetCamera();
}

void CancelLayerDrag(void) {
    s_layerDragging = false;
}

GZ_ENUM_RETURN(ViewDirection, i32) GetViewDirection(void) {
    return g_viewDirection;
}

void InvalidateSelectedHotspot(void) {
    g_selectedHotspot = HOTSPOT_NONE;
}

void ResetSprites(GZ_ENUM_PARAM(SpriteLayerMode, i16) mode) {
    i16 slot;

    s_spriteMode = mode;
    ClearScenePicture();
    for (slot = 0; slot < SPRITE_GROUP_COUNT; slot++) {
        FreeSpriteImages(slot);
    }
}

GZ_ENUM_RETURN(SpriteLayerMode, i16) GetSpriteMode(void) {
    return s_spriteMode;
}

void TickFrameCount(void) {
    s_frameCount++;
}

i16 GetFrameCount(void) {
    return s_frameCount;
}

void ResetFrameCount(void) {
    s_frameCount = 0;
}

void StopMusic(i16 unused) {
    if (g_midiStream != NULL) {
        g_midiStream->Stop();
    }
}

i16 PlayMusic(i16 track, i16 loop) {
    i16 previous;

    if (!g_soundEnabled) {
        return 0;
    }
    if (track < 0) {
        StopMusic(0);
    } else {
        if (s_musicTrack == track) {
            return s_musicTrack;
        }
        if (g_midiStream != NULL) {
            g_midiStream->Stop();
            delete g_midiStream;
            g_midiStream = NULL;
        }
        if (track < 24 && s_musicFiles[track] != NULL) {
            g_midiStream = new CMidiStream;
            if (g_midiStream != NULL) {
                g_midiStream->Play(s_musicFiles[track], NULL, true, 100, NULL);
            }
        }
    }
    previous = s_musicTrack;
    s_musicTrack = track;
    return previous;
}

i16 CurrentMusicTrack(void) {
    return s_musicTrack;
}

void AllowImmediateInput(void) {
    s_immediateInput = true;
}

void ResetRenderMode(void) {
    g_renderMode = RENDER_MODE_EVENT;
    UnplaceAllSprites();
}

void SetViewRenderMode(void) {
    g_renderMode = RENDER_MODE_VIEW;
    ClearScenePicture();
}

void SetPanelRenderMode(void) {
    g_renderMode = RENDER_MODE_PANEL;
    g_screenLayers[SCREEN_LAYER_NAVIGATION]->visible = false;
}

void SetSceneRenderMode(void) {
    g_renderMode = RENDER_MODE_SCENE;
}

void EndSaveRenderMode(void) {
    if (g_renderMode == RENDER_MODE_SAVE) {
        g_renderMode = RENDER_MODE_SCENE;
    }
}

void SetPictureRenderMode(void) {
    g_renderMode = RENDER_MODE_PICTURE;
    ClearDisplaySurface(g_statusPicture.surface, NULL);
}

void RefreshScreenMode(void) {
    if (s_savedRenderMode == RENDER_MODE_VIEW) {
        SetViewRenderMode();
        return;
    }
    g_renderMode = RENDER_MODE_VIEW_FRAME;
}

void SaveScreenMode(void) {
    s_savedRenderMode = g_renderMode;
    g_selectedHotspot = HOTSPOT_NONE;
    s_screenSaved = true;
}

void RestoreScreenMode(void) {
    g_renderMode = static_cast<i16>(s_savedRenderMode);
    s_savedRenderMode = 0xffff;
    g_selectedHotspot = HOTSPOT_NONE;
    s_screenSaved = false;
}

void SetFieldRenderMode(void) {
    g_renderMode = RENDER_MODE_FIELD;
}

void SetStatusRenderMode(void) {
    g_renderMode = RENDER_MODE_STATUS;
}

void SetLayersRenderMode(void) {
    g_renderMode = RENDER_MODE_LAYERS;
}

void SetBlankRenderMode(void) {
    g_renderMode = RENDER_MODE_BLANK;
    s_blankStep = BLANK_STEP_NONE;
}

void SetBlankStep(GZ_ENUM_PARAM(BlankRenderStep, i16) step) {
    s_blankStep = step;
}

void StepBlankRenderMode(void) {
    if (s_blankStep == BLANK_STEP_SECOND) {
        s_blankStep = BLANK_STEP_NONE;
        g_renderMode = RENDER_MODE_SCENE;
    } else if (s_blankStep == BLANK_STEP_FIRST) {
        s_blankStep = BLANK_STEP_SECOND;
        g_renderMode = RENDER_MODE_BLANK;
    }
}

GZ_ENUM_RETURN(RenderMode, i16) GetRenderMode(void) {
    return g_renderMode;
}

b32 s_viewDirty;

static i16 s_fadeCountdown;

static i32 s_fadeAlpha;

b32 g_boxOpening;

b32 s_screenCovered;

b16 s_pendingNonNavigationRightClick;

i16 g_fadeMode;

D3DVALUE g_billboardX;

D3DVALUE g_billboardZ;

D3DCOLOR g_fadeColor;

i32 g_hotspotCellX;

i32 g_hotspotCellY;

u32 g_turnStep;

u32 g_moveState;

TreasureBox* g_openingBox;

BOOL s_viewChanged;

i32 g_hotspotObject;

static i16 s_fadeSteps;

void StartScreenFade(GZ_ENUM_PARAM(ScreenFadeMode, i16) mode, i16 steps) {
    if (g_fadeMode != SCREEN_FADE_NONE) {
        return;
    }
    if (s_screenCovered && !IsScreenFadeIn(mode)) {
        return;
    }
    g_fadeMode = mode;
    s_fadeSteps = steps;
    s_fadeCountdown = steps;
    s_fadeAlpha = IsScreenFadeIn(mode) ? 0xff : 0;
    if (mode > 4) {
        g_fadeColor = RGBA_MAKE(0xff, 0xff, 0xff, s_fadeAlpha);
    } else {
        g_fadeColor = RGBA_MAKE(0, 0, 0, s_fadeAlpha);
    }
}

void StepScreenFade(void) {
    if (g_fadeMode == SCREEN_FADE_NONE) {
        return;
    }
    if (--s_fadeCountdown != 0) {
        return;
    }
    s_screenCovered = false;
    s_fadeCountdown = s_fadeSteps;
    if (IsScreenFadeIn(g_fadeMode)) {
        if (s_fadeAlpha <= 0) {
            g_fadeMode = SCREEN_FADE_NONE;
            return;
        }
        s_fadeAlpha -= 17;
    } else {
        if (s_fadeAlpha >= 0xff) {
            g_fadeMode = SCREEN_FADE_NONE;
            s_screenCovered = true;
            SetScreenFadeAlpha(0xff);
            if (g_renderMode == RENDER_MODE_VIEW && g_scenePicture.visible) {
                ClearScenePicture();
            }
            return;
        }
        s_fadeAlpha += 17;
    }
    SetScreenFadeAlpha(s_fadeAlpha);
}

GZ_ENUM_RETURN(ScreenFadeMode, i16) GetScreenFade(void) {
    return g_fadeMode;
}

void FinishScreenFade(void) {
    while (g_fadeMode != SCREEN_FADE_NONE) {
        RenderFrame();
    }
    s_screenCovered = false;
    PollInput();
    ClearMouseClicks();
    SetMouseState(MOUSE_BUTTONS_NONE, 0, 0);
    ClearDisplaySurface(g_renderTarget, NULL);
}

void WaitFrames(i16 count) {
    i16 frame;

    GetTextPlane(0)->visible = false;
    ResetRenderMode();
    for (frame = 0; frame <= count - 1; frame++) {
        PollInput();
        RenderFrame();
    }
}

void RunFrame(void) {
    PumpMessages();
    PollInput();
    LatchMouseClicks();
    RenderFrame();
}

static b32 NoMoveCommand(i16 nextPhase) {
    return true;
}

BOOL RunMoveCommand(i16 command, i16 nextPhase) {
    if (g_screenLayers[SCREEN_LAYER_PANEL]->visible) {
        g_screenLayers[SCREEN_LAYER_PANEL]->visible = false;
        ClearPanelLayerSurface();
    }
    return s_moveCommands[command & 7](nextPhase);
}

void RedrawFieldView(void) {
    if (g_renderMode == RENDER_MODE_VIEW) {
        s_viewDirty = true;
        s_viewChanged = true;
        DrawFieldView();
    }
}

void OpenTreasureBox(TreasureBox* box) {
    s_viewDirty = true;
    s_viewChanged = true;
    g_boxOpening = true;
    g_openingBox = box;
}

void RequestObjectRedraw(i16 index, i16 x, i16 y) {
    if (g_renderMode == RENDER_MODE_VIEW) {
        s_viewDirty = true;
        s_viewChanged = true;
        if (g_hotspotObject == index && (g_hotspotCellX != x || g_hotspotCellY != y)) {
            g_selectedHotspot = HOTSPOT_NONE;
        }
        DrawFieldView();
    }
}

u16 RotateByDirection(u16 mask, i16 direction) {
    u16 bits;

    for (bits = (direction & 3) << 2; bits > 0; bits--) {
        if (mask & 1) {
            mask = (mask >> 1) | 0x8000;
        } else {
            mask >>= 1;
        }
    }
    return mask;
}

i16 HasPendingNonNavigationRightClick(void) {
    return s_pendingNonNavigationRightClick;
}

void ClearPendingNonNavigationRightClick(void) {
    s_pendingNonNavigationRightClick = false;
}

void HideTextPlane(i16 plane) {
    GetTextPlane(plane)->visible = false;
}

u32 s_joystickBits;

static u32 s_lastJoystickBits;

static u32 s_joystickPressed;

void PollJoystick(void) {
    JoystickState state;

    s_lastJoystickBits = s_joystickBits;
    s_joystickBits = ReadJoystick(&state);
    s_joystickPressed = (s_lastJoystickBits ^ 0xffff) & s_joystickBits;
}

b32 s_directXReady;

void ReleaseGraphics(void) {
    i32 i;
    i32 j;

    FreeAutomap();
    for (i = 0; i < TEXT_PLANE_COUNT; i++) {
        FreeTextPlane(i);
    }
    for (i = 0; i < SPRITE_GROUP_COUNT; i++) {
        for (j = 0; j < SPRITE_FRAME_COUNT; j++) {
            ReleaseComObject(GetSpriteFramePicture(i, j)->surface);
        }
    }
    FreeMesh(&g_roomMesh);
    FreeMesh(&g_wallMesh);
    FreeMesh(&g_doorMesh);
    ReleaseTexture(&g_textBoxTexture);
    ReleaseTexture(&g_roomTexture);
    ReleaseTexture(&g_npcTexture);
    ReleaseTexture(&g_stairsUpTexture);
    ReleaseTexture(&g_stairsDownTexture);
    ReleaseTexture(&g_darkWallTexture);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            ReleaseTexture(&g_enemyTextures[i][j]);
        }
    }
    ReleaseComObject(g_viewCachePicture.surface);
    ReleaseComObject(g_targetPicture.surface);
    ReleaseComObject(g_fightBannerPicture.surface);
    ReleaseComObject(g_titleMenuPicture.surface);
    ReleaseComObject(g_statusPortraitPicture.surface);
    ReleaseComObject(g_commandBarPicture.surface);
    ReleaseComObject(g_statusPicture.surface);
    ReleaseComObject(g_leftFieldMessagePicture.surface);
    ReleaseComObject(g_centerFieldMessagePicture.surface);
    ReleaseComObject(g_rightFieldMessagePicture.surface);
    ReleaseComObject(g_mapMarkerPicture.surface);
    ReleaseComObject(g_iconStagingPicture.surface);
    ReleaseComObject(g_backdropPicture.surface);
    ReleaseComObject(g_effectFramePicture.surface);
    ReleaseComObject(g_whitePicture.surface);
    ReleaseComObject(g_cursorPicture.surface);
    ReleaseComObject(g_busyCursorPicture.surface);
    ReleaseComObject(g_spritePicture.surface);
    for (i = 0; i < ENEMY_PICTURE_COUNT; i++) {
        ReleaseComObject(g_enemyPictures[i].surface);
    }
    ReleaseComObject(g_scenePicture.surface);
    FreeScreenLayers();
    FreeGlyphSurface();
    ReleaseDirectInput();
    ReleaseComObject(g_shortSoundBuffer);
    ReleaseComObject(g_longSoundBuffer);
    ReleaseComObject(g_directSound);
    if (g_midiStream != NULL) {
        g_midiStream->Stop();
        delete g_midiStream;
        g_midiStream = NULL;
    }
    ReleaseComObject(g_screenViewport);
    ReleaseComObject(g_screenDevice);
    ReleaseComObject(g_viewport);
    ReleaseComObject(g_d3dDevice);
    ReleaseComObject(g_d3d);
    ReleaseComObject(g_zBuffer);
    ReleaseComObject(g_roomObject);
    ReleaseComObject(g_renderTarget);
    ReleaseComObject(g_primarySurface);
    ReleaseComObject(g_ddraw2);
    ReleaseComObject(g_ddraw);
    s_directXReady = false;
}

b32 InitDirectX(void) {
    ReleaseGraphics();
    if (!InitDirectDraw()) {
        return false;
    }
    if (!InitDirect3D()) {
        return false;
    }
    ClearScreenSurfaces();
    InitDirectInput();
    InitJoystick();
    g_soundEnabled = InitDirectSound();
    s_directXReady = true;
    return true;
}

b32 SlideForward(D3DVALUE* progress) {
    D3DVALUE step = STEP_SLIDE;
    b32 done = false;

    *progress += STEP_SLIDE;
    if (*progress > CELL_UNITS) {
        step = -320.0f;
        done = true;
        CommitPartyStep();
        BuildRoomGeometry();
    }
    switch (g_viewDirection) {
        case VIEW_NORTH:
            g_cameraFrom.z += step;
            g_cameraAt.z += step;
            break;
        case VIEW_EAST:
            g_cameraFrom.x += step;
            g_cameraAt.x += step;
            break;
        case VIEW_SOUTH:
            g_cameraFrom.z -= step;
            g_cameraAt.z -= step;
            break;
        case VIEW_WEST:
            g_cameraFrom.x -= step;
            g_cameraAt.x -= step;
            break;
    }
    return done;
}

b32 SlideBack(D3DVALUE* progress) {
    D3DVALUE step = STEP_SLIDE;
    b32 done = false;

    *progress += STEP_SLIDE;
    if (*progress > CELL_UNITS) {
        step = -CELL_UNITS;
        done = true;
        CommitPartyStep();
        BuildRoomGeometry();
    }
    switch (g_viewDirection) {
        case VIEW_NORTH:
            g_cameraFrom.z -= step;
            g_cameraAt.z -= step;
            break;
        case VIEW_EAST:
            g_cameraFrom.x -= step;
            g_cameraAt.x -= step;
            break;
        case VIEW_SOUTH:
            g_cameraFrom.z += step;
            g_cameraAt.z += step;
            break;
        case VIEW_WEST:
            g_cameraFrom.x += step;
            g_cameraAt.x += step;
            break;
    }
    return done;
}

b32 SlideLeft(D3DVALUE* progress) {
    D3DVALUE step = STEP_SLIDE;
    b32 done = false;

    *progress += STEP_SLIDE;
    if (*progress > CELL_UNITS) {
        step = -CELL_UNITS;
        done = true;
        CommitPartyStep();
        BuildRoomGeometry();
    }
    switch (g_viewDirection) {
        case VIEW_NORTH:
            g_cameraFrom.x -= step;
            g_cameraAt.x -= step;
            break;
        case VIEW_EAST:
            g_cameraFrom.z += step;
            g_cameraAt.z += step;
            break;
        case VIEW_SOUTH:
            g_cameraFrom.x += step;
            g_cameraAt.x += step;
            break;
        case VIEW_WEST:
            g_cameraFrom.z -= step;
            g_cameraAt.z -= step;
            break;
    }
    return done;
}

b32 SlideRight(D3DVALUE* progress) {
    D3DVALUE step = STEP_SLIDE;
    b32 done = false;

    *progress += STEP_SLIDE;
    if (*progress > CELL_UNITS) {
        step = -CELL_UNITS;
        done = true;
        CommitPartyStep();
        BuildRoomGeometry();
    }
    switch (g_viewDirection) {
        case VIEW_NORTH:
            g_cameraFrom.x += step;
            g_cameraAt.x += step;
            break;
        case VIEW_EAST:
            g_cameraFrom.z -= step;
            g_cameraAt.z -= step;
            break;
        case VIEW_SOUTH:
            g_cameraFrom.x -= step;
            g_cameraAt.x -= step;
            break;
        case VIEW_WEST:
            g_cameraFrom.z += step;
            g_cameraAt.z += step;
            break;
    }
    return done;
}

b32 TurnLeftStep(D3DVALUE* progress) {
    D3DVALUE dx;
    D3DVALUE dz;
    i32 step;

    *progress += TURN_SPEED;
    step = static_cast<i32>(*progress);
    switch (g_viewDirection) {
        case VIEW_NORTH:
            dx = s_turnSine[step];
            dz = -s_turnSine[TURN_STEPS - step];
            break;
        case VIEW_EAST:
            dx = -s_turnSine[TURN_STEPS - step];
            dz = -s_turnSine[step];
            break;
        case VIEW_SOUTH:
            dx = -s_turnSine[step];
            dz = s_turnSine[TURN_STEPS - step];
            break;
        case VIEW_WEST:
            dx = s_turnSine[TURN_STEPS - step];
            dz = s_turnSine[step];
            break;
    }
    g_billboardX = dz;
    g_billboardZ = -dx;
    g_turnStep = step;
    g_cameraFrom.x = dx * CAMERA_DISTANCE;
    g_cameraFrom.z = dz * CAMERA_DISTANCE;
    if (*progress == TURN_END) {
        g_viewDirection = static_cast<i32>((g_viewDirection - 1) & 3);
        SetPartyDirection(g_viewDirection);
        BlitImage(
            g_screenLayers[SCREEN_LAYER_NAVIGATION]->surface,
            g_compassImages[g_viewDirection],
            32,
            32
        );
        return true;
    }
    return false;
}

b32 TurnRightStep(D3DVALUE* progress) {
    D3DVALUE dx;
    D3DVALUE dz;
    i32 step;

    *progress += TURN_SPEED;
    step = static_cast<i32>(*progress);
    switch (g_viewDirection) {
        case VIEW_NORTH:
            dx = -s_turnSine[step];
            dz = -s_turnSine[TURN_STEPS - step];
            break;
        case VIEW_EAST:
            dx = -s_turnSine[TURN_STEPS - step];
            dz = s_turnSine[step];
            break;
        case VIEW_SOUTH:
            dx = s_turnSine[step];
            dz = s_turnSine[TURN_STEPS - step];
            break;
        case VIEW_WEST:
            dx = s_turnSine[TURN_STEPS - step];
            dz = -s_turnSine[step];
            break;
    }
    g_billboardX = dz;
    g_billboardZ = -dx;
    g_turnStep = step;
    g_cameraFrom.x = dx * CAMERA_DISTANCE;
    g_cameraFrom.z = dz * CAMERA_DISTANCE;
    if (*progress == TURN_END) {
        g_viewDirection = static_cast<i32>((g_viewDirection + 1) & 3);
        SetPartyDirection(g_viewDirection);
        BlitImage(
            g_screenLayers[SCREEN_LAYER_NAVIGATION]->surface,
            g_compassImages[g_viewDirection],
            32,
            32
        );
        return true;
    }
    return false;
}

b32 TurnAroundStep(D3DVALUE* progress) {
    D3DVALUE dx;
    D3DVALUE dz;
    i32 step;

    *progress += TURN_SPEED;
    step = static_cast<i32>(*progress);
    switch (g_viewDirection) {
        case VIEW_NORTH:
            dx = -s_turnSine[step];
            dz = -s_turnSine[TURN_STEPS - step];
            break;
        case VIEW_EAST:
            dx = -s_turnSine[TURN_STEPS - step];
            dz = s_turnSine[step];
            break;
        case VIEW_SOUTH:
            dx = s_turnSine[step];
            dz = s_turnSine[TURN_STEPS - step];
            break;
        case VIEW_WEST:
            dx = s_turnSine[TURN_STEPS - step];
            dz = -s_turnSine[step];
            break;
    }
    g_billboardX = dz;
    g_billboardZ = -dx;
    g_turnStep = step;
    g_cameraFrom.x = dx * CAMERA_DISTANCE;
    g_cameraFrom.z = dz * CAMERA_DISTANCE;
    if (*progress == TURN_END) {
        g_viewDirection = static_cast<i32>((g_viewDirection + 1) & 3);
        if (s_halfTurned) {
            s_halfTurned = false;
            BlitImage(
                g_screenLayers[SCREEN_LAYER_NAVIGATION]->surface,
                g_compassImages[g_viewDirection],
                32,
                32
            );
            SetPartyDirection(g_viewDirection);
            return true;
        }
        *progress = 0.0f;
        s_halfTurned = true;
    }
    return false;
}

b32 NoMoveStep(D3DVALUE* progress) {
    return true;
}

void PressPadButton(GZ_ENUM_PARAM(NavPadButton, i32) button, BOOL pressed) {
    DrawPadButton(g_screenLayers[SCREEN_LAYER_NAVIGATION]->surface, button, pressed);
}

#ifdef GITEN_N64
// Deferred depth shading (n64/src/emu_d3d.cpp, PlatformDeferShade). Shading every vertex of
// the room and wall meshes, then copying them all for the 3D view, each swept about 33 KB of
// vertices per new view, about 3.4 ms apiece in ares, although only about a third of the
// quads are in view. ShadeMesh therefore hands the mesh and a copy of the view matrix to the
// D3D layer, which calls ShadeVertex only for the corners of quads in view, when it reads
// them. The colours are never stored back into the mesh: only the view's draw uses them, and
// it always comes straight after ShadeMesh (RenderViewMode).
typedef DWORD (*PlatformShadeFn)(const D3DMATRIX* view, const D3DTLVERTEX* vertex);
void PlatformDeferShade(const D3DTLVERTEX* vertices, DWORD count, const D3DMATRIX* view,
                        PlatformShadeFn shade);

// One vertex of ShadeMesh's depth shading, with the same arithmetic in the same types (the
// result is bit for bit the colour ShadeMesh would store). The view matrix's last column is
// 0, 0, 0, 1, so w is exactly 1 and the division, slow on the N64, would change nothing; any
// other w is still divided by.
// Run for every corner of every quad in view, so it goes with the N64 renderer's per-quad
// code (n64/src/n64p.h, N64P_HOT_SECTION: kept together in the instruction cache).
__attribute__((section("keep.text.n64p_hot"))) static DWORD ShadeVertex(const D3DMATRIX* matrix,
                                                                    const D3DTLVERTEX* vertex) {
    const D3DMATRIX& m = *matrix;
    D3DVALUE w = m(0, 3) * vertex->sx + m(1, 3) * vertex->sy + m(2, 3) * vertex->sz + m(3, 3);
    D3DVALUE z = m(0, 2) * vertex->sx + m(1, 2) * vertex->sy + m(2, 2) * vertex->sz + m(3, 2);
    D3DVALUE shade;
    if (w != 1.0f) {
        z /= w;
    }
    if (z <= SHADE_NEAR) {
        shade = 1.0f;
    } else {
        shade = (320.0f - z * 0.125f) / (z - 640.0);
    }
    return D3DRGB(shade, shade, shade);
}
#endif

void ShadeMesh(Mesh* mesh) {
    D3DVALUE w;
    D3DVECTOR view;
    u32 i;
    D3DVALUE shade;

    if (g_deviceType == D3D_DEVICE_RAMP) {
        for (i = 0; i < mesh->vertexCount; i++) {
            mesh->vertices[i].color = 0xffffffff;
        }
        return;
    }
    if (g_fixedLighting) {
        for (i = 0; i < mesh->vertexCount; i++) {
            mesh->vertices[i].color = 0xffffffff;
        }
        return;
    }
#ifdef GITEN_N64
    PlatformDeferShade(mesh->vertices, mesh->vertexCount, &g_viewMatrix, ShadeVertex);
    return;
#endif
    for (i = 0; i < mesh->vertexCount; i++) {
        w = g_viewMatrix(0, 3) * mesh->vertices[i].sx + g_viewMatrix(1, 3) * mesh->vertices[i].sy
            + g_viewMatrix(2, 3) * mesh->vertices[i].sz + g_viewMatrix(3, 3);
        view.z =
            (g_viewMatrix(0, 2) * mesh->vertices[i].sx + g_viewMatrix(1, 2) * mesh->vertices[i].sy
             + g_viewMatrix(2, 2) * mesh->vertices[i].sz + g_viewMatrix(3, 2))
            / w;
        if (view.z <= SHADE_NEAR) {
            shade = 1.0f;
        } else {
            shade = (320.0f - view.z * 0.125f) / (view.z - 640.0);
        }
        mesh->vertices[i].color = D3DRGB(shade, shade, shade);
    }
}

Picture g_targetPicture;

void DrawSceneOverlay(void) {
    if (GetGameState() == GAME_STATE_SCRIPT_ANIMATION) {
#ifdef GITEN_N64
        DrawEffectOverlay(g_renderTarget); // the overlay is a sprite list (bitmapio.cpp, D65)
#else
        BlitPicture(g_renderTarget, 0, 0, &g_backdropPicture, DDBLTFAST_SRCCOLORKEY);
#endif
    }
}

void BlitScreenLayers(i32 first, i32 last, u32 flags) {
    i32 i;
    GZ_ENUM_LOCAL(ScreenLayerSlot, i32) index;

    if (flags & BLIT_LAYERS_ORDERED) {
        for (i = first; i < last; i++) {
            index = s_layerOrder[i];
            BlitScreenLayer(g_renderTarget, g_screenLayers[index]);
        }
    } else {
        for (i = last - 1; i >= first; i--) {
            BlitScreenLayer(g_renderTarget, g_layerStack[i]);
        }
    }
}

Picture g_viewCachePicture;

Mesh g_roomMesh;
#ifdef GITEN_N64
Mesh g_roomDrawMesh; // the floor and ceiling squares culling keeps (CullRoomGeometry)
#endif

Picture g_whitePicture;

void RenderEventMode(BOOL draw) {
    if (g_scenePicture.visible) {
        BlitPicture(g_renderTarget, 0, 0, &g_scenePicture, DDBLTFAST_WAIT);
    } else {
        ClearDisplaySurface(g_renderTarget, NULL);
    }
    BlitPicture(g_renderTarget, 240, 365, &g_titleMenuPicture, DDBLTFAST_SRCCOLORKEY);
    if ((g_scenePicture.id > EVENT_CURSOR_DELAY_EXCLUSIVE_BEGIN
         && g_scenePicture.id < EVENT_CURSOR_DELAY_END)
        || g_scenePicture.id == EVENT_CURSOR_DELAY_SINGLE) {
        if (GetFrameCount() < 60) {
            TickFrameCount();
            s_cursorArmed = false;
        } else {
            s_cursorArmed = true;
        }
    } else {
        s_cursorArmed = (g_scenePicture.id > EVENT_CURSOR_ACTIVE_EXCLUSIVE_BEGIN
                         && g_scenePicture.id < EVENT_CURSOR_ACTIVE_END)
                        || (g_scenePicture.id > EVENT_CURSOR_ACTIVE_ALT_EXCLUSIVE_BEGIN
                            && g_scenePicture.id < EVENT_CURSOR_ACTIVE_ALT_END)
                        || g_scenePicture.id == EVENT_CURSOR_ACTIVE_SINGLE;
    }
    if (DrawSprites()) {
        s_cursorArmed = true;
    }
    if (BlitTextPlanes(0, TEXT_PLANE_COUNT, 0)) {
        s_cursorArmed = true;
    }
}

void RenderSceneMode(BOOL draw) {
    if (draw) {
        if (g_scenePicture.visible) {
            BlitPicture(g_renderTarget, 0, 0, &g_scenePicture, DDBLTFAST_WAIT);
        } else {
            ClearDisplaySurface(g_renderTarget, NULL);
        }
        DrawSprites();
        if (GetSpriteMode() == SPRITE_LAYERS_PARTY_AND_TEXT) {
            BlitScreenLayers(0, 7, BLIT_LAYERS_ORDERED);
        } else {
            BlitScreenLayers(0, SCREEN_LAYER_COUNT, 0);
        }
        BlitTextPlanes(0, TEXT_PLANE_COUNT, SKIP_TEXT_PLANE(TEXT_PLANE_SCENE_HIDDEN));
    }
}

Picture g_commandBarPicture;

void RenderPictureMode(BOOL draw) {
    if (draw) {
        ClearDisplaySurface(g_renderTarget, NULL);
        BlitPicture(g_renderTarget, 16, 16, &g_commandBarPicture, DDBLTFAST_SRCCOLORKEY);
        BlitPicture(
            g_renderTarget,
            0,
            40,
            &g_statusPicture,
            DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT
        );
        if (GetGameState() == GAME_STATE_STATUS && GetGamePhase() != STATUS_PHASE_NO_LAYERS) {
            BlitScreenLayers(0, 7, BLIT_LAYERS_ORDERED);
        }
        BlitTextPlanes(1, TEXT_PLANE_COUNT, 0);
    }
}

MarkerColor g_markerColors[4];

Picture g_mapMarkerPicture;

void RenderBlankMode(BOOL draw) {
    if (draw) {
        ClearDisplaySurface(g_renderTarget, NULL);
        if (s_blankStep == BLANK_STEP_FIRST) {
            BlitPicture(
                g_renderTarget,
                0,
                40,
                &g_statusPicture,
                DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT
            );
            BlitTextPlanes(1, TEXT_PLANE_COUNT, 0);
            return;
        }
        if (s_blankStep == BLANK_STEP_SECOND) {
            BlitPicture(g_renderTarget, 0, 0, &g_scenePicture, DDBLTFAST_WAIT);
            DrawSceneSprites();
            DrawSceneOverlay();
        }
        BlitTextPlanes(1, TEXT_PLANE_COUNT, 0);
    }
}

void RenderStatusMode(BOOL draw) {
    if (draw) {
        ClearDisplaySurface(g_renderTarget, NULL);
        BlitPicture(
            g_renderTarget,
            0,
            40,
            &g_statusPicture,
            DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT
        );
        BlitTextPlanes(1, TEXT_PLANE_COUNT, 0);
    }
}

void RenderLayersMode(BOOL draw) {
    if (draw) {
        BlitScreenLayers(0, 7, BLIT_LAYERS_ORDERED);
        BlitTextPlanes(1, TEXT_PLANE_COUNT, 0);
    }
}

void RenderNothing(BOOL draw) {}

void BuildQuadMesh(Mesh* mesh) {
    i32 pass;
    i32 quad;
    i32 k;

    mesh->vertices = new D3DTLVERTEX[48];
    mesh->indices = new u16[72];
    for (pass = 0; pass < 2; pass++) {
        for (quad = 0; quad < 6; quad++) {
            for (k = 0; k < 6; k++) {
                mesh->indices[mesh->indexCount] = mesh->vertexCount + s_quadIndices[k];
                mesh->indexCount++;
            }
            for (k = 0; k < 4; k++, mesh->vertexCount++) {
                mesh->vertices[mesh->vertexCount].sx = 0;
                mesh->vertices[mesh->vertexCount].sz = 0;
                mesh->vertices[mesh->vertexCount].sy = D3DVAL(s_quadY[quad * 4 + k]);
                mesh->vertices[mesh->vertexCount].color = 0xffffffff;
                mesh->vertices[mesh->vertexCount].specular = 0;
                mesh->vertices[mesh->vertexCount].tu = s_quadUV[quad * 4 + k][0];
                mesh->vertices[mesh->vertexCount].tv = s_quadUV[quad * 4 + k][1];
            }
        }
    }
}

void FreeMesh(Mesh* mesh) {
    if (mesh->vertices != NULL) {
        delete[] mesh->vertices;
    }
    if (mesh->indices != NULL) {
        delete[] mesh->indices;
    }
    mesh->indexCount = 0;
    mesh->vertexCount = 0;
}

void BuildRoomMesh(Mesh* mesh, i32 cols, i32 rows) {
    i32 layer;
    i32 col;
    i32 row;
    i32 k;
    i32 x;
    i32 z;
    i32 x0;
    i32 z0;

    mesh->vertices = new D3DTLVERTEX[cols * rows * 8];
    mesh->indices = new u16[cols * rows * 12];
    mesh->vertexCount = 0;
    mesh->indexCount = 0;
    z0 = (rows / 2) * 320;
    for (layer = 0; layer < 2; layer++) {
        z = z0;
        for (col = 0; col < cols; col++) {
            x0 = -(cols / 2) * 320;
            x = x0;
            for (row = 0; row < rows; row++) {
                for (k = 0; k < 6; k++) {
                    if (layer == 0) {
                        mesh->indices[mesh->indexCount++] = s_floorIndices[k] + mesh->vertexCount;
                    } else {
                        mesh->indices[mesh->indexCount++] = s_ceilingIndices[k] + mesh->vertexCount;
                    }
                }
                for (k = 0; k < 4; k++, mesh->vertexCount++) {
                    mesh->vertices[mesh->vertexCount].sx = D3DVAL(s_cellCorner[k][0] + x);
                    mesh->vertices[mesh->vertexCount].sz = D3DVAL(z + s_cellCorner[k][1]);
                    mesh->vertices[mesh->vertexCount].specular = 0;
                    if (layer == 0) {
                        mesh->vertices[mesh->vertexCount].sy = 0;
                        if (g_deviceType == D3D_DEVICE_HAL) {
                            mesh->vertices[mesh->vertexCount].tu = s_hardwareAtlasUV[0][k][0];
                            mesh->vertices[mesh->vertexCount].tv = s_hardwareAtlasUV[0][k][1];
                        } else {
                            mesh->vertices[mesh->vertexCount].tu = s_softwareAtlasUV[0][k][0];
                            mesh->vertices[mesh->vertexCount].tv = s_softwareAtlasUV[0][k][1];
                        }
                    } else {
                        mesh->vertices[mesh->vertexCount].sy = 320.0f;
                        if (g_deviceType == D3D_DEVICE_HAL) {
                            mesh->vertices[mesh->vertexCount].tu = s_hardwareAtlasUV[1][k][0];
                            mesh->vertices[mesh->vertexCount].tv = s_hardwareAtlasUV[1][k][1];
                        } else {
                            mesh->vertices[mesh->vertexCount].tu = s_softwareAtlasUV[1][k][0];
                            mesh->vertices[mesh->vertexCount].tv = s_softwareAtlasUV[1][k][1];
                        }
                    }
                }
                x += 320;
            }
            z -= 320;
        }
    }
}

void AllocWallMesh(Mesh* mesh) {
    mesh->vertices = new D3DTLVERTEX[1936];
    mesh->indices = new u16[2904];
}

Mesh g_wallMesh;

Mesh g_doorMesh;

#ifdef GITEN_N64
// Hidden-square culling for the N64 (n64/src/roomcull.c, DECISIONS.md D45). The room is
// built as on Windows, noting each square's walls and which square each wall quad belongs
// to; then the squares that no camera position in the party's square can see are taken out
// of the wall and room meshes, so their quads are never prepared or drawn.
extern "C" {
int n64p_room_cull(const unsigned short* sides, unsigned int blocking, unsigned int viewers,
                   unsigned char* visible);
#ifdef GITEN_REPLAY
int n64p_room_cull_check(void); // TEST-ONLY(REPLAY): see below
#endif
int PlatformTextureAreaOpaque(DWORD handle, float u0, float v0, float u1, float v1);
u8 WallStops(i16 wall, i16 mode); // fieldview.c; mode 1 is WALL_STOP_MOVEMENT
}
#ifndef GITEN_REPLAY
// TEST-ONLY(REPLAY), docs/TEST_ONLY_CODE.md (D130): the culling's check mode exists in test
// ROMs only. Elsewhere it is always off, and the compiler drops every check-mode branch.
#define n64p_room_cull_check() 0
#endif

static u16 s_roomSides[ROOM_SPAN * ROOM_SPAN];   // wall nibbles of each square, 0 off the map
static u8 s_roomVisible[ROOM_SPAN * ROOM_SPAN];  // 1 for each square to draw
static u8 s_wallQuadSquare[1936 / 4];            // the square of each quad of g_wallMesh

// Check mode only (TEST-ONLY(REPLAY), D130: unused in the release ROM): the quads left out,
// drawn in magenta by DrawCulledSquares() in winmain.cpp.
Mesh g_culledMesh;

// Index of a square of the block from its centre in room coordinates.
static i32 RoomSquare(i32 cellX, i32 cellZ) {
    return (cellZ / CELL_SIZE + ROOM_RADIUS) * ROOM_SPAN + cellX / CELL_SIZE + ROOM_RADIUS;
}

// Whether one area of the room texture atlas has no transparent texel in either texture the
// walls can be drawn with. A wall drawn from an area with holes must not hide anything.
static b32 AtlasAreaOpaque(i32 area) {
    const D3DVALUE(*uv)[2] =
        g_deviceType == D3D_DEVICE_HAL ? s_hardwareAtlasUV[area] : s_softwareAtlasUV[area];
    D3DVALUE u0 = uv[0][0], u1 = uv[0][0], v0 = uv[0][1], v1 = uv[0][1];
    for (i32 k = 1; k < 4; k++) {
        u0 = min(u0, uv[k][0]);
        u1 = max(u1, uv[k][0]);
        v0 = min(v0, uv[k][1]);
        v1 = max(v1, uv[k][1]);
    }
    if (g_roomTexture.handle != 0 && !PlatformTextureAreaOpaque(g_roomTexture.handle, u0, v0, u1, v1)) {
        return false;
    }
    if (g_darkWallTexture.handle != 0
        && !PlatformTextureAreaOpaque(g_darkWallTexture.handle, u0, v0, u1, v1)) {
        return false;
    }
    return true;
}

// One bit per wall kind that is drawn and solid all over, which may hide what is behind it.
// Kinds use one of two atlas areas, as in BuildRoomGeometry() below.
static u32 BlockingWallKinds(void) {
    b32 walls = AtlasAreaOpaque(2);
    b32 doors = AtlasAreaOpaque(3);
    u32 mask = 0;
    for (u32 kind = WALL_KIND_NONE + 1; kind < 16; kind++) {
        if (kind == WALL_KIND_INVISIBLE_BARRIER) {
            continue;
        }
        b32 doorArea = !(kind > WALL_KIND_PLAIN_ATLAS_LAST && kind != WALL_KIND_UNBARRED_DOOR);
        if (doorArea ? doors : walls) {
            mask |= 1u << kind;
        }
    }
    return mask;
}

// Check mode: keeps a left-out quad, in magenta, for DrawCulledSquares().
static void KeepCulledQuad(const D3DTLVERTEX* corners, const u16* pattern) {
    for (i32 k = 0; k < 6; k++) {
        g_culledMesh.indices[g_culledMesh.indexCount++] = g_culledMesh.vertexCount + pattern[k];
    }
    for (i32 k = 0; k < 4; k++) {
        D3DTLVERTEX& v = g_culledMesh.vertices[g_culledMesh.vertexCount++];
        v = corners[k];
        v.color = 0xffff00ff;
        v.specular = 0;
    }
}

// The neighbours the party could move into before the room is next rebuilt, one bit each for
// north, east, south and west: the camera can enter them (roomcull.c). A side counts as
// passable unless the game's step rule calls its wall solid (StepParty() in fieldmain.c);
// doors count as passable.
static u32 ReachableNeighbours(void) {
    u32 cell = s_roomSides[ROOM_RADIUS * ROOM_SPAN + ROOM_RADIUS];
    u32 reachable = 0;
    for (i32 side = 0; side < 4; side++, cell >>= 4) {
        if (WallStops(static_cast<i16>(cell & 0xf), 1) != 3) { // 3: WALL_STOP_SOLID
            reachable |= 1u << side;
        }
    }
    return reachable;
}

// Finds the hidden squares from s_roomSides, before the walls are built. Returns whether
// BuildRoomGeometry() may skip the hidden squares' walls: always, except in check mode, where
// they are built and then kept aside by CullRoomGeometry() to be drawn in magenta. Building
// them and taking them out again cost about 4 ms a step (ISSUES.md I-002).
static u32 s_roomBlocking; // BlockingWallKinds() at the last culling
static u32 s_roomViewers;  // ReachableNeighbours() at the last culling

static b32 FindHiddenSquares(void) {
    s_roomBlocking = BlockingWallKinds();
    s_roomViewers = ReachableNeighbours();
    n64p_room_cull(s_roomSides, s_roomBlocking, s_roomViewers, s_roomVisible);
    return !n64p_room_cull_check();
}

// Copies one quad's 4 vertices (128 bytes, 8 cache lines) to a cache-line-aligned place.
// Each line is claimed with `cache 0x0d` (create dirty exclusive) before it is written, so
// the cache does not first read the memory it is about to replace. The source is 8-byte
// aligned (new[]), so it is read 64 bits at a time.
static void CopyRoomQuad(D3DTLVERTEX* to, const D3DTLVERTEX* from) {
    typedef uint64_t __attribute__((may_alias)) Word;
    Word* out = reinterpret_cast<Word*>(to);
    const Word* in = reinterpret_cast<const Word*>(from);
    static_assert(sizeof(D3DTLVERTEX) * 4 == 128, "a quad is 8 cache lines");
    for (i32 line = 0; line < 8; line++, out += 2, in += 2) {
        __asm__ volatile("cache 0x0d, 0(%0)" : : "r"(out));
        out[0] = in[0];
        out[1] = in[1];
    }
}

// Takes the hidden squares' quads out of g_wallMesh (in check mode; otherwise they were never
// built) and copies the kept floor and ceiling quads into g_roomDrawMesh.
static void CullRoomGeometry(void) {
    b32 check = n64p_room_cull_check();
    if (check && g_culledMesh.vertices == NULL) {
        i32 quads = 1936 / 4 + ROOM_SPAN * ROOM_SPAN * 2;
        g_culledMesh.vertices =
            reinterpret_cast<D3DTLVERTEX*>(NewGameBlock(quads * 4 * sizeof(D3DTLVERTEX)));
        g_culledMesh.indices = reinterpret_cast<u16*>(NewGameBlock(quads * 6 * sizeof(u16)));
    }
    g_culledMesh.vertexCount = 0;
    g_culledMesh.indexCount = 0;
    // Walls: each quad is 4 vertices and 6 indices in order, so kept quads move down.
    i32 kept = 0;
    for (i32 q = 0; check && q < g_wallMesh.vertexCount / 4; q++) {
        D3DTLVERTEX* corners = &g_wallMesh.vertices[q * 4];
        if (!s_roomVisible[s_wallQuadSquare[q]]) {
            if (check) {
                KeepCulledQuad(corners, s_wallQuadIndices);
            }
            continue;
        }
        if (kept != q) {
            memmove(&g_wallMesh.vertices[kept * 4], corners, 4 * sizeof(D3DTLVERTEX));
        }
        for (i32 k = 0; k < 6; k++) {
            g_wallMesh.indices[kept * 6 + k] = kept * 4 + s_wallQuadIndices[k];
        }
        kept++;
    }
    if (check) {
        g_wallMesh.vertexCount = kept * 4;
        g_wallMesh.indexCount = kept * 6;
    }
    // Floor and ceiling: the vertices never change (BuildRoomMesh()). Its quads go by layer,
    // then rows from north to south, then west to east. The kept quads are copied into
    // g_roomDrawMesh, which the view draws instead of g_roomMesh: ShadeMesh and the vertex
    // copy then handle only those (about 520 of the 968 vertices in the first dungeon)
    // instead of every square's. Its vertices are 31 KB of static memory, aligned to cache
    // lines so that each line can be claimed before it is written (CopyRoomQuad()).
    // There are two sets, and each build writes the one not being drawn, so that the next
    // room can be built during a step while the current one is still drawn (PrepareNextRoom()).
    static D3DTLVERTEX s_roomDrawVertices[2][ROOM_SPAN * ROOM_SPAN * 8] __attribute__((aligned(16)));
    static u16 s_roomDrawIndices[2][ROOM_SPAN * ROOM_SPAN * 12];
    if (g_roomMesh.indices == NULL) {
        return;
    }
    i32 set = g_roomDrawMesh.vertices == s_roomDrawVertices[0] ? 1 : 0;
    g_roomDrawMesh.vertices = s_roomDrawVertices[set];
    g_roomDrawMesh.indices = s_roomDrawIndices[set];
    g_roomDrawMesh.vertexCount = 0;
    g_roomDrawMesh.indexCount = 0;
    for (i32 layer = 0; layer < 2; layer++) {
        const u16* pattern = layer == 0 ? s_floorIndices : s_ceilingIndices;
        for (i32 col = 0; col < ROOM_SPAN; col++) {
            for (i32 row = 0; row < ROOM_SPAN; row++) {
                i32 base = ((layer * ROOM_SPAN + col) * ROOM_SPAN + row) * 4;
                if (!s_roomVisible[(ROOM_SPAN - 1 - col) * ROOM_SPAN + row]) {
                    if (check) {
                        KeepCulledQuad(&g_roomMesh.vertices[base], pattern);
                    }
                    continue;
                }
                for (i32 k = 0; k < 6; k++) {
                    g_roomDrawMesh.indices[g_roomDrawMesh.indexCount++] =
                        g_roomDrawMesh.vertexCount + pattern[k];
                }
                CopyRoomQuad(&g_roomDrawMesh.vertices[g_roomDrawMesh.vertexCount],
                             &g_roomMesh.vertices[base]);
                g_roomDrawMesh.vertexCount += 4;
            }
        }
    }
}

// --- The next room, built during a step (ISSUES.md I-002) -------------------------------
// The room around the party is rebuilt on the tick a step ends (about 7 ms in ares), and
// that frame also redraws the automap: it took three ticks instead of two. The destination
// is known when the step starts, so PrepareNextRoom() builds its room part way through the
// step into spare meshes, while the current room is still drawn. When the step ends,
// BuildRoomGeometry() reads the destination's walls again (cheap) and, if they, the blocking
// wall kinds and the reachable neighbours are all as prepared, takes the prepared meshes
// instead of building; the result is the same either way. The spare wall mesh takes about
// 68 KB, allocated on first use, and the second floor and ceiling set 34 KB.
// (Tried once before the view read its vertices in place, it gained nothing: every walking
// frame then had no time to spare, so the frame that built the room overran instead.)
static Mesh s_nextWallMesh;
static Mesh s_nextRoomDrawMesh;
static u16 s_nextRoomSides[ROOM_SPAN * ROOM_SPAN];
static u8 s_nextRoomVisible[ROOM_SPAN * ROOM_SPAN];
static u32 s_nextRoomBlocking;
static u32 s_nextRoomViewers;
static b32 s_nextRoomReady;
static b32 s_preparingRoom; // BuildRoomGeometry() is building the next room
static b32 s_nextRoomBusy;  // PrepareNextRoom() is running: the spare mesh is in use

extern "C" void GetStepDestination(i16* x, i16* y); // fieldmain.c
extern "C" void* n64p_cache_alloc(size_t alignment, size_t size); // render3d.c, D88

// The spare wall mesh is kept only for speed, so it is taken only from free memory (D88):
// AllocWallMesh's new threw when memory ran short and the game stopped (an autoplayer soak,
// I-019). Without a spare, the step's room is built at its end as on Windows. The blocks are
// freed with delete[] like AllocWallMesh's, which ends in free() (the element types are plain
// data, and free is wrapped by render3d.c). Returns false if there was no room.
static b32 AllocSpareWallMesh(Mesh* mesh) {
    mesh->vertices = static_cast<D3DTLVERTEX*>(n64p_cache_alloc(8, 1936 * sizeof(D3DTLVERTEX)));
    mesh->indices = static_cast<u16*>(n64p_cache_alloc(2, 2904 * sizeof(u16)));
    if (mesh->vertices == NULL || mesh->indices == NULL) {
        free(mesh->vertices);
        free(mesh->indices);
        mesh->vertices = NULL;
        mesh->indices = NULL;
        return false;
    }
    return true;
}

// Called when memory runs out (n64/src/render3d.c): frees the spare wall mesh, about 68 KB,
// unless PrepareNextRoom() is using it. The next step builds its room as usual, and the
// spare is allocated again the step after. Returns 1 if it was freed.
extern "C" int ReleasePreparedRoom(void) {
    if (s_nextRoomBusy || s_nextWallMesh.vertices == NULL) {
        return 0;
    }
    free(s_nextWallMesh.vertices); // from n64p_cache_alloc (AllocSpareWallMesh): free, not delete[]
    free(s_nextWallMesh.indices);
    s_nextWallMesh.vertices = NULL;
    s_nextWallMesh.indices = NULL;
    s_nextRoomReady = false;
    return 1;
}

// Builds the room the party will stand in after the step under way, without changing what
// is drawn.
void PrepareNextRoom(void) {
    if (s_nextRoomReady || n64p_room_cull_check() || g_roomMesh.indices == NULL
        || g_wallMesh.vertices == NULL) {
        return;
    }
    if (s_nextWallMesh.vertices == NULL && !AllocSpareWallMesh(&s_nextWallMesh)) {
        return; // no free memory for the spare: the room is built at the step's end
    }
    s_nextRoomBusy = true; // until the end: ReleasePreparedRoom() must leave the spare alone
    // Keep what BuildRoomGeometry() changes, and point it at the spare wall mesh and the
    // destination square.
    Mesh wallMesh = g_wallMesh;
    Mesh roomDrawMesh = g_roomDrawMesh;
    u16 sides[ROOM_SPAN * ROOM_SPAN];
    u8 visible[ROOM_SPAN * ROOM_SPAN];
    memcpy(sides, s_roomSides, sizeof(sides));
    memcpy(visible, s_roomVisible, sizeof(visible));
    u32 blocking = s_roomBlocking, viewers = s_roomViewers;
    b32 viewChanged = s_viewChanged, viewDirty = s_viewDirty;
    MapPosition* position = GetMapPosition();
    i16 x = position->x, y = position->y;
    i16 nextX, nextY;
    GetStepDestination(&nextX, &nextY);
    g_wallMesh = s_nextWallMesh;
    position->x = nextX;
    position->y = nextY;
    s_preparingRoom = true;
    BuildRoomGeometry();
    s_preparingRoom = false;
    // Keep the result, then put everything back.
    s_nextWallMesh = g_wallMesh;
    s_nextRoomDrawMesh = g_roomDrawMesh;
    memcpy(s_nextRoomSides, s_roomSides, sizeof(s_nextRoomSides));
    memcpy(s_nextRoomVisible, s_roomVisible, sizeof(s_nextRoomVisible));
    s_nextRoomBlocking = s_roomBlocking;
    s_nextRoomViewers = s_roomViewers;
    s_nextRoomReady = true;
    position->x = x;
    position->y = y;
    g_wallMesh = wallMesh;
    g_roomDrawMesh = roomDrawMesh;
    memcpy(s_roomSides, sides, sizeof(sides));
    memcpy(s_roomVisible, visible, sizeof(visible));
    s_roomBlocking = blocking;
    s_roomViewers = viewers;
    s_viewChanged = viewChanged;
    s_viewDirty = viewDirty;
    s_nextRoomBusy = false;
}

// Called by BuildRoomGeometry() once s_roomSides holds the walls around the party. Takes
// the prepared room if it was built from the same walls, blocking kinds and reachable
// neighbours; a prepared room is used at most once either way.
static b32 TakePreparedRoom(void) {
    if (!s_nextRoomReady || s_preparingRoom) {
        return false;
    }
    s_nextRoomReady = false;
    if (n64p_room_cull_check() || memcmp(s_roomSides, s_nextRoomSides, sizeof(s_roomSides)) != 0
        || BlockingWallKinds() != s_nextRoomBlocking || ReachableNeighbours() != s_nextRoomViewers) {
        return false;
    }
    // The current wall mesh becomes the spare for the next step.
    Mesh spare = g_wallMesh;
    g_wallMesh = s_nextWallMesh;
    s_nextWallMesh = spare;
    g_roomDrawMesh = s_nextRoomDrawMesh;
    memcpy(s_roomVisible, s_nextRoomVisible, sizeof(s_roomVisible));
    s_roomBlocking = s_nextRoomBlocking;
    s_roomViewers = s_nextRoomViewers;
    return true;
}
#endif

void BuildRoomGeometry(void) {
    i32 partyX;
    i32 partyY;
    u16 width;
    u16 height;
    UnalignedU16* walls;
    i16 area;
    i32 startX;
    i32 countX;
    i32 offsetX;
    i32 startY;
    i32 countY;
    i32 offsetY;
    i32 mapX;
    i32 mapY;
    i32 wrapX;
    i32 wrapY;
    i32 cellX;
    i32 cellZ;
    u16 cell;
    u16 kind;
    u32 side;
    u32 corner;
    u32 k;
    MapPosition* position;

    s_viewChanged = s_viewDirty = true;
    position = GetMapPosition();
    partyX = position->x;
    partyY = position->y;
    GetMapSize(reinterpret_cast<i16*>(&width), reinterpret_cast<i16*>(&height));
    walls = GetWallMap();
    area = GetCurrentArea();
    if (area != AREA_WRAP_X && area != AREA_WRAP_XY) {
        if (partyX <= ROOM_RADIUS) {
            offsetX = -partyX;
            startX = 0;
            countX = width > partyX + ROOM_RADIUS + 1 ? partyX + ROOM_RADIUS + 1 : width;
        } else {
            startX = partyX - ROOM_RADIUS;
            offsetX = -ROOM_RADIUS;
            countX =
                width - partyX + ROOM_RADIUS < ROOM_SPAN ? width - partyX + ROOM_RADIUS : ROOM_SPAN;
        }
    } else {
        if (partyX <= ROOM_RADIUS) {
            startX = partyX + width - ROOM_RADIUS;
        } else {
            startX = partyX - ROOM_RADIUS;
        }
        countX = ROOM_SPAN;
        offsetX = -ROOM_RADIUS;
    }
    if (area == AREA_WRAP_XY) {
        if (partyY <= ROOM_RADIUS) {
            startY = partyY + height - ROOM_RADIUS;
        } else {
            startY = partyY - ROOM_RADIUS;
        }
        countY = ROOM_SPAN;
        offsetY = ROOM_RADIUS;
    } else if (partyY <= ROOM_RADIUS) {
        startY = 0;
        offsetY = partyY;
        countY = height > partyY + ROOM_RADIUS + 1 ? partyY + ROOM_RADIUS + 1 : height;
    } else {
        startY = partyY - ROOM_RADIUS;
        offsetY = ROOM_RADIUS;
        countY =
            height - partyY + ROOM_RADIUS < ROOM_SPAN ? height - partyY + ROOM_RADIUS : ROOM_SPAN;
    }
    g_wallMesh.indexCount = 0;
    g_wallMesh.vertexCount = 0;
#ifdef GITEN_N64
    // The culling needs every square's walls first (s_roomSides, 0 off the map), so that the
    // walls of the squares it hides need not be built.
    memset(s_roomSides, 0, sizeof(s_roomSides));
    for (mapY = startY, cellZ = offsetY * CELL_SIZE; mapY < startY + countY;
         mapY++, cellZ -= CELL_SIZE) {
        for (mapX = startX, cellX = offsetX * CELL_SIZE; mapX < startX + countX;
             mapX++, cellX += CELL_SIZE) {
            wrapY = mapY >= height ? mapY - height : mapY;
            wrapX = mapX >= width ? mapX - width : mapX;
            s_roomSides[RoomSquare(cellX, cellZ)] = walls[wrapY * width + wrapX];
        }
    }
    if (TakePreparedRoom()) {
        UpdateAreaPalette();
        return;
    }
    b32 skipHidden = FindHiddenSquares();
#endif
    for (mapY = startY, cellZ = offsetY * CELL_SIZE; mapY < startY + countY;
         mapY++, cellZ -= CELL_SIZE) {
        for (mapX = startX, cellX = offsetX * CELL_SIZE; mapX < startX + countX;
             mapX++, cellX += CELL_SIZE) {
            wrapY = mapY;
            if (mapY >= height) {
                wrapY -= height;
            }
            wrapX = mapX;
            if (mapX >= width) {
                wrapX -= width;
            }
            cell = walls[wrapY * width + wrapX];
#ifdef GITEN_N64
            if (skipHidden && !s_roomVisible[RoomSquare(cellX, cellZ)]) {
                continue;
            }
#endif
            for (side = 0; side < 8; side += 2) {
                kind = cell & 0xf;
                if (kind > WALL_KIND_NONE && kind != WALL_KIND_INVISIBLE_BARRIER) {
#ifdef GITEN_N64
                    s_wallQuadSquare[g_wallMesh.vertexCount / 4] = RoomSquare(cellX, cellZ);
#endif
                    for (k = 0; k < 6; k++) {
                        g_wallMesh.indices[g_wallMesh.indexCount++] =
                            g_wallMesh.vertexCount + s_wallQuadIndices[k];
                    }
                    for (corner = 0; corner < 4; corner++, g_wallMesh.vertexCount++) {
                        g_wallMesh.vertices[g_wallMesh.vertexCount].sx =
                            D3DVAL(s_wallCorners[(corner & 1) + side][0] + cellX);
                        g_wallMesh.vertices[g_wallMesh.vertexCount].sz =
                            D3DVAL(s_wallCorners[(corner & 1) + side][1] + cellZ);
                        g_wallMesh.vertices[g_wallMesh.vertexCount].sy =
                            corner < 2 ? WALL_TOP : 0.0f;
                        g_wallMesh.vertices[g_wallMesh.vertexCount].specular = 0;
                        if (kind > WALL_KIND_PLAIN_ATLAS_LAST && kind != WALL_KIND_UNBARRED_DOOR) {
                            if (g_deviceType == D3D_DEVICE_HAL) {
                                g_wallMesh.vertices[g_wallMesh.vertexCount].tu =
                                    s_hardwareAtlasUV[2][corner][0];
                                g_wallMesh.vertices[g_wallMesh.vertexCount].tv =
                                    s_hardwareAtlasUV[2][corner][1];
                            } else {
                                g_wallMesh.vertices[g_wallMesh.vertexCount].tu =
                                    s_softwareAtlasUV[2][corner][0];
                                g_wallMesh.vertices[g_wallMesh.vertexCount].tv =
                                    s_softwareAtlasUV[2][corner][1];
                            }
                        } else if (g_deviceType == D3D_DEVICE_HAL) {
                            g_wallMesh.vertices[g_wallMesh.vertexCount].tu =
                                s_hardwareAtlasUV[3][corner][0];
                            g_wallMesh.vertices[g_wallMesh.vertexCount].tv =
                                s_hardwareAtlasUV[3][corner][1];
                        } else {
                            g_wallMesh.vertices[g_wallMesh.vertexCount].tu =
                                s_softwareAtlasUV[3][corner][0];
                            g_wallMesh.vertices[g_wallMesh.vertexCount].tv =
                                s_softwareAtlasUV[3][corner][1];
                        }
                    }
                }
                cell >>= 4;
            }
        }
    }
#ifdef GITEN_N64
    CullRoomGeometry();
    if (s_preparingRoom) {
        return; // the palette is the party's area's, set when the room is taken
    }
#endif
    UpdateAreaPalette();
}

i32 GetWallCode(i32 x, i32 y, i32 side, i32 width, i32 height) {
    i32 wall;
    u16 cell = GetWallMap()[y * width + x];

    switch (side % 4) {
        case VIEW_NORTH:
            wall = cell & 0xf;
            break;
        case VIEW_EAST:
            wall = (cell >> 4) & 0xf;
            break;
        case VIEW_SOUTH:
            wall = (cell >> 8) & 0xf;
            break;
        case VIEW_WEST:
            wall = cell >> 12;
            break;
    }
    return wall;
}

void RepeatPadMove(BOOL turn) {
    if (g_heldPadButton && g_renderMode == RENDER_MODE_VIEW && !s_screenSaved
        && !g_screenLayers[SCREEN_LAYER_PANEL]->visible) {
        if (turn) {
            switch (g_heldPadButton) {
                case PAD_RELEASED:
                    break;
                case PAD_FORWARD:
                    MoveForwardCommand(true);
                    break;
                case PAD_BACK:
                    TurnAroundCommand(true);
                    break;
                case PAD_LEFT:
                    TurnLeftCommand(true);
                    break;
                case PAD_RIGHT:
                    TurnRightCommand(true);
                    break;
            }
        } else {
            switch (g_heldPadButton) {
                case PAD_RELEASED:
                    break;
                case PAD_FORWARD:
                    MoveForwardCommand(true);
                    break;
                case PAD_BACK:
                    MoveBackCommand(true);
                    break;
                case PAD_LEFT:
                    MoveLeftCommand(true);
                    break;
                case PAD_RIGHT:
                    MoveRightCommand(true);
                    break;
            }
        }
    }
}

i32 ClickMenuBar(u32 x, u32 y) {
    i32 button;

    if (y < MENU_BAR_TOP || y >= MENU_BAR_BOTTOM) {
        return 0;
    }
    for (button = 0; button < MENU_BUTTON_COUNT; button++) {
        if (x >= g_menuButtonX[button] && x < g_menuButtonX[button] + MENU_BUTTON_WIDTH) {
            BlitImage(
                g_screenLayers[SCREEN_LAYER_MENU_BAR]->surface,
                g_menuButtonImages[button].pressed,
                g_menuButtonX[button],
                MENU_BAR_TOP
            );
            if (button >= 0 && button < MENU_BUTTON_AUTOMAP) {
                if (g_renderMode == RENDER_MODE_PANEL
                    && button + MENU_LAYER_OFFSET == SCREEN_LAYER_NAVIGATION) {
                    g_screenLayers[SCREEN_LAYER_NAVIGATION]->visible = false;
                } else {
                    g_screenLayers[button + MENU_LAYER_OFFSET]->visible =
                        !g_screenLayers[button + MENU_LAYER_OFFSET]->visible;
                }
                return button + MENU_LAYER_OFFSET;
            }
            if (button == MENU_BUTTON_AUTOMAP) {
                OpenAutomap();
                BlitImage(
                    g_screenLayers[SCREEN_LAYER_MENU_BAR]->surface,
                    IDB_BITMAP297,
                    g_menuButtonX[MENU_BUTTON_AUTOMAP],
                    MENU_BAR_TOP
                );
                g_screenLayers[SCREEN_LAYER_MENU_BAR]->visible = false;
            } else if (button == MENU_BUTTON_FIELD_MENU) {
                OpenFieldMenu();
                BlitImage(
                    g_screenLayers[SCREEN_LAYER_MENU_BAR]->surface,
                    IDB_BITMAP70,
                    g_menuButtonX[MENU_BUTTON_FIELD_MENU],
                    MENU_BAR_TOP
                );
                g_screenLayers[SCREEN_LAYER_MENU_BAR]->visible = false;
            }
            return button + MENU_LAYER_OFFSET;
        }
    }
    return 0;
}

void RestoreTextures(void) {
    Texture* texture;
    int i;
    int j;

    RestoreTexture(&g_textBoxTexture);
    RestoreTexture(&g_roomTexture);
    texture = g_enemyTextures[0];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            RestoreTexture(texture);
            texture++;
        }
    }
    texture = g_objectTextures;
    for (i = 0; i < 6; i++) {
        RestoreTexture(texture);
        texture++;
    }
    RestoreTexture(&g_npcTexture);
    RestoreTexture(&g_stairsUpTexture);
    RestoreTexture(&g_stairsDownTexture);
    RestoreTexture(&g_darkWallTexture);
}

b32 MoveForwardCommand(i16 nextPhase) {
    b32 moved = false;
    GZ_ENUM_LOCAL(PartyStepResult, i16) step = StepParty(MOVE_FORWARD);

    if (step) {
        UpdateAreaPalette();
        UpdateViewPalette();
        if (nextPhase) {
            NextGamePhase();
        }
        g_viewDirection = GetMapPosition()->direction;
        g_moveState = step == STEP_WALK ? MOVE_STATE_STEP : MOVE_STATE_DOOR_AHEAD;
        moved = true;
        PressPadButton(PAD_FORWARD, true);
    }
    return moved;
}

b32 TurnAroundCommand(i16 nextPhase) {
    b32 moved = false;

    if (FindObjectAtParty() < 0) {
        if (nextPhase) {
            NextGamePhase();
        }
        g_viewDirection = GetMapPosition()->direction;
        moved = true;
        g_moveState = MOVE_STATE_TURN_AROUND;
        PressPadButton(PAD_BACK, true);
    }
    return moved;
}

b32 MoveBackCommand(i16 nextPhase) {
    b32 moved = false;
    GZ_ENUM_LOCAL(PartyStepResult, i16) step = StepParty(MOVE_BACK);

    if (step) {
        UpdateAreaPalette();
        UpdateViewPalette();
        if (nextPhase) {
            NextGamePhase();
        }
        g_viewDirection = GetMapPosition()->direction;
        g_moveState = step == STEP_WALK ? MOVE_STATE_BACK : MOVE_STATE_DOOR_BACK;
        moved = true;
        PressPadButton(PAD_BACK, true);
    }
    return moved;
}

b32 TurnLeftCommand(i16 nextPhase) {
    b32 moved = false;

    if (FindObjectAtParty() < 0) {
        if (nextPhase) {
            NextGamePhase();
        }
        g_viewDirection = GetMapPosition()->direction;
        moved = true;
        g_moveState = MOVE_STATE_TURN_LEFT;
        PressPadButton(PAD_LEFT, true);
    }
    return moved;
}

b32 MoveLeftCommand(i16 nextPhase) {
    b32 moved = false;
    GZ_ENUM_LOCAL(PartyStepResult, i16) step = StepParty(MOVE_LEFT);

    if (step) {
        UpdateAreaPalette();
        UpdateViewPalette();
        if (nextPhase) {
            NextGamePhase();
        }
        g_viewDirection = GetMapPosition()->direction;
        g_moveState = step == STEP_WALK ? MOVE_STATE_LEFT : MOVE_STATE_DOOR_LEFT;
        moved = true;
        PressPadButton(PAD_LEFT, true);
    }
    return moved;
}

b32 TurnRightCommand(i16 nextPhase) {
    b32 moved = false;

    if (FindObjectAtParty() < 0) {
        if (nextPhase) {
            NextGamePhase();
        }
        g_viewDirection = GetMapPosition()->direction;
        moved = true;
        g_moveState = MOVE_STATE_TURN_RIGHT;
        PressPadButton(PAD_RIGHT, true);
    }
    return moved;
}

b32 MoveRightCommand(i16 nextPhase) {
    b32 moved = false;
    GZ_ENUM_LOCAL(PartyStepResult, i16) step = StepParty(MOVE_RIGHT);

    if (step) {
        UpdateAreaPalette();
        UpdateViewPalette();
        if (nextPhase) {
            NextGamePhase();
        }
        g_viewDirection = GetMapPosition()->direction;
        g_moveState = step == STEP_WALK ? MOVE_STATE_RIGHT : MOVE_STATE_DOOR_RIGHT;
        moved = true;
        PressPadButton(PAD_RIGHT, true);
    }
    return moved;
}

b32 RunJoystickMove(void) {
    BOOL moved;

    if (!s_screenSaved) {
        if (s_joystickBits & JOY_UP) {
            moved = MoveForwardCommand(true);
        } else if (s_joystickBits & JOY_DOWN) {
            if (s_joystickBits & JOY_SIDESTEP) {
                moved = MoveBackCommand(true);
            } else {
                moved = TurnAroundCommand(true);
            }
        } else if (s_joystickBits & JOY_LEFT) {
            if (s_joystickBits & JOY_SIDESTEP) {
                moved = MoveLeftCommand(true);
            } else {
                moved = TurnLeftCommand(true);
            }
        } else if (s_joystickBits & JOY_RIGHT) {
            if (s_joystickBits & JOY_SIDESTEP) {
                moved = MoveRightCommand(true);
            } else {
                moved = TurnRightCommand(true);
            }
        } else {
            return false;
        }
        if (moved) {
            return true;
        }
    }
    return false;
}

i32 s_heldPanelRelease = SCREEN_LAYER_NONE;

b32 s_pressedOutsidePick;

b32 ClockTickedThisPass(void) {
    return g_clock.frames == g_clock.framesPerTick;
}

b32 CanHoldBattleInput(void) {
    return GetFieldBattleActive() && GetPickMode() == 0 && g_renderMode == RENDER_MODE_VIEW
           && !g_screenLayers[SCREEN_LAYER_PANEL]->visible;
}

static b32 CanPressPartyPanel(void) {
    i32 i;

    if (g_screenLayers[SCREEN_LAYER_PANEL]->visible) {
        return false;
    }
    for (i = 0; i < TEXT_PLANE_COUNT; i++) {
        if (GetTextPlane(i)->visible) {
            return false;
        }
    }
    return true;
}

void ApplyHeldPanelRelease(void) {
    GZ_ENUM_LOCAL(ScreenLayerSlot, i32) slot = s_heldPanelRelease;

    if (slot == SCREEN_LAYER_NONE) {
        return;
    }
    if (!CanHoldBattleInput() || !CanPressPartyPanel()) {
        s_heldPanelRelease = SCREEN_LAYER_NONE;
        return;
    }
    if (!ClockTickedThisPass()) {
        return;
    }
    s_heldPanelRelease = SCREEN_LAYER_NONE;
    ReleasePartyPanel(slot, false);
}

void ReleasePartyPanelOnTick(GZ_ENUM_PARAM(ScreenLayerSlot, i32) slot, b32 dragged) {
    if (dragged || !GetFieldBattleActive() || g_renderMode != RENDER_MODE_VIEW) {
        ReleasePartyPanel(slot, dragged);
        return;
    }
    if (s_pressedOutsidePick && GetPickMode() == 0) {
        s_heldPanelRelease = slot;
        ApplyHeldPanelRelease();
    }
}

Picture g_titleMenuPicture;

Picture g_iconStagingPicture;

Picture g_cursorPicture;

Picture g_busyCursorPicture;

Picture g_enemyPictures[ENEMY_PICTURE_COUNT];

Picture g_fightBannerPicture;

Picture g_statusPortraitPicture;

Picture g_centerFieldMessagePicture;

Picture g_leftFieldMessagePicture;

Picture g_rightFieldMessagePicture;

Picture g_effectFramePicture;

Picture g_backdropPicture;

Texture g_npcTexture;

Texture g_stairsDownTexture;

Texture g_darkWallTexture;

Texture g_stairsUpTexture;

Texture g_textBoxTexture;

b32 LoadGraphics(void) {
    i32 i;
    i32 layer;
    b32 failed;

#ifdef GITEN_N64
    // Only at boot. The N64 build also runs LoadGraphics to restart at the title (winmain.cpp
    // RestartToTitle, D69), and the game's modules keep handles across that (the script cache,
    // fieldmain.c's object event states, ...): clearing the table gave those handles out again
    // while their owners still used them, and the game stopped soon after a restart (D90).
    static bool s_handleTableReady = false;
    if (!s_handleTableReady) {
        ClearHandleTable();
        s_handleTableReady = true;
    }
#else
    ClearHandleTable();
#endif
    CreatePicture(&g_scenePicture, 640, 480, 640, 480, true);
    if (StartGame()) {
        return false;
    }
    if (!CreateGlyphSurface()) {
        return false;
    }
    BuildRoomMesh(&g_roomMesh, ROOM_SPAN, ROOM_SPAN);
    AllocWallMesh(&g_wallMesh);
    BuildQuadMesh(&g_doorMesh);
    CreatePicture(&g_viewCachePicture, 640, 328, 640, 328, true);
    CreatePicture(&g_targetPicture, MARK_SIZE, MARK_SIZE, MARK_SIZE, MARK_SIZE, false);
    LoadPictureFile(&g_targetPicture, "w\\target.bmp");
    CreatePicture(&g_fightBannerPicture, 224, 48, 224, 48, false);
    LoadPictureFile(&g_fightBannerPicture, "w\\fight.bmp");
    CreatePicture(&g_titleMenuPicture, 128, 56, 128, 56, false);
    CreatePicture(&g_statusPortraitPicture, 256, 256, 256, 256, false);
    CreatePicture(&g_commandBarPicture, 608, 24, 608, 24, false);
#ifdef GITEN_N64
    // Shown in battles and menus only, and cleared when hidden: no memory while walking (D95).
    PlatformFreeOnClear(g_commandBarPicture.surface);
#endif
    CreatePicture(&g_statusPicture, 640, 440, 640, 440, false);
    CreatePicture(&g_leftFieldMessagePicture, 176, 16, 176, 16, false);
    CreatePicture(&g_centerFieldMessagePicture, 176, 16, 176, 16, false);
    CreatePicture(&g_rightFieldMessagePicture, 176, 16, 176, 16, false);
    CreatePicture(&g_iconStagingPicture, 24, 16, 24, 16, false);
    CreatePicture(&g_backdropPicture, 640, 480, 640, 480, true);
    CreatePicture(&g_effectFramePicture, 640, 328, 640, 328, false);
    CreatePicture(&g_whitePicture, 640, 328, 640, 328, false);
    LoadPictureFile(&g_whitePicture, "w\\white.bmp");
    CreatePicture(&g_mapMarkerPicture, 6, 6, 6, 6, false);
    DrawResourceBitmap(g_mapMarkerPicture.surface, MARKER_BITMAP_FIRST);
    g_markerColors[0].color = ReadSurfaceWord(g_mapMarkerPicture.surface, 0, 0, 6);
    DrawResourceBitmap(g_mapMarkerPicture.surface, MARKER_BITMAP_FIRST + 1);
    g_markerColors[2].color = ReadSurfaceWord(g_mapMarkerPicture.surface, 0, 0, 6);
    DrawResourceBitmap(g_mapMarkerPicture.surface, MARKER_BITMAP_FIRST + 2);
    g_markerColors[3].color = ReadSurfaceWord(g_mapMarkerPicture.surface, 0, 0, 6);
    DrawResourceBitmap(g_mapMarkerPicture.surface, MARKER_BITMAP_FIRST + 3);
    g_markerColors[1].color = ReadSurfaceWord(g_mapMarkerPicture.surface, 0, 0, 6);
    DrawResourceBitmap(g_mapMarkerPicture.surface, MARKER_BITMAP_PARTY);
    CreatePicture(&g_cursorPicture, 32, 32, 32, 32, false);
    BlitImage(g_cursorPicture.surface, CURSOR_IMAGE, 0, 0);
    CreatePicture(&g_busyCursorPicture, 32, 32, 32, 32, false);
    BlitImage(g_busyCursorPicture.surface, BUSY_CURSOR_IMAGE, 0, 0);
    CreatePicture(&g_spritePicture, 640, 400, 640, 400, false);
    for (i = 0; i < ENEMY_PICTURE_COUNT; i++) {
        CreatePicture(&g_enemyPictures[i], 512, 256, 512, 256, false);
    }
    LoadTexture(&g_textBoxTexture, "w\\txrtbox.bmp", true);
    LoadTexture(&g_stairsUpTexture, "w\\up.bmp", true);
    LoadTexture(&g_stairsDownTexture, "w\\dn.bmp", true);
    LoadTexture(&g_darkWallTexture, "w\\darkwall.bmp", true);
    LoadTexture(&g_npcTexture, "w\\npc.bmp", true);
    ResetRenderMode();
    failed = false;
    for (layer = 0; layer < SCREEN_LAYER_COUNT; layer++) {
        failed |= CreateScreenLayer(static_cast<GZ_ENUM_PARAM(ScreenLayerSlot, i32)>(layer));
    }
    if (failed) {
        return false;
    }
    DrawLayerText(
        3,
        24,
        8,
        "\201^28" /* ／28 */,
        TEXT_ATTR_OPAQUE | TEXT_ATTR_FLAG1
            | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_BLACK, TEXT_COLOR_BLACK)
    );
    return true;
}
