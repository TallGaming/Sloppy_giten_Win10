#include <rva.h>
#include <Platform/ByteOrder.h>

#include <File/DataFile.h>
#include <File/DataFileKind.h>
#include <File/DataTableId.h>
#include <Game/FieldSight.h>
#include <Gfx/Background.h>
#include <Gfx/Bitmap.h>
#include <Gfx/SpriteBitmap.h>
#include <Gfx/Vram.h>
#include <Mem/Alloc.h>
#include <Mem/Handle.h>
#include <Platform/PlatformApi.h>

#include <io.h>
#include <stdio.h>
#include <string.h>

const u8 g_pixelMasks[8] = {0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01};

static MaskGrid s_savedMaskData = {0};

static MaskGrid s_maskData = {0};

static MaskGrid* s_savedMask = NULL;

static MaskGrid* s_mask = NULL;

static u8 s_paletteRgb[PALETTE_SIZE][3] = {0};

static i16 s_paletteColors[PALETTE_SIZE] = {0};

static i16 s_paletteRefs[PALETTE_SIZE] = {0};

static u8* s_paletteRgbTarget = NULL;

static u8 s_paletteFlags = 0;

static i16 s_areaPaletteMode = CELL_PALETTE_NORMAL;

static i16 s_viewPaletteMode = CELL_PALETTE_NORMAL;

static __inline void StorePaletteColor(i16 index, i16 color) {
    s_paletteColors[index] = color;
}

void ResetMask(b16 copySaved) {
    u16 size;
    s_mask->rect = s_savedMask->rect;
    size = s_mask->rect.height * s_mask->rect.width;
    if (copySaved) {
        memcpy(s_mask->bits, s_savedMask->bits, size);
    } else {
        memset(s_mask->bits, 0, size);
    }
}

void LoadMask(void) {
    u16 size;
    FILE* fp = OpenDataFile(DATA_TABLE_MAP_MASK, DATA_FILE_TABLE, 0);
    fread(&size, 2, 1, fp);
    FixLe16(size);
    s_savedMask = &s_savedMaskData;
    s_mask = &s_maskData;
    fread(s_savedMask, 1, size, fp);
    SwapLe16Array(&s_savedMask->rect, sizeof(s_savedMask->rect) / 2);
    CloseDataFile(fp);
    ResetMask(true);
}

void ClearMaskView(void) {}

void ClearMaskSeam(i16 column) {
    i16 i;
    i16 index;
    index = (column - s_mask->rect.left) * s_mask->rect.height;
    for (i = 0; i < s_mask->rect.height; i++) {
        s_mask->bits[index++] &= 0xfe;
    }
    for (i = 0; i < s_mask->rect.height; i++) {
        s_mask->bits[index++] &= 0x7f;
    }
}

void GetMaskColumn(u8* out, i16 column, i16 line) {
    i16 i;
    i16 start;
    if (!IsMaskColumnInBounds(s_mask, column)) {
        memset(out, 0, 8);
        return;
    }
    start = GetMaskGridOffset(s_mask, column, line);
    for (i = start; i < start + 8; i++) {
        if (line >= s_mask->rect.top && line <= s_mask->rect.bottom) {
            *out++ = s_mask->bits[i];
        } else {
            *out++ = 0;
        }
        line++;
    }
}

u8 GetMaskByte(i16 column, i16 line) {
    i16 index;
    if (!IsMaskColumnInBounds(s_mask, column) || s_mask->rect.top > line
        || s_mask->rect.bottom < line) {
        return 0;
    }
    index = GetMaskGridOffset(s_mask, column, line);
    return s_mask->bits[index];
}

void ReadMaskColumn(u8* out, i16 column, i16 line) {
    GetMaskColumn(out, column, line);
}

void WriteMaskColumn(const u8* src, i16 column, i16 line, i16 set) {
    i16 start;
    i16 k;
    if (!IsMaskColumnInBounds(s_mask, column)) {
        return;
    }
    start = GetMaskGridOffset(s_mask, column, line);
    for (k = 0; k < 8; line++, k++) {
        if (line >= s_mask->rect.top && line <= s_mask->rect.bottom) {
            if (set) {
                s_mask->bits[start + k] |= src[k];
            } else {
                s_mask->bits[start + k] &= ~src[k];
            }
        }
    }
}

i16 TestMaskPixel(i16 x, i16 line) {
    u16 pixel = x;
    i16 column = x / 8;
    if (!IsMaskColumnInBounds(s_mask, column) || s_mask->rect.top > line
        || s_mask->rect.bottom < line) {
        return 0;
    }
    return s_mask->bits[GetMaskGridOffset(s_mask, column, line)] & GetPixelMask(pixel);
}

void ResetUpperPalette(void) {
    i16 i;
    memset(&s_paletteRefs[PALETTE_SIZE / 2], 0, sizeof s_paletteRefs / 2);
    for (i = PALETTE_SIZE / 2; i < PALETTE_SIZE; i++) {
        StorePaletteColor(i, 0);
    }
}

PaletteState* SavePaletteState(PaletteState* state, i16 mode) {
    return state;
}

PaletteState* RestorePaletteState(PaletteState* state, i16 release) {
    return state;
}

u8 FindPaletteEntry(i16 color) {
    return 2;
}

void RetainPaletteEntry(u8 index) {
    i16* ref;
    if (index < PALETTE_SIZE) {
        ref = &s_paletteRefs[index];
        (*ref)++;
    }
}

b16 SetPaletteColor(u8 index, i16 color) {
    if (index < PALETTE_SIZE) {
        StorePaletteColor(index, color);
        MarkPaletteDirty();
        return true;
    }
    return false;
}

void UnusedPaletteUpdateHook(void) {}

void SetPaletteEntry(u8 index, i16 color) {
    if (SetPaletteColor(index, color)) {
        RetainPaletteEntry(index);
    }
}

u32 GrbToRgb(u32 grb) {
    u32 green = (grb >> 4) & 0xf0;
    u32 red = ((u8)grb & 0xf0) << 4;
    u32 blue = grb & 0x0f;
    return red | green | blue;
}

void ReleasePaletteEntry(u8 index) {
    i16* ref;
    if (index < PALETTE_SIZE) {
        ref = &s_paletteRefs[index];
        if (*ref > 0) {
            (*ref)--;
        }
    }
}

void MarkPaletteDirty(void) {
    s_paletteFlags |= PALETTE_UPDATE_DIRTY;
}

void SetAreaPaletteMode(GZ_ENUM_PARAM(CellPaletteMode, i16) mode) {
    i16 changed = s_areaPaletteMode - mode;
    s_areaPaletteMode = mode;
    if (changed) {
        MarkPaletteDirty();
    }
}

GZ_ENUM_RETURN(CellPaletteMode, i16) GetAreaPaletteMode(void) {
    return s_areaPaletteMode;
}

void SetViewPaletteMode(GZ_ENUM_PARAM(CellPaletteMode, i16) mode) {
    s_viewPaletteMode = mode;
}

GZ_ENUM_RETURN(CellPaletteMode, i16) GetViewPaletteMode(void) {
    return s_viewPaletteMode;
}

void QueuePaletteUpload(void) {
    if (s_paletteFlags & PALETTE_UPDATE_DIRTY) {
        s_paletteFlags |= PALETTE_UPDATE_QUEUED;
        s_paletteFlags &= ~PALETTE_UPDATE_DIRTY;
    }
}

void SkipQueuedPaletteUpload(void) {}

void SkipPaletteModeChange(void) {}

void SkipPaletteSync(void) {}

void ReleaseImagePalette(ImagePalette* palette) {
    i16 i;
    for (i = 0; i < PALETTE_SIZE; i++) {
        if (palette->entries[i] != PALETTE_ENTRY_NONE) {
            ReleasePaletteEntry(palette->entries[i]);
            palette->entries[i] = PALETTE_ENTRY_NONE;
        }
    }
}

void SkipImagePaletteCleanup(void) {}

b32 GetLegacyImagePaletteResult(void) {
    return false;
}

u32 FreeImageHandle(u32 handle) {
    return 0;
}

#define ReadImageBytes(block, file, byteCount)                                                     \
    do {                                                                                           \
        (block) = AllocClearedLong(1, (byteCount));                                                \
        fread((block), (byteCount), 1, (file));                                                    \
    } while (0)

void* LoadImageData(ImageRequest* request) {
    void* block = NULL;
    FILE* fp = OpenDataFile(request->file, DATA_FILE_IMAGE, request->variant);
    i32 size;
    if (fp != NULL) {
        size = _filelength(_fileno(fp));
        ReadImageBytes(block, fp, size);
    }
    CloseDataFile(fp);
    return block;
}

#ifdef GITEN_N64
void* EmuReadImageHeaders(FILE* fp, long size, long* outSize); /* n64/src/emu_files.cpp */
#endif

void* LoadImageVariant(ImageRequest* request, UnalignedI32* size) {
    void* block = NULL;
    FILE* fp = OpenDataFile(request->file, DATA_FILE_IMAGE, request->variant);
    if (fp != NULL) {
        *size = _filelength(_fileno(fp));
#ifdef GITEN_N64
        // Sprite frames, effect images and the fusion animation become pictures that are
        // decoded from the cartridge when drawn, so only each image's header and palette are
        // read (DECISIONS.md D67): about 1 KB a frame instead of the whole file (266 KB for a
        // scene's sprite). The whole file is read as before if it is not made of ROM images.
        {
            long headers;
            block = EmuReadImageHeaders(fp, *size, &headers);
            if (block != NULL) {
                *size = headers;
                CloseDataFile(fp);
                return block;
            }
        }
#endif
        ReadImageBytes(block, fp, *size);
    }
    CloseDataFile(fp);
    return block;
}

void* LoadImageRequest(ImageRequest* request, i16 mode) {
    void* block = NULL;
    FILE* fp = OpenDataFile(request->file, DATA_FILE_IMAGE, request->variant);
    u32 size;
    i32 length;
    if (fp != NULL) {
        length = _filelength(_fileno(fp));
        fp = SeekBitmap(fp, mode, length, &size);
        if (fp == NULL) {
            return NULL;
        }
        ReadImageBytes(block, fp, size);
    }
    CloseDataFile(fp);
    return block;
}

#ifdef GITEN_N64
void* EmuReadImageHeader(FILE* fp, long size); /* n64/src/emu_files.cpp */

// LoadImageRequest for a scene picture (LoadRequestedScenePicture, include/Gfx/Scene.h): a
// picture from a ROM image is decoded from the cartridge when drawn, so only the BMP's header
// and palette are read, not its pixels (DECISIONS.md D67). Falls back to the whole file when
// the image is not a ROM image.
void* LoadImageRequestHeader(ImageRequest* request, i16 mode) {
    void* block = NULL;
    FILE* fp = OpenDataFile(request->file, DATA_FILE_IMAGE, request->variant);
    u32 size;
    i32 length;
    if (fp != NULL) {
        length = _filelength(_fileno(fp));
        fp = SeekBitmap(fp, mode, length, &size);
        if (fp == NULL) {
            return NULL;
        }
        block = EmuReadImageHeader(fp, (long)size);
        if (block == NULL) {
            ReadImageBytes(block, fp, size);
        }
    }
    CloseDataFile(fp);
    return block;
}
#endif

void* LoadImageKind1(ImageRequest* request) {
    void* block = NULL;
    FILE* fp = OpenDataFile(request->file, DATA_FILE_IMAGE_FCH, 0);
    i32 size;
    if (fp != NULL) {
        size = _filelength(_fileno(fp));
        ReadImageBytes(block, fp, size);
    }
    CloseDataFile(fp);
    return block;
}

void* LoadImageFile(ImageRequest* request, i32* size) {
    void* block = NULL;
    FILE* fp = OpenDataFile(request->file, DATA_FILE_IMAGE_VARIANT, request->variant);
    if (fp != NULL) {
        *size = _filelength(_fileno(fp));
        ReadImageBytes(block, fp, *size);
    }
    CloseDataFile(fp);
    return block;
}

void* FreeImageFile(void* data) {
    return FreeBlock(data);
}

b32 GetLegacyImageHandleResult(void) {
    return false;
}

b32 GetLegacyImageBlockResult(void) {
    return false;
}

b32 GetLegacySpriteCopyResult(void) {
    return false;
}

i32 ReadImageBlockHandle(FILE* file) {
    u16 size;
    i32 handle;
    void* data;
    fread(&size, 2, 1, file);
    FixLe16(size);
    handle = AllocHandle(size);
    data = HandleWritePtr(handle);
    fread(data, 1, size, file);
    return handle;
}

i32 ReleaseImageBlockHandle(i32 handle) {
    FreeHandle(handle);
    return handle;
}

i32 CopySpriteBitmap(SpriteBitmap* image) {
    i32 size = image->height * image->width * 2 + sizeof(SpriteBitmap);
    i32 handle = AllocHandle(size);
    void* copy = HandleWritePtr(handle);
    u16 copySize = size;
    memmove(copy, image, copySize);
    return handle;
}
