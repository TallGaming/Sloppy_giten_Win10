#include <rva.h>

#include <Util/BitChangeMode.h>
#include <Util/BitSet.h>
#include <Util/PixelMask.h>

b32 TestBit(u8* bits, i16 index) {
    return (bits[index / 8] & GetPixelMask(index)) != 0;
}

b32 SetBit(u8* bits, u16 index) {
    b32 prev = TestBit(bits, index);
    bits[index >> 3] |= GetPixelMask(index);
    return prev;
}

b32 ClearBit(u8* bits, u16 index) {
    b32 prev = TestBit(bits, index);
    bits[index >> 3] &= ~GetPixelMask(index);
    return prev;
}

b32 ToggleBit(u8* bits, u16 index) {
    b32 prev = TestBit(bits, index);
    bits[index >> 3] ^= GetPixelMask(index);
    return prev;
}

b32 ChangeBit(u8* bits, u16 index, GZ_ENUM_PARAM(BitChangeMode, i16) op) {
    if (op < 0) {
        return ToggleBit(bits, index);
    }
    if (op > BIT_CHANGE_CLEAR) {
        return SetBit(bits, index);
    }
    return ClearBit(bits, index);
}
