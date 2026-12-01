#include <rva.h>

#include <Script/ScriptStatus.h>
#include <Script/TextState.h>
#include <Text/Font.h>
#include <Text/TextPlane.h>
#include <Text/TextWindow.h>
#include <Text/WindowText.h>

#include <mbstring.h>

void PrintWindowText(i16 window, const char* text, u16 attr, i16 style, i16 noKinsoku) {
    TextState state;
    u16 ch;
    u16 savedAttr;
    u16 activeAttr;
    i16 pos;

    if (window == TEXT_PLANE_NONE) {
        return;
    }
    activeAttr = attr;
    if (!activeAttr) {
        activeAttr = GetTextPlaneAttr(window);
    }
    InitTextStateFlags(&state, style, false);
    state.messageHookEnabled = false;
    state.delayRamp = false;
    state.scrollEnabled = false;
    state.timedWait = false;
    state.inputWait = 0;
    savedAttr = SetTextPlaneAttr(window, activeAttr);
    for (pos = 0; text[pos];) {
        pos = ReadTextChar(&ch, text, pos);
        if (ch == '\n') {
            AdvanceWindowLine(window);
        } else {
#if defined(GITEN_ENGLISH)
            BreakBeforeWord(window, ch, (const u8*)text + pos, (i32)strlen(text + pos), noKinsoku);
#endif
            PutTextChar(window, ch, &state, noKinsoku);
        }
    }
    SetTextPlaneAttr(window, savedAttr);
}

i16 PutTextChar(i16 plane, u16 ch, TextState* state, i16 choosing) {
    i16 width = 1;
    i16 slack;
    i16 result;
    i16 x;
    i16 y;
    u16 attr;
    u8* text;
    TextAttr* attrs;

    if (IsTwoByteTextChar(ch)) {
        width = 2;
    }
    slack = 0;
    if (!choosing) {
        slack = -2;
        if (_mbschr(
                "\201\146\201\150\201\152\201\154\201\156\201\160\201\162\201\164\201\166\201\170"
                "\201\172\201\101\201\103\201\102\201\104\201\111\201\110",
                ch
            )) {
            slack = 0;
        } else if (_mbschr(
                       "\201\145\201\147\201\151\201\153\201\155\201\157\201\161\201\163\201\165"
                       "\201\167\201\171",
                       ch
                   )) {
            slack = -4;
        }
    }
#if defined(GITEN_ENGLISH)
    // D143: the 2-cell right margin is Japanese line breaking (kinsoku: room for closing marks
    // that may not start a line); half-width English uses the whole line, the widths the
    // translation is fitted to (the event window's 76 cells).
    if (ch < 0x80) {
        slack = 0;
    }
    // D143: a space that does not fit ends the line instead of starting the next one with a
    // blank; dropped, so a full window then waits on the word after it as usual.
    if (ch == ' ' && plane != TEXT_PLANE_NONE
        && GetTextPlaneCursorX(plane) + width > GetTextPlane(plane)->cols + slack) {
        ReserveTextPlaneCells(plane, width, slack);
        return 0;
    }
#endif
    if (ReserveTextPlaneCells(plane, width, slack)) {
        SetWindowDeferredChar(plane, ch);
        return SCRIPT_DEFERRED_CHAR;
    }
    x = GetTextPlaneCursorX(plane);
    y = GetTextPlaneCursorY(plane);
    attr = GetTextPlaneAttr(plane);
    DrawTextCell(plane, ch, attr, x * 8, y);
    text = GetTextPlaneRowText(plane, y);
    attrs = GetTextPlaneAttrRow(plane, y);
    if (width > 1) {
        StoreTextCell(text, attrs, x, ch >> 8, attr);
        x++;
    }
    StoreTextCell(text, attrs, x, ch, attr);
    MoveTextPlaneCursorX(plane, width);
    result = state->delayOn ? width : 0;
    return result;
}

#if defined(GITEN_ENGLISH)
// A half-width character that belongs to a word: printable, not a space.
static b32 IsWordByte(u16 ch) {
    return ch > 0x20 && ch < 0x7f;
}

void BreakBeforeWord(i16 plane, u16 ch, const u8* next, i32 avail, i16 choosing) {
    TextPlane* p;
    u8* row;
    i16 length;

    if (plane == TEXT_PLANE_NONE || !IsWordByte(ch)) {
        return;
    }
    p = GetTextPlane(plane);
    if (p->cursorX <= 0 || p->cursorY >= p->rows) {
        return;
    }
    row = GetTextPlaneRowText(plane, p->cursorY);
    if (row[p->cursorX - 1] != 0x20) {
        return; // inside a word, or after full-width text: nothing to keep together
    }
    for (length = 1; length - 1 < avail && IsWordByte(next[length - 1]); length++) {
    }
    // No right margin, as PutTextChar gives half-width characters in English
    (void)choosing;
    ReserveTextPlaneCells(plane, length, 0);
}
#endif
