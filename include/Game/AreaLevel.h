#ifndef GITEN_GAME_AREALEVEL_H
#define GITEN_GAME_AREALEVEL_H

#include <rva.h>

#include <EnumDomain.h>
#include <Enums.h>
#include <Game/MapArea.h>
#include <Ints.h>

struct MapSpawn;

typedef enum WallTextureKind {
    WALL_TEXTURE_UNLIT = 6,
    WALL_TEXTURE_MAP_OVERRIDE = 10
} WallTextureKind;

#ifdef __cplusplus
extern "C" {
#endif

    void SetAreaFlagPreservation(i16 area, i16 level);
    void SelectAreaLevel(i16 level, i16 force);

    void SpawnMapObjects(i16 cellCode);
    i16 IsSpawnEnabled(struct MapSpawn* entry);

    i16 GetCellSpawnRate(i16 code);

    void SetSpawnInterval(i16 interval);

    void MarkRoomRegions(u8* walls, u8* doors, i16 width, i16 height);

    i16 RoomRegionsChanged(u8* walls, u8* doors, i16 width, i16 height);

    void ResetFieldMemory(void);

    void LoadWallTextures(GZ_ENUM_PARAM(WallTextureKind, i16) wallSet, i16 variant);

#ifdef __cplusplus
}
#endif

#endif
