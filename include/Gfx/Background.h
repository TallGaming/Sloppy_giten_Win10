#ifndef GITEN_GFX_BACKGROUND_H
#define GITEN_GFX_BACKGROUND_H

#include <rva.h>

#include <Ints.h>

struct ImageRequest;

void* LoadImageRequest(struct ImageRequest* request, i16 mode);
#ifdef GITEN_N64
void* LoadImageRequestHeader(struct ImageRequest* request, i16 mode); /* D67 */
#endif

void ShowBackground(i16 image, i16 arg);

void RestoreBackground(void);

void BackgroundParameterNop(i16 parameter, i16 mode);
void RestoreBackgroundParameter(void);

void RequestPaletteRefresh(void);

void WaitPaletteRefresh(void);

static __inline void RefreshPalette(void) {
    RequestPaletteRefresh();
    WaitPaletteRefresh();
}

#endif
