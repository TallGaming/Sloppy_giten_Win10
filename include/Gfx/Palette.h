#ifndef GITEN_GFX_PALETTE_H
#define GITEN_GFX_PALETTE_H

#include <EnumDomain.h>
#include <Enums.h>
#include <Ints.h>

#define PALETTE_SIZE 16
#define PALETTE_ENTRY_NONE 0xff

// clang-format off
GZ_ENUM_FLAGS_BEGIN(PaletteUpdateFlags, u8)
    PALETTE_UPDATE_DIRTY = 0x40,
    PALETTE_UPDATE_QUEUED = 0x80
} PaletteUpdateFlags;;
// clang-format on

typedef enum CellPaletteMode {
    CELL_PALETTE_NORMAL = 0,
    CELL_PALETTE_DARK = 1
} CellPaletteMode;

typedef struct PaletteState {
    i16 references[PALETTE_SIZE];
    i16 colors[PALETTE_SIZE];
} PaletteState;

typedef struct ImagePalette {
    i16 variant;
    u16 colorMask;
    u16 colors[PALETTE_SIZE];
    u8 entries[PALETTE_SIZE];
} ImagePalette;

#ifdef __cplusplus
extern "C" {
#endif

    void ReleaseImagePalette(ImagePalette* palette);
    b16 SetPaletteColor(u8 index, i16 color);

#ifdef __cplusplus
}
#endif

#endif
