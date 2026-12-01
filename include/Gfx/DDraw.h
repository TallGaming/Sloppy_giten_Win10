#ifndef GITEN_GFX_DDRAW_H
#define GITEN_GFX_DDRAW_H

#include <Win32.h>

#ifdef __cplusplus
extern "C" {
#endif

#define IsPalettizedSurface(desc) ((desc).ddpfPixelFormat.dwRGBBitCount < 16)

    extern IDirectDraw* g_ddraw;

    extern DDBLTFX g_clearBltFx;

#ifdef GITEN_N64
    void PlatformClearSurface(LPDIRECTDRAWSURFACE surface, const RECT* rect);
    void PlatformFreeOnClear(LPDIRECTDRAWSURFACE surface); /* n64/src/emu_ddraw.cpp, D95 */
#define ClearDisplaySurface(surface, rect) PlatformClearSurface((surface), (rect))
#else
#define ClearDisplaySurface(surface, rect)                                                         \
    IDirectDrawSurface_Blt(surface, rect, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &g_clearBltFx)
#endif

#define InitOffscreenSurfaceDesc(desc, width, height, pixelFormat)                                 \
    do {                                                                                           \
        ZeroMemory(&(desc), sizeof(desc));                                                         \
        (desc).dwSize = sizeof(desc);                                                              \
        (desc).dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;                  \
        (desc).dwWidth = (width);                                                                  \
        (desc).dwHeight = (height);                                                                \
        (desc).ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;                     \
        (desc).ddpfPixelFormat = (pixelFormat);                                                    \
    } while (0)

    extern u8 g_redShift;
    extern u8 g_greenShift;
    extern u8 g_blueShift;
    extern u8 g_redLoss;
    extern u8 g_greenLoss;
    extern u8 g_blueLoss;

#ifdef GITEN_N64
#define WriteSurfacePixel16(destination, offset, pixel)                                            \
    (((destination)[offset] = HIBYTE(pixel)), ((destination)[(offset) + 1] = LOBYTE(pixel)))
#else
#define WriteSurfacePixel16(destination, offset, pixel)                                            \
    (((destination)[offset] = LOBYTE(pixel)), ((destination)[(offset) + 1] = HIBYTE(pixel)))
#endif

    static __inline DWORD PackSurfaceColor(u8 red, u8 green, u8 blue) {
        DWORD blueValue = blue >> g_blueLoss;
        DWORD greenValue = green >> g_greenLoss;
        DWORD redValue = red >> g_redLoss;
        return (blueValue << g_blueShift) | (greenValue << g_greenShift) | (redValue << g_redShift);
    }

#ifdef __cplusplus
}
#endif

#endif
