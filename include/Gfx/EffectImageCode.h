#ifndef GITEN_GFX_EFFECTIMAGECODE_H
#define GITEN_GFX_EFFECTIMAGECODE_H

#include <Ints.h>

typedef struct EffectImageCode {
#ifdef GITEN_N64 // GCC fills big-endian bit-fields from the top
    u16 mirrorHorizontal : 1;
    u16 mirrorVertical : 1;
    u16 frame : 14;
#else
    u16 frame : 14;
    u16 mirrorVertical : 1;
    u16 mirrorHorizontal : 1;
#endif
} EffectImageCode;

#define EffectImagesDiffer(first, second)                                                          \
    ((first).frame != (second).frame || (first).mirrorVertical != (second).mirrorVertical          \
     || (first).mirrorHorizontal != (second).mirrorHorizontal)

#endif
