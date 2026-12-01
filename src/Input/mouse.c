#include <rva.h>

#include <Input/Mouse.h>
#include <Input/MouseClickState.h>
#include <Sound/Sound.h>

i16 g_mouseLeftClick;

i16 g_mouseLeftClickX;

i16 g_mouseLeftClickY;

i16 g_mouseRightClickY;

i16 g_mouseRightClickX;

i16 g_hoveredObjectId;

MousePosition g_mousePosition;

i16 g_selectedObjectId;

i16 g_mouseRightClick;

void LatchMouseClicks(void) {
    if ((g_mousePosition.buttons & MOUSE_LEFT_PRESSED) && g_mouseLeftClick == MOUSE_CLICK_NONE) {
        g_mouseLeftClick = MOUSE_CLICK_PRESENT;
        g_mouseLeftClickX = g_mousePosition.x;
        g_mouseLeftClickY = g_mousePosition.y;
    }
    if ((g_mousePosition.buttons & MOUSE_RIGHT_PRESSED) && g_mouseRightClick == MOUSE_CLICK_NONE) {
        g_mouseRightClick = MOUSE_CLICK_PRESENT;
        g_mouseRightClickX = g_mousePosition.x;
        g_mouseRightClickY = g_mousePosition.y;
    }
}

void ClearMouseClicks(void) {
    g_mouseLeftClick = MOUSE_CLICK_NONE;
    g_mouseRightClick = MOUSE_CLICK_NONE;
}

GZ_ENUM_RETURN(MouseClickState, i16) TakeMouseCancel(GZ_ENUM_PARAM(MouseCancelMode, i16) clearSelection) {
    if (g_mouseRightClick == MOUSE_CLICK_NONE) {
        return MOUSE_CLICK_NONE;
    }
    ClearMouseClicks();
    if (clearSelection == MOUSE_CANCEL_IGNORE) {
        return MOUSE_CLICK_NONE;
    }
    ClearMouseSelection();
    PlaySoundEffect(2);
    return MOUSE_CLICK_PRESENT;
}

GZ_ENUM_RETURN(MouseClickState, i16) TakeMouseCancelSound(void) {
    if (g_mouseRightClick == MOUSE_CLICK_NONE) {
        return MOUSE_CLICK_NONE;
    }
    ClearMouseClicks();
    PlaySoundEffect(2);
    return MOUSE_CLICK_PRESENT;
}

GZ_ENUM_RETURN(MouseClickState, i16) TakeMouseLeftClick(void) {
    if (g_mouseLeftClick != MOUSE_CLICK_NONE) {
        ClearMouseClicks();
        return MOUSE_CLICK_PRESENT;
    }
    return MOUSE_CLICK_NONE;
}

void SetMouseState(GZ_ENUM_PARAM(MouseButtonBits, i16) buttons, i16 x, i16 y) {
    g_mousePosition.buttons = buttons;
    g_mousePosition.x = x;
    g_mousePosition.y = y;
}

i16 GetMouseX(void) {
    return g_mousePosition.x;
}

i16 GetMouseY(void) {
    return g_mousePosition.y;
}

GZ_ENUM_RETURN(MouseClickState, i16) GetMouseRightClick(void) {
    return g_mouseRightClick;
}

GZ_ENUM_RETURN(MouseClickState, i16) GetMouseLeftClick(void) {
    return g_mouseLeftClick;
}
