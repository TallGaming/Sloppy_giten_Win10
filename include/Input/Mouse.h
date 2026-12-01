#ifndef GITEN_INPUT_MOUSE_H
#define GITEN_INPUT_MOUSE_H

#include <EnumDomain.h>
#include <Input/MouseCancelMode.h>
#include <Input/MouseClickState.h>
#include <Ints.h>

GZ_ENUM_FLAGS_BEGIN(MouseButtonBits, i16)
MOUSE_BUTTONS_NONE = 0, MOUSE_LEFT_DOWN = 0x01, MOUSE_LEFT_WAS_DOWN = 0x02,
                        MOUSE_LEFT_PRESSED = 0x04, MOUSE_LEFT_RELEASED = 0x08,
                        MOUSE_RIGHT_DOWN = 0x10, MOUSE_RIGHT_WAS_DOWN = 0x20,
                        MOUSE_RIGHT_PRESSED = 0x40,
                        MOUSE_RIGHT_RELEASED = 0x80 GZ_ENUM_FLAGS_END(MouseButtonBits)

#define MOUSE_STATE_MASK 0x0f
#define MOUSE_RIGHT_SHIFT 4
#define MOUSE_UP 0
#define MOUSE_HELD (MOUSE_LEFT_DOWN | MOUSE_LEFT_WAS_DOWN)
#define MOUSE_CLICK (MOUSE_LEFT_DOWN | MOUSE_LEFT_PRESSED)
#define MOUSE_LET_GO (MOUSE_LEFT_WAS_DOWN | MOUSE_LEFT_RELEASED)

#define RecordMouseButtonEdges(buttons, current, previous, shift)                                  \
    do {                                                                                           \
        if ((current) != (previous)) {                                                             \
            if (current) {                                                                         \
                (buttons) |= MOUSE_LEFT_PRESSED << (shift);                                        \
            } else {                                                                               \
                (buttons) |= MOUSE_LEFT_RELEASED << (shift);                                       \
            }                                                                                      \
        }                                                                                          \
        if (previous) {                                                                            \
            (buttons) |= MOUSE_LEFT_WAS_DOWN << (shift);                                           \
        }                                                                                          \
        (previous) = (current);                                                                    \
    } while (0)

                            typedef struct MousePosition {
    i16 x;
    i16 y;
    i16 buttons;
} MousePosition;

extern MousePosition g_mousePosition;
extern i16 g_mouseLeftClick;
extern i16 g_mouseLeftClickX;
extern i16 g_mouseLeftClickY;
extern i16 g_mouseRightClick;
extern i16 g_mouseRightClickX;
extern i16 g_mouseRightClickY;

extern i16 g_hoveredObjectId;
extern i16 g_selectedObjectId;

static __inline void ClearMouseSelection(void) {
    g_hoveredObjectId = -1;
    g_selectedObjectId = -1;
}

void LatchMouseClicks(void);
void ClearMouseClicks(void);
GZ_ENUM_RETURN(MouseClickState, i16) TakeMouseCancel(GZ_ENUM_PARAM(MouseCancelMode, i16) clearSelection);
GZ_ENUM_RETURN(MouseClickState, i16) TakeMouseCancelSound(void);
GZ_ENUM_RETURN(MouseClickState, i16) TakeMouseLeftClick(void);
void SetMouseState(GZ_ENUM_PARAM(MouseButtonBits, i16) buttons, i16 x, i16 y);
i16 GetMouseX(void);
i16 GetMouseY(void);
GZ_ENUM_RETURN(MouseClickState, i16) GetMouseRightClick(void);
GZ_ENUM_RETURN(MouseClickState, i16) GetMouseLeftClick(void);

#endif
