#ifndef GITEN_PLATFORM_BYTEORDER_H
#define GITEN_PLATFORM_BYTEORDER_H

// The game's data files are little-endian. On Windows every macro here does
// nothing, so the Windows build is unaffected; the N64 converts values as they
// are loaded.

#ifdef GITEN_N64

#include <Ints.h>

static __inline u16 FromLe16(u16 value) {
    return (u16)((value << 8) | (value >> 8));
}

static __inline u32 FromLe32(u32 value) {
    return (value << 24) | ((value & 0xff00) << 8) | ((value >> 8) & 0xff00) | (value >> 24);
}

static __inline void SwapLe16Array(void* data, i32 count) {
    u8* p = (u8*)data;
    for (; count > 0; count--, p += 2) {
        u8 first = p[0];
        p[0] = p[1];
        p[1] = first;
    }
}

// Marks a pointer target that may sit at any address, as `#pragma pack(1)`
// members can: the N64 CPU faults on misaligned word and halfword accesses.
#define GITEN_UNALIGNED __attribute__((aligned(1)))

// The N64 build packs structures to 2 bytes so halfwords stay at even addresses.
// Structures whose layout is fixed by a data file keep Windows's 1-byte packing.
#define GITEN_FILE_LAYOUT_BEGIN _Pragma("pack(push, 1)")
#define GITEN_FILE_LAYOUT_END _Pragma("pack(pop)")

typedef u32 GITEN_UNALIGNED UnalignedU32;
typedef i32 GITEN_UNALIGNED UnalignedI32;
typedef u16 GITEN_UNALIGNED UnalignedU16;
#define GITEN_ALIGN4 __attribute__((aligned(4)))

#define FixLe16(value) ((value) = (__typeof__(value))FromLe16((u16)(value)))
#define FixLe32(value) ((value) = (__typeof__(value))FromLe32((u32)(value)))

// Reads a little-endian halfword that stays unconverted in memory, for records
// whose bytes are also read as other cell kinds or copied whole.
#define LeI16(value) ((i16)FromLe16((u16)(value)))
#define LeU16(value) FromLe16((u16)(value))

// Converts a { u16 count; u16 offsets[count]; } table at any address.
static __inline void FixLe16TableAt(void* table) {
    u8* p = (u8*)table;
    SwapLe16Array(p, 1 + (p[0] | (p[1] << 8)));
}

// Whole-file conversions of a loaded handle; the caller includes Mem/Handle.h.
#define FixLe16Handle(handle) SwapLe16Array(HandleWritePtr(handle), (i32)GetHandleSize(handle) / 2)
#define FixLe16TableHandle(handle) FixLe16TableAt(HandleWritePtr(handle))

#else

#define FromLe32(value) (value)
#define SwapLe16Array(data, count) ((void)0)
#define FixLe16(value) ((void)0)
#define FixLe32(value) ((void)0)
#define LeI16(value) (value)
#define LeU16(value) (value)
#define FixLe16Handle(handle) ((void)0)
#define FixLe16TableHandle(handle) ((void)0)
#define GITEN_UNALIGNED
#define GITEN_FILE_LAYOUT_BEGIN
#define GITEN_FILE_LAYOUT_END
// Macros, not typedefs: the Windows build must see no new identifiers, because
// header edits alone were seen to change its register choices.
#define UnalignedU32 u32
#define UnalignedI32 i32
#define UnalignedU16 u16
#define GITEN_ALIGN4

#endif

// Converts a { count; offsets[count] } table header.
#define FixLe16Table(table)                                                                        \
    do {                                                                                           \
        FixLe16((table).count);                                                                    \
        SwapLe16Array((table).offsets, (table).count);                                             \
    } while (0)

#endif
