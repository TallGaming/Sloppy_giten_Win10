#ifndef GITEN_GFX_VRAMACCESS_H
#define GITEN_GFX_VRAMACCESS_H

#include <Ints.h>

typedef struct ScreenSaveHeader {
    i16 offset;
    i16 columns;
    i16 scanlines;
} ScreenSaveHeader;

static __inline void SetScreenSaveSize(ScreenSaveHeader* save, i16 columns, i16 scanlines) {
    save->columns = columns;
    save->scanlines = scanlines;
}

i32 AllocScreenSaveHandle(i16 columns, i16 scanlines);
ScreenSaveHeader* AllocScreenSaveBuffer(i16 columns, i16 scanlines);

typedef struct ScreenSaveRegion {
    i16 column;
    i16 row;
    i16 columns;
    i16 rows;
} ScreenSaveRegion;

ScreenSaveHeader* AllocRegionScreenSave(ScreenSaveRegion* region);

b16 SaveDrawState(void);
void __fastcall RestoreDrawState(i16 token);
b16 SaveScreenState(void);
b16 SaveCellState(void);
void __fastcall RestoreScreenState(i16 token);

void InitCheckerPatterns(void);

#endif
