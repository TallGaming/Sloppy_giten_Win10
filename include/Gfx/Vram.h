#ifndef GITEN_GFX_VRAM_H
#define GITEN_GFX_VRAM_H

#include <Gfx/ImageHandle.h>
#include <Gfx/Palette.h>
#include <Ints.h>
#include <Util/PixelMask.h>

#include <Platform/ByteOrder.h>

#include <stdio.h>

typedef struct MaskRect {
    i16 left;
    i16 top;
    i16 right;
    i16 bottom;
    i16 width;
    i16 height;
} MaskRect;

typedef struct MaskGrid {
    MaskRect rect;
    u8 bits[0x2400 - sizeof(MaskRect)];
} MaskGrid;

#define IsMaskColumnInBounds(mask, column)                                                         \
    ((mask)->rect.left <= (column) && (mask)->rect.right >= (column))

static __inline i16 GetMaskGridOffset(const MaskGrid* mask, i16 column, i16 line) {
    return (column - mask->rect.left) * mask->rect.height - mask->rect.top + line;
}

void ResetMask(b16 copySaved);
void LoadMask(void);
void ClearMaskView(void);
void ClearMaskSeam(i16 column);
void GetMaskColumn(u8* out, i16 column, i16 line);
u8 GetMaskByte(i16 column, i16 line);
void ReadMaskColumn(u8* out, i16 column, i16 line);
void WriteMaskColumn(const u8* src, i16 column, i16 line, i16 set);
i16 TestMaskPixel(i16 x, i16 line);

void ResetUpperPalette(void);
PaletteState* SavePaletteState(PaletteState* state, i16 mode);
PaletteState* RestorePaletteState(PaletteState* state, i16 release);
u8 FindPaletteEntry(i16 color);
void RetainPaletteEntry(u8 index);
void SetPaletteEntry(u8 index, i16 color);
u32 GrbToRgb(u32 grb);
void ReleasePaletteEntry(u8 index);
void MarkPaletteDirty(void);
void SetAreaPaletteMode(GZ_ENUM_PARAM(CellPaletteMode, i16) mode);
GZ_ENUM_RETURN(CellPaletteMode, i16) GetAreaPaletteMode(void);
void SetViewPaletteMode(GZ_ENUM_PARAM(CellPaletteMode, i16) mode);
GZ_ENUM_RETURN(CellPaletteMode, i16) GetViewPaletteMode(void);
void QueuePaletteUpload(void);

struct ImageRequest;

void* LoadImageData(struct ImageRequest* request);

void* LoadImageVariant(struct ImageRequest* request, UnalignedI32* size);

void* LoadImageKind1(struct ImageRequest* request);

void* LoadImageFile(struct ImageRequest* request, i32* size);

i32 ReadImageBlockHandle(FILE* file);
i32 ReleaseImageBlockHandle(i32 handle);

#endif
