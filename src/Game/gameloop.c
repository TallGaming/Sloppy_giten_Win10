#include <rva.h>
#ifdef GITEN_N64
#include <Mem/Handle.h> /* StartGame's handle record, D92 */
#endif

#include <Game/AreaMap.h>
#include <Game/Attack.h>
#include <Game/AutomapData.h>
#include <Game/BagItems.h>
#include <Game/Clock.h>
#include <Game/DemonTable.h>
#include <Game/DropTable.h>
#include <Game/Familiarity.h>
#include <Game/FieldMain.h>
#include <Game/FieldObject.h>
#include <Game/FieldScreen.h>
#include <Game/FieldSupport.h>
#include <Game/GameLoop.h>
#include <Game/Growth.h>
#include <Game/ItemRecord.h>
#include <Game/Party.h>
#include <Game/PlayTime.h>
#include <Game/Skill.h>
#include <Game/StateStack.h>
#include <Game/WorldMap.h>
#include <Gfx/Motion.h>
#include <Gfx/Shot.h>
#include <Gfx/Vram.h>
#include <Input/Mouse.h>
#include <Script/EventFlags.h>
#include <Script/ScriptVars.h>
#ifdef GITEN_N64
#include <Script/Script.h> // ReleaseEndedRunContexts (D84)
#endif
#include <Sound/Sound.h>
#include <Text/Font.h>
#include <Text/TextWindow.h>
#include <Ui/Message.h>

#include <string.h>

i32 g_scriptVars[256];

i16 g_cellX = 0;

i16 g_cellY = 0;

u8 g_cellCode = CELL_NONE;

u8 g_cellDestDirection = 0;

i16 g_cellDestX = 0;

i16 g_cellDestY = 0;

i16 g_cellDestLevel = 0;

i16 g_cellDestArea = 0;

i16 g_featureMask;

static i16 s_legacyListCount = 0;

i16 g_quitRequest = 0;

static i16 s_longFrame = 0;

static i16 s_quitArea = -1;
static i16 s_quitLevel = -1;
static i16 s_quitX = -1;
static i16 s_quitY = -1;
static i16 s_quitDirection = -1;

i16 g_infoPlane;

b16 InitGameData(void) {
    ClearScriptVars();
    ResetSceneInput();
    PlayMusic(5, true);
    ResetSubscreen();
    ResetTextPlanes();
    g_infoPlane = CreateTextPlane(0, 0x4001);
    LoadMask();
    LoadEffectTables();
    PreloadScriptFiles();
    LoadSkillFiles();
    LoadItemFiles();
    LoadEquipTable();
    ClearBag();
    LoadGunDistributionTable();
    LoadMoonTable();
    LoadDemonTables();
    LoadLearnableSkillTables();
    g_featureMask = 0xc000;
    InitFieldObjects();
    ClearAnalyzed();
    LoadFieldMessages();
    LoadEncounterWeights();
    LoadFieldEventTable();
    InitClock();
    ResetEventFlags();
    ClearDropSlots();
    return false;
}

void ClearScriptVars(void) {
    memset(g_scriptVars, 0, sizeof(g_scriptVars));
}

void ResetGameSession(void) {
    ClearGameStateStack();
    ResetFieldCursors();
    InitFieldPanels();
    InitAutomap();
    InitNewGame();
}

i16 SetLongFrame(i16 longFrame) {
    i16 old = s_longFrame;
    s_longFrame = longFrame;
    return old;
}

b16 TickGameTasks(void) {
    TickMessageWindow();
    RunMessageHook();
    TickCounter();
    return false;
}

#ifdef GITEN_N64
/* The handles StartGame allocated (the game's data tables, loaded once at boot on Windows),
 * each with its block, so the N64 build can free them before it restarts at the title
 * (winmain.cpp RestartToTitle, D69): StartGame then loads them all again, and without this
 * each restart left about 17 handles and 83 KB behind (ISSUES.md I-020, D92). */
#define START_HANDLES_MAX 96
static i16 s_startHandles[START_HANDLES_MAX];
static void* s_startBlocks[START_HANDLES_MAX];
static i16 s_startHandleCount;

/* Frees the handles the last StartGame allocated that still hold the block they got then (a
 * handle freed and given out again since belongs to someone else and is left alone). */
void ReleaseStartHandles(void) {
    i16 i;
    for (i = 0; i < s_startHandleCount; i++) {
        i16 handle = s_startHandles[i];
        if (IsHandleUsed(handle) && HandlePtr(handle) == s_startBlocks[i]) {
            FreeHandle(handle);
        }
    }
    s_startHandleCount = 0;
}
#endif

b16 StartGame(void) {
#ifdef GITEN_N64
    /* Notes which handles are in use before, to record the ones StartGame adds. */
    u8 usedBefore[HANDLE_COUNT];
    i16 handle;
    for (handle = 0; handle < HANDLE_COUNT; handle++) {
        usedBefore[handle] = IsHandleUsed(handle) != 0;
    }
#endif
    InitGameData();
    ResetGameSession();
#ifdef GITEN_N64
    s_startHandleCount = 0;
    for (handle = HANDLE_FIRST; handle < HANDLE_COUNT; handle++) {
        if (!usedBefore[handle] && IsHandleUsed(handle) && s_startHandleCount < START_HANDLES_MAX) {
            s_startHandles[s_startHandleCount] = handle;
            s_startBlocks[s_startHandleCount] = HandlePtr(handle);
            s_startHandleCount++;
        }
    }
#endif
    g_mouseLeftClick = MOUSE_CLICK_NONE;
    g_mouseRightClick = MOUSE_CLICK_NONE;
    SetGameState(GAME_STATE_PICTURE_TRANSITION);
    return false;
}

i16 StepGame(void) {
    i16 state;
#ifdef GITEN_N64
    // The top of the game's step: no script is running, so the message contexts RunScript
    // never freed can go (DECISIONS.md D84).
    ReleaseEndedRunContexts();
#endif
    LatchMouseClicks();
    g_tickElapsed = TickGameClock(0);
    state = DispatchGameState();
    if (state == -1) {
        g_quitRequest = -1;
    }
    TickGameTasks();
    state |= s_longFrame;
    s_longFrame = 0;
    g_mouseLeftClick = MOUSE_CLICK_NONE;
    g_mouseRightClick = MOUSE_CLICK_NONE;
    AdvancePlayTime(state ? 31 : 24);
    if (g_party.field.pos.area == s_quitArea && g_party.field.pos.level == s_quitLevel
        && g_party.field.pos.x == s_quitX && g_party.field.pos.y == s_quitY
        && g_party.field.pos.direction == s_quitDirection) {
        g_quitRequest = -1;
    }
    return g_quitRequest;
}
