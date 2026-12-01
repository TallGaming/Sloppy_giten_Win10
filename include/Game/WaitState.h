#ifndef GITEN_GAME_WAITSTATE_H
#define GITEN_GAME_WAITSTATE_H

#include <rva.h>

#include <EnumDomain.h>
#include <Platform/ScreenFade.h>

typedef enum WaitMode {
    WAIT_FRAMES = 0,
    WAIT_INPUT = 1,
    WAIT_INPUT_OR_FRAMES = 2,
    WAIT_FADE = 3,
} WaitMode;

GZ_ENUM_FLAGS_BEGIN(WaitInputMask, u16)
WAIT_ON_LEFT_DOWN = 1, WAIT_ON_LEFT_PRESSED = 2,
                       WAIT_ON_ANY_INPUT = 0xffff GZ_ENUM_FLAGS_END(WaitInputMask)

                           void
                           PushWaitState(
                               i16 mode,
                               GZ_ENUM_PARAM(WaitInputMask, u16) inputMask,
                               u16 frames,
                               i16 unused
                           );

static __inline void StartScreenFadeAndWait(GZ_ENUM_PARAM(ScreenFadeMode, i16) kind, i16 speed) {
    StartScreenFade(kind, speed);
    PushWaitState(WAIT_FADE, 0, 0, -1);
}

void PushScreenFade(GZ_ENUM_PARAM(ScreenFadeMode, i16) kind, i16 speed);

void FadeScreenAndWait(GZ_ENUM_PARAM(ScreenFadeMode, i16) kind, i16 speed);

i16 PushMessageBox(i16 window, const char* text);

#endif
