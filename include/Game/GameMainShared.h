#ifndef INCLUDE_GAME_GAMEMAINSHARED_H
#define INCLUDE_GAME_GAMEMAINSHARED_H

// Declarations shared by the game logic and its Windows backend.

#define SetDistanceLight(light, distance)                                                          \
    do {                                                                                           \
        if ((distance) < 640.0) {                                                                  \
            (light) = 1.0f;                                                                        \
        } else {                                                                                   \
            (light) = (320.0 - (distance) * 1.0 / 6.0) / ((distance) - 323.2);                     \
        }                                                                                          \
    } while (0)

#define SetScreenFadeAlpha(value)                                                                  \
    do {                                                                                           \
        const D3DCOLOR color = g_fadeColor;                                                        \
        s_fadeAlpha = (value);                                                                     \
        g_fadeColor = RGBA_SETALPHA(color, (value));                                               \
    } while (0)

#define STEP_SLIDE 40.0f

#define CELL_UNITS 320.0f

#define TURN_STEPS 30

#define TURN_SPEED 3.0f

#define TURN_END 30.0f

#define CAMERA_DISTANCE 160.0f

#define SHADE_NEAR 1120.0

#ifdef GITEN_N64
/* The N64 build reads the drawing interval from a variable, so tests can change it
 * (n64/src/emu_system.cpp). */
extern volatile int g_frameInterval;
#define FRAME_INTERVAL g_frameInterval
/* The drawing interval while the party turns (n64/src/emu_system.cpp, DECISIONS.md D55, D59). */
extern volatile int g_turnInterval;
/* How late the tick clock may run before a due picture is put off, and the most ticks
 * between pictures (n64/src/emu_system.cpp, DECISIONS.md D48). */
extern volatile int g_drawLateLimit;
extern volatile int g_drawMaxTicks;
#else
#define FRAME_INTERVAL 50
#endif

#define REFRESH_RATE 60

#define FRAME_PERIOD ((1000 + REFRESH_RATE - 1) / REFRESH_RATE)

#define FRAME_MAX_LAG 100

#define INPUT_DELAY_FRAMES 60

#define MENU_BAR_HIDE_Y 32

#define JOY_DIRECTIONS (JOY_UP | JOY_DOWN | JOY_LEFT | JOY_RIGHT)

extern i32 g_selectedHotspot;
extern MenuButtonImages g_menuButtonImages[MENU_BUTTON_COUNT];
extern u16 g_compassImages[4];
extern u32 g_menuButtonX[MENU_BUTTON_COUNT];
extern b32 s_busyCursor;
extern Texture g_roomTexture;
extern Texture g_enemyTextures[2][ENEMY_TEXTURE_FRAMES];
extern Picture g_scenePicture;
extern ScreenLayer* g_screenLayers[SCREEN_LAYER_COUNT];
extern D3DVECTOR g_cameraFrom;
extern D3DVECTOR g_cameraAt;
extern D3DMATRIX g_viewMatrix;
extern i32 g_viewDirection;
extern b32 g_fixedLighting;
extern b32 s_layerDragging;
extern i16 g_renderMode;
extern b32 s_immediateInput;
extern i32 g_heldPadButton;
extern Picture g_spritePicture;
extern b32 s_cursorArmed;
extern b32 s_screenSaved;
i16 GetFrameCount(void);
#ifdef GITEN_N64
void ResetFrameCount(void); // winmain.cpp RestartToTitle (D96)
#endif
extern b32 s_viewDirty;
extern b32 g_boxOpening;
extern b32 s_screenCovered;
extern b16 s_pendingNonNavigationRightClick;
extern i16 g_fadeMode;
extern D3DVALUE g_billboardX;
extern D3DVALUE g_billboardZ;
extern D3DCOLOR g_fadeColor;
extern i32 g_hotspotCellX;
extern i32 g_hotspotCellY;
extern u32 g_turnStep;
extern u32 g_moveState;
extern TreasureBox* g_openingBox;
extern BOOL s_viewChanged;
extern i32 g_hotspotObject;
void StepScreenFade(void);
void PumpMessages(void);
extern u32 s_joystickBits;
void PollJoystick(void);
extern b32 s_directXReady;
void ReleaseGraphics(void);
b32 InitDirectX(void);
b32 SlideForward(D3DVALUE* progress);
b32 SlideBack(D3DVALUE* progress);
b32 SlideLeft(D3DVALUE* progress);
b32 SlideRight(D3DVALUE* progress);
b32 TurnLeftStep(D3DVALUE* progress);
b32 TurnRightStep(D3DVALUE* progress);
b32 TurnAroundStep(D3DVALUE* progress);
b32 NoMoveStep(D3DVALUE* progress);
void PressPadButton(GZ_ENUM_PARAM(NavPadButton, i32) button, BOOL pressed);
void ShadeMesh(Mesh* mesh);
extern Picture g_targetPicture;
i32 DrawSprites(void);
void DrawSceneSprites(void);
void BlitScreenLayers(i32 first, i32 last, u32 flags);
i32 BlitTextPlanes(i32 first, i32 last, u32 skip);
extern Picture g_viewCachePicture;
extern Mesh g_roomMesh;
#ifdef GITEN_N64
extern Mesh g_roomDrawMesh; /* the floor and ceiling squares culling keeps */
void PrepareNextRoom(void); /* builds the next square's room during a step (gamemain.cpp) */
#endif
extern Picture g_whitePicture;
void RenderEventMode(BOOL draw);
void RenderSceneMode(BOOL draw);
void RenderPictureMode(BOOL draw);
extern Picture g_mapMarkerPicture;
void RenderBlankMode(BOOL draw);
void RenderStatusMode(BOOL draw);
void RenderLayersMode(BOOL draw);
void RenderNothing(BOOL draw);
void RenderFrame(void);
void ResetCamera(void);
extern Mesh g_wallMesh;
extern Mesh g_doorMesh;
void RepeatPadMove(BOOL turn);
i32 ClickMenuBar(u32 x, u32 y);
void RestoreTextures(void);
GZ_ENUM_RETURN(MouseButtonBits, u8) PollInput(void);
b32 RunJoystickMove(void);
extern i32 s_heldPanelRelease;
extern b32 s_pressedOutsidePick;
b32 ClockTickedThisPass(void);
b32 CanHoldBattleInput(void);
void ApplyHeldPanelRelease(void);
void ReleasePartyPanelOnTick(GZ_ENUM_PARAM(ScreenLayerSlot, i32) slot, b32 dragged);
extern Picture g_cursorPicture;
extern Picture g_busyCursorPicture;
extern Picture g_enemyPictures[ENEMY_PICTURE_COUNT];
extern Picture g_fightBannerPicture;
extern Picture g_backdropPicture;
extern Texture g_stairsDownTexture;
extern Texture g_darkWallTexture;
extern Texture g_stairsUpTexture;
extern Texture g_textBoxTexture;
b32 LoadGraphics(void);

#endif // INCLUDE_GAME_GAMEMAINSHARED_H
