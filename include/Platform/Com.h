#ifndef GITEN_PLATFORM_COM_H
#define GITEN_PLATFORM_COM_H

#include <Win32.h>

#ifdef GITEN_N64
#ifdef __cplusplus
extern "C"
#endif
    void PlatformReleaseObject(void* object);
#define ReleaseComObject(object)                                                                   \
    do {                                                                                           \
        if ((object) != NULL) {                                                                    \
            PlatformReleaseObject(object);                                                         \
            (object) = NULL;                                                                       \
        }                                                                                          \
    } while (0)
#else
#define ReleaseComObject(object)                                                                   \
    do {                                                                                           \
        if ((object) != NULL) {                                                                    \
            (object)->Release();                                                                   \
            (object) = NULL;                                                                       \
        }                                                                                          \
    } while (0)
#endif

#endif
