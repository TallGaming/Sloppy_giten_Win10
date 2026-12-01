#ifndef GITEN_GFX_SCENE_H
#define GITEN_GFX_SCENE_H

#include <rva.h>

#include <EnumDomain.h>
#include <Gfx/Bitmap.h>
#include <Gfx/Picture.h>
#include <Gfx/ScreenLayer.h>

extern Picture g_scenePicture;

extern Picture g_viewCachePicture;

void ShowScenePicture(void);
void LoadScenePicture(BmpFile* bmp, u16 id);
void ClearScenePicture(void);

#ifdef GITEN_N64
// Only the header and palette of a ROM image are read (src/Gfx/vram.c, DECISIONS.md D67).
#define LoadRequestedScenePicture(request, mode)                                                   \
    do {                                                                                           \
        void* imageData = LoadImageRequestHeader(&(request), (mode));                              \
        LoadScenePicture(imageData, (request).file);                                               \
        FreeImageFile(imageData);                                                                  \
    } while (0)
#else
#define LoadRequestedScenePicture(request, mode)                                                   \
    do {                                                                                           \
        void* imageData = LoadImageRequest(&(request), (mode));                                    \
        LoadScenePicture(imageData, (request).file);                                               \
        FreeImageFile(imageData);                                                                  \
    } while (0)
#endif

typedef struct WorldMapBlitRegion {
    i32 destX;
    i32 destY;
    i32 sourceX;
    i32 sourceY;
    i32 width;
    i32 height;
} WorldMapBlitRegion;

void LoadWorldMapTile(BmpFile* bmp, i16 slot);
void LoadWorldMapOverlay(BmpFile* bmp, i16 slot);
u8 ReadWorldMapTileCode(i16 x, i16 y, i16 slot, i16 layer);
GZ_ENUM_FLAGS_BEGIN(WorldMapHitFlags, i16)
WORLD_MAP_HIT_NONE = 0, WORLD_MAP_HIT_AUTOMAP_LAYER = 1,
                        WORLD_MAP_HIT_MARKER_COLOR = 2 GZ_ENUM_FLAGS_END(WorldMapHitFlags)

                            i16
                            HitTestWorldMap(i16 x, i16 y, i16 layer);
b16 IsWorldMapMarkerNearEdge(i16 x, i16 y);
void DrawWorldMapCursor(i16 x, i16 y, i16 layer);

#endif
