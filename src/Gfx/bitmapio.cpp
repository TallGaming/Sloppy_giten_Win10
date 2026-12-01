#include <rva.h>

#include <EnumDomain.h>
#include <Game/AbortFlag.h>
#include <Game/AreaLevel.h>
#include <Game/AreaNpc.h>
#include <Game/MapArea.h>
#include <Game/ViewDirection.h>
#include <Gfx/DDError.h>
#include <Gfx/Texture.h>
#include <Platform/Com.h>
#include <Platform/D3DApp.h>
#include <Platform/GameApi.h>
#include <Platform/Scene3D.h>

#include <io.h>
#include <new.h>
#include <stdio.h>
#include <string.h>

BmpFile* ReadBitmapFile(const char* path) {
    FILE* file = fopen(path, "rb");
    u32 size;
    BmpFile* bmp;
    if (file == NULL) {
        return NULL;
    }
    size = _filelength(_fileno(file));
    bmp = static_cast<BmpFile*>(operator new(size));
    if (fread(bmp, 1, size, file) != size) {
        operator delete(bmp);
        fclose(file);
        return NULL;
    }
    fclose(file);
    return bmp;
}

void FreeBitmap(BmpFile** bmp) {
    if (*bmp != NULL) {
        operator delete(*bmp);
    }
    *bmp = NULL;
}

FILE* SeekBitmap(FILE* fp, i16 skip, i32 limit, u32* size) {
    BITMAPFILEHEADER header;
    if (fread(&header, sizeof(header), 1, fp) < 1) {
        return NULL;
    }
    if (!HasBitmapFileSignature(&header)) {
        return NULL;
    }
    while (skip > 0) {
        if (fseek(fp, header.bfSize - sizeof(header), SEEK_CUR) != 0) {
            return NULL;
        }
        limit -= header.bfSize;
        if (limit <= 0) {
            return NULL;
        }
        if (fread(&header, sizeof(header), 1, fp) < 1) {
            return NULL;
        }
        if (!HasBitmapFileSignature(&header)) {
            return NULL;
        }
        skip--;
    }
    if (fseek(fp, -static_cast<i32>(sizeof(header)), SEEK_CUR) != 0) {
        return NULL;
    }
    *size = header.bfSize;
    return fp;
}

#ifdef GITEN_N64
extern "C" int PlatformSetIndexedPixels(
    LPDIRECTDRAWSURFACE surface,
    const BmpFile* bmp,
    const unsigned short* colors
);
#endif

b32 LoadBitmapToSurface16(BmpFile* bmp, SurfaceSlot* surface, UnalignedDword* colorKey) {
    DDSURFACEDESC desc;
    u16 colors[256];
    DDCOLORKEY key;
    u8* src;
    u8* dst;
    u8* p;
    RGBQUAD* palette;
    DWORD count;
    DWORD i;
    i32 row;
    i32 col;
    DWORD value;

#ifdef GITEN_N64
    memset(colors, 0, sizeof(colors));
    palette = bmp->colors;
    count = bmp->info.biClrUsed ? bmp->info.biClrUsed : 256;
    for (i = 0; i < count; i++) {
        colors[i] = PackSurfaceColor(palette[i].rgbRed, palette[i].rgbGreen, palette[i].rgbBlue);
    }
    if (PlatformSetIndexedPixels(*surface, bmp, colors)) {
        goto setKey;
    }
    // The 16-bit way locks one row at a time instead of the whole surface: a big surface is
    // kept in strips (DECISIONS.md D80), and a lock across strips is served from a temporary
    // block of its size, which for a whole 640x328 surface is 420 KB in one piece.
    {
        DDSURFACEDESC whole;
        whole.dwSize = sizeof(whole);
        (*surface)->GetSurfaceDesc(&whole);
        i32 width = bmp->info.biWidth < (i32)whole.dwWidth ? bmp->info.biWidth : whole.dwWidth;
        i32 height = bmp->info.biHeight < (i32)whole.dwHeight ? bmp->info.biHeight : whole.dwHeight;
        src = GetBitmapPixels(bmp) + (bmp->info.biHeight - 1) * bmp->info.biWidth;
        for (row = 0; row < height; row++) {
            RECT line = {0, row, width, row + 1};
            desc.dwSize = sizeof(desc);
            if (IDirectDrawSurface_Lock(*surface, &line, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL)
                != DD_OK) {
                return false;
            }
            dst = static_cast<u8*>(desc.lpSurface);
            p = src;
            for (col = 0; col < width * 2; col += 2) {
                WriteSurfacePixel16(dst, col, colors[*p]);
                p++;
            }
            IDirectDrawSurface_Unlock(*surface, NULL);
            src -= bmp->info.biWidth;
        }
        goto setKey;
    }
#endif
    desc.dwSize = sizeof(desc);
    if (IDirectDrawSurface_Lock(
            *surface,
            NULL,
            &desc,
            DDLOCK_WAIT | DDLOCK_WRITEONLY | DDLOCK_NOSYSLOCK,
            NULL
        )
        != DD_OK) {
        return false;
    }
    dst = static_cast<u8*>(desc.lpSurface);
    src = GetBitmapPixels(bmp) + (bmp->info.biHeight - 1) * bmp->info.biWidth;
    memset(colors, 0, sizeof(colors));
    palette = bmp->colors;
    count = bmp->info.biClrUsed ? bmp->info.biClrUsed : 256;
    for (i = 0; i < count; i++) {
        colors[i] = PackSurfaceColor(palette[i].rgbRed, palette[i].rgbGreen, palette[i].rgbBlue);
    }
    for (row = 0; row < bmp->info.biHeight; row++) {
        p = src;
        for (col = 0; col < bmp->info.biWidth * 2; col += 2) {
            WriteSurfacePixel16(dst, col, colors[*p]);
            p++;
        }
        dst += desc.lPitch;
        src -= bmp->info.biWidth;
    }
    IDirectDrawSurface_Unlock(*surface, NULL);
#ifdef GITEN_N64
setKey:
#endif
    value =
        RGB(palette[BMP_TRANSPARENT_INDEX].rgbBlue & 0x1f,
            palette[BMP_TRANSPARENT_INDEX].rgbGreen & 0x1f,
            palette[BMP_TRANSPARENT_INDEX].rgbRed & 0x1f);
    key.dwColorSpaceLowValue = key.dwColorSpaceHighValue = value;
    IDirectDrawSurface_SetColorKey(*surface, DDCKEY_SRCBLT, &key);
    if (colorKey != NULL) {
        *colorKey = value;
    }
    return true;
}

b32 LoadBitmapToSurface8(
    BmpFile* bmp,
    SurfaceSlot* surface,
    PALETTEENTRY* entries,
    PaletteSlot* palette
) {
    DDSURFACEDESC desc;
    HRESULT result;
    DDCOLORKEY key;
    u8* src;
    u8* dst;
    DWORD row;
    ConvertBitmapPalette(reinterpret_cast<DWORD*>(bmp->colors), reinterpret_cast<DWORD*>(entries));
    if (IDirectDraw_CreatePalette(g_ddraw, DDPCAPS_8BIT | DDPCAPS_ALLOW256, entries, palette, NULL)
        != DD_OK) {
        return false;
    }
    result = IDirectDrawSurface_SetPalette(*surface, *palette);
    if (result != DD_OK) {
        return false;
    }
    desc.dwSize = sizeof(desc);
    if (IDirectDrawSurface_Lock(
            *surface,
            NULL,
            &desc,
            DDLOCK_WAIT | DDLOCK_WRITEONLY | DDLOCK_NOSYSLOCK,
            NULL
        )
        != DD_OK) {
        return false;
    }
    dst = static_cast<u8*>(desc.lpSurface);
    src = GetBitmapPixels(bmp) + (desc.dwHeight - 1) * desc.dwWidth;
    for (row = 0; row < desc.dwHeight; row++) {
        memcpy(dst, src, desc.dwWidth);
        dst += desc.lPitch;
        src -= desc.dwWidth;
    }
    IDirectDrawSurface_Unlock(*surface, NULL);
    key.dwColorSpaceLowValue = key.dwColorSpaceHighValue = BMP_TRANSPARENT_INDEX;
    IDirectDrawSurface_SetColorKey(*surface, DDCKEY_SRCBLT, &key);
    return true;
}

#ifdef GITEN_N64
// The automap draws about 50 tiles of 16 x 16 pixels after every move and turn, and every
// bitmap's palette differs from the others in entry 1 (LoadBitmapResource sets it per
// picture), so converting each tile's palette cost about 190 us a tile, 10 ms a move.
// Instead the converted pixels of small bitmaps are kept, by the bitmap's address. Small
// bitmaps stay in emu_files.cpp's cache, so while none has been freed since
// (g_bitmapResourceDrops), an address still holds the same bitmap, and a kept tile can be
// copied as it is. (Counting every load instead emptied the slots at each step of a walk,
// since a step loads a large picture: 18 tiles a step were converted again, 2.6 ms.)
// Turning on the spot outside the shelter shows more than 32 kinds of tile, and 32 slots
// missed 16 tiles a move; 64 missed none, saving another 1.4 ms a move.
// D113: a slot keeps a tile's palette indices packed at 1, 2 or 4 bits (the fewest that
// hold its colours) in 32 bytes, with its colours converted, instead of 16-bit pixels:
// 4 KB for the 64 slots instead of 32 KB, the same pixels. Every small bitmap fits: the
// automap tiles and marks have 2 colours (16x16 at 1 bit), the stat bar marks 3 (8x16 at 2
// bits), the 6x6 icons up to 8 (4 bits). One that does not fit is converted the ordinary way.
extern unsigned int g_bitmapResourceDrops; // in n64/src/emu_files.cpp
static const int KEPT_TILES = 64;
static const int KEPT_TILE_PIXELS = 16 * 16;
static const int KEPT_TILE_BYTES = 32;   // packed indices: 256 pixels at 1 bit
static const int KEPT_TILE_COLOURS = 16; // at most 4 bits
// The addresses and use counts sit in small arrays of their own, apart from the pixels, so
// a search reads a few cache lines instead of one line in every slot.
static const BitmapResource* s_keptTileBitmaps[KEPT_TILES]; // NULL while a slot is empty
static unsigned int s_keptTileLastUsed[KEPT_TILES];
// Top row first, most significant bits first.
static u8 s_keptTileData[KEPT_TILES][KEPT_TILE_BYTES];
static u16 s_keptTileColours[KEPT_TILES][KEPT_TILE_COLOURS];
static u8 s_keptTileBits[KEPT_TILES];
// One row expanded to 16-bit pixels for the copy. Aligned so that rows of whole cache lines
// can be copied 64 bits at a time (CopyTileRow).
static u16 s_keptTileRow[KEPT_TILE_PIXELS] __attribute__((aligned(16)));
// The size of the last bitmap CopyResourceBitmap16 drew (GetLastBitmapSize).
static i32 s_lastBitmapWidth;
static i32 s_lastBitmapHeight;

extern "C" void GetLastBitmapSize(i32* width, i32* height) {
    *width = s_lastBitmapWidth;
    *height = s_lastBitmapHeight;
}

// Copies one row of a kept tile. A row that starts on a cache line and is made of whole
// lines (a 16-pixel automap tile at an even cell is two lines) is written with each line
// claimed by `cache 0x0d` first, so the cache does not read memory the row replaces.
static void CopyTileRow(u8* dst, const u16* src, i32 width) {
    i32 bytes = width * 2;
    if ((reinterpret_cast<uintptr_t>(dst) & 15) != 0 || (bytes & 15) != 0) {
        memcpy(dst, src, bytes);
        return;
    }
    typedef uint64_t __attribute__((may_alias)) Word;
    Word* to = reinterpret_cast<Word*>(dst);
    const Word* from = reinterpret_cast<const Word*>(src);
    for (i32 done = 0; done < bytes; done += 16) {
        __asm__ volatile("cache 0x0d, 0(%0)" : : "r"(to));
        to[0] = from[0];
        to[1] = from[1];
        to += 2;
        from += 2;
    }
}
static unsigned int s_keptTileClock;
static unsigned int s_keptTileDrops; // g_bitmapResourceDrops when the slots were last valid

// Kept tiles are also found by resource number, so that BlitImage can copy one without
// looking the resource up at all (DrawKeptTileByImage). A resource's pixels and palette
// never change (LoadBitmapResource sets palette entry 1 from the picture itself), so a slot
// converted from resource N holds N's pixels for as long as the slot is not reused, even
// after the resource itself has been dropped from emu_files.cpp's cache. Finding the
// resource and its kept pixels cost about 30 us a tile, 1.5 ms per automap redraw.
static const int KEPT_TILE_IMAGES = 1024;                // resource numbers run to 704
static unsigned short s_keptTileImage[KEPT_TILES];       // each slot's resource, 0 if unknown
static unsigned char s_keptTileSize[KEPT_TILES][2];      // each slot's width and height
static unsigned char s_keptSlotOfImage[KEPT_TILE_IMAGES]; // slot + 1, 0 if none (a hint)
static u16 s_blitImage; // the resource BlitImage is drawing, 0 for other callers

// Records that kept slot `slot` holds resource s_blitImage, when BlitImage is drawing one.
static void NameKeptTile(int slot, const BitmapResource* bmp) {
    if (s_blitImage == 0 || s_blitImage >= KEPT_TILE_IMAGES || bmp->info.biWidth > 255
        || bmp->info.biHeight > 255) {
        return;
    }
    s_keptTileImage[slot] = s_blitImage;
    s_keptTileSize[slot][0] = static_cast<unsigned char>(bmp->info.biWidth);
    s_keptTileSize[slot][1] = static_cast<unsigned char>(bmp->info.biHeight);
    s_keptSlotOfImage[s_blitImage] = static_cast<unsigned char>(slot + 1);
}

// Packs a bitmap of at most KEPT_TILE_PIXELS into kept slot `slot` (D113): its palette
// indices become codes 0..n-1 in order of first use, packed at the fewest bits that hold n,
// and colours[code] is the 16-bit colour of that index. Returns false, with the slot
// unchanged, if the bitmap has more than 16 colours or does not fit in KEPT_TILE_BYTES.
static bool PackKeptTile(int slot, const BitmapResource* bmp, DWORD count) {
    const RGBQUAD* palette = bmp->colors;
    int width = bmp->info.biWidth, height = bmp->info.biHeight;
    const u8* last = GetResourceBitmapLastRow(const_cast<BitmapResource*>(bmp));
    // First pass: the distinct indices (rows are bottom-up in the BMP; last row first).
    u8 indexOf[KEPT_TILE_COLOURS];
    int colours = 0;
    const u8* src = last;
    for (i32 row = 0; row < height; row++, src -= width) {
        for (i32 col = 0; col < width; col++) {
            int c = 0;
            while (c < colours && indexOf[c] != src[col]) {
                c++;
            }
            if (c == colours) {
                if (colours == KEPT_TILE_COLOURS) {
                    return false;
                }
                indexOf[colours++] = src[col];
            }
        }
    }
    int bits = colours <= 2 ? 1 : colours <= 4 ? 2 : 4;
    if (width * height * bits > KEPT_TILE_BYTES * 8) {
        return false;
    }
    for (int c = 0; c < colours; c++) {
        u8 index = indexOf[c];
        // Entries past the palette's end read as black, as in the full conversion below.
        s_keptTileColours[slot][c] = index < count ? PackSurfaceColor(palette[index].rgbRed,
                                                                      palette[index].rgbGreen,
                                                                      palette[index].rgbBlue)
                                                   : 0;
    }
    // Second pass: the codes, top row first, most significant bits first.
    u8* data = s_keptTileData[slot];
    memset(data, 0, KEPT_TILE_BYTES);
    unsigned int pos = 0;
    src = last;
    for (i32 row = 0; row < height; row++, src -= width) {
        for (i32 col = 0; col < width; col++, pos += bits) {
            int c = 0;
            while (indexOf[c] != src[col]) {
                c++;
            }
            data[pos >> 3] |= static_cast<u8>(c << (8 - bits - (pos & 7)));
        }
    }
    s_keptTileBits[slot] = static_cast<u8>(bits);
    return true;
}

// Expands row `row` of kept slot `slot` (width pixels) into s_keptTileRow and returns it.
static const u16* ExpandKeptRow(int slot, i32 row, i32 width) {
    int bits = s_keptTileBits[slot];
    unsigned int mask = (1u << bits) - 1;
    unsigned int pos = static_cast<unsigned int>(row * width * bits);
    const u8* data = s_keptTileData[slot];
    const u16* colours = s_keptTileColours[slot];
    for (i32 x = 0; x < width; x++, pos += bits) {
        s_keptTileRow[x] = colours[(data[pos >> 3] >> (8 - bits - (pos & 7))) & mask];
    }
    return s_keptTileRow;
}

// Copies a kept tile, width x height, to dst (pitch bytes a row).
static void DrawKeptRows(int slot, u8* dst, LONG pitch, i32 width, i32 height) {
    for (i32 row = 0; row < height; row++) {
        CopyTileRow(dst, ExpandKeptRow(slot, row, width), width);
        dst += pitch;
    }
}

// Returns the kept slot of a bitmap of at most KEPT_TILE_PIXELS, packing it into the slot
// used longest ago when it is not kept yet, or -1 if it cannot be kept (PackKeptTile).
static int KeptTileSlot(const BitmapResource* bmp, DWORD count) {
    if (s_keptTileDrops != g_bitmapResourceDrops) {
        // A small resource was freed, so a kept address may now hold another bitmap.
        memset(s_keptTileBitmaps, 0, sizeof(s_keptTileBitmaps));
        s_keptTileDrops = g_bitmapResourceDrops;
    }
    int slot = 0;
    for (int k = 0; k < KEPT_TILES; k++) {
        if (s_keptTileBitmaps[k] == bmp) {
            s_keptTileLastUsed[k] = ++s_keptTileClock;
            NameKeptTile(k, bmp);
            return k;
        }
        if (s_keptTileLastUsed[k] < s_keptTileLastUsed[slot]) {
            slot = k;
        }
    }
    // The slot is about to be overwritten: forget what it held first, so a failed pack
    // leaves no stale name or address pointing at it.
    s_keptTileBitmaps[slot] = NULL;
    s_keptTileImage[slot] = 0;
    if (!PackKeptTile(slot, bmp, count)) {
        return -1;
    }
    s_keptTileBitmaps[slot] = bmp;
    s_keptTileLastUsed[slot] = ++s_keptTileClock;
    NameKeptTile(slot, bmp);
    return slot;
}

// Copies resource `image` to (x, y) of the surface from its kept pixels, as
// CopyResourceBitmap16 would, without finding the resource. Returns false, having done
// nothing, when the resource has no kept tile.
static b32 DrawKeptTileByImage(LPDIRECTDRAWSURFACE surface, u16 image, i32 x, i32 y) {
    if (image == 0 || image >= KEPT_TILE_IMAGES) {
        return false;
    }
    int slot = s_keptSlotOfImage[image] - 1;
    if (slot < 0 || s_keptTileImage[slot] != image) {
        return false;
    }
    i32 width = s_keptTileSize[slot][0], height = s_keptTileSize[slot][1];
    DDSURFACEDESC desc;
    desc.dwSize = sizeof(desc);
    RECT area = {x, y, x + width, y + height};
    if (surface->Lock(&area, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY | DDLOCK_NOSYSLOCK, NULL)
        != DD_OK) {
        return false;
    }
    // at (x, y): only that area was locked
    DrawKeptRows(slot, static_cast<u8*>(desc.lpSurface), desc.lPitch, width, height);
    s_keptTileLastUsed[slot] = ++s_keptTileClock;
    s_lastBitmapWidth = width;
    s_lastBitmapHeight = height;
    surface->Unlock(NULL);
    DDCOLORKEY key;
    ZeroMemory(&key, sizeof(key));
    surface->SetColorKey(DDCKEY_SRCBLT, &key);
    return true;
}
#endif

b32 CopyResourceBitmap16(BitmapResource* bmp, SurfaceSlot* surface, i32 x, i32 y) {
    DDSURFACEDESC desc;
    u16 colors[256];
    DDCOLORKEY key;
    RGBQUAD* palette;
    DWORD count;
    DWORD i;
    i32 row;
    i32 col;
    u8* src;
    u8* dst;
    u8* pixels;
    desc.dwSize = sizeof(desc);
#ifdef GITEN_N64
    // Only the area the bitmap covers is locked, so the copies kept of the surface (the HUD
    // copies the RDP draws from) are brought up to date by that area alone. The pointer
    // returned already points at (x, y).
    RECT area = {x, y, x + bmp->info.biWidth, y + bmp->info.biHeight};
    if ((*surface)->Lock(&area, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY | DDLOCK_NOSYSLOCK, NULL)
        != DD_OK) {
        return false;
    }
#else
    if ((*surface)->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY | DDLOCK_NOSYSLOCK, NULL)
        != DD_OK) {
        return false;
    }
    memset(colors, 0, sizeof(colors));
#endif
    palette = bmp->colors;
    count = bmp->info.biClrUsed;
    if (count == 0) {
        count = 256;
    }
#ifdef GITEN_N64
    int keptSlot = bmp->info.biWidth * bmp->info.biHeight <= KEPT_TILE_PIXELS
                       ? KeptTileSlot(bmp, count)
                       : -1;
    if (keptSlot >= 0) {
        // at (x, y): only that area was locked
        DrawKeptRows(keptSlot, static_cast<u8*>(desc.lpSurface), desc.lPitch,
                     bmp->info.biWidth, bmp->info.biHeight);
        s_lastBitmapWidth = bmp->info.biWidth;
        s_lastBitmapHeight = bmp->info.biHeight;
        (*surface)->Unlock(NULL);
        ZeroMemory(&key, sizeof(key));
        (*surface)->SetColorKey(DDCKEY_SRCBLT, &key);
        return true;
    }
    // Larger pictures: the last palette and its converted colours are kept, and reused when
    // the next picture's palette has the same entries. When the palette is at the same place
    // as last time and no resource has been loaded since, it is the same palette, and even
    // the comparison is skipped.
    extern unsigned int g_bitmapResourceLoads; // in n64/src/emu_files.cpp
    static RGBQUAD s_lastPalette[256];
    static u16 s_lastColors[256];
    static DWORD s_lastCount;
    static const RGBQUAD* s_lastSource;
    static unsigned int s_lastLoads;
    if (palette != s_lastSource || g_bitmapResourceLoads != s_lastLoads || count != s_lastCount) {
        if (count != s_lastCount || memcmp(palette, s_lastPalette, count * sizeof(RGBQUAD)) != 0) {
            memset(s_lastColors, 0, sizeof(s_lastColors));
            for (i = 0; i < count; i++) {
                s_lastColors[i] =
                    PackSurfaceColor(palette[i].rgbRed, palette[i].rgbGreen, palette[i].rgbBlue);
            }
            memcpy(s_lastPalette, palette, count * sizeof(RGBQUAD));
            s_lastCount = count;
        }
        s_lastSource = palette;
        s_lastLoads = g_bitmapResourceLoads;
    }
    src = GetResourceBitmapLastRow(bmp);
    dst = static_cast<u8*>(desc.lpSurface); // at (x, y): only that area was locked
    // Surfaces are 16-bit and the N64 is big-endian, so one 16-bit store writes the same
    // bytes as WriteSurfacePixel16.
    for (row = 0; row < bmp->info.biHeight; row++) {
        u16* out = reinterpret_cast<u16*>(dst);
        for (col = 0; col < bmp->info.biWidth; col++) {
            out[col] = s_lastColors[src[col]];
        }
        dst += desc.lPitch;
        src -= bmp->info.biWidth;
    }
    (void)colors;
    (void)pixels;
#else
    for (i = 0; i < count; i++) {
        colors[i] = PackSurfaceColor(palette[i].rgbRed, palette[i].rgbGreen, palette[i].rgbBlue);
    }
    src = GetResourceBitmapLastRow(bmp);
    dst = static_cast<u8*>(desc.lpSurface) + desc.lPitch * y + x * 2;
    for (row = 0; row < bmp->info.biHeight; row++) {
        pixels = src;
        for (col = 0; col < bmp->info.biWidth * 2; col += 2) {
            WriteSurfacePixel16(dst, col, colors[*pixels]);
            pixels++;
        }
        dst += desc.lPitch;
        src -= bmp->info.biWidth;
    }
#endif
    (*surface)->Unlock(NULL);
    ZeroMemory(&key, sizeof(key));
    (*surface)->SetColorKey(DDCKEY_SRCBLT, &key);
    return true;
}

b32 CopyResourceBitmap8(
    BitmapResource* bmp,
    SurfaceSlot* surface,
    PALETTEENTRY* entries,
    PaletteSlot* palette,
    i32 x,
    i32 y
) {
    DDSURFACEDESC desc;
    HRESULT result;
    DDCOLORKEY key;
    i32 row;
    u8* src;
    u8* dst;
    ConvertBitmapPalette(reinterpret_cast<DWORD*>(bmp->colors), reinterpret_cast<DWORD*>(entries));
    if (g_ddraw->CreatePalette(DDPCAPS_8BIT | DDPCAPS_ALLOW256, entries, palette, NULL) != DD_OK) {
        return false;
    }
    result = (*surface)->SetPalette(*palette);
    if (result != DD_OK) {
        return false;
    }
    desc.dwSize = sizeof(desc);
    if ((*surface)->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY | DDLOCK_NOSYSLOCK, NULL)
        != DD_OK) {
        return false;
    }
    src = GetResourceBitmapLastRow(bmp);
    dst = static_cast<u8*>(desc.lpSurface) + desc.lPitch * y + x;
    for (row = 0; row < bmp->info.biHeight; row++) {
        memcpy(dst, src, bmp->info.biWidth);
        dst += desc.lPitch;
        src -= bmp->info.biWidth;
    }
    (*surface)->Unlock(NULL);
    ZeroMemory(&key, sizeof(key));
    (*surface)->SetColorKey(DDCKEY_SRCBLT, &key);
    return true;
}

#ifdef GITEN_N64
extern "C" int EmuOpenResourceRows(int id, int* width, int* height, unsigned char* colors);
extern "C" void EmuReadResourceRow(unsigned char* row);
extern "C" void EmuCloseResourceRows(void);

// N64 (DECISIONS.md D83): CopyResourceBitmap16 for a bitmap too big for the resource cache,
// drawn row by row straight from the cartridge (n64/src/emu_files.cpp), each row through a
// lock of that row alone. Neither the bitmap (88 KB for the level-up window) nor, on a
// surface kept in strips (D80), a temporary block for a lock of its whole area (177 KB) is
// needed. Returns false, having drawn nothing, for a small bitmap: it takes the ordinary way.
static b32 BlitLargeResourceRows(LPDIRECTDRAWSURFACE surface, u16 image, i32 x, i32 y) {
    i32 width;
    i32 height;
    RGBQUAD palette[256];
    if (!EmuOpenResourceRows(image, &width, &height, reinterpret_cast<unsigned char*>(palette))) {
        return false;
    }
    u16 colors[256];
    for (i32 i = 0; i < 256; i++) {
        colors[i] = PackSurfaceColor(palette[i].rgbRed, palette[i].rgbGreen, palette[i].rgbBlue);
    }
    u8 indices[1024];
    DDSURFACEDESC desc;
    for (i32 row = 0; row < height; row++) {
        EmuReadResourceRow(indices);
        RECT line = {x, y + row, x + width, y + row + 1};
        desc.dwSize = sizeof(desc);
        if (surface->Lock(&line, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY | DDLOCK_NOSYSLOCK, NULL)
            != DD_OK) {
            break;
        }
        u16* out = static_cast<u16*>(desc.lpSurface);
        for (i32 col = 0; col < width; col++) {
            out[col] = colors[indices[col]];
        }
        surface->Unlock(NULL);
    }
    EmuCloseResourceRows();
    DDCOLORKEY key;
    ZeroMemory(&key, sizeof(key));
    surface->SetColorKey(DDCKEY_SRCBLT, &key);
    return true;
}
#endif

#ifdef GITEN_N64
extern "C" int PlatformKeepRowsAsPicture(LPDIRECTDRAWSURFACE s, int w, int h, const u16* colors,
                                         void (*next)(unsigned char* row), int (*restart)(void));

// The bitmap KeepResourceAsPicture is reading, for its restart.
static u16 s_keptPictureImage;

// Reopens the bitmap's rows for PlatformKeepRowsAsPicture's second pass.
static int RestartResourceRows(void) {
    i32 width;
    i32 height;
    RGBQUAD palette[256];
    EmuCloseResourceRows();
    return EmuOpenResourceRows(s_keptPictureImage, &width, &height,
                               reinterpret_cast<unsigned char*>(palette));
}

// N64 (DECISIONS.md D107): a big bitmap drawn whole at (0, 0) onto a blank surface (the windows'
// backgrounds: text planes, CreateTextPlane in fontwin32.cpp) is kept as an 8-bit picture coded
// in runs instead of 16-bit pixels: 3,118 bytes instead of 194,560 for the message window. The
// surface takes 16-bit pixels as before as soon as anything draws into it. Returns false, having
// drawn nothing, when that does not apply.
static b32 KeepResourceAsPicture(LPDIRECTDRAWSURFACE surface, u16 image) {
    i32 width;
    i32 height;
    RGBQUAD palette[256];
    if (!EmuOpenResourceRows(image, &width, &height, reinterpret_cast<unsigned char*>(palette))) {
        return false;
    }
    u16 colors[256];
    for (i32 i = 0; i < 256; i++) {
        colors[i] = PackSurfaceColor(palette[i].rgbRed, palette[i].rgbGreen, palette[i].rgbBlue);
    }
    s_keptPictureImage = image;
    b32 kept = PlatformKeepRowsAsPicture(surface, width, height, colors, EmuReadResourceRow,
                                         RestartResourceRows) != 0;
    EmuCloseResourceRows();
    if (kept) {
        s_lastBitmapWidth = width; // as CopyResourceBitmap16 records it (GetLastBitmapSize)
        s_lastBitmapHeight = height;
        DDCOLORKEY key;
        ZeroMemory(&key, sizeof(key));
        surface->SetColorKey(DDCKEY_SRCBLT, &key);
    }
    return kept;
}
#endif

b32 BlitImage(LPDIRECTDRAWSURFACE surface, u16 image, i32 x, i32 y) {
#ifdef GITEN_N64
    // Paths that do not record the size leave 0, so GetLastBitmapSize never gives an older
    // bitmap's size (DrawMapTile in font.cpp, D130).
    s_lastBitmapWidth = 0;
    s_lastBitmapHeight = 0;
    if (DrawKeptTileByImage(surface, image, x, y)) {
        return true;
    }
    if (x == 0 && y == 0 && KeepResourceAsPicture(surface, image)) {
        return true;
    }
    if (BlitLargeResourceRows(surface, image, x, y)) {
        return true;
    }
#endif
    HRSRC resource = FindResource(NULL, MAKEINTRESOURCE(image), RT_BITMAP);
    BitmapResource* bmp;
    if (resource == NULL) {
        return false;
    }
    bmp = static_cast<BitmapResource*>(LockResource(LoadResource(NULL, resource)));
    if (bmp == NULL) {
        return false;
    }
#ifdef GITEN_N64
    s_blitImage = image; // lets a newly kept tile be found by its number next time
    CopyResourceBitmap16(bmp, &surface, x, y);
    s_blitImage = 0;
#else
    CopyResourceBitmap16(bmp, &surface, x, y);
#endif
    return true;
}

b32 DrawResourceBitmap(IDirectDrawSurface* surface, u16 bitmap) {
    HRSRC resource = FindResource(NULL, MAKEINTRESOURCE(bitmap), RT_BITMAP);
    BitmapResource* bmp;
    HDC dc;
    if (!resource) {
        return false;
    }
    bmp = static_cast<BitmapResource*>(LockResource(LoadResource(NULL, resource)));
    if (!bmp) {
        return false;
    }
    surface->GetDC(&dc);
    SetStretchBltMode(dc, COLORONCOLOR);
    StretchDIBits(
        dc,
        0,
        0,
        bmp->info.biWidth,
        bmp->info.biHeight,
        0,
        0,
        bmp->info.biWidth,
        bmp->info.biHeight,
        bmp->pixels,
        reinterpret_cast<BITMAPINFO*>(bmp),
        DIB_RGB_COLORS,
        SRCCOPY
    );
    surface->ReleaseDC(dc);
    return true;
}

b32 CreatePicture(
    Picture* picture,
    i32 width,
    i32 height,
    i32 surfaceWidth,
    i32 surfaceHeight,
    b32 colorKey
) {
    DDSURFACEDESC primaryDesc;
    DDSURFACEDESC desc;
    DDCOLORKEY key;
    HRESULT result;
    if (picture->surface != NULL) {
        return true;
    }
    primaryDesc.dwSize = sizeof(primaryDesc);
    primaryDesc.dwFlags = DDSD_ALL;
    if (g_primarySurface->GetSurfaceDesc(&primaryDesc) != DD_OK) {
        return false;
    }
    memset(picture, 0, sizeof(*picture));
    InitOffscreenSurfaceDesc(desc, surfaceWidth, surfaceHeight, primaryDesc.ddpfPixelFormat);
    if (g_ddraw->CreateSurface(&desc, &picture->surface, NULL) != DD_OK) {
        return false;
    }
    picture->rect.right = width;
    picture->rect.bottom = height;
    picture->rect.left = picture->rect.top = 0;
    picture->surfaceWidth = surfaceWidth;
    picture->surfaceHeight = surfaceHeight;
    picture->id = 0;
    result = picture->surface->GetSurfaceDesc(&desc);
    if (result == DD_OK) {
        if (IsPalettizedSurface(desc)) {
            key.dwColorSpaceLowValue = key.dwColorSpaceHighValue = colorKey;
        } else {
            ZeroMemory(&key, sizeof(key));
        }
        picture->surface->SetColorKey(DDCKEY_SRCBLT, &key);
    } else if (result == DDERR_INVALIDOBJECT) {
        OutputDebugString("GetSurfaceDesc() returns DDERR_INVALIDOBJECT\n");
    } else if (result == DDERR_INVALIDPARAMS) {
        OutputDebugString("GetSurfaceDesc() returns DDERR_INVALIDPARAMS\n");
    } else {
        OutputDebugString("GetSurfaceDesc() returns UNKNOWN\n");
    }
    return true;
}

b32 LoadPictureFile(Picture* picture, const char* path) {
    BmpFile* bmp = ReadBitmapFile(path);
    if (bmp == NULL) {
        return false;
    }
    LoadBitmapToSurface16(bmp, &picture->surface, NULL);
    picture->rect.left = 0;
    picture->rect.top = 0;
    picture->surfaceWidth = picture->rect.right = bmp->info.biWidth;
    picture->surfaceHeight = picture->rect.bottom = bmp->info.biHeight;
    FreeBitmap(&bmp);
    return true;
}

static float s_textureDiffuse[TEXTURE_SHADE_COUNT][3] = {
    {1.0f, 1.0f, 1.0f},
    {0.0f, 0.0f, 0.0f},
    {1.0f, 1.0f, 1.0f},
};

void ShadeTexture(Texture* texture, TextureShade shade) {
    D3DMATERIAL material;
    HRESULT result;
    if (g_deviceType != D3D_DEVICE_RAMP) {
        return;
    }
    if (texture->materials[shade] != NULL) {
        return;
    }
    result = g_d3d->CreateMaterial(&texture->materials[shade], NULL);
    if (result != D3D_OK) {
        TraceD3DCallError("lpD3D->CreateMaterial() returns ", result);
    }
    result = texture->materials[shade]->GetHandle(g_d3dDevice, &texture->materialHandles[shade]);
    if (result != D3D_OK) {
        TraceD3DCallError("lpTS->material[col]->GetHandle() returns ", result);
    }
    ZeroMemory(&material, sizeof(material));
    material.dwSize = sizeof(material);
    material.dwRampSize = 16;
    material.diffuse.r = s_textureDiffuse[shade][0];
    material.diffuse.g = s_textureDiffuse[shade][1];
    material.diffuse.b = s_textureDiffuse[shade][2];
    material.hTexture = GetTextureHandle(texture);
    material.power = 1.0f;
    if (shade == TEXTURE_SHADE_LIT) {
        material.emissive.r = material.emissive.g = material.emissive.b = 1.0f;
    }
    result = texture->materials[shade]->SetMaterial(&material);
    if (result != D3D_OK) {
        TraceD3DCallError("lpTS->material[col]->SetMaterial() returns ", result);
    }
}

#ifdef GITEN_N64
// Texture residency (n64/src/emu_d3d.cpp, DECISIONS.md D62): a texture registered with its
// source on the cartridge may give its pixels back while it is not near, and has them decoded
// again from there: a "w\..." file, or, for a texture loaded with g_n64TextureFromGfxImage set
// (an NPC's, LoadNpcTexture in treasurebox.c; an enemy frame's, DecodeLayerImageFrames below,
// D105), the gfx image its BMP was decoded from. Other textures from memory keep their pixels. Every texture's pixels live
// with the platform, in bands of at most 32 KB (D87): the texture's own copy (image) holds
// only the header and palette, and the platform copies the pixels from the source bitmap.
extern "C" void PlatformRegisterTexture(DWORD handle, BmpFile* image,
                                        const unsigned char* pixels, const char* file,
                                        int imageNumber);
extern "C" void PlatformReleaseTexture(DWORD handle);
extern "C" int PlatformTexel(DWORD handle, int u, int v);
// Set by LoadTexture around OpenTextureBitmap: the texture will be registered, so its own copy
// needs only the header and palette (D87).
static bool s_n64TextureHeaderOnly;
extern "C" int EmuFindDecodedImage(const void* bmp);
extern "C" {
int g_n64TextureFromGfxImage;
}
#endif

void ReleaseTexture(Texture* texture) {
    i32 shade;
#ifdef GITEN_N64
    PlatformReleaseTexture(texture->handle);
#endif
    ReleaseTextureSurfaces(texture);
    if (g_deviceType == D3D_DEVICE_RAMP) {
        for (shade = 0; shade < TEXTURE_SHADE_COUNT; shade++) {
            ReleaseComObject(texture->materials[shade]);
            texture->materialHandles[shade] = 0;
        }
    }
    if (texture->image != NULL) {
        FreeBlock(texture->image);
        texture->image = NULL;
    }
}

#define TEXTURE_MAX_WIDTH 512
#define TEXTURE_MAX_HEIGHT 256

b32 LoadTexture(Texture* texture, const char* name, b32 fromFile) {
    BmpFile* bmp;
    BITMAPINFOHEADER* header;
    DDSURFACEDESC desc;
    DDSURFACEDESC sourceDesc;
    HRESULT result;
    IDirect3DTexture2** source;

#ifdef GITEN_N64
    s_n64TextureHeaderOnly = true; // registered below, so the copy needs no pixels (D87)
    bmp = OpenTextureBitmap(texture, name, fromFile);
    s_n64TextureHeaderOnly = false;
#else
    bmp = OpenTextureBitmap(texture, name, fromFile);
#endif
    if (bmp == NULL) {
        return false;
    }
    header = &bmp->info;
    ZeroMemory(&desc, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    desc.dwWidth = min(TEXTURE_MAX_WIDTH, header->biWidth);
    desc.dwHeight = min(TEXTURE_MAX_HEIGHT, header->biHeight);
    desc.ddpfPixelFormat = g_textureFormat;
    desc.ddsCaps.dwCaps = g_deviceType != D3D_DEVICE_HAL
                              ? DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY | DDSCAPS_ALLOCONLOAD
                              : DDSCAPS_TEXTURE | DDSCAPS_VIDEOMEMORY | DDSCAPS_ALLOCONLOAD;
    sourceDesc = desc;
    sourceDesc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY;
    source = &texture->source;
    if (IDirectDraw_CreateSurface(g_ddraw, &sourceDesc, &texture->sourceSurface, NULL) != DD_OK) {
        if (fromFile == true) {
            FreeBitmap(&bmp);
        }
        return false;
    }
    IDirectDrawSurface_QueryInterface(
        texture->sourceSurface,
        IID_IDirect3DTexture2,
        reinterpret_cast<void**>(source)
    );
    texture->width = min(TEXTURE_MAX_WIDTH, header->biWidth);
    if (IsPalettizedSurface(desc)) {
        if (!LoadBitmapToSurface8(
                bmp,
                &texture->sourceSurface,
                texture->palette,
                &texture->ddPalette
            )) {
            return false;
        }
        texture->colorKey = BMP_TRANSPARENT_INDEX;
    } else if (!LoadBitmapToSurface16(bmp, &texture->sourceSurface, &texture->colorKey)) {
        return false;
    }
    result = IDirectDraw_CreateSurface(g_ddraw, &desc, &texture->surface, NULL);
    if (result != DD_OK) {
        if (fromFile == true) {
            FreeBitmap(&bmp);
        }
        return false;
    }
    if (IsPalettizedSurface(desc)
        && IDirectDrawSurface_SetPalette(texture->surface, texture->ddPalette) != DD_OK) {
        if (fromFile == true) {
            FreeBitmap(&bmp);
        }
        return false;
    }
#ifndef GITEN_N64
    if (fromFile == true) {
        FreeBitmap(&bmp);
    }
#endif
    if (IDirectDrawSurface_QueryInterface(
            texture->surface,
            IID_IDirect3DTexture2,
            reinterpret_cast<void**>(&texture->texture)
        )
        != DD_OK) {
        return false;
    }
    if (IDirect3DTexture2_Load(texture->texture, texture->source) != D3D_OK) {
        return false;
    }
    if (IDirect3DTexture2_GetHandle(texture->texture, g_d3dDevice, &texture->handle) != D3D_OK) {
        return false;
    }
    ShadeTexture(texture, TEXTURE_SHADE_NORMAL);
    ShadeTexture(texture, TEXTURE_SHADE_LIT);
#ifdef GITEN_N64
    // The pixels come from the source bitmap, which is still held here: the texture's own copy
    // has only the header and palette (OpenTextureBitmap, D87). A file's bitmap is freed after.
    // (The emulated calls above do not fail, so their early returns do not leak it.)
    if (fromFile == true) {
        PlatformRegisterTexture(texture->handle, texture->image, GetBitmapPixels(bmp), name, 0);
        FreeBitmap(&bmp);
    } else {
        PlatformRegisterTexture(texture->handle, texture->image, GetBitmapPixels(bmp), NULL,
                                g_n64TextureFromGfxImage ? EmuFindDecodedImage(name) : 0);
    }
#endif
    return true;
}

BmpFile* OpenTextureBitmap(Texture* texture, const char* name, b32 fromFile) {
    BmpFile* bmp;
    u8* pixels;
    i32 row;
    i32 col;
    if (HasTextureHandle(texture)) {
        return NULL;
    }
    if (fromFile == true) {
        bmp = ReadBitmapFile(name);
        if (bmp == NULL) {
            return NULL;
        }
    } else {
        bmp = reinterpret_cast<BmpFile*>(const_cast<char*>(name));
    }
#ifdef GITEN_N64
    // For LoadTexture, only the header and palette (D87): the pixels go to the platform, in
    // bands (PlatformRegisterTexture). A 256x256 texture's whole copy needed a 64 KB block,
    // which after battles and a floor change was not found (ISSUES.md I-017). A texture opened
    // without being registered (DecodeLayerImageAlt's) keeps the whole copy, as the game reads
    // its pixels for the hotspot test.
    // The header-only copy keeps room for a whole 256-colour palette, which the platform reads
    // (image->colors) even when the file holds fewer colours.
    DWORD size = bmp->file.bfSize;
    if (s_n64TextureHeaderOnly) {
        size = max(bmp->file.bfOffBits, static_cast<DWORD>(sizeof(BmpFile) + 256 * 4));
    }
    texture->image = static_cast<BmpFile*>(AllocClearedLong(1, size));
    if (texture->image == NULL) {
        return NULL;
    }
    memcpy(texture->image, bmp, min(size, bmp->file.bfSize));
#else
    texture->image = static_cast<BmpFile*>(AllocClearedLong(1, bmp->file.bfSize));
    if (texture->image == NULL) {
        return NULL;
    }
    memcpy(texture->image, bmp, bmp->file.bfSize);
#endif
    pixels = GetBitmapPixels(bmp);
    texture->bottomMargin = 0;
    for (row = 0; row < bmp->info.biHeight; row++) {
        for (col = 0; col < bmp->info.biWidth; pixels++, col++) {
            if (*pixels != BMP_TRANSPARENT_INDEX) {
                texture->bottomMargin = row;
                row = bmp->info.biHeight;
                break;
            }
        }
    }
    return bmp;
}

static WorldMapBlitRegion s_worldMapRegions[6] = {
    {0, 0, 112, 36, 176, 164},
    {176, 0, 0, 36, 288, 164},
    {464, 0, 0, 36, 176, 164},
    {0, 164, 112, 0, 176, 164},
    {176, 164, 0, 0, 288, 164},
    {464, 164, 0, 0, 176, 164},
};

void RestoreTexture(Texture* texture) {
    if (texture != NULL && texture->surface != NULL
        && IDirectDrawSurface_IsLost(texture->surface) == DDERR_SURFACELOST) {
        IDirectDrawSurface_Restore(texture->surface);
        IDirect3DTexture2_Load(texture->texture, texture->source);
    }
}

void ShowScenePicture(void) {
    g_scenePicture.visible = true;
}

void LoadScenePicture(BmpFile* bmp, u16 id) {
    if (bmp != NULL) {
        LoadBitmapToSurface16(bmp, &g_scenePicture.surface, NULL);
        g_scenePicture.id = id;
        GetBitmapRect(g_scenePicture.rect, bmp);
        g_scenePicture.visible = true;
    }
}

void ClearSceneSurfaces(void) {
    ClearDisplaySurface(g_scenePicture.surface, NULL);
    ClearDisplaySurface(g_viewCachePicture.surface, NULL);
    GetTextPlane(0)->visible = false;
    g_scenePicture.visible = false;
}

void ClearScenePicture(void) {
    ClearDisplaySurface(g_scenePicture.surface, NULL);
    GetTextPlane(0)->visible = false;
    g_scenePicture.visible = false;
}

static __inline void GetWorldMapBlitRects(i16 slot, RECT* dest, RECT* source) {
    dest->left = s_worldMapRegions[slot].destX;
    dest->top = s_worldMapRegions[slot].destY;
    dest->right = s_worldMapRegions[slot].destX + s_worldMapRegions[slot].width;
    dest->bottom = s_worldMapRegions[slot].destY + s_worldMapRegions[slot].height;
    source->left = s_worldMapRegions[slot].sourceX;
    source->top = s_worldMapRegions[slot].sourceY;
    source->right = s_worldMapRegions[slot].sourceX + s_worldMapRegions[slot].width;
    source->bottom = s_worldMapRegions[slot].sourceY + s_worldMapRegions[slot].height;
}

void LoadWorldMapTile(BmpFile* bmp, i16 slot) {
    if (bmp != NULL && slot <= 5) {
        Picture tile;
        RECT source;
        RECT dest;
        memset(&tile, 0, sizeof(tile));
        CreatePicture(
            &tile,
            bmp->info.biWidth,
            bmp->info.biHeight,
            bmp->info.biWidth,
            bmp->info.biHeight,
            true
        );
        LoadBitmapToSurface16(bmp, &tile.surface, NULL);
        GetWorldMapBlitRects(slot, &dest, &source);
        IDirectDrawSurface_Blt(
            g_scenePicture.surface,
            &dest,
            tile.surface,
            &source,
            DDBLT_WAIT,
            NULL
        );
        g_scenePicture.rect.left = 0;
        g_scenePicture.rect.top = 0;
        g_scenePicture.rect.right = 640;
        g_scenePicture.rect.bottom = 328;
        g_scenePicture.visible = false;
    }
}

void LoadWorldMapOverlay(BmpFile* bmp, i16 slot) {
    if (bmp != NULL && slot <= 5) {
        Picture tile;
        RECT source;
        RECT dest;
        memset(&tile, 0, sizeof(tile));
        CreatePicture(
            &tile,
            bmp->info.biWidth,
            bmp->info.biHeight,
            bmp->info.biWidth,
            bmp->info.biHeight,
            true
        );
        LoadBitmapToSurface16(bmp, &tile.surface, NULL);
        GetWorldMapBlitRects(slot, &dest, &source);
        IDirectDrawSurface_Blt(
            g_viewCachePicture.surface,
            &dest,
            tile.surface,
            &source,
            DDBLT_WAIT | DDBLT_KEYSRC,
            NULL
        );
        g_viewCachePicture.rect.left = 0;
        g_viewCachePicture.rect.top = 0;
        g_viewCachePicture.rect.right = 640;
        g_viewCachePicture.rect.bottom = 328;
    }
}

void LoadWallTextures(i16 wallSet, i16 variant) {
    static const char* s_wallTextureNames[16][4] = {
        {"w\\wall00_0.bmp", "w\\wall00_1.bmp", "w\\wall00_2.bmp", "w\\wall00_3.bmp"},
        {"w\\wall01_0.bmp", "w\\wall01_0.bmp", "w\\wall01_0.bmp", "w\\wall01_0.bmp"},
        {"w\\wall02_0.bmp", "w\\wall02_1.bmp", "w\\wall02_2.bmp", "w\\wall02_0.bmp"},
        {"w\\wall03_0.bmp", "w\\wall03_1.bmp", "w\\wall03_0.bmp", "w\\wall03_1.bmp"},
        {"w\\wall04_0.bmp", "w\\wall04_1.bmp", "w\\wall04_2.bmp", "w\\wall04_0.bmp"},
        {"w\\wall05_0.bmp", "w\\wall05_0.bmp", "w\\wall05_0.bmp", "w\\wall05_0.bmp"},
        {"w\\wall06_0.bmp", "w\\wall06_1.bmp", "w\\wall06_2.bmp", "w\\wall06_3.bmp"},
        {"w\\wall07_0.bmp", "w\\wall07_0.bmp", "w\\wall07_0.bmp", "w\\wall07_0.bmp"},
        {"w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp"},
        {"w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp"},
        {"w\\wall10_0.bmp", "w\\wall10_0.bmp", "w\\wall10_0.bmp", "w\\wall10_0.bmp"},
        {"w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp"},
        {"w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp"},
        {"w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp"},
        {"w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp"},
        {"w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp", "w\\wall08_0.bmp"},
    };
    GZ_ENUM_LOCAL(MapAreaId, u8) area;
    u8 level;
    ReleaseTexture(&g_roomTexture);
    g_fixedLighting = false;
    if ((wallSet & 0xf) == WALL_TEXTURE_UNLIT) {
        g_fixedLighting = true;
    }
    if (wallSet == WALL_TEXTURE_MAP_OVERRIDE) {
        area = GetMapArea();
        level = GetMapLevel();
        if ((area == MAP_AREA_CHIYODA_LINE && level > 1)
            || (area == MAP_AREA_HIBIYA_LINE && level < 4)) {
            LoadTexture(&g_roomTexture, "w\\wall11_0.bmp", true);
            return;
        }
    }
    LoadTexture(&g_roomTexture, s_wallTextureNames[wallSet & 0xf][variant & 3], true);
}

b16 DecodeLayerImage(BmpFile* data, i16 layer, i32 size) {
    b32 loaded = true;
    BmpFile* bmp = data;
    i32 frame;
    u32 consumed;
    u32 bitmapSize;
    if (data == NULL) {
        return loaded;
    }
    for (frame = 0; frame < ENEMY_TEXTURE_FRAMES; frame++) {
        ReleaseTexture(&g_enemyTextures[layer][frame]);
    }
    consumed = 0;
    for (frame = 0; frame < ENEMY_TEXTURE_FRAMES; frame++) {
        if (consumed > size) {
            break;
        }
        bitmapSize = bmp->file.bfSize;
        if (!LoadTexture(
                &g_enemyTextures[layer][frame],
                reinterpret_cast<const char*>(bmp),
                false
            )) {
            loaded = false;
        }
        bmp = reinterpret_cast<BmpFile*>(reinterpret_cast<u8*>(bmp) + bitmapSize);
        consumed += bitmapSize;
    }
    if (!loaded) {
        for (frame = 0; frame < ENEMY_TEXTURE_FRAMES; frame++) {
            Texture* texture = &g_enemyTextures[layer][frame];
            ReleaseTextureSurfaces(texture);
        }
    }
    return loaded;
}

#ifdef GITEN_N64
extern "C" long EmuImageSizeAt(FILE* fp); // n64/src/emu_files.cpp

// N64 (DECISIONS.md D78): DecodeLayerImage for a layer file still open in fp (`size` bytes),
// read one frame at a time. The file is five 256x256 8-bit frames, 333 KB in all; reading it
// whole needed that in one block, which after several battles the heaps no longer had (1.3 MB
// free in pieces). One frame (about 66 KB) is read, made into its texture (LoadTexture copies
// it) and freed before the next. The textures are released first, as their memory can then
// serve the frames. Returns false, having read nothing, if fp is not made of ROM images; the
// caller then reads the whole file as before.
b16 DecodeLayerImageFrames(FILE* fp, i16 layer, i32 size) {
    b32 loaded = true;
    i32 frame;
    u32 consumed = 0;
    if (EmuImageSizeAt(fp) <= 0) {
        return false;
    }
    for (frame = 0; frame < ENEMY_TEXTURE_FRAMES; frame++) {
        ReleaseTexture(&g_enemyTextures[layer][frame]);
    }
    for (frame = 0; frame < ENEMY_TEXTURE_FRAMES; frame++) {
        // DecodeLayerImage stops once past the file's end; here a frame must also be whole.
        if (consumed >= static_cast<u32>(size)) {
            break;
        }
        long bytes = EmuImageSizeAt(fp);
        if (bytes <= 0) {
            loaded = false;
            break;
        }
        void* bmp = AllocClearedLong(1, bytes);
        if (fread(bmp, bytes, 1, fp) != 1) {
            FreeBlock(bmp);
            loaded = false;
            break;
        }
        // The frame was decoded whole from its gfx image (n64_fopen's chain files record it), so
        // the texture is registered with that image as its source: while walking, the platform
        // gives its pixels back after two seconds unused and decodes them again when it is drawn
        // (D62, D105). Without a source the ten enemy textures (640 KB) stayed resident between
        // battles: a soak's out-of-memory census found them unused for minutes (MEMORY_SAVINGS.md).
        g_n64TextureFromGfxImage = 1;
        if (!LoadTexture(&g_enemyTextures[layer][frame], static_cast<const char*>(bmp), false)) {
            loaded = false;
        }
        g_n64TextureFromGfxImage = 0;
        FreeBlock(bmp);
        consumed += static_cast<u32>(bytes);
    }
    if (!loaded) {
        for (frame = 0; frame < ENEMY_TEXTURE_FRAMES; frame++) {
            ReleaseTextureSurfaces(&g_enemyTextures[layer][frame]);
        }
    }
    return true;
}
#endif

void DecodeLayerImageAlt(BmpFile* data, i16 layer, i32 size) {
    BmpFile* bmp;
    i32 frame;
    u32 consumed;
    u32 bitmapSize;
    if (g_enemyPictures[0].id != 0) {
        return;
    }
    bmp = data;
    if (bmp == NULL) {
        return;
    }
    for (frame = 0; frame < ENEMY_TEXTURE_FRAMES; frame++) {
        ReleaseTexture(&g_enemyTextures[layer][frame]);
    }
    consumed = 0;
    for (frame = 0; frame < ENEMY_TEXTURE_FRAMES; frame++) {
        if (consumed > size) {
            break;
        }
        bitmapSize = bmp->file.bfSize;
        OpenTextureBitmap(
            &g_enemyTextures[layer][frame],
            reinterpret_cast<const char*>(bmp),
            false
        );
        bmp = reinterpret_cast<BmpFile*>(reinterpret_cast<u8*>(bmp) + bitmapSize);
        consumed += bitmapSize;
    }
    consumed = 0;
    for (frame = 0; frame < 6; frame++) {
        if (consumed > size) {
            break;
        }
        bmp = data;
        bitmapSize = bmp->file.bfSize;
        LoadBitmapToSurface16(bmp, &g_enemyPictures[frame].surface, NULL);
        data = reinterpret_cast<BmpFile*>(reinterpret_cast<u8*>(data) + bitmapSize);
        consumed += bitmapSize;
    }
}

void LoadObjectTexture(void* image, i16 slot) {
    if (slot < 0 || slot > OBJECT_TEXTURE_COUNT - 1) {
        return;
    }
    if (image == NULL) {
        ReleaseTexture(&g_objectTextures[slot]);
        LoadTexture(&g_objectTextures[slot], "w\\npc.bmp", true);
    } else {
        ReleaseTexture(&g_objectTextures[slot]);
        LoadTexture(&g_objectTextures[slot], static_cast<const char*>(image), false);
    }
}

void ReleaseObjectTextures(void) {
    i32 slot;
    for (slot = 0; slot < OBJECT_TEXTURE_COUNT; slot++) {
        ReleaseTexture(&g_objectTextures[slot]);
    }
}

static RECT s_cursorPreviewRect = {8, 8, 119, 119};

i16 HitTestWorldMap(i16 x, i16 y, i16 layer) {
    i32 index = LayerIndexAtPoint(x, y);
    u16 color;
    i32 result;
    if (index >= 0 && g_layerStack[index]->slot != SCREEN_LAYER_AUTOMAP) {
        return WORLD_MAP_HIT_NONE;
    }
    result = WORLD_MAP_HIT_NONE;
    if (index < 0) {
        if (layer & 1) {
            color = ReadSurfaceWord(g_viewCachePicture.surface, x, y, 640);
        } else {
            color = ReadSurfaceWord(g_scenePicture.surface, x, y, 640);
        }
    } else {
        x -= g_layerStack[index]->x;
        y -= g_layerStack[index]->y;
        result = WORLD_MAP_HIT_AUTOMAP_LAYER;
        color = ReadSurfaceWord(g_layerStack[index]->canvas, x, y, 128);
    }
    if (color == g_markerColors[0].color) {
        result |= WORLD_MAP_HIT_MARKER_COLOR;
    } else if (color == g_markerColors[2].color) {
        result |= WORLD_MAP_HIT_MARKER_COLOR;
    } else if (color == g_markerColors[3].color) {
        result |= WORLD_MAP_HIT_MARKER_COLOR;
    } else if (color == g_markerColors[1].color) {
        result |= WORLD_MAP_HIT_MARKER_COLOR;
    } else {
        result = WORLD_MAP_HIT_NONE;
    }
    return result;
}

b16 IsWorldMapMarkerNearEdge(i16 x, i16 y) {
    i16 slot = GetWorldMapMarker(&x, &y);
    if (slot >= 0 && slot < MAP_SCREEN_COUNT) {
        x += g_mapScreenOffsets[slot].x;
        y += g_mapScreenOffsets[slot].y;
        if (x < 16 || x > 624) {
            return true;
        }
        if (y < 16 || y > 312) {
            return true;
        }
    }
    return false;
}

u8 ReadWorldMapTileCode(i16 x, i16 y, i16 slot, i16 layer) {
    u16 color;
    if (slot < 0) {
        return 0;
    }
    if (slot > 5) {
        return 0;
    }
    x += g_mapScreenOffsets[slot].x;
    y += g_mapScreenOffsets[slot].y;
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
    if (layer & 1) {
        color = ReadSurfaceWord(g_viewCachePicture.surface, x, y, 640);
    } else {
        color = ReadSurfaceWord(g_scenePicture.surface, x, y, 640);
    }
    if (color == g_markerColors[0].color) {
        return 15;
    }
    if (color == g_markerColors[2].color) {
        return 4;
    }
    if (color == g_markerColors[3].color) {
        return 5;
    }
    if (color == g_markerColors[1].color) {
        return 2;
    }
    return 0;
}

void DrawWorldMapCursor(i16 x, i16 y, i16 layer) {
    RECT source;
    if (LayerIndexAtPoint(x, y) >= 0) {
        return;
    }
    source.left = x - 7;
    source.top = y - 7;
    source.right = source.left + 13;
    source.bottom = source.top + 13;
    if (source.left < 0) {
        source.left = 0;
        source.right = 13;
    } else if (source.right >= 640) {
        source.right = 639;
        source.left = 626;
    }
    if (source.top < 0) {
        source.top = 0;
        source.bottom = 13;
    } else if (source.bottom >= 328) {
        source.bottom = 327;
        source.top = 314;
    }
    g_screenLayers[SCREEN_LAYER_AUTOMAP]
        ->canvas->Blt(NULL, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
    if (layer & 1) {
        g_screenLayers[SCREEN_LAYER_AUTOMAP]->canvas->Blt(
            &s_cursorPreviewRect,
            g_viewCachePicture.surface,
            &source,
            DDBLT_KEYSRC,
            NULL
        );
    } else {
        g_screenLayers[SCREEN_LAYER_AUTOMAP]->canvas->Blt(
            &s_cursorPreviewRect,
            g_scenePicture.surface,
            &source,
            DDBLT_KEYSRC,
            NULL
        );
    }
}

void ScreenToAutomapCell(i16* x, i16* y) {
    *x += -8 - g_screenLayers[SCREEN_LAYER_AUTOMAP]->x;
    *y += -8 - g_screenLayers[SCREEN_LAYER_AUTOMAP]->y;
    if (*x < 0) {
        *x = 0;
    }
    if (*x >= 0x70) {
        *x = 0x6f;
    }
    if (*y < 0) {
        *y = 0;
    }
    if (*y >= 0x70) {
        *y = 0x6f;
    }
    *x = *x / 8 - 7;
    *y = *y / 8 - 7;
}

void ClearSelectedHotspot(void) {
    g_selectedHotspot = HOTSPOT_NONE;
}

void SetSelectedHotspot(i32 index) {
    g_selectedHotspot = index;
}

i16 GetSelectedHotspotValue(void) {
    if (g_selectedHotspot < 0) {
        return FIELD_OBJECT_INDEX_NONE;
    }
    return GetHotspot(g_selectedHotspot)->value;
}

i16 GetSelectedHotspotObject(void) {
    if (g_selectedHotspot < 0) {
        return FIELD_OBJECT_INDEX_NONE;
    }
    if (g_screenLayers[SCREEN_LAYER_PANEL]->visible) {
        return FIELD_OBJECT_INDEX_NONE;
    }
    return GetHotspot(g_selectedHotspot)->value;
}

b16 HasHotspotTo(i16 x, i16 y) {
    u32 i;
    for (i = 0; i < g_hotspotCount; i++) {
        if (GetHotspot(i)->kind == HOTSPOT_TARGET && GetHotspot(i)->targetX == x
            && GetHotspot(i)->targetY == y) {
            return true;
        }
    }
    return false;
}

i16 CountFieldObjects(void) {
    char buffer[128];
    i16 count = IsAbortPending();
    if (count) {
        SetAbortPending(false);
        count = -1;
    } else if (g_renderMode == RENDER_MODE_VIEW) {
        u32 i;
        sprintf(buffer, "\nobjcnt = %d\n", g_hotspotCount);
        OutputDebugString(buffer);
        for (i = 0; i < g_hotspotCount; i++) {
            if (GetHotspot(i)->kind == HOTSPOT_TARGET) {
                count++;
            }
        }
    } else {
        count = CountActiveObjects();
    }
    return count;
}

void UnplaceAllSprites(void) {
    i32 slot;
    for (slot = 0; slot < SPRITE_SLOT_COUNT; slot++) {
        g_spriteOrder[slot] = SPRITE_UNPLACED;
        SetSpriteSlotFrame(GetSpriteSlot(slot), SPRITE_UNPLACED);
    }
}

void UnplaceSprite(i16 slot) {
    i16 order;
    if (slot < 0 && slot > SPRITE_SLOT_COUNT - 1) {
        return;
    }
    GetSpriteSlot(slot)->group = 0;
    SetSpriteSlotFrame(GetSpriteSlot(slot), SPRITE_UNPLACED);
    GetSpriteSlot(slot)->x = 0;
    GetSpriteSlot(slot)->y = 0;
    for (order = 0; order < SPRITE_SLOT_COUNT; order++) {
        if (g_spriteOrder[order] == slot) {
            memmove(
                &g_spriteOrder[order],
                &g_spriteOrder[order + 1],
                SPRITE_SLOT_COUNT - 1 - order
            );
            g_spriteOrder[SPRITE_SLOT_COUNT - 1] = SPRITE_UNPLACED;
            return;
        }
    }
}

void PlaceSprite(i16 id, i16 slot, i16 frame, i16 x, i16 y) {
    i16 order;
    if (slot < 0 || slot > SPRITE_SLOT_COUNT - 1) {
        return;
    }
    GetSpriteSlot(slot)->group = id;
    SetSpriteSlotFrame(GetSpriteSlot(slot), frame);
    GetSpriteSlot(slot)->x = x * 8;
    GetSpriteSlot(slot)->y = y;
    for (order = 0; order < SPRITE_SLOT_COUNT; order++) {
        if (g_spriteOrder[order] == SPRITE_UNPLACED) {
            g_spriteOrder[order] = slot;
            return;
        }
    }
}

b16 IsSpritePlaced(i16 slot) {
    return GetSpriteSlotFrame(GetSpriteSlot(slot)) != SPRITE_UNPLACED;
}

void FreeSpriteImages(i16 slot) {
    i32 frame;
    if (slot < 0 || slot > SPRITE_GROUP_COUNT - 1) {
        return;
    }
    for (frame = 0; frame < SPRITE_FRAME_COUNT; frame++) {
        ReleaseComObject(GetSpriteFramePicture(slot, frame)->surface);
        GetSpriteFramePicture(slot, frame)->visible = false;
    }
}

b16 IsSpriteFrameLoaded(i16 slot, i16 frame) {
    if (IsSpriteFrameIndexOutOfRange(slot, frame)) {
        return false;
    }
    if (GetSpriteFramePicture(slot, frame)->surface == NULL) {
        return false;
    }
    return GetSpriteFramePicture(slot, frame)->visible != false;
}

void LoadSpriteFrames(BmpFile* data, i16 slot, i16 image, i32 size) {
    BmpFile* bmp;
    i32 frame;
    i32 width;
    i32 height;
    i32 displayWidth;
    i32 displayHeight;
    if (slot < 0 || slot > SPRITE_GROUP_COUNT - 1 || data == NULL) {
        return;
    }
    bmp = data;
    for (frame = 0; frame < SPRITE_FRAME_COUNT; frame++) {
        width = bmp->info.biWidth;
        height = bmp->info.biHeight;
        displayWidth = width;
        displayHeight = height;
        if (image >= 0x2000 && image < 0x3000 && (image & 0xf) == SPRITE_IMAGE_HALF_SIZE) {
            displayWidth /= 2;
            displayHeight /= 2;
        }
        if (!CreatePicture(
                GetSpriteFramePicture(slot, frame),
                displayWidth,
                displayHeight,
                width,
                height,
                false
            )) {
            return;
        }
        GetSpriteFramePicture(slot, frame)->id = image;
        LoadBitmapToSurface16(bmp, &GetSpriteFramePicture(slot, frame)->surface, NULL);
        bmp = GetNextBitmap(bmp);
        if (reinterpret_cast<u8*>(data) + size <= reinterpret_cast<u8*>(bmp)) {
            return;
        }
    }
}

static EffectImageCode s_effectImage = {0};
static i16 s_effectShotX = 0;
static i16 s_effectShotY = 0;
static i16 s_effectShotZ = 0;

#define CacheEffectFrame(bitmap, imageCode)                                                        \
    do {                                                                                           \
        if (EffectImagesDiffer(s_effectImage, imageCode)) {                                        \
            LoadBitmapToSurface16(bitmap, &g_effectFramePicture.surface, NULL);                    \
            s_effectImage = (imageCode);                                                           \
        }                                                                                          \
    } while (0)

#define SetEffectSurfaceColorKey(surface)                                                          \
    DDSURFACEDESC desc;                                                                            \
    DDCOLORKEY key;                                                                                \
    key.dwColorSpaceLowValue = key.dwColorSpaceHighValue = 0;                                      \
    desc.dwSize = sizeof(desc);                                                                    \
    desc.dwFlags = DDSD_ALL;                                                                       \
    if ((surface)->GetSurfaceDesc(&desc) == DD_OK && IsPalettizedSurface(desc)) {                  \
        key.dwColorSpaceLowValue = key.dwColorSpaceHighValue = BMP_TRANSPARENT_INDEX;              \
    }                                                                                              \
    (surface)->SetColorKey(DDCKEY_SRCBLT, &key)

#ifdef GITEN_N64
// The effect overlay without its picture (DECISIONS.md D65). Windows draws each step's effect
// sprites (attacks, spells, the fusion animation) into g_backdropPicture, a 640x480 picture
// cleared to its colour key, and keys that picture over the screen whenever a frame is drawn
// (BlitFieldBackground, DrawSceneOverlay). Its pixels need 614,400 bytes in one block, which a
// battle in the dungeon does not have. Here the step records the sprite blits instead, and
// drawing a frame replays them onto the screen in the same order with the same colour key, which
// gives the same pixels: the overlay held nothing but these sprites over its key colour.
// A step clears the list first (ClearEffectLayer) and draws at most 32 sprites
// (ClampEffectCount). The sprites' bitmaps stay loaded while they are listed: freeing an effect
// image set or the fusion animation image clears the effect layer first.
struct EffectOverlaySprite {
    BmpFile* bmp;
    EffectImageCode code;
    RECT dest;
    RECT source;
};
static const i32 EFFECT_OVERLAY_SPRITES = 32;
static EffectOverlaySprite s_effectOverlay[EFFECT_OVERLAY_SPRITES];
static i32 s_effectOverlayCount;

static void AddEffectOverlaySprite(BmpFile* bmp, EffectImageCode code, const RECT& dest,
                                   const RECT& source) {
    if (s_effectOverlayCount < EFFECT_OVERLAY_SPRITES) {
        EffectOverlaySprite& sprite = s_effectOverlay[s_effectOverlayCount++];
        sprite.bmp = bmp;
        sprite.code = code;
        sprite.dest = dest;
        sprite.source = source;
    }
}

// Draws the listed sprites onto target, where Windows keyed the overlay picture over it. Each
// sprite's bitmap is loaded into g_effectFramePicture again only when it differs from the one
// already there (CacheEffectFrame).
void DrawEffectOverlay(IDirectDrawSurface* target) {
    for (i32 i = 0; i < s_effectOverlayCount; i++) {
        EffectOverlaySprite& sprite = s_effectOverlay[i];
        CacheEffectFrame(sprite.bmp, sprite.code);
        DDBLTFX fx;
        InitEffectBlitFx(fx, sprite.code);
        target->Blt(&sprite.dest, g_effectFramePicture.surface, &sprite.source,
                    DDBLT_DDFX | DDBLT_KEYSRC, &fx);
    }
}
#endif

void ClearEffectLayer(i16 unused) {
#ifdef GITEN_N64
    s_effectOverlayCount = 0;
#else
    ClearDisplaySurface(g_backdropPicture.surface, NULL);
#endif
    GetShotPosition(&s_effectShotX, &s_effectShotY, &s_effectShotZ);
    s_effectImage.frame = 0xfff;
}

static i16 s_effectLateralOffsets[4] = {60, 0, 0, 0};
static i16 s_effectHeightOffsets[4] = {0, 80, 56, 55};

void DrawProjectedEffectSprite(EffectImageCode code, i16 x, i16 y) {
    i16 screenX;
    i16 screenY;
    i16 frame = ProjectEffectFrame(x, y, &screenX, &screenY);
    i32 size;
    BmpFile* bmp = GetEffectFrame(&size, frame);
    i16 left;
    i16 right;
    i16 top;
    i16 bottom;
    RECT dest;
    RECT source;
    float scaleX;
    float scaleY;
    for (u16 i = 0; i < code.frame; i++) {
        if (!HasBitmapFileSignature(&bmp->file)) {
            return;
        }
        u32 imageSize = bmp->file.bfSize;
        if (size <= imageSize) {
            break;
        }
        bmp = GetNextBitmap(bmp);
        size -= imageSize;
    }
    if (!HasBitmapFileSignature(&bmp->file)) {
        return;
    }
    CacheEffectFrame(bmp, code);
    left = GetEffectBitmapOffsetX(bmp) * 8;
    top = GetEffectBitmapOffsetY(bmp) * 8;
    const u16 dimensions = bmp->file.bfReserved2;
    const i32 width = LOBYTE(dimensions) * 8;
    const i32 height = HIBYTE(dimensions) * 8;
    if (code.mirrorHorizontal) {
        left = -1 - left;
        right = left - width + 1;
    } else {
        right = left + width - 1;
    }
    if (code.mirrorVertical) {
        top = -1 - top;
        bottom = top - height + 1;
    } else {
        bottom = top + height - 1;
    }
    left += screenX;
    right += screenX;
    top += screenY;
    bottom += screenY;
    SortShortPair(&left, &right);
    SortShortPair(&top, &bottom);
    if (screenX & 7) {
        right++;
    }
    if (left < 0) {
        left = 0;
    }
    if (right > 639) {
        right = 639;
    }
    if (top < 0) {
        top = 0;
    }
    if (bottom > 327) {
        bottom = 327;
    }
    if (left > right || top > bottom) {
        return;
    }
    if (static_cast<i16>(GetEffectImageBase()) == EFFECT_IMAGE_LATERAL_ADJUST && code.frame == 0) {
        dest.left = screenX < 320 ? left + s_effectLateralOffsets[frame / 2]
                                  : left - s_effectLateralOffsets[frame / 2];
        dest.right = screenX < 320 ? right + s_effectLateralOffsets[frame / 2]
                                   : right - s_effectLateralOffsets[frame / 2];
    } else {
        dest.left = left;
        dest.right = right;
    }
    dest.top = top + s_effectHeightOffsets[GetShotPower()];
    dest.bottom = dest.top + bottom - top;
    source.left = source.top = 0;
    source.right = bmp->info.biWidth;
    source.bottom = bmp->info.biHeight;
    scaleX = static_cast<float>(dest.right - dest.left) / bmp->info.biWidth;
    scaleY = static_cast<float>(dest.bottom - dest.top) / bmp->info.biHeight;
    if (dest.left < 0) {
        source.left = -dest.left / scaleX;
        dest.left = 0;
    }
    if (dest.top < 0) {
        source.top = -dest.top / scaleY;
        dest.top = 0;
    }
    if (dest.right > SCREEN_WIDTH) {
        source.right = (dest.right - SCREEN_WIDTH) / scaleX;
        source.right = bmp->info.biWidth - source.right;
        dest.right = SCREEN_WIDTH;
    }
    if (dest.bottom > VIEW_HEIGHT) {
        if (code.mirrorVertical) {
            source.top = (dest.bottom - VIEW_HEIGHT) / scaleY;
        } else {
            source.bottom =
                bmp->info.biHeight - static_cast<i32>((dest.bottom - VIEW_HEIGHT) / scaleY);
        }
        dest.bottom = VIEW_HEIGHT;
    }
#ifdef GITEN_N64
    AddEffectOverlaySprite(bmp, code, dest, source);
#else
    DDBLTFX fx;
    InitEffectBlitFx(fx, code);
    g_backdropPicture.surface
        ->Blt(&dest, g_effectFramePicture.surface, &source, DDBLT_DDFX | DDBLT_KEYSRC, &fx);
    SetEffectSurfaceColorKey(g_backdropPicture.surface);
#endif
}

void DrawScreenEffectSprite(BmpFile* imageData, EffectImageCode code, i16 x, i16 y) {
    BmpFile* bmp = imageData;
    for (u16 i = 0; i < code.frame; i++) {
        if (!HasBitmapFileSignature(&bmp->file)) {
            return;
        }
        bmp = GetNextBitmap(bmp);
    }
    if (!HasBitmapFileSignature(&bmp->file)) {
        return;
    }
    CacheEffectFrame(bmp, code);
    i16 screenX;
    i16 screenY;
    GetScriptAnimationPosition(x, y, &screenX, &screenY);
    RECT dest;
    RECT source;
    source.left = source.top = 0;
    source.right = bmp->info.biWidth;
    source.bottom = bmp->info.biHeight;
    const i8 horizontalOffset = GetEffectBitmapOffsetX(bmp);
    dest.left = screenX + horizontalOffset * 8;
    const i8 verticalOffset = GetEffectBitmapOffsetY(bmp);
    const i32 topOffset = verticalOffset - bmp->info.biHeight / 2;
    dest.top = (screenY + topOffset) * 11 / 10;
    dest.right = dest.left + bmp->info.biWidth;
    dest.bottom = dest.top + bmp->info.biHeight * 11 / 10;
    if (dest.left < 0) {
        source.left = -dest.left;
        dest.left = 0;
    }
    if (dest.top < 0) {
        dest.bottom -= dest.top;
        dest.top = 0;
    }
    if (dest.right > SCREEN_WIDTH) {
        source.right = bmp->info.biWidth - dest.right + SCREEN_WIDTH;
        dest.right = SCREEN_WIDTH;
    }
    if (dest.bottom > SCREEN_HEIGHT) {
        source.bottom = (bmp->info.biHeight - dest.bottom + SCREEN_HEIGHT) * 10 / 11;
        dest.bottom = SCREEN_HEIGHT;
    }
#ifdef GITEN_N64
    AddEffectOverlaySprite(bmp, code, dest, source);
#else
    DDBLTFX fx;
    InitEffectBlitFx(fx, code);
    g_backdropPicture.surface
        ->Blt(&dest, g_effectFramePicture.surface, &source, DDBLT_DDFX | DDBLT_KEYSRC, &fx);
    SetEffectSurfaceColorKey(g_backdropPicture.surface);
#endif
}

void CopySurfaceSquare(IDirectDrawSurface* dest, IDirectDrawSurface* source, i32 size) {
    HDC destDC;
    HDC sourceDC;
    DDSURFACEDESC desc;
    DDCOLORKEY key;
    u16 color;
    dest->GetDC(&destDC);
    source->GetDC(&sourceDC);
    StretchBlt(destDC, 0, 0, size, size, sourceDC, 0, 0, size, size, SRCCOPY);
    dest->ReleaseDC(destDC);
    source->ReleaseDC(sourceDC);
    ZeroMemory(&desc, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS;
    desc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY;
    dest->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_READONLY | DDLOCK_NOSYSLOCK, NULL);
    color = *static_cast<u16*>(desc.lpSurface);
    dest->Unlock(desc.lpSurface);
    key.dwColorSpaceLowValue = key.dwColorSpaceHighValue = color;
    dest->SetColorKey(DDCKEY_SRCBLT, &key);
}

#define ClampHotspotTexel(value, extent)                                                           \
    do {                                                                                           \
        if ((value) < 0) {                                                                         \
            (value) = 0;                                                                           \
        } else if ((value) > (extent) - 1) {                                                       \
            (value) = (extent) - 1;                                                                \
        }                                                                                          \
    } while (0)

b32 ClickHotspotAt(const i32 x, const i32 y) {
    if (GetTextPlane(0)->visible) {
        return false;
    }
    if (y > VIEW_HEIGHT - 1) {
        return false;
    }
    i32 hit = HOTSPOT_NONE;
    const GZ_ENUM_LOCAL(ViewDirection, i16) direction = GetMapPosition()->direction;
    for (i32 i = g_hotspotCount - 1; i >= 0; i--) {
        const Hotspot* candidate = GetHotspot(i);
        if (candidate->rect.left > x || candidate->rect.right <= x || candidate->rect.top > y
            || candidate->rect.bottom <= y) {
            continue;
        }
        const Texture* texture = candidate->texture;
#ifndef GITEN_N64
        const u8* pixels = GetBitmapPixels(texture->image);
#endif
        const u32 width = texture->width;
        const u32 height = min(256, width);
        i32 u = (x - candidate->rect.left) * width / (candidate->rect.right - candidate->rect.left);
        i32 v =
            height
            - (y - candidate->rect.top) * height / (candidate->rect.bottom - candidate->rect.top)
            - 1;
        ClampHotspotTexel(u, texture->width);
        ClampHotspotTexel(v, static_cast<i32>(height));
#ifdef GITEN_N64
        // A registered texture keeps its pixels with the platform (D62, D87); one that is not
        // (DecodeLayerImageAlt's) keeps them in its own copy.
        // -2: registered but its pixels could not be had, counted as not transparent.
        i32 texel = PlatformTexel(texture->handle, u, v);
        if (texel == -1) {
            texel = GetBitmapPixels(texture->image)[v * width + u];
        }
        if (texel == BMP_TRANSPARENT_INDEX) {
            continue;
        }
#else
        if (pixels[v * width + u] == BMP_TRANSPARENT_INDEX) {
            continue;
        }
#endif
        if (hit != HOTSPOT_NONE) {
            const Hotspot* selected = GetHotspot(hit);
            i32 candidateCoord;
            i32 selectedCoord;
            switch (direction) {
                case VIEW_NORTH:
                    selectedCoord = selected->targetY;
                    candidateCoord = candidate->targetY;
                    goto nearerGreater;
                case VIEW_EAST:
                    selectedCoord = selected->targetX;
                    candidateCoord = candidate->targetX;
                    goto nearerLess;
                case VIEW_SOUTH:
                    selectedCoord = selected->targetY;
                    candidateCoord = candidate->targetY;
                    goto nearerLess;
                default:
                    selectedCoord = selected->targetX;
                    candidateCoord = candidate->targetX;
                    goto nearerGreater;
                nearerGreater:
                    if (candidateCoord > selectedCoord) {
                        hit = i;
                    }
                    break;
                nearerLess:
                    if (candidateCoord < selectedCoord) {
                        hit = i;
                    }
                    break;
            }
        } else {
            hit = i;
        }
    }
    if (hit < 0) {
        return false;
    }
    const Hotspot* hotspot = GetHotspot(hit);
    switch (hotspot->kind) {
        case HOTSPOT_BOX:
            StartBoxScene(static_cast<TreasureBox*>(hotspot->data));
            return true;
        case HOTSPOT_NPC:
            StartNpcScene(static_cast<AreaNpc*>(hotspot->data));
            return true;
        case HOTSPOT_TARGET:
            if (hit == g_selectedHotspot) {
                TalkCommand();
                return true;
            }
            if (!AnyObjectInReach() || IsPartyAt(hotspot->targetX, hotspot->targetY)) {
                g_selectedHotspot = hit;
            }
            break;
    }
    return true;
}
