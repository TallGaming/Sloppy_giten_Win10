#include <rva.h>

#include <Gfx/VramCell.h>
#include <Mem/Alloc.h>
#include <Mem/Handle.h>
#include <Mem/Pool.h>

#include <stdlib.h>
#include <string.h>

static const i16 s_poolElementSizes[4] =
    {8 * sizeof(CellRow), 8 * sizeof(CellRow3), 8 * sizeof(CellRow2), 8 * sizeof(CellRow1)};

static i16 s_fontBufferFill = 64;

static i16 s_fontBufferPos = 64;

static b16 s_fontEof = false;

static i32 s_fontRemaining = 0;

static u8 s_fontBuffer[64];

void AllocatePool(ElementPool* pools, i16 index, u16 count) {
    u16 chunks;
    u16 remaining;
    u16 size;
    u16 chunk;
    ResetPool(pools, index);
    pools[index].count = count;
    size = pools[index].elementSize;
    chunks = count >> 8;
    if (count & 0xff) {
        chunks++;
    }
    remaining = count;
    for (chunk = 0; chunk < chunks; chunk++) {
        u16 part = min(remaining, 256);
        i32 handle = AllocArrayHandle(part, size);
        ElementPool* writable = HandleWritePtr((i32)pools);
        writable[index].chunks[chunk] = handle;
        remaining -= part;
    }
}

void ResetPool(ElementPool* pools, i16 index) {
    ElementPool* pool;
    if (index < 0 || index > 4) {
        return;
    }
    pool = &pools[index];
    pool->elementSize = s_poolElementSizes[index];
    pool->count = 0;
    memset(pool->chunks, 0, sizeof(pool->chunks));
}

ElementPool* CreatePools(void) {
    ElementPool* pools = AllocCleared(1, 4 * sizeof(ElementPool));
    i16 index;
    for (index = 0; index < 4; index++) {
        ResetPool(pools, index);
    }
    return pools;
}

b32 GetLegacyPoolResetResult(void) {
    return false;
}

b32 FreePools(i32 pools) {
    return FreeHandle(pools);
}

void* GetPoolChunk(i32 pools, i16 index, u32 id) {
    ElementPool* poolArray = HandleReadPtr(pools);
    return HandleWritePtr(poolArray[index].chunks[(id >> 8) & 0xf]);
}
