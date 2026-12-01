#include <rva.h>
#include <Platform/ByteOrder.h>

#include <File/DataFile.h>
#include <File/DataFileKind.h>
#include <Game/FieldSight.h>
#include <Game/PlayTime.h>
#include <Game/ScreenEffect.h>
#include <Game/WaitLoop.h>
#include <Gfx/Background.h>
#include <Gfx/EffectDraw.h>
#include <Gfx/Motion.h>
#include <Gfx/Shot.h>
#include <Gfx/Vram.h>
#include <Gfx/VramAccess.h>
#include <Input/Mouse.h>
#include <Input/MouseClickState.h>
#include <Math/Vec3.h>
#include <Mem/Alloc.h>
#include <Sound/Sound.h>
#include <Util/Range.h>

#include <stddef.h>

static i16 s_sceneInputFirst = 0;

static i16 s_sceneInputSecond = 0;

static i16 s_sceneFlags = 0;

static i16 s_displayPage = 0;

static i16 s_sceneInputPending = 0;

MotionFile g_motionFile = {0};

static i32 s_legacyEffectStateValue = 0;

static EffectSlot s_effectSlots[EFFECT_SLOTS] = {0};

MotionTable g_loadedMotionTable = {0};

static i32 s_legacyImageSetStateValue = 0;

static EffectImageSet s_imageSets[EFFECT_IMAGE_SETS] = {0};

static EffectPalette s_paletteData[64] = {0};

static i16 s_currentImageSet = 0;

static b16 s_effectSkipping = false;

static i16 s_paletteRefs = 0;

static i16 s_motionDelay = 0;

static i16 s_motionCountdown = 0;

static i16 s_effectDelay = 0;

static EffectPalette* s_palettes = NULL;

static u8* s_effectScriptBase = NULL;

static MotionPath* s_motionPath = NULL;

static EffectCommand* s_effectScript = NULL;

static MotionTable* s_motionTable = NULL;

static u16 s_motionStep = 0;

static i16 s_currentEffect = EFFECT_ID_NONE;

static i16 s_motionScale = 1;

void SetSceneFlags(i32 bits) {
    s_sceneFlags |= bits;
}

void ResetSceneInput(void) {
    ResetPlayTime();
    InitCheckerPatterns();
    g_mouseLeftClick = MOUSE_CLICK_NONE;
    g_mouseRightClick = MOUSE_CLICK_NONE;
    s_sceneInputPending = 0;
    s_sceneInputFirst = 0;
    s_sceneInputSecond = 0;
    SetSceneFlags(0);
}

void SkipLegacySceneInputHook(void) {}

#ifdef GITEN_N64
#include <Platform/PlatformApi.h>
#endif

b16 PollIdle(i16 mode, i16 frames) {
#ifdef GITEN_N64
    // Scripts in "hold" mode wait for input in a loop of their own (OpWaitMessage in
    // scriptvars.c: PollIdle, then StepWaitState), for example the message when a party
    // member's condition makes them act on their own in battle. With PollIdle empty that loop
    // never read input or drew a frame, so the game hung (seen in the fifth battle in a row).
    // One frame of the game's own nested-loop helper reads input and draws, as the other
    // nested waits do (WaitFrames, RunFrame in gamemain.cpp).
    //
    // Reference: the retail Windows function is empty (the decomp matches it), because the
    // Windows message pump fed input between calls. The PC-98 original's equivalent waits one
    // vertical blank, WaitTicks_83D8(1, 0x18) in iodrv/VSYNC.C, while its interrupt handler
    // (IrqHandler_53D8) latches the mouse buttons and pointer and flips display pages. One
    // RunFrame here is the same in effect: one tick, input latched, the screen drawn.
    // `mode` and `frames` are unused, as in both originals' callers on this path.
    RunFrame();
#endif
    return false;
}

i16 GetSceneFlags(void) {
    return s_sceneFlags;
}

void RequestPaletteRefresh(void) {}

void WaitPaletteRefresh(void) {}

void SkipLegacyPaletteRefresh(void) {}

void SkipLegacyPaletteWait(void) {}

void SkipLegacyMotionReset(void) {}

void LoadMotionTable(FILE* file) {
    u16 index;
    s_motionTable = &g_loadedMotionTable;
    ReadRawBlock(file, &g_motionFile);
    FixLe16Table(g_motionFile.table);
    s_motionTable->count = g_motionFile.table.count;
    for (index = 0; index < g_motionFile.table.count; ++index) {
        void* path = g_motionFile.bytes + g_motionFile.table.offsets[index];
        s_motionTable->paths[index] = path;
#ifdef GITEN_N64
        // Each path is { u16 count; i16 x, y per step } in little-endian order (ISSUES I-004).
        // Two indices could name the same path, which must be converted only once.
        {
            u16 earlier;
            for (earlier = 0; earlier < index; ++earlier) {
                if (g_motionFile.table.offsets[earlier] == g_motionFile.table.offsets[index]) {
                    break;
                }
            }
            if (earlier == index) {
                u8* bytes = (u8*)path;
                SwapLe16Array(bytes, 1 + 2 * (bytes[0] | (bytes[1] << 8)));
            }
        }
#endif
    }
}

#ifdef GITEN_N64
// The effect script stream (ISSUES I-004) stays as on disc: its commands differ in length
// (2-byte parameter, 3-byte jump, frames of 2 + 6 * count bytes), so it cannot be converted
// as one array at load, and a command may start at an odd address. Its halfwords are read
// here byte by byte, little-endian.
static __inline u16 EffectLe16(const void* at) {
    const u8* bytes = (const u8*)at;
    return (u16)(bytes[0] | (bytes[1] << 8));
}

// A sprite's image code: frame in the low 14 bits, then vertical and horizontal mirroring.
static __inline EffectImageCode EffectSpriteImage(const EffectSprite* sprite) {
    u16 value = EffectLe16(&sprite->image);
    EffectImageCode code;
    code.frame = value & 0x3fff;
    code.mirrorVertical = (value >> 14) & 1;
    code.mirrorHorizontal = value >> 15;
    return code;
}
#define EffectSpriteX(sprite) ((i16)EffectLe16(&(sprite)->x))
#define EffectSpriteY(sprite) ((i16)EffectLe16(&(sprite)->y))
#define EffectJumpOffset(command) EffectLe16((const u8*)(command) + 1)
#else
#define EffectSpriteImage(sprite) ((sprite)->image)
#define EffectSpriteX(sprite) ((sprite)->x)
#define EffectSpriteY(sprite) ((sprite)->y)
#define EffectJumpOffset(command) ((command)->jump.offset)
#endif

void StartMotion(i16 index, i16 delay, i16 scale) {
    s_motionPath = s_motionTable->paths[index];
    s_motionScale = scale;
    s_motionStep = 0;
    s_motionDelay = delay;
    s_motionCountdown = delay;
}

static __inline void AdvanceMotionStep(void) {
    if (++s_motionStep >= s_motionPath->count) {
        s_motionStep = 0;
    }
}

b16 StepMotion(i16 immediate) {
    if (s_motionDelay == 0 && immediate == 0) {
        AdvanceMotionStep();
        return true;
    }
    if (--s_motionCountdown <= 0) {
        s_motionCountdown = s_motionDelay;
        AdvanceMotionStep();
        return true;
    }
    return false;
}

void MotionPoint(i16 x, i16 y, Vec3* out) {
    ShotRelativePoint(x, y, 731, out);
    out->x += GetMotionPathStep(s_motionPath, s_motionStep)->x * s_motionScale / 16384;
    out->y += GetMotionPathStep(s_motionPath, s_motionStep)->y * s_motionScale / 16384;
}

i32 ClampEffectCount(i16 count) {
    if (count > 32) {
        return 32;
    }
    return count;
}

static __inline EffectSprite* GetEffectFrameEnd(EffectCommand* command) {
    return &command->frame.sprites[command->frame.count];
}

void StartEffectScript(u8* base, u16 offset) {
    void* command;
    s_effectScriptBase = base;
    command = OffsetBy(base, offset);
    s_effectScript = command;
    s_effectDelay = 0;
}

EffectCommand* StepEffectScript(void) {
    GZ_ENUM_LOCAL(EffectCommandResult, i16) result;
    i16 count;
    i16 i;
    void* next;
    StepMotion(--s_effectDelay);
    if (s_effectDelay > 0) {
        return s_effectScript;
    }
    while ((result = ExecuteEffectCommand()) < EFFECT_COMMAND_FRAME) {
        if (result == EFFECT_COMMAND_END) {
            return s_effectScript;
        }
    }
    s_effectDelay = s_effectScript->frame.delay;
    count = ClampEffectCount(s_effectScript->frame.count);
    ClearEffectLayer(0);
    for (i = 0; i < count; i++) {
        DrawProjectedEffectSprite(
            EffectSpriteImage(&s_effectScript->frame.sprites[i]),
            EffectSpriteX(&s_effectScript->frame.sprites[i]),
            EffectSpriteY(&s_effectScript->frame.sprites[i])
        );
    }
    next = GetEffectFrameEnd(s_effectScript);
    s_effectScript = next;
    return s_effectScript;
}

GZ_ENUM_RETURN(EffectCommandResult, i16) ExecuteEffectCommand(void) {
    void* next;
    switch (s_effectScript->opcode) {
        case EFFECT_JUMP:
            if (!EffectJumpOffset(s_effectScript)) {
                s_effectScript = NULL;
                return EFFECT_COMMAND_END;
            }
            next = OffsetBy(s_effectScriptBase, EffectJumpOffset(s_effectScript));
            s_effectScript = next;
            return EFFECT_COMMAND_ADVANCE;
        case EFFECT_PALETTE:
            SetEffectPalette(s_effectScript->parameter.value);
            break;
        case EFFECT_SOUND:
            PlaySoundEffect(MapEffectSoundId(s_effectScript->parameter.value));
            break;
        default:
            return EFFECT_COMMAND_FRAME;
    }
    next = &s_effectScript->parameter + 1;
    s_effectScript = next;
    return EFFECT_COMMAND_ADVANCE;
}

void StopEffectScript(void) {
    s_effectScript = NULL;
}

EffectCommand* GetEffectScript(void) {
    return s_effectScript;
}

EffectCommand* StepScreenEffectScript(void) {
    GZ_ENUM_LOCAL(EffectCommandResult, i16) result;
    i16 count;
    i16 i;
    void* next;
    struct BmpFile* image;
    if (--s_effectDelay > 0) {
        return s_effectScript;
    }
    while ((result = ExecuteEffectCommand()) < EFFECT_COMMAND_FRAME) {
        if (result == EFFECT_COMMAND_END) {
            return s_effectScript;
        }
    }
    s_effectDelay = s_effectScript->frame.delay;
    count = ClampEffectCount(s_effectScript->frame.count);
    ClearEffectLayer(1);
    image = GetScreenEffectImage();
    if (image) {
        for (i = 0; i < count; i++) {
            DrawScreenEffectSprite(
                image,
                EffectSpriteImage(&s_effectScript->frame.sprites[i]),
                EffectSpriteX(&s_effectScript->frame.sprites[i]),
                EffectSpriteY(&s_effectScript->frame.sprites[i])
            );
        }
    }
    next = GetEffectFrameEnd(s_effectScript);
    s_effectScript = next;
    return s_effectScript;
}

i32 GetLegacyEffectStateValue(void) {
    return s_legacyEffectStateValue;
}

i32 GetLegacyImageSetStateValue(void) {
    return s_legacyImageSetStateValue;
}

void InitEffectImageSets(void) {
    i16 i;
    i16 frame;
    for (i = 0; i < EFFECT_IMAGE_SETS; i++) {
        s_imageSets[i].id = EFFECT_ID_NONE;
        for (frame = 0; frame < EFFECT_FRAMES; frame++) {
            s_imageSets[i].frames[frame].size = 0;
            s_imageSets[i].frames[frame].image = NULL;
        }
    }
    s_currentImageSet = EFFECT_ID_NONE;
}

b16 ExchangeEffectSkipping(b16 skipping) {
    b16 old = s_effectSkipping;
    s_effectSkipping = skipping;
    return old;
}

i16 FindEffectImageSet(i16 id) {
    i16 i;
    for (i = 0; i < EFFECT_IMAGE_SETS; i++) {
        if (s_imageSets[i].id == id) {
            return i;
        }
    }
    return EFFECT_ID_NONE;
}

void LoadEffectImageSet(i16 slot, i16 id) {
    ImageRequest request;
    i16 frame;
    s_imageSets[slot].id = id;
    id <<= 4;
    for (frame = 0; frame < EFFECT_FRAMES; frame++) {
        request.file = frame + id + 0x6000;
        request.variant = 0;
        request.flags = 2;
        s_imageSets[slot].frames[frame].image =
            LoadImageVariant(&request, &s_imageSets[slot].frames[frame].size);
    }
}

void FreeEffectImageSet(i16 slot) {
    i16 frame;
    for (frame = EFFECT_FRAMES - 1; frame >= 0; frame--) {
        s_imageSets[slot].frames[frame].image =
            FreeImageFile(s_imageSets[slot].frames[frame].image);
    }
    ClearEffectLayer(0);
    s_imageSets[slot].id = EFFECT_ID_NONE;
}

i16 AcquireEffectImageSet(i16 id) {
    EffectImageSet swap;
    i16 slot = FindEffectImageSet(id);
    if (slot > 0) {
        swap = s_imageSets[slot];
        s_imageSets[slot] = s_imageSets[slot - 1];
        s_imageSets[slot - 1] = swap;
        slot--;
    } else if (slot < 0) {
        slot = FindEffectImageSet(EFFECT_ID_NONE);
        if (slot == EFFECT_ID_NONE) {
            slot = 0;
            FreeEffectImageSet(slot);
        }
        LoadEffectImageSet(slot, id);
    }
    s_currentImageSet = slot;
    return slot;
}

i16 ProjectEffectFrame(i16 x, i16 y, i16* screenX, i16* screenY) {
    Vec3 point;
    ScreenPoint screen;
    i16 frame;
    MotionPoint(x, y, &point);
    screen = ProjectPoint(point.x, point.y, point.z);
    *screenX = screen.x;
    *screenY = screen.y;
    frame = (i16)(point.z - 56) / 450;
    if (frame < 0) {
        frame = 0;
    }
    frame *= 2;
    if (frame > 6) {
        frame = 6;
    } else if (frame < 2 && s_imageSets[s_currentImageSet].frames[frame].image == NULL) {
        frame = 2;
    }
    return frame;
}

struct BmpFile* GetEffectFrame(i32* size, i16 frame) {
    *size = s_imageSets[s_currentImageSet].frames[frame].size;
    return s_imageSets[s_currentImageSet].frames[frame].image;
}

i32 GetEffectImageBase(void) {
    return s_imageSets[s_currentImageSet].id << 4;
}

void InitEffectSlots(void) {
    i16 i;
    for (i = 0; i < EFFECT_SLOTS; i++) {
        s_effectSlots[i].record = NULL;
        s_effectSlots[i].id = EFFECT_ID_NONE;
    }
}

i16 FindEffectSlot(i16 id) {
    i16 i;
    for (i = 0; i < EFFECT_SLOTS; i++) {
        if (s_effectSlots[i].id == id) {
            return i;
        }
    }
    return EFFECT_ID_NONE;
}

void LoadEffectRecord(i16 slot, i16 id) {
    FILE* fp;
    s_effectSlots[slot].id = id;
    fp = OpenDataFile((id + 0x600) * 16, DATA_FILE_EFFECT, 0);
    s_effectSlots[slot].record = ReadRawAlloc(fp);
    CloseDataFile(fp);
#ifdef GITEN_N64
    // The record's halfword fields, at +4 to +0x18 (ISSUES I-004). The script stream after
    // them stays as on disc and is read through EffectLe16().
    if (s_effectSlots[slot].record != NULL) {
        EffectRecord* record = s_effectSlots[slot].record;
        FixLe16(record->palette);
        FixLe16(record->script);
        FixLe16(record->closingScript);
        FixLe16(record->shotHeight);
        FixLe16(record->shotKind);
        FixLe16(record->motion);
        FixLe16(record->motionDelay);
        FixLe16(record->motionScale);
        FixLe16(record->imageSet);
    }
#endif
}

void FreeEffectRecord(i16 slot) {
    s_effectSlots[slot].record = FreeBlock(s_effectSlots[slot].record);
    s_effectSlots[slot].id = EFFECT_ID_NONE;
}

i16 AcquireEffectRecord(i16 id) {
    EffectSlot swap;
    i16 slot = FindEffectSlot(id);
    if (slot > 0) {
        swap = s_effectSlots[slot];
        s_effectSlots[slot] = s_effectSlots[slot - 1];
        s_effectSlots[slot - 1] = swap;
        slot--;
    } else if (slot < 0) {
        slot = FindEffectSlot(EFFECT_ID_NONE);
        if (slot == EFFECT_ID_NONE) {
            slot = 0;
            FreeEffectRecord(slot);
        }
        LoadEffectRecord(slot, id);
    }
    s_currentEffect = slot;
    return slot;
}

u16 StartEffect(i16 id, i16 strength) {
    EffectRecord* record = s_effectSlots[AcquireEffectRecord(id)].record;
    AcquireEffectImageSet(record->imageSet);
    SetEffectPalette(record->palette);
    StartShot(record->shotKind, strength, record->shotHeight);
    StartMotion(record->motion, record->motionDelay, record->motionScale);
    StartEffectScript((u8*)record, record->script);
    return record->closingScript;
}

void CloseEffect(void) {
    EffectRecord* record = s_effectSlots[s_currentEffect].record;
    StartEffectScript((u8*)record, record->closingScript);
    StartMotion(0, 0, 0);
    StopShot();
}

void LoadEffectPalettes(FILE* fp) {
    ReadRawBlock(fp, s_paletteData);
    SwapLe16Array(s_paletteData, sizeof(s_paletteData) / 2);
    s_palettes = s_paletteData;
    ApplyEffectPalette(&s_palettes[0]);
}

void ReleaseEffectPalette(void) {
    if (s_paletteRefs > 0) {
        ReleasePaletteEntry(14);
        ReleasePaletteEntry(15);
        s_paletteRefs--;
    }
}

i16 SetEffectPalette(i16 index) {
    ReleaseEffectPalette();
    ApplyEffectPalette(&s_palettes[index]);
    s_paletteRefs++;
    return index;
}

void ReleaseEffectPalettes(void) {
    while (s_paletteRefs > 0) {
        ReleaseEffectPalette();
    }
}
