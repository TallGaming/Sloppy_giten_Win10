#include <rva.h>
#include <Gfx/Texture.h>
#include <Giten/Resource.h>
#include <Platform/Com.h>
#include <Platform/GameApi.h>
#include <Platform/Scene3D.h>
#include <Platform/WindowsX.h>
#include <Text/FontApi.h>
#include <stdio.h>
#include <string.h>

#include <Text/FontShared.h>

#if defined(GITEN_N64) && defined(GITEN_ENGLISH)
// D152: the English N64 ROM's half-width letters, derived from Terminus Font Bold 8x16
// (SIL OFL 1.1). The game's own letters have strokes one line thick, which flicker and blur
// at the N64's 480i on a TV. The steady table (the default) draws every stroke at least two
// lines tall so it shows in both fields; make EN_FONT=plain picks the font's glyphs as they are.
#include <en_halfwidth.h>
#ifdef GITEN_EN_FONT_PLAIN
#define EN_HALFWIDTH_TABLE s_enHalfWidthPlain
#else
#define EN_HALFWIDTH_TABLE s_enHalfWidthSteady
#endif
#endif

static u8 s_halfWidthGlyphs[192][16] = {
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x6c,
     0x6c,
     0x24,
     0x48,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x28,
     0x28,
     0x28,
     0x7c,
     0x28,
     0x28,
     0x28,
     0xfc,
     0x50,
     0x50,
     0x50,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x38,
     0x54,
     0x54,
     0x30,
     0x18,
     0x14,
     0x54,
     0x54,
     0x38,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x44,
     0xa4,
     0xa8,
     0x48,
     0x10,
     0x10,
     0x24,
     0x2a,
     0x4a,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x30,
     0x48,
     0x48,
     0x30,
     0x30,
     0x52,
     0x8a,
     0x8c,
     0x8c,
     0x72,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x30,
     0x30,
     0x10,
     0x20,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x08,
     0x10,
     0x10,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x10,
     0x10,
     0x08,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x20,
     0x10,
     0x10,
     0x08,
     0x08,
     0x08,
     0x08,
     0x08,
     0x10,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x92,
     0x54,
     0x38,
     0x10,
     0x38,
     0x54,
     0x92,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x10,
     0xfe,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x30,
     0x30,
     0x10,
     0x20,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0xfe,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x10,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x10,
     0x20,
     0x20,
     0x40,
     0x40,
     0x80,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x30,
     0x70,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x44,
     0x08,
     0x08,
     0x10,
     0x20,
     0x20,
     0x40,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x04,
     0x18,
     0x08,
     0x04,
     0x44,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x08,
     0x18,
     0x18,
     0x28,
     0x28,
     0x28,
     0x48,
     0x48,
     0x7c,
     0x08,
     0x08,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x40,
     0x40,
     0x40,
     0x78,
     0x44,
     0x04,
     0x04,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x40,
     0x78,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x04,
     0x08,
     0x08,
     0x08,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x44,
     0x38,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x44,
     0x44,
     0x3c,
     0x04,
     0x44,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x30,
     0x30,
     0x00,
     0x00,
     0x00,
     0x30,
     0x30,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x30,
     0x30,
     0x00,
     0x00,
     0x00,
     0x30,
     0x30,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x02,
     0x04,
     0x08,
     0x10,
     0x20,
     0x40,
     0x20,
     0x10,
     0x08,
     0x04,
     0x02,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0xfe,
     0x00,
     0x00,
     0xfe,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x40,
     0x20,
     0x10,
     0x08,
     0x04,
     0x02,
     0x04,
     0x08,
     0x10,
     0x20,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x44,
     0x08,
     0x08,
     0x10,
     0x10,
     0x10,
     0x00,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x82,
     0xba,
     0xca,
     0xca,
     0xca,
     0xb4,
     0x80,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x28,
     0x28,
     0x28,
     0x44,
     0x44,
     0x7c,
     0x44,
     0x44,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x78,
     0x44,
     0x44,
     0x44,
     0x44,
     0x78,
     0x44,
     0x44,
     0x44,
     0x44,
     0x78,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x44,
     0x40,
     0x40,
     0x40,
     0x44,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x70,
     0x48,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x48,
     0x70,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x40,
     0x40,
     0x40,
     0x40,
     0x78,
     0x40,
     0x40,
     0x40,
     0x40,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x40,
     0x40,
     0x40,
     0x78,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x44,
     0x40,
     0x5c,
     0x44,
     0x44,
     0x44,
     0x44,
     0x3c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x7c,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x44,
     0x44,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x48,
     0x50,
     0x60,
     0x50,
     0x48,
     0x48,
     0x44,
     0x44,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x6c,
     0x6c,
     0x6c,
     0x54,
     0x54,
     0x54,
     0x54,
     0x54,
     0x54,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x64,
     0x64,
     0x64,
     0x54,
     0x54,
     0x4c,
     0x4c,
     0x4c,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x28,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x28,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x42,
     0x42,
     0x42,
     0x7c,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x28,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x74,
     0x4c,
     0x2c,
     0x3a,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x78,
     0x44,
     0x44,
     0x44,
     0x44,
     0x78,
     0x50,
     0x48,
     0x48,
     0x44,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x44,
     0x20,
     0x10,
     0x08,
     0x44,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x28,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x28,
     0x28,
     0x28,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x54,
     0x54,
     0x54,
     0x54,
     0x54,
     0x54,
     0x6c,
     0x6c,
     0x6c,
     0x44,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x28,
     0x28,
     0x10,
     0x10,
     0x10,
     0x28,
     0x28,
     0x44,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x28,
     0x28,
     0x28,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x08,
     0x08,
     0x08,
     0x10,
     0x20,
     0x20,
     0x20,
     0x40,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x20,
     0x20,
     0x20,
     0xfc,
     0x20,
     0x20,
     0x20,
     0x2c,
     0x32,
     0x22,
     0x22,
     0x22,
     0x22,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x08,
     0x08,
     0x08,
     0x08,
     0x08,
     0x08,
     0x08,
     0x08,
     0x08,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0xfe,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x18,
     0x18,
     0x10,
     0x08,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x38,
     0x04,
     0x3c,
     0x44,
     0x44,
     0x3c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x78,
     0x44,
     0x44,
     0x44,
     0x78,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x40,
     0x40,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x3c,
     0x44,
     0x44,
     0x44,
     0x3c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x7c,
     0x40,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x0c,
     0x10,
     0x10,
     0x10,
     0x10,
     0x3c,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x04,
     0x38,
     0x48,
     0x70,
     0x40,
     0x78,
     0x44,
     0x44,
     0x38},
    {0x00,
     0x00,
     0x00,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x58,
     0x64,
     0x44,
     0x44,
     0x44,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x10,
     0x00,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x08,
     0x00,
     0x08,
     0x08,
     0x08,
     0x08,
     0x08,
     0x48,
     0x30},
    {0x00,
     0x00,
     0x00,
     0x40,
     0x40,
     0x40,
     0x40,
     0x48,
     0x50,
     0x60,
     0x50,
     0x50,
     0x48,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x68,
     0x54,
     0x54,
     0x54,
     0x54,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x40,
     0x78,
     0x64,
     0x44,
     0x44,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x44,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x78,
     0x44,
     0x44,
     0x44,
     0x78,
     0x40,
     0x40,
     0x40},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x3c,
     0x44,
     0x44,
     0x44,
     0x3c,
     0x04,
     0x04,
     0x04},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x58,
     0x64,
     0x40,
     0x40,
     0x40,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x38,
     0x44,
     0x30,
     0x08,
     0x44,
     0x38,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x38,
     0x10,
     0x10,
     0x10,
     0x08,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x44,
     0x44,
     0x3c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x28,
     0x28,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x54,
     0x54,
     0x54,
     0x7c,
     0x28,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x44,
     0x28,
     0x10,
     0x28,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x28,
     0x18,
     0x10,
     0x10,
     0x60},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x7c,
     0x08,
     0x10,
     0x20,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x1c,
     0x10,
     0x10,
     0x10,
     0x10,
     0x30,
     0x10,
     0x10,
     0x10,
     0x10,
     0x1c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x70,
     0x10,
     0x10,
     0x10,
     0x10,
     0x18,
     0x10,
     0x10,
     0x10,
     0x10,
     0x70,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x34,
     0x4c,
     0x48,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x10,
     0x28,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x1c,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x70,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x20,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x18,
     0x18,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x04,
     0x04,
     0x7c,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x60,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x18,
     0x10,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x0c,
     0x18,
     0x70,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x10,
     0x7c,
     0x44,
     0x04,
     0x08,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x7c,
     0x10,
     0x10,
     0x7c,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x08,
     0x7c,
     0x08,
     0x18,
     0x68,
     0x18,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x20,
     0x7c,
     0x24,
     0x28,
     0x20,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x38,
     0x08,
     0x08,
     0x7c,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x78,
     0x08,
     0x78,
     0x08,
     0x78,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x54,
     0x54,
     0x04,
     0x08,
     0x30,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x80,
     0x7e,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x14,
     0x14,
     0x18,
     0x10,
     0x10,
     0x10,
     0x10,
     0x20,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x04,
     0x08,
     0x10,
     0x70,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x7c,
     0x44,
     0x44,
     0x44,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x08,
     0x08,
     0x7c,
     0x08,
     0x08,
     0x18,
     0x18,
     0x28,
     0x28,
     0x48,
     0x18,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x7c,
     0x14,
     0x14,
     0x14,
     0x14,
     0x24,
     0x24,
     0x2c,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x1c,
     0x70,
     0x10,
     0x1c,
     0x70,
     0x08,
     0x08,
     0x08,
     0x08,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x20,
     0x3c,
     0x24,
     0x24,
     0x44,
     0x44,
     0x04,
     0x08,
     0x08,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x20,
     0x20,
     0x3c,
     0x28,
     0x48,
     0x48,
     0x08,
     0x08,
     0x10,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x28,
     0x28,
     0x7c,
     0x28,
     0x28,
     0x28,
     0x28,
     0x08,
     0x08,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x64,
     0x14,
     0x04,
     0x64,
     0x14,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x60,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x04,
     0x04,
     0x08,
     0x08,
     0x18,
     0x18,
     0x24,
     0x24,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x20,
     0x20,
     0x20,
     0x7c,
     0x24,
     0x24,
     0x28,
     0x20,
     0x20,
     0x20,
     0x1c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x24,
     0x24,
     0x24,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x60,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x20,
     0x3c,
     0x24,
     0x24,
     0x74,
     0x4c,
     0x04,
     0x08,
     0x08,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x04,
     0x18,
     0x70,
     0x10,
     0x10,
     0x7c,
     0x10,
     0x10,
     0x20,
     0x20,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x54,
     0x54,
     0x54,
     0x54,
     0x54,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x60,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x00,
     0x00,
     0x7c,
     0x10,
     0x10,
     0x10,
     0x10,
     0x20,
     0x20,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x40,
     0x40,
     0x40,
     0x40,
     0x60,
     0x70,
     0x48,
     0x44,
     0x40,
     0x40,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x10,
     0x7c,
     0x10,
     0x10,
     0x10,
     0x10,
     0x20,
     0x20,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x78,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x04,
     0x04,
     0x48,
     0x28,
     0x10,
     0x18,
     0x28,
     0x24,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x7c,
     0x04,
     0x08,
     0x10,
     0x38,
     0x54,
     0x10,
     0x10,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x10,
     0x20,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x08,
     0x28,
     0x28,
     0x28,
     0x28,
     0x28,
     0x28,
     0x24,
     0x44,
     0x44,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x40,
     0x40,
     0x40,
     0x4c,
     0x70,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x3c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x30,
     0x28,
     0x28,
     0x48,
     0x48,
     0x04,
     0x04,
     0x04,
     0x04,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x7c,
     0x10,
     0x10,
     0x58,
     0x54,
     0x54,
     0x54,
     0x54,
     0x10,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x04,
     0x04,
     0x48,
     0x38,
     0x30,
     0x10,
     0x10,
     0x08,
     0x08,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x60,
     0x18,
     0x04,
     0x00,
     0x60,
     0x18,
     0x00,
     0x00,
     0x60,
     0x18,
     0x04,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x10,
     0x10,
     0x10,
     0x10,
     0x20,
     0x28,
     0x28,
     0x28,
     0x4c,
     0x74,
     0x04,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x04,
     0x04,
     0x04,
     0x04,
     0x28,
     0x18,
     0x18,
     0x08,
     0x14,
     0x24,
     0x40,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x10,
     0x10,
     0x10,
     0x7c,
     0x10,
     0x10,
     0x10,
     0x10,
     0x10,
     0x0c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x20,
     0x20,
     0x3c,
     0x64,
     0x24,
     0x28,
     0x20,
     0x10,
     0x10,
     0x08,
     0x08,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x3c,
     0x04,
     0x04,
     0x04,
     0x04,
     0x08,
     0x08,
     0x08,
     0x08,
     0x08,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x04,
     0x04,
     0x04,
     0x3c,
     0x04,
     0x04,
     0x04,
     0x04,
     0x7c,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x00,
     0x00,
     0x7c,
     0x04,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x04,
     0x08,
     0x08,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x28,
     0x28,
     0x28,
     0x28,
     0x28,
     0x28,
     0x2a,
     0x2a,
     0x2a,
     0x4c,
     0x48,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x40,
     0x44,
     0x44,
     0x48,
     0x50,
     0x60,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x44,
     0x7c,
     0x44,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x7c,
     0x44,
     0x44,
     0x44,
     0x44,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x20,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x40,
     0x24,
     0x14,
     0x04,
     0x04,
     0x04,
     0x04,
     0x08,
     0x08,
     0x10,
     0x60,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x50,
     0x28,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
    {0x00,
     0x00,
     0x00,
     0x30,
     0x48,
     0x48,
     0x30,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00,
     0x00},
};

static SIZE s_layerSize[SCREEN_LAYER_COUNT] = {
    {640, 32},
    {80, 192},
    {36, 36},
    {64, 32},
    {216, 32},
    {104, 56},
    {128, 128},
    {96, 96},
    {192, 64},
    {192, 64},
    {192, 64},
    {192, 64},
    {192, 64},
    {192, 64},
    {640, 152},
};

static b32 s_layerHasWorkSurface[SCREEN_LAYER_COUNT] =
    {false, false, true, true, true, true, true, false, true, true, true, true, true, true, false};

static BITMAPINFO s_glyphInfo = {{sizeof(BITMAPINFOHEADER), 16, 16, 1, 24}};

static TextColor s_textPalette[16] = {
    {0x00, 0x00, 0x00},
    {0x80, 0x00, 0x00},
    {0x00, 0x80, 0x00},
    {0x80, 0x80, 0x00},
    {0xff, 0xff, 0xff},
    {0xff, 0x00, 0x00},
    {0x00, 0xff, 0x00},
    {0xff, 0xff, 0x00},
    {0x00, 0x00, 0x80},
    {0x80, 0x00, 0x80},
    {0x00, 0x80, 0x80},
    {0x80, 0x80, 0x80},
    {0x40, 0x40, 0x40},
    {0x00, 0x00, 0xff},
    {0xff, 0x00, 0xff},
    {0x00, 0xff, 0xff},
};

static MAT2 s_identityMatrix = {{0, 1}, {0, 0}, {0, 0}, {0, 1}};

static i32 s_glyphRowOffset[24] = {28, 26, 24, 22, 20, 18, 16, 14, 12, 10, 8, 6, 4, 2};

static HFONT s_glyphFont = NULL;

static LPDIRECTDRAWSURFACE s_glyphSurface = NULL;

static i32 s_pressedPadButton = PAD_NONE;

HDC g_fontDC = NULL;

u8* RenderGlyph(u16 code, u8* glyph) {
    u8* src;
    GLYPHMETRICS metrics;
    char bits[128];
    i32 i;
    i32 j;

    memset(bits, 0, sizeof(bits));
    if (code >= 0x20 && code <= 0xdf) {
        src = s_halfWidthGlyphs[code - 0x20];
#if defined(GITEN_N64) && defined(GITEN_ENGLISH)
        // D152: the English N64 ROM draws ASCII letters, digits and punctuation from a font
        // made for the TV's 480i picture (n64/include/en_halfwidth.h). The space, the yen sign
        // (0x5C), 0x7E and the half-width kana keep the game's own glyphs.
        if (code > EN_HALFWIDTH_FIRST && code < EN_HALFWIDTH_LAST && code != 0x5c) {
            src = (u8*)EN_HALFWIDTH_TABLE[code - EN_HALFWIDTH_FIRST];
        }
#endif
        for (i = 0; i < 16; i++) {
            glyph[i * 2] = src[i];
            glyph[i * 2 + 1] = 0;
        }
    } else {
#ifdef GITEN_WIN10
        // D154: the two-byte Shift-JIS code as a Unicode character, converted through code page
        // 932 itself. The ANSI GetGlyphOutline reads the code through the system's code page,
        // which on a non-Japanese Windows (1252) has no two-byte characters at all.
        char sjis[2];
        WCHAR wide = 0;
        sjis[0] = (char)(code >> 8);
        sjis[1] = (char)code;
        MultiByteToWideChar(932, 0, sjis, 2, &wide, 1);
        if (GetGlyphOutlineW(
                g_fontDC,
                wide,
                GGO_BITMAP,
                &metrics,
                sizeof(bits),
                bits,
                &s_identityMatrix
            )
            == GDI_ERROR) {
            memset(&metrics, 0, sizeof(metrics));
        }
#else
        if (GetGlyphOutline(
                g_fontDC,
                code,
                GGO_BITMAP,
                &metrics,
                sizeof(bits),
                bits,
                &s_identityMatrix
            )
            == GDI_ERROR) {
            memset(&metrics, 0, sizeof(metrics));
        }
#endif
        if (metrics.gmBlackBoxX <= 7) {
            for (i = 0; i < 64; i += 4) {
                char carry = bits[i] & 0x0f;
                bits[i] = (bits[i] >> 4) & 0x0f;
                bits[i + 1] = (carry << 4) | (bits[i + 1] >> 4);
            }
        }
        if (code != SJIS_LOW_LINE) {
            const LONG tops = sizeof(s_glyphRowOffset) / sizeof(s_glyphRowOffset[0]);
            if (metrics.gmptGlyphOrigin.y < 0) {
                metrics.gmptGlyphOrigin.y = 0;
            } else if (metrics.gmptGlyphOrigin.y >= tops) {
                metrics.gmptGlyphOrigin.y = tops - 1;
            }
            for (i = s_glyphRowOffset[metrics.gmptGlyphOrigin.y], j = 0; i < 30; i += 2, j += 4) {
                glyph[i + 2] = bits[j];
                glyph[i + 3] = bits[j + 1];
            }
        } else {
            glyph[30] = glyph[31] = 0xff;
        }
    }
    return glyph;
}

void BlitGlyph(i32 x, i32 y, u16 attr, HDC dc, u8* glyph, i32 width) {
    RGBTRIPLE pixels[256];
    u8 inkR;
    u8 inkG;
    u8 inkB;
    u8 shadeR;
    u8 shadeG;
    u8 shadeB;
    i32 background;
    u16 bg;
    u16 fg;
    i32 row;
    i32 bit;
    i32 i;

    background = attr & TEXT_ATTR_BG;
    bg = background;
    if (!(attr & TEXT_ATTR_OPAQUE) && bg == 0) {
        memset(pixels, 0, sizeof(pixels));
    } else {
        RGBTRIPLE fill;
        fill.rgbtRed = s_textPalette[bg].r;
        fill.rgbtGreen = s_textPalette[bg].g;
        fill.rgbtBlue = s_textPalette[bg].b;
        for (i = 0; i < 256; i++) {
            pixels[i] = fill;
        }
    }
    fg = (attr & TEXT_ATTR_FG) >> 8;
    inkR = s_textPalette[fg].r;
    inkG = s_textPalette[fg].g;
    inkB = s_textPalette[fg].b;
    if (fg == 0) {
        if (attr & TEXT_ATTR_DIM) {
            if (bg == 0) {
                inkR = shadeR = s_textPalette[TEXT_COLOR_GREY].r;
                inkG = shadeG = s_textPalette[TEXT_COLOR_GREY].g;
                inkB = shadeB = s_textPalette[TEXT_COLOR_GREY].b;
            } else {
                shadeR = inkR >> 1;
                shadeG = inkG >> 1;
                shadeB = inkB >> 1;
            }
        } else if (bg == 0) {
            inkR = s_textPalette[TEXT_COLOR_WHITE].r;
            inkG = s_textPalette[TEXT_COLOR_WHITE].g;
            inkB = s_textPalette[TEXT_COLOR_WHITE].b;
            shadeR = s_textPalette[TEXT_COLOR_GREY].r;
            shadeG = s_textPalette[TEXT_COLOR_GREY].g;
            shadeB = s_textPalette[TEXT_COLOR_GREY].b;
        } else {
            shadeR = inkR >> 1;
            shadeG = inkG >> 1;
            shadeB = inkB >> 1;
        }
    } else {
        shadeR = inkR >> 1;
        shadeG = inkG >> 1;
        shadeB = inkB >> 1;
    }
    for (row = 0; row < 32; row++) {
        for (bit = 0; bit < 8; bit++) {
            if ((glyph[row] >> (7 - bit)) & 1) {
                i = ((15 - row / 2) * 2 + (row & 1)) * 8 + bit;
                pixels[i].rgbtBlue = inkB;
                pixels[i].rgbtGreen = inkG;
                pixels[i].rgbtRed = inkR;
                i++;
                pixels[i].rgbtBlue = shadeB;
                pixels[i].rgbtGreen = shadeG;
                pixels[i].rgbtRed = shadeR;
            }
        }
    }
    StretchDIBits(
        dc,
        x,
        y,
        width,
        16,
        0,
        0,
        width,
        16,
        pixels,
        &s_glyphInfo,
        DIB_RGB_COLORS,
        SRCCOPY
    );
}

b32 CreateGlyphSurface(void) {
    DDSURFACEDESC desc;

    ZeroMemory(&desc, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    desc.dwWidth = 1;
    desc.dwHeight = 1;
    desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
    if (g_ddraw->CreateSurface(&desc, &s_glyphSurface, NULL) != DD_OK) {
        return false;
    }
    s_glyphFont = CreateFontA(
        17,
        0,
        0,
        0,
        FW_THIN,
        false,
        false,
        false,
#ifdef GITEN_WIN10
        // D154: ask for MS Gothic by name. The original asks for no face and gets the system's
        // default font, which is MS Gothic only on a Japanese Windows; elsewhere it is a Western
        // font without Japanese glyphs. On Windows 10 MS Gothic comes with the "Japanese
        // Supplemental Fonts" feature (Settings > Apps > Optional features), installed on the
        // owner's PC; without it Windows substitutes another Japanese font if it has one.
        SHIFTJIS_CHARSET,
#else
        DEFAULT_CHARSET,
#endif
        OUT_DEFAULT_PRECIS,
        CLIP_EMBEDDED,
        DEFAULT_QUALITY,
        FF_MODERN,
#ifdef GITEN_WIN10
        "MS Gothic"
#else
        NULL
#endif
    );
    if (s_glyphSurface->GetDC(&g_fontDC) != DD_OK) {
        return false;
    }
    SelectFont(g_fontDC, s_glyphFont);
    return true;
}

void FreeGlyphSurface(void) {
    if (s_glyphSurface != NULL) {
        DeleteFont(s_glyphFont);
        s_glyphSurface->ReleaseDC(g_fontDC);
        ReleaseComObject(s_glyphSurface);
    }
}

void DrawLayerText(i16 layer, i16 x, i16 y, const char* text, i32 attr) {
    HDC dc;
    u8 glyph[32];
    i16 pos;
    i16 next;

    g_screenLayers[layer]->canvas->GetDC(&dc);
    SetStretchBltMode(dc, COLORONCOLOR);
    pos = 0;
    while (text[pos] != 0) {
        u16 code;

        next = ReadStringTextChar(&code, text, pos);
        memset(glyph, 0, sizeof(glyph));
        if (code != '\t' && code != '\n') {
            BlitGlyph(x, y, attr, dc, RenderGlyph(code, glyph), GetTextGlyphWidth(attr));
        }
        x += 8;
        if (next - pos == SJIS_WIDE_BYTES) {
            x += 8;
        }
        pos = next;
    }
    g_screenLayers[layer]->canvas->ReleaseDC(dc);
}

void DrawPlaneText(i16 plane, i16 x, i16 y, const char* text, i32 attr) {
    HDC dc;
    u8 glyph[32];
    i16 pos;
    i16 next;

    GetTextPlane(plane)->glyphSurface->GetDC(&dc);
    SetStretchBltMode(dc, COLORONCOLOR);
    pos = 0;
    while (text[pos] != 0) {
        u16 code;

        next = ReadStringTextChar(&code, text, pos);
        memset(glyph, 0, sizeof(glyph));
        if (code != '\t' && code != '\n') {
            BlitGlyph(x, y, attr, dc, RenderGlyph(code, glyph), GetTextGlyphWidth(attr));
        }
        x += 8;
        if (next - pos == SJIS_WIDE_BYTES) {
            x += 8;
        }
        pos = next;
    }
    GetTextPlane(plane)->glyphSurface->ReleaseDC(dc);
}

void DrawStatusText(i16 x, i16 y, const char* text, i32 attr) {
    HDC dc;
    u8 glyph[32];
    i16 pos;
    i16 next;

    x *= 8;
    y *= 8;
    g_statusPicture.surface->GetDC(&dc);
    SetStretchBltMode(dc, COLORONCOLOR);
    pos = 0;
    while (text[pos] != 0) {
        u16 code;

        next = ReadStringTextChar(&code, text, pos);
        memset(glyph, 0, sizeof(glyph));
        if (code != '\t' && code != '\n') {
            BlitGlyph(x, y, attr, dc, RenderGlyph(code, glyph), GetTextGlyphWidth(attr));
        }
        x += 8;
        if (next - pos == SJIS_WIDE_BYTES) {
            x += 8;
        }
        pos = next;
    }
    g_statusPicture.surface->ReleaseDC(dc);
}

b16 DrawBandText(i16 x, i16 y, const char* text, i32 attr, i16 band) {
    Picture* picture;
    HDC dc;
    u8 glyph[32];
    i16 pos;
    i16 next;
    i16 px;
    RECT source;

    switch (band) {
        case TEXT_BAND_LEFT:
            picture = &g_leftFieldMessagePicture;
            break;
        case TEXT_BAND_CENTER:
            picture = &g_centerFieldMessagePicture;
            break;
        case TEXT_BAND_RIGHT:
            picture = &g_rightFieldMessagePicture;
            break;
    }
    picture->surface->Blt(NULL, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
    px = 0;
    picture->surface->GetDC(&dc);
    SetStretchBltMode(dc, COLORONCOLOR);
    pos = 0;
    while (text[pos] != 0) {
        u16 code;

        next = ReadStringTextChar(&code, text, pos);
        memset(glyph, 0, sizeof(glyph));
        if (code != '\t' && code != '\n') {
            BlitGlyph(px, 0, attr, dc, RenderGlyph(code, glyph), GetTextGlyphWidth(attr));
        }
        px += 8;
        if (next - pos == SJIS_WIDE_BYTES) {
            px += 8;
        }
        pos = next;
    }
    picture->surface->ReleaseDC(dc);
    if (band == TEXT_BAND_RIGHT) {
        source = picture->rect;
        source.right = min(SCREEN_WIDTH - x, source.right);
        g_renderTarget->BltFast(x, y, picture->surface, &source, DDBLTFAST_SRCCOLORKEY);
        return false;
    }
    BlitPicture(g_renderTarget, x, y, picture, DDBLTFAST_SRCCOLORKEY);
    return false;
}

void RepaintTextPlane(i16 plane, i16 mode) {
    TextPlane* p;
    HDC dc;
    u8 glyph[32];
    u16 code;
    i32 px;
    i32 py;
    i32 row;
    i32 col;
    i16 next;
    u8* text;
    TextAttr* attrs;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    px = 0;
    if (plane == 0) {
        GetTextPlane(0)->visible = true;
    }
    p = GetTextPlane(plane);
    p->glyphSurface->GetDC(&dc);
    SetStretchBltMode(dc, COLORONCOLOR);
    py = 0;
    for (row = 0; row < p->rows; row++, py += 16) {
        text = TextPlaneTextRow(p, row);
        attrs = TextPlaneAttrRow(p, row);
        for (col = 0; col < p->cols; col++) {
            next = ReadTextChar(&code, text, col);
            memset(glyph, 0, sizeof(glyph));
            if (code != '\t') {
                if (code != '\n') {
                    py += 16;
                    px = 0;
                } else {
                    BlitGlyph(
                        px + 8,
                        py + 8,
                        attrs[col].value,
                        dc,
                        RenderGlyph('\n', glyph),
                        GetTextGlyphWidth(attrs[col].value)
                    );
                }
            }
            px += 8;
            if (next - col == SJIS_WIDE_BYTES) {
                px += 8;
            }
            col = next;
        }
    }
    p->glyphSurface->ReleaseDC(dc);
}

i16 DrawTextCell(i16 plane, u16 code, u16 attr, i16 px, i16 y) {
    HDC dc;
    u8 glyph[32];
    i32 width;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    if (plane == 0) {
        GetTextPlane(plane)->visible = true;
    }
    GetTextPlane(plane)->glyphSurface->GetDC(&dc);
    SetStretchBltMode(dc, COLORONCOLOR);
    memset(glyph, 0, sizeof(glyph));
    width = IsTwoByteTextChar(code) ? 16 : 8;
    y *= 16;
    BlitGlyph(px + 8, y + 8, attr, dc, RenderGlyph(code, glyph), width);
    GetTextPlane(plane)->glyphSurface->ReleaseDC(dc);
    return px + width;
}

static TextPlaneLayout s_planeLayouts[TEXT_PLANE_COUNT] = {
    {0, 328, 640, 152, 76, 6},   {0, 358, 640, 80, 76, 4},    {104, 248, 432, 80, 52, 4},
    {0, 30, 640, 288, 76, 16},   {10, 30, 304, 288, 34, 16},  {40, 40, 196, 168, 24, 9},
    {416, 88, 208, 208, 24, 12}, {334, 30, 288, 80, 32, 4},   {334, 140, 288, 80, 32, 4},
    {208, 56, 416, 200, 52, 11}, {10, 30, 280, 288, 34, 16},  {334, 250, 288, 80, 32, 4},
    {0, 358, 640, 80, 76, 4},    {0, 0, 0, 0, 0, 0},          {104, 232, 432, 96, 52, 5},
    {120, 264, 400, 64, 48, 3},  {416, 116, 208, 112, 24, 6}, {64, 272, 504, 176, 10, 10},
    {24, 80, 288, 136, 34, 11},  {160, 312, 456, 116, 54, 7}, {0, 0, 0, 0, 0, 0},
    {464, 56, 152, 272, 18, 16}, {0, 0, 0, 0, 0, 0},          {0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0},          {16, 48, 288, 184, 34, 10},  {56, 40, 528, 288, 64, 16},
    {0, 0, 0, 0, 0, 0},          {416, 48, 176, 208, 20, 12}, {0, 0, 0, 0, 0, 0},
    {130, 32, 352, 184, 42, 9},  {0, 0, 640, 328, 0, 0},      {72, 264, 496, 112, 60, 6},
    {304, 48, 256, 184, 30, 10}, {480, 32, 144, 240, 16, 14}, {490, 32, 136, 160, 15, 1},
    {112, 384, 416, 80, 50, 4},
};

#if defined(GITEN_N64) && defined(GITEN_ENGLISH)
// D148 (translation code-side item 9): wider list windows for whole English names. Each frame
// picture is widened to match by tools/text/giten_english.py (ENGLISH_FRAMES, the middle column
// repeated), so a plane's surface and its picture keep the same size.
struct EnglishPlaneWidth {
    u16 kind;
    i16 width;
    i16 cols;
};
static const EnglishPlaneWidth s_englishPlaneWidths[] = {
    {4, 304, 36},   // the fusion list: name 20 (the picture already has room)
    {5, 212, 26},   // item, skill and party lists: item 22 and a count, skill 18 and a cost
    {10, 304, 36},  // the fusion list: name 20
    {0x13, 472, 56}, // the two-column equipment lists: item 22 and a count per column
};

static void WidenEnglishPlanes(void) {
    static b32 s_done = false;
    if (s_done) {
        return;
    }
    s_done = true;
    for (u32 i = 0; i < sizeof(s_englishPlaneWidths) / sizeof(s_englishPlaneWidths[0]); i++) {
        s_planeLayouts[s_englishPlaneWidths[i].kind].width = s_englishPlaneWidths[i].width;
        s_planeLayouts[s_englishPlaneWidths[i].kind].cols = s_englishPlaneWidths[i].cols;
    }
}
#endif

i16 CreateTextPlane(u16 kind, i16 arg) {
    DDSURFACEDESC primary;
    DDSURFACEDESC desc;
    DDCOLORKEY key;
    i32 plane;
    TextPlane* p;
    i32 i;

    for (plane = 0; plane < TEXT_PLANE_COUNT; plane++) {
        if (GetTextPlane(plane)->kind == TEXT_PLANE_FREE) {
            break;
        }
    }
    if (plane == TEXT_PLANE_COUNT) {
        return TEXT_PLANE_NONE;
    }
#if defined(GITEN_N64) && defined(GITEN_ENGLISH)
    WidenEnglishPlanes();
#endif
    if (kind == 0 && GetTextPlane(0)->surface != NULL) {
        return 0;
    }
    p = GetTextPlane(plane);
    primary.dwSize = sizeof(primary);
    primary.dwFlags = DDSD_ALL;
    if (g_primarySurface->GetSurfaceDesc(&primary) != DD_OK) {
        return 0;
    }
    InitOffscreenSurfaceDesc(
        desc,
        s_planeLayouts[kind].width,
        s_planeLayouts[kind].height,
        primary.ddpfPixelFormat
    );
    if (g_ddraw->CreateSurface(&desc, &p->surface, NULL) != DD_OK) {
        return TEXT_PLANE_NONE;
    }
    if (kind == TEXT_PLANE_KIND_ANALYZE_NAME && GetFieldBattleActive()) {
        if (!BlitImage(p->surface, ANALYZE_NAME_EXPLORING_IMAGE, 0, 0)) {
            ReleaseComObject(p->surface);
            return TEXT_PLANE_NONE;
        }
    } else if (!BlitImage(p->surface, g_textPlaneImages[kind], 0, 0)) {
        ReleaseComObject(p->surface);
        return TEXT_PLANE_NONE;
    }
    if (g_ddraw->CreateSurface(&desc, &p->glyphSurface, NULL) != DD_OK) {
        ReleaseComObject(p->surface);
        return TEXT_PLANE_NONE;
    }
    ZeroMemory(&key, sizeof(key));
    p->glyphSurface->SetColorKey(DDCKEY_SRCBLT, &key);
    p->text = new u8*[TEXT_PLANE_MAX_ROWS];
    p->attrs = new TextAttr*[TEXT_PLANE_MAX_ROWS];
    for (i = 0; i < TEXT_PLANE_MAX_ROWS; i++) {
        p->text[i] = new u8[TEXT_PLANE_MAX_COLS];
        memset(p->text[i], 0, TEXT_PLANE_MAX_COLS);
        p->attrs[i] = new TextAttr[TEXT_PLANE_MAX_COLS];
        memset(p->attrs[i], 0, TEXT_PLANE_MAX_COLS * sizeof(TextAttr));
    }
    p->arg = arg;
    p->kind = kind;
    p->cols = s_planeLayouts[kind].cols;
    p->rows = s_planeLayouts[kind].rows;
    p->cursorX = 0;
    p->cursorY = 0;
    p->indent = 0;
    if (kind == TEXT_PLANE_KIND_KEYPAD) {
        p->indent = 1;
    }
    p->lineStep = 1;
    p->savedAttr.value = TEXT_ATTR_DEFAULT;
    p->attr.value = TEXT_ATTR_DEFAULT;
    p->headerRows = 0;
    p->normalAttr.value = TEXT_ATTR_NORMAL;
    p->accentAttr.value = TEXT_ATTR_ACCENT;
    p->flags.cancelEnabled = 0;
    p->flags.indentEnabled = true;
    p->flags.savedIndentEnabled = 1;
    p->firstSelectableRow = 1;
    p->highlightY = TEXT_MENU_HIGHLIGHT_NONE;
    p->highlightX = TEXT_MENU_HIGHLIGHT_NONE;
    if (kind == TEXT_PLANE_KIND_TWO_COLUMN_MENU) {
        p->flags.twoColumns = true;
    } else {
        p->flags.twoColumns = false;
    }
    p->flags.highlight = TEXT_HIGHLIGHT_MIDDLE;
    p->flags.flag8 = 0;
    p->visible = kind != 0;
    p->left = s_planeLayouts[kind].left;
    p->menuLines = NULL;
    p->sourceRect.top = 0;
    p->sourceRect.left = 0;
    p->top = s_planeLayouts[kind].top;
    p->sourceRect.right = s_planeLayouts[kind].width;
    p->sourceRect.bottom = s_planeLayouts[kind].height;
    return plane;
}

void ScrollTextPlaneSurface(i16 plane) {
    TextPlane* p;
    i32 line;
    i32 y;
    RECT rect;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = GetTextPlane(plane);
    line = p->headerRows < 1 ? 0 : p->headerRows - 1;
    rect.right = p->sourceRect.right;
    rect.right -= 8;
    rect.bottom = p->sourceRect.bottom;
    rect.bottom -= 8;
    y = line * 16 + 8;
    LPDIRECTDRAWSURFACE surface = p->glyphSurface;
    rect.left = 8;
    rect.top = y + 16;
    surface->BltFast(8, y, surface, &rect, DDBLTFAST_NOCOLORKEY);
    rect.left = 8;
    rect.right = p->sourceRect.right - 8;
    rect.bottom = p->sourceRect.bottom - 8;
    rect.top = rect.bottom - 16;
    p->glyphSurface->Blt(&rect, NULL, &rect, DDBLT_COLORFILL, &g_clearBltFx);
}

void ClearTextPlane(i16 plane) {
    RECT rect;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    EraseTextPlaneText(plane);
    SetTextPlaneCursor(plane, GetActiveTextPlaneIndent(plane), 0);
    if (GetTextPlane(plane)->glyphSurface == NULL) {
        return;
    }
    if (GetTextPlane(plane)->kind != TEXT_PLANE_KIND_KEYPAD) {
        GetTextPlane(plane)->glyphSurface->Blt(NULL, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
        return;
    }
    rect.left = 0;
    rect.top = 0;
    rect.right = 134;
    rect.bottom = 32;
    GetTextPlane(plane)->glyphSurface->Blt(&rect, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
}

void ClearTextPlaneText(i16 plane) {
    RECT rect;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    EraseTextPlaneText(plane);
    SetTextPlaneCursor(plane, GetActiveTextPlaneIndent(plane), 0);
    if (GetTextPlane(plane)->glyphSurface == NULL) {
        return;
    }
    if (GetTextPlane(plane)->kind == TEXT_PLANE_KIND_ANALYZE_NAME) {
        return;
    }
    if (GetTextPlane(plane)->kind != TEXT_PLANE_KIND_KEYPAD) {
        GetTextPlane(plane)->glyphSurface->Blt(NULL, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
        return;
    }
    rect.left = 0;
    rect.top = 0;
    rect.right = 134;
    rect.bottom = 32;
    GetTextPlane(plane)->glyphSurface->Blt(&rect, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
}

static u16 s_hotspotImages[40][2] = {
    {0, 0},
    {IDB_BITMAP14, IDB_BITMAP148},
    {IDB_BITMAP15, IDB_BITMAP149},
    {IDB_BITMAP27, 0},
    {IDB_BITMAP28, 0},
    {IDB_BITMAP153, IDB_BITMAP163},
    {IDB_BITMAP161, IDB_BITMAP171},
    {IDB_BITMAP159, IDB_BITMAP169},
    {IDB_BITMAP158, IDB_BITMAP168},
    {IDB_BITMAP156, IDB_BITMAP166},
    {IDB_BITMAP155, IDB_BITMAP165},
    {IDB_BITMAP160, IDB_BITMAP170},
    {IDB_BITMAP157, IDB_BITMAP167},
    {IDB_BITMAP154, IDB_BITMAP164},
    {IDB_BITMAP152, IDB_BITMAP162},
    {IDB_BITMAP134, IDB_BITMAP135},
    {IDB_BITMAP138, IDB_BITMAP139},
    {IDB_BITMAP140, IDB_BITMAP141},
    {IDB_BITMAP128, IDB_BITMAP129},
    {IDB_BITMAP142, IDB_BITMAP143},
    {IDB_BITMAP144, IDB_BITMAP145},
    {IDB_BITMAP132, IDB_BITMAP133},
    {IDB_BITMAP136, IDB_BITMAP137},
    {IDB_BITMAP130, IDB_BITMAP131},
    {IDB_BITMAP146, IDB_BITMAP150},
    {IDB_BITMAP147, IDB_BITMAP151},
    {0, IDB_BITMAP345},
    {0, IDB_BITMAP335},
    {0, IDB_BITMAP336},
    {0, IDB_BITMAP337},
    {0, IDB_BITMAP338},
    {0, IDB_BITMAP339},
    {0, IDB_BITMAP340},
    {0, IDB_BITMAP341},
    {0, IDB_BITMAP342},
    {0, IDB_BITMAP343},
    {0, IDB_BITMAP344},
    {0, IDB_BITMAP334},
    {0, 0},
    {0, 0},
};

void HighlightHotspot(i16 plane, i16 id, i16 on) {
    RECT rect;
    i16 keypad;

    if (plane == TEXT_PLANE_NONE || id == HOTSPOT_AREA_NONE) {
        return;
    }
    if (plane == 0) {
        if (id >= AREA_KEYPAD_FIRST && id <= AREA_KEYPAD_LAST) {
            if (on == true) {
                keypad = FindTextPlaneByKind(TEXT_PLANE_KIND_KEYPAD);
                if (keypad != TEXT_PLANE_NONE) {
                    i32 x = s_hotspotAreas[id].left - GetTextPlane(keypad)->left;
                    i32 y = s_hotspotAreas[id].top - GetTextPlane(keypad)->top;
                    BlitImage(GetTextPlane(keypad)->glyphSurface, GetHotspotAreaImage(id, 1), x, y);
                }
            }
            return;
        }
        if (id >= AREA_MODE_FIRST) {
            BlitImage(
                g_commandBarPicture.surface,
                GetHotspotAreaImage(id, on),
                s_hotspotAreas[id].left - 16,
                0
            );
            return;
        }
        if (id == TITLE_MENU_NEW_GAME_AREA || id == TITLE_MENU_CONTINUE_AREA) {
            BlitImage(
                g_titleMenuPicture.surface,
                GetHotspotAreaImage(id, on),
                s_hotspotAreas[id].left - 240,
                s_hotspotAreas[id].top - 365
            );
            return;
        }
        BlitImage(
            g_screenLayers[SCREEN_LAYER_PANEL]->surface,
            GetHotspotAreaImage(id, on),
            0,
            s_hotspotAreas[id].top - 80
        );
        if (s_hotspotAreas[id].images == HOTSPOT_IMAGES_PANEL_LEAVE) {
            rect = g_screenLayers[SCREEN_LAYER_PANEL]->source;
            rect.top = s_hotspotAreas[id].bottom - 79;
            g_screenLayers[SCREEN_LAYER_PANEL]
                ->surface->Blt(&rect, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
        }
        g_screenLayers[SCREEN_LAYER_PANEL]->visible = true;
        return;
    }
    i32 x = s_hotspotAreas[id].left - GetTextPlane(plane)->left;
    i32 y = s_hotspotAreas[id].top - GetTextPlane(plane)->top;
    BlitImage(GetTextPlane(plane)->glyphSurface, GetHotspotAreaImage(id, on), x, y);
}

void ErasePictureSurface(i16 picture) {
    if (picture == -1) {
        return;
    }
    if (picture >= AREA_KEYPAD_FIRST && picture <= AREA_KEYPAD_LAST) {
        return;
    }
    if (picture >= AREA_MODE_FIRST) {
        g_commandBarPicture.surface->Blt(NULL, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
    } else if (picture == TITLE_MENU_NEW_GAME_AREA || picture == TITLE_MENU_CONTINUE_AREA) {
        g_titleMenuPicture.surface->Blt(NULL, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
    } else {
        g_screenLayers[SCREEN_LAYER_PANEL]->visible = false;
        ClearPanelLayerSurface();
    }
}

#ifdef GITEN_N64
// Lists a draw into the automap layer while the prepared automap is made or checked, and
// says whether to leave it out (treasurebox.c). Kinds: 0 not listed, 2 mark, 3 clear.
extern "C" b32 NoteAutomapDraw(i16 kind, i16 a, i16 b, i16 c);
#endif

void ClearLayerSurface(GZ_ENUM_PARAM(ScreenLayerSlot, i16) layer) {
    ScreenLayer* screen = g_screenLayers[layer];

#ifdef GITEN_N64
    if (layer == SCREEN_LAYER_AUTOMAP && NoteAutomapDraw(3, 0, 0, 0)) {
        return;
    }
#endif
    screen->canvas->Blt(NULL, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
}

#ifdef GITEN_N64
// Clears part of a screen layer, as ClearLayerSurface clears all of it. The area is
// clipped to the surface. Used by the automap (treasurebox.c, ClearUncoveredAutomapCells).
extern "C" void ClearLayerArea(i16 layer, i32 left, i32 top, i32 right, i32 bottom) {
    if (layer == SCREEN_LAYER_AUTOMAP && NoteAutomapDraw(0, 0, 0, 0)) {
        return; // these clears follow from the tiles listed before them
    }
    RECT area = {left < 0 ? 0 : left, top < 0 ? 0 : top, right, bottom};
    g_screenLayers[layer]->canvas->Blt(&area, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
}

extern "C" void EmuPrepareHudCopy(LPDIRECTDRAWSURFACE surface); // emu_ddraw.cpp

// The automap layer's second canvas, which the automap prepared during a step is drawn into
// (treasurebox.c, PrepareAutomap). Made when first needed, like the layer's own canvas.
static LPDIRECTDRAWSURFACE s_spareAutomapCanvas;

extern "C" int EmuGiveCachePixels(LPDIRECTDRAWSURFACE surface); // emu_ddraw.cpp, D116
extern "C" b32 ForgetPreparedAutomap(void);                     // treasurebox.c, D116

// Makes the spare canvas, the size of the automap layer, if there is none. Returns false
// when it cannot be made.
static b32 MakeSpareAutomapCanvas(void) {
    if (s_spareAutomapCanvas != NULL) {
        return true;
    }
    DDSURFACEDESC primary;
    DDSURFACEDESC desc;
    DDCOLORKEY key;
    primary.dwSize = sizeof(primary);
    primary.dwFlags = DDSD_ALL;
    if (g_primarySurface->GetSurfaceDesc(&primary) != DD_OK) {
        return false;
    }
    InitOffscreenSurfaceDesc(
        desc,
        s_layerSize[SCREEN_LAYER_AUTOMAP].cx,
        s_layerSize[SCREEN_LAYER_AUTOMAP].cy,
        primary.ddpfPixelFormat
    );
    if (g_ddraw->CreateSurface(&desc, &s_spareAutomapCanvas, NULL) != DD_OK) {
        s_spareAutomapCanvas = NULL;
        return false;
    }
    ZeroMemory(&key, sizeof(key));
    s_spareAutomapCanvas->SetColorKey(DDCKEY_SRCBLT, &key);
    return true;
}

// D116 (ISSUES.md I-024 item 4): the spare canvas is only for speed, so it gets its pixels
// from free memory alone before the automap is prepared into it (treasurebox.c
// PrepareAutomap). When there is none, the step's automap is not prepared (it is drawn at
// the step's end as usual); before, the first draw into it took them in a way that stopped
// the game when memory was short.
extern "C" b32 SpareAutomapCanvasReady(void) {
    return MakeSpareAutomapCanvas() && EmuGiveCachePixels(s_spareAutomapCanvas) != 0;
}

// D116: gives the spare canvas's pixels back when memory runs out or a battle starts
// (render3d.c release_speed_caches), unless an automap is being prepared into it. The surface
// itself is kept (it reads as zero without memory): after a swap it is the canvas shown until
// the step ended, so this frame's recorded copies may still name it. Returns 1 if memory was
// given back.
extern "C" int EmuDropSurfacePixels(LPDIRECTDRAWSURFACE surface); // emu_ddraw.cpp, D116

extern "C" int ReleaseSpareAutomapCanvas(void) {
    if (s_spareAutomapCanvas == NULL || !ForgetPreparedAutomap()) {
        return 0;
    }
    return EmuDropSurfacePixels(s_spareAutomapCanvas);
}

// Swaps the automap layer's canvas with the spare one. Returns false, having done nothing,
// when there is no spare canvas and none can be made.
extern "C" b32 SwapAutomapCanvas(void) {
    ScreenLayer* layer = g_screenLayers[SCREEN_LAYER_AUTOMAP];
    if (layer == NULL || layer->canvas == NULL || !MakeSpareAutomapCanvas()) {
        return false;
    }
    LPDIRECTDRAWSURFACE canvas = layer->canvas;
    layer->canvas = s_spareAutomapCanvas;
    s_spareAutomapCanvas = canvas;
    return true;
}

// Converts the spare canvas's HUD copy ahead of its use, in a tick without a picture.
extern "C" void PrepareAutomapHudCopy(void) {
    if (s_spareAutomapCanvas != NULL) {
        EmuPrepareHudCopy(s_spareAutomapCanvas);
    }
}

#ifdef GITEN_REPLAY
// TEST-ONLY(REPLAY), docs/TEST_ONLY_CODE.md (D130): whether the automap layer's canvas and
// the spare one hold the same pixels (the check of the prepared automap in test ROMs,
// treasurebox.c TakePreparedAutomap).
extern "C" b32 CompareAutomapCanvases(void) {
    LPDIRECTDRAWSURFACE canvas = g_screenLayers[SCREEN_LAYER_AUTOMAP]->canvas;
    DDSURFACEDESC a;
    DDSURFACEDESC b;
    a.dwSize = sizeof(a);
    b.dwSize = sizeof(b);
    if (s_spareAutomapCanvas == NULL
        || canvas->Lock(NULL, &a, DDLOCK_WAIT | DDLOCK_READONLY, NULL) != DD_OK) {
        return false;
    }
    if (s_spareAutomapCanvas->Lock(NULL, &b, DDLOCK_WAIT | DDLOCK_READONLY, NULL) != DD_OK) {
        canvas->Unlock(NULL);
        return false;
    }
    b32 same = true;
    for (DWORD row = 0; row < a.dwHeight && same; row++) {
        same = memcmp(static_cast<u8*>(a.lpSurface) + row * a.lPitch,
                      static_cast<u8*>(b.lpSurface) + row * b.lPitch, a.dwWidth * 2)
               == 0;
    }
    s_spareAutomapCanvas->Unlock(NULL);
    canvas->Unlock(NULL);
    return same;
}
#endif
#endif

void DrawPlaneIconKeyed(i16 plane, i16 x, i16 y, i16 icon, i16 frame) {
    RECT source;

    BlitImage(g_iconStagingPicture.surface, g_fusionSummaryImages[icon][frame], 0, 0);
    source.top = 0;
    source.left = 0;
    source.right = 24;
    source.bottom = 16;
    GetTextPlane(plane)->glyphSurface->BltFast(
        static_cast<i16>(x * 8),
        y,
        g_iconStagingPicture.surface,
        &source,
        DDBLTFAST_SRCCOLORKEY
    );
}

void DrawPlaneMapTileLit(i16 tile, i16 x, i16 y, i16 plane) {
    RECT source;
    RECT cell;
    DDBLTFX fx;
    i16 px;
    i16 py;

    BlitImage(g_iconStagingPicture.surface, g_mapTileImages[tile], 0, 0);
    source.right = MAP_CELL;
    source.bottom = MAP_CELL;
    source.top = 0;
    px = static_cast<i16>((x + 1) * MAP_CELL);
    py = static_cast<i16>((y + 1) * MAP_CELL);
    cell.left = px + 1;
    cell.top = py + 1;
    cell.right = px + MAP_CELL - 1;
    cell.bottom = py + MAP_CELL - 1;
    source.left = 0;
    ZeroMemory(&fx, sizeof(fx));
    fx.dwSize = sizeof(fx);
    fx.dwFillColor = (g_greenMask >> 1) & g_greenMask;
    GetTextPlane(plane)->glyphSurface->Blt(&cell, NULL, NULL, DDBLT_COLORFILL, &fx);
    GetTextPlane(plane)->glyphSurface->BltFast(
        px,
        py,
        g_iconStagingPicture.surface,
        &source,
        DDBLTFAST_SRCCOLORKEY
    );
}

void DrawPlaneMapTile(i16 tile, i16 x, i16 y, i16 plane) {
    RECT source;
    RECT cell;
    DDBLTFX fx;

    BlitImage(g_iconStagingPicture.surface, g_mapTileImages[tile], 0, 0);
    source.right = MAP_CELL;
    source.bottom = MAP_CELL;
    source.top = 0;
    source.left = 0;
    cell.left = static_cast<i16>((x + 1) * MAP_CELL);
    cell.top = static_cast<i16>((y + 1) * MAP_CELL);
    cell.right = static_cast<i16>((x + 1) * MAP_CELL) + MAP_CELL;
    cell.bottom = static_cast<i16>((y + 1) * MAP_CELL) + MAP_CELL;
    ZeroMemory(&fx, sizeof(fx));
    fx.dwSize = sizeof(fx);
    fx.dwFillColor = 0;
    GetTextPlane(plane)->glyphSurface->Blt(&cell, NULL, NULL, DDBLT_COLORFILL, &fx);
    GetTextPlane(plane)->glyphSurface->BltFast(
        static_cast<i16>((x + 1) * MAP_CELL),
        static_cast<i16>((y + 1) * MAP_CELL),
        g_iconStagingPicture.surface,
        &source,
        DDBLTFAST_SRCCOLORKEY
    );
}

void DrawMapMark(i16 mark, i16 x, i16 y) {
    RECT source;

#ifdef GITEN_N64
    if (NoteAutomapDraw(2, mark, x, y)) {
        return;
    }
#endif
    BlitImage(g_iconStagingPicture.surface, g_mapMarkImages[mark], 0, 0);
    source.top = 0;
    source.right = MAP_CELL;
    source.bottom = MAP_CELL;
    source.left = 0;
    g_screenLayers[SCREEN_LAYER_AUTOMAP]->canvas->BltFast(
        static_cast<i16>(x * MAP_CELL + MAP_CELL / 2),
        static_cast<i16>(y * MAP_CELL + MAP_CELL / 2),
        g_iconStagingPicture.surface,
        &source,
        DDBLTFAST_SRCCOLORKEY
    );
}

void DrawPlaneMapMark(i16 mark, i16 x, i16 y, i16 plane) {
    RECT source;

    if (GetTextPlane(plane)->kind == TEXT_PLANE_FREE) {
        return;
    }
    BlitImage(g_iconStagingPicture.surface, g_mapMarkImages[mark], 0, 0);
    source.top = 0;
    source.right = MAP_CELL;
    source.bottom = MAP_CELL;
    source.left = 0;
    GetTextPlane(plane)->glyphSurface->BltFast(
        static_cast<i16>((x + 1) * MAP_CELL),
        static_cast<i16>((y + 1) * MAP_CELL),
        g_iconStagingPicture.surface,
        &source,
        DDBLTFAST_SRCCOLORKEY
    );
}

void ClearTextPlaneRight(i16 plane) {
    RECT rect;

    rect = GetTextPlane(plane)->sourceRect;
    rect.left = 264;
    rect.bottom = 264;
    GetTextPlane(plane)->glyphSurface->Blt(&rect, NULL, NULL, DDBLT_COLORFILL, &g_clearBltFx);
}

#ifdef GITEN_N64
extern "C" unsigned int PlatformSurfaceGeneration(const IDirectDrawSurface* s); // emu_ddraw.cpp

// The content number of a screen layer's surface: it changes whenever anything draws there.
extern "C" unsigned int GetLayerGeneration(i16 layer) {
    return PlatformSurfaceGeneration(g_screenLayers[layer]->canvas);
}
#endif

void DrawLayerGauge(i16 slot, u16 value, u16 max, i16 upper) {
    RECT full;
    RECT used;
    DDBLTFX red;
    DDBLTFX green;
    ScreenLayer* layer;
    i32 width;

    used.left = GAUGE_LEFT;
    full.left = GAUGE_LEFT;
    used.right = GAUGE_LEFT + GAUGE_WIDTH;
    full.right = GAUGE_LEFT + GAUGE_WIDTH;
    if (upper) {
        used.top = 29;
        full.top = 29;
        used.bottom = 39;
        full.bottom = 39;
    } else {
        used.top = 45;
        full.top = 45;
        used.bottom = 55;
        full.bottom = 55;
    }
    ZeroMemory(&red, sizeof(red));
    red.dwSize = sizeof(red);
    red.dwFillColor = g_redMask;
    ZeroMemory(&green, sizeof(green));
    green.dwSize = sizeof(green);
    green.dwFillColor = g_greenMask;
    layer = g_screenLayers[slot];
    if (value <= 0) {
        layer->canvas->Blt(&used, NULL, NULL, DDBLT_COLORFILL, &red);
        return;
    }
    if (value >= max) {
        layer->canvas->Blt(&full, NULL, NULL, DDBLT_COLORFILL, &green);
        return;
    }
    if (max != 0) {
        width = value * GAUGE_WIDTH / max;
    } else {
        width = value * GAUGE_WIDTH;
    }
    full.left = used.right = GAUGE_LEFT + GAUGE_WIDTH - width;
    layer->canvas->Blt(&used, NULL, NULL, DDBLT_COLORFILL, &red);
    layer->canvas->Blt(&full, NULL, NULL, DDBLT_COLORFILL, &green);
}

void DrawStatusPortrait(BmpFile* bmp) {
    RECT source;

    if (bmp == NULL) {
        CopySurfaceSquare(
            g_statusPortraitPicture.surface,
            g_npcTexture.surface,
            g_npcTexture.width
        );
    } else {
        LoadBitmapToSurface16(bmp, &g_statusPortraitPicture.surface, NULL);
    }
    source.left = 0;
    source.bottom = 256;
    source.right = 256;
    source.top = 0;
    g_statusPicture.surface
        ->BltFast(148, 20, g_statusPortraitPicture.surface, &source, DDBLTFAST_SRCCOLORKEY);
}

static RECT s_scrollStripRect = {0, 304, 640, 328};

void ScrollPlaneMapDown(i16 plane) {
    TextPlane* p = GetTextPlane(plane);
    RECT rect;

    rect.right = p->sourceRect.right - MAP_CELL;
    rect.left = MAP_CELL;
    rect.top = MAP_CELL;
    rect.bottom = p->sourceRect.bottom - 40;
    p->glyphSurface->BltFast(MAP_CELL, 2 * MAP_CELL, p->glyphSurface, &rect, DDBLTFAST_NOCOLORKEY);
    rect.bottom = 2 * MAP_CELL;
    p->glyphSurface->Blt(&rect, NULL, &rect, DDBLT_COLORFILL, &g_clearBltFx);
    p->glyphSurface
        ->Blt(&s_scrollStripRect, NULL, &s_scrollStripRect, DDBLT_COLORFILL, &g_clearBltFx);
}

void ScrollPlaneMapLeft(i16 plane) {
    TextPlane* p = GetTextPlane(plane);
    RECT rect;

    rect.left = 2 * MAP_CELL;
    rect.top = MAP_CELL;
    rect.right = p->sourceRect.right - MAP_CELL;
    rect.bottom = p->sourceRect.bottom - 24;
    p->glyphSurface->BltFast(MAP_CELL, MAP_CELL, p->glyphSurface, &rect, DDBLTFAST_NOCOLORKEY);
    rect.left = rect.right - MAP_CELL;
    p->glyphSurface->Blt(&rect, NULL, &rect, DDBLT_COLORFILL, &g_clearBltFx);
    p->glyphSurface
        ->Blt(&s_scrollStripRect, NULL, &s_scrollStripRect, DDBLT_COLORFILL, &g_clearBltFx);
}

void ScrollPlaneMapUp(i16 plane) {
    TextPlane* p = GetTextPlane(plane);
    RECT rect;

    rect.left = MAP_CELL;
    rect.top = 2 * MAP_CELL;
    rect.right = p->sourceRect.right - MAP_CELL;
    rect.bottom = p->sourceRect.bottom - 24;
    p->glyphSurface->BltFast(MAP_CELL, MAP_CELL, p->glyphSurface, &rect, DDBLTFAST_NOCOLORKEY);
    rect.top = rect.bottom - MAP_CELL;
    p->glyphSurface->Blt(&rect, NULL, &rect, DDBLT_COLORFILL, &g_clearBltFx);
    p->glyphSurface
        ->Blt(&s_scrollStripRect, NULL, &s_scrollStripRect, DDBLT_COLORFILL, &g_clearBltFx);
}

void ScrollPlaneMapRight(i16 plane) {
    TextPlane* p = GetTextPlane(plane);
    RECT rect;

    rect.right = p->sourceRect.right - 2 * MAP_CELL;
    rect.left = MAP_CELL;
    rect.top = MAP_CELL;
    rect.bottom = p->sourceRect.bottom - 24;
    p->glyphSurface->BltFast(2 * MAP_CELL, MAP_CELL, p->glyphSurface, &rect, DDBLTFAST_NOCOLORKEY);
    rect.right = 2 * MAP_CELL;
    p->glyphSurface->Blt(&rect, NULL, &rect, DDBLT_COLORFILL, &g_clearBltFx);
    p->glyphSurface
        ->Blt(&s_scrollStripRect, NULL, &s_scrollStripRect, DDBLT_COLORFILL, &g_clearBltFx);
}

static i32 s_padGrid[10] = {
    PAD_NONE,
    PAD_FORWARD,
    PAD_NONE,
    PAD_LEFT,
    PAD_RELEASED,
    PAD_RIGHT,
    PAD_NONE,
    PAD_BACK,
    PAD_NONE,
    PAD_NONE,
};

b32 CreateScreenLayer(GZ_ENUM_PARAM(ScreenLayerSlot, i32) slot) {
    DDSURFACEDESC primary;
    DDSURFACEDESC desc;
    DDCOLORKEY key;
    ScreenLayer* layer;

    layer = new ScreenLayer;
    if (layer == NULL) {
        return true;
    }
    primary.dwSize = sizeof(primary);
    primary.dwFlags = DDSD_ALL;
    if (g_primarySurface->GetSurfaceDesc(&primary) != DD_OK) {
        return false;
    }
    InitOffscreenSurfaceDesc(
        desc,
        s_layerSize[slot].cx,
        s_layerSize[slot].cy,
        primary.ddpfPixelFormat
    );
    if (g_ddraw->CreateSurface(&desc, &layer->surface, NULL) != DD_OK) {
        delete layer;
        return true;
    }
    ZeroMemory(&key, sizeof(key));
    layer->surface->SetColorKey(DDCKEY_SRCBLT, &key);
    if (!PaintLayer(slot, layer)) {
        ReleaseComObject(layer->surface);
        delete layer;
        return true;
    }
    if (s_layerHasWorkSurface[slot]) {
        if (g_ddraw->CreateSurface(&desc, &layer->canvas, NULL) != DD_OK) {
            ReleaseComObject(layer->surface);
            delete layer;
            return true;
        }
        layer->canvas->SetColorKey(DDCKEY_SRCBLT, &key);
    } else {
        layer->canvas = NULL;
    }
    layer->visible =
        slot > SCREEN_LAYER_DEFAULT_VISIBLE_BEGIN - 1 && slot < SCREEN_LAYER_DEFAULT_VISIBLE_END;
    if (slot == SCREEN_LAYER_TEXT) {
        layer->visible = true;
    }
    layer->slot = slot;
#ifdef GITEN_N64
    // The command panel is cleared whenever it is hidden and shown only in battles and
    // menus: its memory goes back to the heap on each clear (D95, load on demand).
    if (slot == SCREEN_LAYER_PANEL) {
        PlatformFreeOnClear(layer->surface);
        PlatformFreeOnClear(layer->canvas);
    }
#endif
    layer->x = s_layerOrigin[slot].x;
    layer->y = s_layerOrigin[slot].y;
    layer->bltFlags = DDBLTFAST_SRCCOLORKEY;
    layer->source.left = 0;
    layer->source.top = 0;
    layer->source.right = s_layerSize[slot].cx;
    layer->source.bottom = s_layerSize[slot].cy;
    g_layerStack[slot] = layer;
    g_screenLayers[slot] = layer;
    return false;
}

GZ_ENUM_RETURN(ScreenLayerSlot, i32) LayerAtPoint(u32 x, u32 y) {
    i32 i;
    ScreenLayer* layer;
    LPDIRECTDRAWSURFACE surface;
    DDSURFACEDESC desc;
    i32 dx;
    i32 dy;
    u16 pixel;

    for (i = 0; i < SCREEN_LAYER_COUNT - 1; i++) {
        layer = g_layerStack[i];
        if (LAYER_HIT(layer, x, y)) {
            if (layer->slot != SCREEN_LAYER_NAVIGATION) {
                break;
            }
            dx = x - layer->x;
            dy = y - layer->y;
            ZeroMemory(&desc, sizeof(desc));
            surface = layer->surface;
            desc.dwSize = sizeof(desc);
            desc.dwFlags = DDSD_CAPS;
            desc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY;
            surface->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_READONLY | DDLOCK_NOSYSLOCK, NULL);
            pixel = static_cast<u16*>(desc.lpSurface)[dy * PAD_SIZE + dx];
            layer->surface->Unlock(desc.lpSurface);
            if (pixel) {
                g_heldPadButton = s_pressedPadButton = s_padGrid[dy / PAD_CELL * 3 + dx / PAD_CELL];
                break;
            }
        }
    }
    if (i < SCREEN_LAYER_COUNT - 1) {
        return g_layerStack[i]->slot;
    }
    return SCREEN_LAYER_NONE;
}

b32 PadButtonAtPoint(u32 x, u32 y) {
    ScreenLayer* layer = g_screenLayers[SCREEN_LAYER_NAVIGATION];
    LPDIRECTDRAWSURFACE surface;
    DDSURFACEDESC desc;
    i32 dx;
    i32 dy;
    u16 pixel;

    if (LAYER_HIT(layer, x, y) && layer->slot == SCREEN_LAYER_NAVIGATION) {
        dx = x - layer->x;
        dy = y - layer->y;
        ZeroMemory(&desc, sizeof(desc));
        surface = layer->surface;
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS;
        desc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY;
        surface->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_READONLY | DDLOCK_NOSYSLOCK, NULL);
        pixel = static_cast<u16*>(desc.lpSurface)[dy * PAD_SIZE + dx];
        layer->surface->Unlock(desc.lpSurface);
        if (pixel) {
            g_heldPadButton = s_padGrid[dy / PAD_CELL * 3 + dx / PAD_CELL];
            return g_heldPadButton == s_pressedPadButton;
        }
    }
    return false;
}
