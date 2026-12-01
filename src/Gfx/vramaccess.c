#include <rva.h>

#include <Gfx/VramAccess.h>
#include <Mem/Alloc.h>
#include <Mem/Handle.h>

b16 SaveDrawState(void) {
    return false;
}

void __fastcall RestoreDrawState(i16 token) {}

i32 AllocScreenSaveHandle(i16 columns, i16 scanlines) {
    i32 handle = AllocHandle(sizeof(ScreenSaveHeader) + columns * scanlines * 4 + 128);
    ScreenSaveHeader* save = HandleWritePtr(handle);
    SetScreenSaveSize(save, columns, scanlines);
    return handle;
}

ScreenSaveHeader* AllocScreenSaveBuffer(i16 columns, i16 scanlines) {
    ScreenSaveHeader* save = AllocCleared(1, sizeof(ScreenSaveHeader) + columns * scanlines * 4);
    SetScreenSaveSize(save, columns, scanlines);
    return save;
}

ScreenSaveHeader* AllocRegionScreenSave(ScreenSaveRegion* region) {
    ScreenSaveHeader* save = AllocScreenSaveBuffer(region->columns, region->rows * 8);
    save->offset = region->row * 640;
    save->offset += region->column;
    return save;
}

u32 g_checkerPattern[8];

u32 g_checkerPatternInverse[8];

static i16 s_patternState;

void InitCheckerPatterns(void) {
    i16 i;
    for (i = 0; i < 8; i++) {
        g_checkerPattern[i] = 0x55aa55aa;
    }
    for (i = 0; i < 8; i++) {
        g_checkerPatternInverse[i] = 0xaa55aa55;
    }
    s_patternState = 0;
}

b16 SaveScreenState(void) {
    return false;
}

b16 GetLegacyScreenStateToken(void) {
    return false;
}

b16 SaveCellState(void) {
    return false;
}

void __fastcall RestoreScreenState(i16 token) {}

void SkipLegacyScreenRestore(void) {}

void SkipLegacyCellRestore(void) {}
