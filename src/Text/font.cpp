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

POINT s_layerOrigin[SCREEN_LAYER_COUNT] = {
    {0, 0},
    {560, 80},
    {4, 4},
    {40, 6},
    {108, 6},
    {532, 4},
    {4, 80},
    {536, 216},
    {16, 336},
    {224, 336},
    {432, 336},
    {16, 408},
    {224, 408},
    {432, 408},
    {0, 328},
};

static i32 s_panelStates[PARTY_PANEL_COUNT] = {0};

static i16 s_shownCharacter = 0;

static SavedLayer s_savedScreenLayers[SCREEN_LAYER_COUNT] = {0};

static i16 s_panelCommandIds[PANEL_COMMAND_ROWS] = {0};

b16 ReturnZero(void) {
    return false;
}

void RedrawTextPlane(i16 plane) {
    const TextPlane* p;
    i16 y;
    i16 x;
    i16 px;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = GetTextPlane(plane);
    for (y = 0; y < p->rows; y++) {
        px = 0;
        for (x = 0; x < p->cols;) {
            DrawNextTextCell(plane, p, x, y, px);
        }
    }
}

void RedrawTextRun(i16 plane, i16 x, i16 y, i16 count) {
    i16 px = x * 8;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    const TextPlane* const p = GetTextPlane(plane);
    count += x;
    while (x < count) {
        DrawNextTextCell(plane, p, x, y, px);
    }
}

i16 ToggleTextRunHighlight(i16 plane, i16 x, i16 y) {
    TextPlane* p;
    i16 i;
    TextAttr* row;
    u16 attr;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    p = GetTextPlane(plane);
    for (i = x; i < p->cols; i++) {
        if (TextPlaneTextRow(p, y)[i] == 0) {
            return i - x;
        }
        row = TextPlaneAttrRow(p, y);
        attr = row[i].value;
        if (p->flags.highlight == TEXT_HIGHLIGHT_MIDDLE) {
            attr = SwapMiddleNibbles(attr);
        } else if (p->flags.highlight == TEXT_HIGHLIGHT_OUTER) {
            attr = SwapOuterNibbles(attr);
        } else {
            attr = SwapLowNibbles(attr);
        }
        row[i].value = attr;
    }
    return i - x;
}

i16 SetTextRunAttr(i16 plane, i16 x, i16 y, u16 attr) {
    TextPlane* p;
    i16 i;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    p = GetTextPlane(plane);
    for (i = x; i < p->cols; i++) {
        if (TextPlaneTextRow(p, y)[i] == 0) {
            break;
        }
        TextPlaneAttrRow(p, y)[i].value = attr;
    }
    return i - x;
}

void ReverseTextRun(i16 plane, i16 x, i16 y, i16 count) {
    TextAttr* row;
    i16 i;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    row = TextPlaneAttrRow(GetTextPlane(plane), y);
    for (i = 0; i < count; i++) {
        row[x + i].value = SwapOuterNibbles(row[x + i].value);
    }
}

void BlankTextRun(i16 plane, i16 x, i16 y, i16 count) {
    TextAttr* row;
    i16 i;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    row = TextPlaneAttrRow(GetTextPlane(plane), y);
    for (i = 0; i < count; i++) {
        SpreadLowNibble(&row[x + i]);
    }
}

void ResetTextPlanes(void) {
    int i;

    for (i = 0; i < TEXT_PLANE_COUNT; i++) {
        GetTextPlane(i)->kind = TEXT_PLANE_FREE;
        GetTextPlane(i)->visible = false;
        GetTextPlane(i)->surface = NULL;
        GetTextPlane(i)->glyphSurface = NULL;
    }
}

i16 FreeTextPlane(u16 plane) {
    i32 i;

    if (GetTextPlane(plane)->surface == NULL) {
        return -1;
    }
    for (i = 0; i < TEXT_PLANE_MAX_ROWS; i++) {
        delete GetTextPlane(plane)->text[i];
        delete GetTextPlane(plane)->attrs[i];
    }
    GetTextPlane(plane)->text = static_cast<u8**>(FreeBlock(GetTextPlane(plane)->text));
    GetTextPlane(plane)->attrs = static_cast<TextAttr**>(FreeBlock(GetTextPlane(plane)->attrs));
    ReleaseComObject(GetTextPlane(plane)->surface);
    ReleaseComObject(GetTextPlane(plane)->glyphSurface);
    memset(GetTextPlane(plane), 0, sizeof(TextPlane));
    GetTextPlane(plane)->kind = TEXT_PLANE_FREE;
    GetTextPlane(plane)->visible = false;
    return -1;
}

i16 CloseTextWindow(i16 window) {
    if (window == TEXT_PLANE_NONE) {
        return window;
    }
    if (window == 0) {
        GetTextPlane(0)->visible = false;
        return window;
    }
    return FreeTextPlane(window);
}

i32 GetTextPlaneAttr(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->attr.value;
    }
    return 0;
}

u16 SetTextPlaneAttr(i16 plane, u16 attr) {
    u16 old = 0;

    if (plane != TEXT_PLANE_NONE) {
        old = GetTextPlane(plane)->attr.value;
        GetTextPlane(plane)->attr.value = attr;
    }
    return old;
}

void ResetTextPlaneNormalAttr(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        GetTextPlane(plane)->normalAttr.value = TEXT_ATTR_NORMAL;
    }
}

void ResetTextPlaneAccentAttr(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        GetTextPlane(plane)->accentAttr.value = TEXT_ATTR_ACCENT;
    }
}

void SaveTextPlaneAttr(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        SaveCurrentTextAttr(GetTextPlane(plane));
    }
}

void SaveAndResetTextPlaneAttrs(i16 plane) {
    TextPlane* p;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = GetTextPlane(plane);
    SaveCurrentTextAttr(p);
    p->attr.value = TEXT_ATTR_DEFAULT;
    p->normalAttr.value = TEXT_ATTR_NORMAL;
    p->accentAttr.value = TEXT_ATTR_ACCENT;
}

void RestoreTextPlaneAttr(i16 plane) {
    TextPlane* p;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = GetTextPlane(plane);
    p->attr = p->savedAttr;
    p->flags.attrSaved = 0;
    p->savedAttr.value = 0;
}

void ForgetTextPlaneAttr(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        GetTextPlane(plane)->flags.attrSaved = 0;
    }
}

i32 IsTextPlaneAttrSaved(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->flags.attrSaved;
    }
    return 0;
}

u16 SetTextPlaneNormalAttr(i16 plane, u16 attr) {
    u16 old = 0;

    if (plane != TEXT_PLANE_NONE) {
        old = GetTextPlane(plane)->normalAttr.value;
        GetTextPlane(plane)->normalAttr.value = attr;
    }
    return old;
}

u16 SetTextPlaneAccentAttr(i16 plane, u16 attr) {
    u16 old = 0;

    if (plane != TEXT_PLANE_NONE) {
        old = GetTextPlane(plane)->accentAttr.value;
        GetTextPlane(plane)->accentAttr.value = attr;
    }
    return old;
}

i32 GetTextPlaneNormalAttr(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->normalAttr.value;
    }
    return 0;
}

i32 GetTextPlaneAccentAttr(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->accentAttr.value;
    }
    return 0;
}

void ResetTextPlaneAttr(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        GetTextPlane(plane)->attr.value = TEXT_ATTR_DEFAULT;
    }
}

TextAttr* GetTextPlaneAttrRow(i16 plane, i16 y) {
    if (plane != TEXT_PLANE_NONE) {
        return TextPlaneAttrRow(GetTextPlane(plane), y);
    }
    return NULL;
}

void ReverseTextPlaneAttr(i16 plane) {
    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    GetTextPlane(plane)->attr.value = (GetTextPlane(plane)->attr.value & 0xf0f0)
                                      | ((GetTextPlane(plane)->attr.value >> 8) & 0x0f)
                                      | ((GetTextPlane(plane)->attr.value & 0x0f) << 8);
}

void SetTextPlaneColor(i16 plane, GZ_ENUM_PARAM(TextColorPart, i16) which, u16 color) {
    u16 attr;

    color &= 0x0f;
    attr = GetTextPlane(plane)->attr.value;
    switch (which) {
        case TEXT_COLOR_GLYPH:
            attr = (attr & 0xf0ff) | (color << 8);
            break;
        case TEXT_COLOR_DIM:
            attr = (color << 4) | (attr & 0xff0f);
            break;
        case TEXT_COLOR_BG:
            attr = (attr & 0xfff0) | color;
            break;
    }
    GetTextPlane(plane)->attr.value = attr;
}

void SetWindowOpaqueBg(i16 window, i32 on) {
    if (window == TEXT_PLANE_NONE) {
        return;
    }
    SetTextAttrFlag(&GetTextPlane(window)->attr, 1, on);
}

void SetWindowAttrFlag1(i16 window, i32 on) {
    if (window == TEXT_PLANE_NONE) {
        return;
    }
    SetTextAttrFlag(&GetTextPlane(window)->attr, 2, on);
}

void SetWindowHalfWidth(i16 window, i32 on) {
    if (window == TEXT_PLANE_NONE) {
        return;
    }
    SetTextAttrFlag(&GetTextPlane(window)->attr, 8, on);
}

void SetWindowAttrFlag2(i16 window, i32 on) {
    if (window == TEXT_PLANE_NONE) {
        return;
    }
    SetTextAttrFlag(&GetTextPlane(window)->attr, 4, on);
}

i32 GetTextPlaneCursorX(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->cursorX;
    }
    return 0;
}

i32 GetTextPlaneCursorY(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->cursorY;
    }
    return 0;
}

void SetTextPlaneCursor(i16 plane, i16 x, i16 y) {
    TextPlane* p;
    i16 v;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = GetTextPlane(plane);
    v = p->cols;
    v = min(x, v);
    p->cursorX = v;
    v = p->rows;
    v = min(y, v);
    p->cursorY = v;
}

void GetTextPlaneCursor(i16 plane, i16* x, i16* y) {
    if (plane != TEXT_PLANE_NONE) {
        *x = GetTextPlane(plane)->cursorX;
        *y = GetTextPlane(plane)->cursorY;
    }
}

void MoveTextPlaneCursorX(i16 plane, i16 dx) {
    if (plane != TEXT_PLANE_NONE) {
        GetTextPlane(plane)->cursorX += dx;
    }
}

i32 GetTextPlaneLineStep(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->lineStep;
    }
    return 0;
}

void SetTextPlaneCursorLine(i16 plane, i16 x, i16 line) {
    SetTextPlaneCursor(
        plane,
        x,
        (plane != TEXT_PLANE_NONE ? GetTextPlane(plane)->lineStep : 0) * line
    );
}

i32 GetTextPlaneLineStepIf(i16 plane, i16 on) {
    if ((plane != TEXT_PLANE_NONE) * on) {
        return GetTextPlane(plane)->lineStep;
    }
    return 0;
}

i16 TextPlaneRowToLine(i16 plane, i16 row) {
    return row / static_cast<i16>(plane != TEXT_PLANE_NONE ? GetTextPlane(plane)->lineStep : 1);
}

i16 ResetTextPlaneLineStep(i16 plane, i16 step) {
    i16 old;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    old = GetTextPlane(plane)->lineStep;
    GetTextPlane(plane)->lineStep = 1;
    return old;
}

i32 IsTextPlaneIndentEnabled(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->flags.indentEnabled;
    }
    return 0;
}

i16 SetTextPlaneIndentEnabled(i16 plane, i16 on) {
    i16 old;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    old = GetTextPlane(plane)->flags.indentEnabled;
    GetTextPlane(plane)->flags.indentEnabled = on;
    return old;
}

void SaveTextPlaneIndentMode(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        GetTextPlane(plane)->flags.savedIndentEnabled = GetTextPlane(plane)->flags.indentEnabled;
    }
}

void RestoreTextPlaneIndentMode(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        GetTextPlane(plane)->flags.indentEnabled = GetTextPlane(plane)->flags.savedIndentEnabled;
    }
}

i32 GetTextPlaneIndent(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->indent;
    }
    return 0;
}

i16 SetTextPlaneIndent(i16 plane, i16 indent) {
    i16 old;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    old = GetTextPlane(plane)->indent;
    GetTextPlane(plane)->indent = indent;
    return old;
}

i16 GetActiveTextPlaneIndent(i16 plane) {
    if (plane != TEXT_PLANE_NONE && GetTextPlane(plane)->flags.indentEnabled) {
        return GetTextPlaneIndent(plane);
    }
    return 0;
}

i16 ApplyTextPlaneIndent(i16 plane) {
    i16 indent;
    i16 x;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    indent = GetActiveTextPlaneIndent(plane);
    x = GetTextPlaneCursorX(plane);
    if (x < indent) {
        SetTextPlaneCursor(plane, indent, GetTextPlaneCursorY(plane));
    }
    return indent - x;
}

i32 IsTextPlaneCancelEnabled(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->flags.cancelEnabled;
    }
    return 0;
}

i16 SetTextPlaneCancelEnabled(i16 plane, i16 on) {
    i16 old;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    old = GetTextPlane(plane)->flags.cancelEnabled;
    GetTextPlane(plane)->flags.cancelEnabled = on != false;
    return old;
}

i32 GetTextPlaneFirstSelectableRow(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->firstSelectableRow;
    }
    return 0;
}

i16 SetTextPlaneFirstSelectableRow(i16 plane, i16 pos, i16 inLines) {
    i16 old;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    old = GetTextPlane(plane)->firstSelectableRow;
    if (inLines) {
        pos *= GetTextPlane(plane)->lineStep;
    }
    GetTextPlane(plane)->firstSelectableRow = pos;
    return old;
}

i16 SetTextPlaneHighlightMode(i16 plane, i16 mode) {
    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    GetTextPlane(plane)->flags.highlight = mode;
    return mode;
}

void ResetTextPlaneHighlight(i16 plane) {
    GetTextPlane(plane)->highlightX = GetTextPlane(plane)->highlightY = TEXT_MENU_HIGHLIGHT_NONE;
}

void ResetTextPlaneMenu(i16 plane, i16 line, i16 cancelEnabled) {
    TextPlane* p;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = GetTextPlane(plane);
    if (cancelEnabled != -1) {
        p->flags.cancelEnabled = cancelEnabled != 0;
    }
    p->highlightY = TEXT_MENU_HIGHLIGHT_NONE;
    p->firstSelectableRow = p->lineStep * line;
    p->highlightX = TEXT_MENU_HIGHLIGHT_NONE;
}

void ToggleCurrentTextHighlight(i16 plane) {
    TextPlane* p;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = GetTextPlane(plane);
    if (p->highlightX >= 0 && p->highlightY >= 0) {
        ToggleTextHighlight(plane, p->highlightX, p->highlightY);
    }
}

void ClearTextPlaneHighlight(i16 plane) {
    TextPlane* p;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = GetTextPlane(plane);
    if (p->highlightX >= 0 && p->highlightY >= 0) {
        ToggleTextHighlight(plane, p->highlightX, p->highlightY);
    }
    p->highlightY = TEXT_MENU_HIGHLIGHT_NONE;
    p->highlightX = TEXT_MENU_HIGHLIGHT_NONE;
}

void SetTextPlaneHighlight(i16 plane, i16 x, i16 y) {
    TextPlane* p;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = GetTextPlane(plane);
    p->highlightX = x;
    p->highlightY = y;
    if (x >= 0 && y >= 0) {
        ToggleTextHighlight(plane, x, y);
    }
}

i16 GetTextPlanePageLines(i16 plane) {
    i16 rows;
    i16 step;
    i16 lines;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    rows = GetTextPlane(plane)->rows - GetTextPlane(plane)->headerRows;
    step = GetTextPlane(plane)->lineStep;
    if (step == 0) {
        step = 1;
    }
    lines = rows / step;
    if (lines < 1) {
        lines = 1;
    }
    if (static_cast<i16>(rows % step) >= 2) {
        lines++;
    }
    return lines;
}

i16 ClearTextPlaneLine(i16 plane, i16 row) {
    TextPlane* p;
    i16 i;
    i16 x;
    u8* text;
    TextAttr* attrs;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    p = GetTextPlane(plane);
    for (i = 0; i < p->lineStep; i++) {
        if (row + i >= p->rows) {
            return p->rows;
        }
        text = TextPlaneTextRow(p, row + i);
        for (x = 0; x < p->cols; x++) {
            text[x] = 0;
        }
        attrs = TextPlaneAttrRow(p, row + i);
        for (x = 0; x < p->cols; x++) {
            attrs[x].value = 0x30;
        }
    }
    return row + p->lineStep;
}

void MoveTextPlaneCursorToPrevLine(i16 plane) {
    i16 y;

    if (plane != TEXT_PLANE_NONE) {
        y = GetTextPlane(plane)->cursorY - GetTextPlaneLineStep(plane);
        if (y < 0) {
            y = 0;
        }
        SetTextPlaneCursor(plane, GetActiveTextPlaneIndent(plane), y);
    }
}

void ScrollTextPlaneText(i16 plane) {
    TextPlane* p;
    i16 cols;
    i16 row;
    i16 attrBytes;
    u8 buffer[240];

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    p = &g_textPlanes[plane];
    cols = p->cols <= 80 ? p->cols : 80;
    for (row = p->headerRows; row < p->rows - p->lineStep; row++) {
        memmove(buffer, TextPlaneTextRow(p, row + p->lineStep), cols);
        memmove(TextPlaneTextRow(p, row), buffer, cols);
        memmove(buffer, TextPlaneAttrRow(p, row + p->lineStep), static_cast<i16>(cols * 2));
        memmove(TextPlaneAttrRow(p, row), buffer, static_cast<i16>(cols * 2));
    }
    ClearTextPlaneLine(plane, row);
    MoveTextPlaneCursorToPrevLine(plane);
}

void ScrollTextWindowLine(i16 plane) {
    ScrollTextPlaneSurface(plane);
    ScrollTextPlaneText(plane);
}

i32 GetTextPlaneHeaderRows(i16 plane) {
    if (plane != TEXT_PLANE_NONE) {
        return GetTextPlane(plane)->headerRows;
    }
    return 0;
}

i16 SetTextWindowScrollTop(i16 plane, i16 rows) {
    i16 old;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    old = GetTextPlane(plane)->headerRows;
    GetTextPlane(plane)->headerRows = rows;
    return old;
}

void FreeMenuLines(i16 plane) {
    MenuLine* line;

    if (plane != TEXT_PLANE_NONE) {
        while (GetTextPlane(plane)->menuLines != NULL) {
            line = static_cast<MenuLine*>(ListUnlink(GetTextPlane(plane)->menuLines));
            FreeBlock(line->text);
            FreeBlock(line);
        }
    }
}

MenuLine* AddMenuLine(
    i16 plane,
    const char* text,
    i16 attr,
    i16 value,
    GZ_ENUM_PARAM(MenuLineFlags, i16) flags
) {
    MenuLine* line;

    if (plane == TEXT_PLANE_NONE) {
        return NULL;
    }
    line = static_cast<MenuLine*>(AllocCleared(1, sizeof(MenuLine)));
    line->text = static_cast<char*>(AllocCleared(strlen(text) + 1, 1));
    strcpy(line->text, text);
    line->attr = attr;
    line->value = value;
    line->flags = flags;
    ListAppend(&GetTextPlane(plane)->menuLines, line);
    return line;
}

MenuLine* FindMenuLineByValue(i16 plane, i16 value) {
    MenuLine* line;

    if (plane == TEXT_PLANE_NONE) {
        return NULL;
    }
    line = GetTextPlane(plane)->menuLines;
    while (line != NULL && line->value != value) {
        line = static_cast<MenuLine*>(ListNext(line));
    }
    return line;
}

MenuLine* GetMenuLine(i16 plane, i16 index) {
    MenuLine* line;

    if (plane == TEXT_PLANE_NONE) {
        return NULL;
    }
    line = GetTextPlane(plane)->menuLines;
    while (line != NULL && index != 0) {
        index--;
        line = static_cast<MenuLine*>(ListNext(line));
    }
    return line;
}

i16 SetMenuLineAttr(i16 plane, i16 index, i16 attr) {
    MenuLine* line;
    i16 old;

    line = GetMenuLine(plane, index);
    if (line == NULL) {
        return 0;
    }
    old = line->attr;
    line->attr = attr;
    return old;
}

i16 GetMenuLineAttr(i16 plane, i16 index) {
    MenuLine* line;

    line = GetMenuLine(plane, index);
    if (line == NULL) {
        return 0;
    }
    return line->attr;
}

void SetMenuLineText(i16 plane, i16 index, const char* text) {
    MenuLine* line;

    line = GetMenuLine(plane, index);
    if (line != NULL) {
        FreeBlock(line->text);
        line->text = static_cast<char*>(AllocCleared(strlen(text) + 1, 1));
        strcpy(line->text, text);
    }
}

i16 SetTextPlaneFlag8(i16 plane, i16 on) {
    i16 old;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    old = GetTextPlane(plane)->flags.flag8;
    GetTextPlane(plane)->flags.flag8 = on != false;
    return old;
}

i16 GetMenuLineAt(i16 plane, i16 x, i16 y) {
    i16 index;

    index = (y - GetTextPlane(plane)->menuY) / GetTextPlane(plane)->lineStep;
    if (GetTextPlane(plane)->flags.twoColumns != false) {
        index *= 2;
        if (x >= GetTextPlane(plane)->cols / 2) {
            index++;
        }
    }
    return index;
}

TextPoint GetMenuLinePos(i16 plane, i16 index) {
    TextPoint pos;
    MenuLine* line;
    i16 i;

    i = 0;
    pos.x = 0;
    pos.y = 0;
    if (plane == TEXT_PLANE_NONE) {
        return pos;
    }
    line = GetTextPlane(plane)->menuLines;
    pos.x = GetTextPlane(plane)->menuX;
    pos.y = GetTextPlane(plane)->menuY;
    while (line != NULL && i != index) {
        i++;
        if (!GetTextPlane(plane)->flags.twoColumns || !(i & 1)) {
            pos.y += GetTextPlaneLineStep(plane);
        }
        line = static_cast<MenuLine*>(ListNext(line));
    }
    if (GetTextPlane(plane)->flags.twoColumns && (i & 1)) {
        pos.x += GetTextPlane(plane)->cols / 2;
    }
    return pos;
}

void SetTextPlaneMenuOrigin(i16 plane, i16 x, i16 y) {
    if (plane != TEXT_PLANE_NONE) {
        GetTextPlane(plane)->menuX = x;
        GetTextPlane(plane)->menuY = y;
    }
}

i16 ChooseMenuLine(i16 plane) {
    TextPlane* p = GetTextPlane(plane);
    i16 index;
    i16 result;
    MenuLine* line;

    index = GetMenuLineAt(plane, p->highlightX, p->highlightY);
    SetHoveredObject(index);
    result = index;
    if (p->menuLines != NULL) {
        result = -1;
        line = GetMenuLine(plane, index);
        if (line != NULL && !(line->flags & (MENU_LINE_DISABLED | MENU_LINE_UNCHOOSABLE))) {
            result = line->value;
        }
    }
    ClearMouseClicks();
    PlaySoundEffect(1);
    SetSelectedObject(result);
    return result;
}

i16 TextPlaneCellAt(i16 plane, i16 x, i16 y, i16* col, i16* row) {
    TextPlane* p = &g_textPlanes[plane];
    i16 found = -1;
    i16 i;
    u8* text;

    if (static_cast<i16>(p->top + 8) <= y
        && static_cast<i16>(p->top + p->sourceRect.bottom - 8) >= y
        && static_cast<i16>(p->left + 8) <= x
        && static_cast<i16>(p->left + p->sourceRect.right - 8) >= x) {
        *row = static_cast<u32>(y - p->top - 8) >> 4;
        *col = static_cast<u32>(x - p->left - 8) >> 3;
        found = 0;
    }
    if (found == -1) {
        return found;
    }
    text = p->text[*row];
    if (text[*col] == 0) {
        return -1;
    }
    for (i = *col; i >= 0 && text[i] != 0; i--) {
    }
    i++;
    if (i > *col) {
        i = *col;
    }
    return i;
}

GZ_ENUM_RETURN(TextEvent, i16) PollMenuInput(i16 plane) {
    TextPlane* p;
    i16 cancelEnabled;
    i16 x;
    i16 col;
    i16 row;
    MenuLine* line;

    if (plane == TEXT_PLANE_NONE) {
        return TEXT_EVENT_NONE;
    }
    p = GetTextPlane(plane);
    cancelEnabled = IsTextPlaneCancelEnabled(plane);
    if (cancelEnabled) {
        if (TakeMouseCancel(MOUSE_CANCEL_ACCEPT)) {
            CallTextPlaneHook(plane, TEXT_EVENT_CANCEL, 0);
            return TEXT_EVENT_CANCEL;
        }
    } else if (GetTextPlane(plane)->highlightY >= 0 && GetMouseRightClick()) {
        ChooseMenuLine(plane);
        CallTextPlaneHook(plane, TEXT_EVENT_CHOOSE_RIGHT, 0);
        return TEXT_EVENT_CHOOSE_RIGHT;
    }
    if (GetTextPlane(plane)->highlightY >= 0 && GetMouseLeftClick()) {
        ChooseMenuLine(plane);
        CallTextPlaneHook(plane, TEXT_EVENT_CHOOSE, GetTextPlane(plane)->highlightY);
        return TEXT_EVENT_CHOOSE;
    }
    x = TextPlaneCellAt(plane, g_cursorPos.x, g_cursorPos.y, &col, &row);
    if (x < 0) {
        row = TEXT_MENU_HIGHLIGHT_NONE;
    }
    if (x < 0 || row < p->firstSelectableRow) {
        row = TEXT_MENU_HIGHLIGHT_NONE;
    }
    if (p->menuLines != NULL && row != TEXT_MENU_HIGHLIGHT_NONE) {
        line = GetMenuLine(plane, GetMenuLineAt(plane, x, row));
        if (line == NULL || (line->flags & MENU_LINE_DISABLED)) {
            row = TEXT_MENU_HIGHLIGHT_NONE;
        }
    }
    if (row != GetTextPlane(plane)->highlightY || x != p->highlightX) {
        ClearTextPlaneHighlight(plane);
        CallTextPlaneHook(plane, TEXT_EVENT_UNHIGHLIGHT, GetTextPlane(plane)->highlightY);
        if (row != TEXT_MENU_HIGHLIGHT_NONE) {
            SetTextPlaneHighlight(plane, x, row);
            CallTextPlaneHook(plane, TEXT_EVENT_HIGHLIGHT, GetTextPlane(plane)->highlightY);
        }
    }
    return TEXT_EVENT_NONE;
}

void GetTextPlaneOrigin(i16 plane, i16* x, i16* y) {
    if (plane == TEXT_PLANE_NONE) {
        *x = 0;
        *y = 0;
        return;
    }
    *x = GetTextPlane(plane)->left + 8;
    *y = GetTextPlane(plane)->top + 8;
}

void GetTextPlaneOrigin2(i16 plane, i16* x, i16* y) {
    if (plane == TEXT_PLANE_NONE) {
        *x = 0;
        *y = 0;
        return;
    }
    *x = GetTextPlane(plane)->left + 8;
    *y = GetTextPlane(plane)->top + 8;
}

u8* GetTextPlaneRowText(i16 plane, i16 row) {
    if (plane != TEXT_PLANE_NONE) {
        return TextPlaneTextRow(GetTextPlane(plane), row);
    }
    return NULL;
}

void SetWindowDeferredChar(i16 window, u16 ch) {
    if (window != TEXT_PLANE_NONE) {
        GetTextPlane(window)->deferredChar = ch;
    }
}

u16 TakeWindowDeferredChar(i16 window) {
    u16 ch;

    ch = 0;
    if (window != TEXT_PLANE_NONE) {
        ch = GetTextPlane(window)->deferredChar;
        GetTextPlane(window)->deferredChar = 0;
    }
    return ch;
}

i16 AdvanceWindowLine(i16 window) {
    TextPlane* p;
    i16 indent;
    i16 x;
    i16 y;

    if (window == TEXT_PLANE_NONE) {
        return 0;
    }
    p = GetTextPlane(window);
    y = p->cursorY + 1;
    indent = p->flags.indentEnabled != false ? p->indent : 0;
    x = p->cols;
    if (indent < x) {
        x = indent;
    }
    p->cursorX = x;
    if (y >= p->rows) {
        y = p->rows;
    }
    p->cursorY = y;
    return p->rows - p->cursorY;
}

i16 ReserveTextPlaneCells(i16 plane, i16 width, i16 slack) {
    TextPlane* p;
    i16 x;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    p = &g_textPlanes[plane];
    x = p->cursorX + width;
    if (x > p->cols + slack) {
        AdvanceWindowLine(plane);
    }
    return p->cursorY < p->rows ? 0 : -1;
}

void HomeTextPlaneCursor(i16 plane) {
    SetTextPlaneCursor(plane, GetActiveTextPlaneIndent(plane), 0);
}

void EraseTextPlaneText(i16 plane) {
    i16 row;

    if (plane != TEXT_PLANE_NONE) {
        for (row = 0; row < GetTextPlane(plane)->rows;) {
            row = ClearTextPlaneLine(plane, row);
        }
    }
}

void PrintMenuLines(i16 plane) {
    MenuLine* line;
    i16 i;
    TextPoint pos;

    if (plane == TEXT_PLANE_NONE) {
        return;
    }
    ClearTextPlane(plane);
    i = 0;
    for (line = GetTextPlane(plane)->menuLines; line != NULL;
         line = static_cast<MenuLine*>(ListNext(line)), i++) {
        pos = GetMenuLinePos(plane, i);
        SetTextPlaneCursor(plane, pos.x, pos.y);
        PrintWindowText(plane, line->text, line->attr, 0, true);
        PrintWindowText(plane, "\n", line->attr, 0, true);
    }
}

TextPoint GetTextPlaneSize(i16 plane) {
    TextPoint size;

    size.x = GetTextPlane(plane)->cols;
    size.y = GetTextPlane(plane)->rows;
    return size;
}

i16 GetTextPlaneLineCount(i16 plane) {
    TextPoint size;

    if (plane == TEXT_PLANE_NONE) {
        return 0;
    }
    size = GetTextPlaneSize(plane);
    return size.y / static_cast<i16>(GetTextPlaneLineStep(plane));
}

i16 FindTextPlaneByKind(i16 kind) {
    i16 i;

    if (kind < 0 || kind > TEXT_PLANE_COUNT - 1) {
        return TEXT_PLANE_NONE;
    }
    for (i = TEXT_PLANE_COUNT - 1; i >= 0; i--) {
        if (GetTextPlane(i)->kind == kind) {
            break;
        }
    }
    if (i == TEXT_PLANE_COUNT) {
        i = TEXT_PLANE_NONE;
    }
    return i;
}

HotspotArea s_hotspotAreas[88] = {
    {176, 192, 208, 208, HOTSPOT_IMAGES_ARROW_UP},
    {218, 192, 250, 208, HOTSPOT_IMAGES_ARROW_DOWN},
    {432, 232, 464, 248, HOTSPOT_IMAGES_ARROW_UP},
    {474, 232, 506, 248, HOTSPOT_IMAGES_ARROW_DOWN},
    {536, 62, 568, 78, HOTSPOT_IMAGES_ARROW_UP},
    {576, 62, 608, 78, HOTSPOT_IMAGES_ARROW_DOWN},
    {52, 186, 84, 202, HOTSPOT_IMAGES_ARROW_UP},
    {92, 186, 124, 202, HOTSPOT_IMAGES_ARROW_DOWN},
    {32, 208, 64, 224, HOTSPOT_IMAGES_ARROW_UP},
    {74, 208, 106, 224, HOTSPOT_IMAGES_ARROW_DOWN},
    {320, 208, 352, 224, HOTSPOT_IMAGES_ARROW_UP},
    {362, 208, 394, 224, HOTSPOT_IMAGES_ARROW_DOWN},
    {512, 304, 544, 320, HOTSPOT_IMAGES_ARROW_UP},
    {544, 304, 576, 320, HOTSPOT_IMAGES_ARROW_DOWN},
    {501, 295, 532, 311, HOTSPOT_IMAGES_ARROW_UP},
    {533, 295, 564, 311, HOTSPOT_IMAGES_ARROW_DOWN},
    {219, 295, 250, 311, HOTSPOT_IMAGES_ARROW_UP},
    {251, 295, 282, 311, HOTSPOT_IMAGES_ARROW_DOWN},
    {565, 295, 596, 311, HOTSPOT_IMAGES_ARROW_LEFT},
    {597, 295, 628, 311, HOTSPOT_IMAGES_ARROW_RIGHT},
    {501, 304, 532, 319, HOTSPOT_IMAGES_ARROW_UP},
    {597, 304, 628, 319, HOTSPOT_IMAGES_ARROW_RIGHT},
    {533, 304, 564, 319, HOTSPOT_IMAGES_ARROW_DOWN},
    {565, 304, 596, 319, HOTSPOT_IMAGES_ARROW_LEFT},
    {184, 318, 215, 333, HOTSPOT_IMAGES_ARROW_UP},
    {232, 318, 263, 333, HOTSPOT_IMAGES_ARROW_DOWN},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {240, 365, 366, 385, HOTSPOT_IMAGES_NEW_GAME},
    {246, 400, 360, 420, HOTSPOT_IMAGES_CONTINUE},
    {560, 80, 639, 103, HOTSPOT_IMAGES_PANEL_BUY},
    {560, 104, 639, 127, HOTSPOT_IMAGES_PANEL_SELL},
    {560, 128, 639, 151, HOTSPOT_IMAGES_PANEL_LEAVE},
    {560, 80, 639, 103, HOTSPOT_IMAGES_PANEL_HEAL},
    {560, 104, 639, 127, HOTSPOT_IMAGES_PANEL_CURE},
    {560, 128, 639, 151, HOTSPOT_IMAGES_PANEL_BUY},
    {560, 152, 639, 175, HOTSPOT_IMAGES_PANEL_LEAVE},
    {560, 80, 639, 103, HOTSPOT_IMAGES_PANEL_CONSULT},
    {560, 104, 639, 127, HOTSPOT_IMAGES_PANEL_BUY},
    {560, 128, 639, 151, HOTSPOT_IMAGES_PANEL_LEAVE},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {560, 80, 639, 103, HOTSPOT_IMAGES_PANEL_HEAL},
    {560, 104, 639, 127, HOTSPOT_IMAGES_PANEL_CURE},
    {560, 128, 639, 151, HOTSPOT_IMAGES_PANEL_LEAVE},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {560, 80, 639, 103, HOTSPOT_IMAGES_PANEL_OK},
    {560, 104, 639, 127, HOTSPOT_IMAGES_PANEL_EXIT},
    {560, 128, 639, 151, HOTSPOT_IMAGES_PANEL_CANCEL},
    {560, 80, 639, 103, HOTSPOT_IMAGES_PANEL_OK},
    {560, 104, 639, 127, HOTSPOT_IMAGES_PANEL_ARM},
    {560, 128, 639, 151, HOTSPOT_IMAGES_PANEL_EXIT},
    {560, 152, 639, 175, HOTSPOT_IMAGES_PANEL_CANCEL},
    {560, 16, 624, 40, HOTSPOT_IMAGES_MODE_EXIT},
    {336, 16, 399, 40, HOTSPOT_IMAGES_MODE_ITEM},
    {16, 16, 79, 40, HOTSPOT_IMAGES_MODE_MAGIC},
    {80, 16, 143, 40, HOTSPOT_IMAGES_MODE_ABILITY},
    {432, 16, 495, 40, HOTSPOT_IMAGES_MODE_NEXT},
    {496, 16, 559, 40, HOTSPOT_IMAGES_MODE_QUIT},
    {144, 16, 207, 40, HOTSPOT_IMAGES_MODE_EQUIP},
    {208, 16, 271, 40, HOTSPOT_IMAGES_MODE_GEM},
    {272, 16, 335, 40, HOTSPOT_IMAGES_MODE_CHART},
    {545, 159, 569, 183, HOTSPOT_IMAGES_KEYPAD_0},
    {517, 75, 541, 99, HOTSPOT_IMAGES_KEYPAD_1},
    {545, 75, 569, 99, HOTSPOT_IMAGES_KEYPAD_2},
    {573, 75, 597, 99, HOTSPOT_IMAGES_KEYPAD_3},
    {517, 103, 541, 127, HOTSPOT_IMAGES_KEYPAD_4},
    {545, 103, 569, 127, HOTSPOT_IMAGES_KEYPAD_5},
    {573, 103, 597, 127, HOTSPOT_IMAGES_KEYPAD_6},
    {517, 131, 541, 155, HOTSPOT_IMAGES_KEYPAD_7},
    {545, 131, 569, 155, HOTSPOT_IMAGES_KEYPAD_8},
    {573, 131, 597, 155, HOTSPOT_IMAGES_KEYPAD_9},
    {517, 159, 541, 183, HOTSPOT_IMAGES_KEYPAD_CLEAR},
    {573, 159, 597, 183, HOTSPOT_IMAGES_KEYPAD_OK},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {0, 0, -1, -1, HOTSPOT_IMAGES_NONE},
    {264, 204, 271, 219, HOTSPOT_IMAGES_ARROW_UP},
    {256, 204, 263, 219, HOTSPOT_IMAGES_ARROW_UP},
    {248, 204, 255, 219, HOTSPOT_IMAGES_ARROW_UP},
    {240, 204, 247, 219, HOTSPOT_IMAGES_ARROW_UP},
    {232, 204, 239, 219, HOTSPOT_IMAGES_ARROW_UP},
    {224, 204, 231, 219, HOTSPOT_IMAGES_ARROW_UP},
    {216, 204, 223, 219, HOTSPOT_IMAGES_ARROW_UP},
    {208, 204, 215, 219, HOTSPOT_IMAGES_ARROW_UP},
};

static u16 s_hotspotPlaneKinds[32] = {30, 30, 28,    28,    9,     9,     5,     5,     25, 25, 33,
                                      33, 26, 26,    3,     3,     4,     4,     3,     3,  31, 31,
                                      31, 31, 65535, 65535, 65535, 65535, 65535, 65535, 0,  0};

i16 HitTestHotspot(i16 id, i16 x, i16 y, i16 strict) {
    i16 hit = -1;
    i16 plane;

    if (id == HOTSPOT_AREA_NONE) {
        return id;
    }
    if (s_hotspotAreas[id].left <= x && x <= s_hotspotAreas[id].right && s_hotspotAreas[id].top <= y
        && y <= s_hotspotAreas[id].bottom) {
        hit = 1;
        if (id >= AREA_PANEL_LIMIT) {
            HighlightHotspot(0, id, strict == 0);
        } else {
            plane = FindTextPlaneByKind(s_hotspotPlaneKinds[id]);
            HighlightHotspot(plane, id, 1);
        }
    }
    return hit;
}

i16 IsPanelLayerVisible(void) {
    return g_screenLayers[SCREEN_LAYER_PANEL]->visible;
}

void ShowScreenLayer(GZ_ENUM_PARAM(ScreenLayerSlot, i16) layer) {
    g_screenLayers[layer]->visible = true;
    if (layer > SCREEN_LAYER_NONPARTY_LAST) {
        GetTextPlane(0)->visible = false;
    }
}

void HideScreenLayer(i16 layer) {
    g_screenLayers[layer]->visible = false;
    if (layer == SCREEN_LAYER_PANEL) {
        ClearPanelLayerSurface();
    }
}

void ClearStatusPicture(void) {
    ClearDisplaySurface(g_statusPicture.surface, NULL);
}

void DrawStatusImage(i16 x, i16 y, i16 index) {
    BlitImage(
        g_statusPicture.surface,
        g_statusImages[index],
        static_cast<i16>(x * 8),
        static_cast<i16>(y * 8)
    );
}

void DrawPlaneImage(i16 plane, i16 x, i16 y, i16 index) {
    BlitImage(
        GetTextPlane(plane)->surface,
        g_statusImages[index],
        static_cast<i16>(x * 8),
        static_cast<i16>(y * 8)
    );
}

void DrawStatBarMark(i16 x, i16 y, GZ_ENUM_PARAM(StatBarMark, i16) index, i16 plane) {
    BlitImage(
        GetTextPlane(plane)->glyphSurface,
        g_statBarMarkImages[index],
        static_cast<i16>(x * 8),
        static_cast<i16>(y * 8)
    );
}

void DrawPlaneIcon(i16 plane, i16 x, i16 y, i16 icon, i16 frame) {
    BlitImage(
        GetTextPlane(plane)->glyphSurface,
        g_fusionSummaryImages[icon][frame],
        static_cast<i16>(x * 8),
        y
    );
}

#ifdef GITEN_N64
extern "C" void GetLastBitmapSize(i32* width, i32* height); // bitmapio.cpp
extern "C" void NoteAutomapCellDrawn(i16 x, i16 y);         // treasurebox.c
extern "C" b32 NoteAutomapDraw(i16 kind, i16 a, i16 b, i16 c); // treasurebox.c
#endif

void DrawMapTile(i16 tile, i16 x, i16 y) {
#ifdef GITEN_N64
    if (NoteAutomapDraw(1, tile, x, y)) {
        return; // only listed (treasurebox.c, the prepared automap)
    }
    // A tile that fills its whole cell lets the automap skip clearing that cell first.
    if (BlitImage(
            g_screenLayers[SCREEN_LAYER_AUTOMAP]->canvas,
            g_mapTileImages[tile],
            static_cast<i16>(x * MAP_CELL + MAP_CELL / 2),
            static_cast<i16>(y * MAP_CELL + MAP_CELL / 2)
        )) {
        i32 width, height;
        GetLastBitmapSize(&width, &height);
        if (width == MAP_CELL && height == MAP_CELL) {
            NoteAutomapCellDrawn(x, y);
        }
    }
#else
    BlitImage(
        g_screenLayers[SCREEN_LAYER_AUTOMAP]->canvas,
        g_mapTileImages[tile],
        static_cast<i16>(x * MAP_CELL + MAP_CELL / 2),
        static_cast<i16>(y * MAP_CELL + MAP_CELL / 2)
    );
#endif
}

i16 FindPartyPanel(i16 x, i16 y) {
    i16 i;

    for (i = 0; i < PARTY_PANEL_COUNT; i++) {
        if (static_cast<i16>(s_layerOrigin[SCREEN_LAYER_FIRST_PANEL + i].x) <= x
            && static_cast<i16>(s_layerOrigin[SCREEN_LAYER_FIRST_PANEL + i].x + PARTY_PANEL_WIDTH)
                   >= x
            && static_cast<i16>(s_layerOrigin[SCREEN_LAYER_FIRST_PANEL + i].y) <= y
            && static_cast<i16>(s_layerOrigin[SCREEN_LAYER_FIRST_PANEL + i].y + PARTY_PANEL_HEIGHT)
                   >= y) {
            break;
        }
    }
    if (i >= PARTY_PANEL_COUNT) {
        i = -1;
    }
    return i;
}

i16 PartyPanelAtPoint(i16 x, i16 y) {
    return FindPartyPanel(x, y);
}

i16 SaveScreenLayers(FILE* file) {
    i32 i;

    for (i = 0; i < SCREEN_LAYER_COUNT; i++) {
        s_savedScreenLayers[i].visible = g_screenLayers[i]->visible;
        s_savedScreenLayers[i].x = g_screenLayers[i]->x;
        s_savedScreenLayers[i].y = g_screenLayers[i]->y;
    }
    return 1 - fwrite(s_savedScreenLayers, sizeof(s_savedScreenLayers), 1, file);
}

i16 LoadScreenLayers(FILE* file) {
    i16 result;
    i32 i;

    result = 1 - fread(s_savedScreenLayers, sizeof(s_savedScreenLayers), 1, file);
    for (i = 0; i < SCREEN_LAYER_COUNT; i++) {
        g_screenLayers[i]->visible = s_savedScreenLayers[i].visible;
        g_screenLayers[i]->x = s_savedScreenLayers[i].x;
        g_screenLayers[i]->y = s_savedScreenLayers[i].y;
    }
    g_screenLayers[SCREEN_LAYER_PANEL]->visible = false;
    return result;
}

void DrawIconLayerImage(i16 index) {
    BlitImage(g_screenLayers[SCREEN_LAYER_ICON]->surface, g_iconLayerImages[index], 0, 0);
}

static POINT s_padPositions[4] = {{32, 0}, {32, 64}, {0, 32}, {64, 32}};

static void (*s_panelCommands[PANEL_COMMAND_COUNT])(i16 character) = {
    FightCommand,
    GunCommand,
    SkillCommand,
    ItemCommand,
    DefenceCommand,
    ReturnCommand,
    reinterpret_cast<void (*)(i16)>(DdsCommand),
    reinterpret_cast<void (*)(i16)>(StatusCommand),
    reinterpret_cast<void (*)(i16)>(SetEncounterPending),
};

void FreeScreenLayers(void) {
    i32 i;

    for (i = 0; i < SCREEN_LAYER_COUNT; i++) {
        if (g_layerStack[i] != NULL) {
            ReleaseComObject(g_layerStack[i]->surface);
            ReleaseComObject(g_layerStack[i]->canvas);
            delete g_layerStack[i];
        }
    }
}

b32 DrawPadButton(
    LPDIRECTDRAWSURFACE surface,
    GZ_ENUM_PARAM(NavPadButton, i32) button,
    b32 pressed
) {
    if (button < PAD_FIRST || button > PAD_LAST) {
        return false;
    }
    return BlitImage(
        surface,
        g_padImages[button - PAD_FORWARD][pressed],
        s_padPositions[button - PAD_FORWARD].x,
        s_padPositions[button - PAD_FORWARD].y
    );
}

b32 PaintLayer(GZ_ENUM_PARAM(ScreenLayerSlot, i32) slot, ScreenLayer* layer) {
    i32 i;

    switch (slot) {
        case SCREEN_LAYER_MENU_BAR:
            if (!BlitImage(layer->surface, g_layerImages[SCREEN_LAYER_MENU_BAR], 0, 0)) {
                return false;
            }
            for (i = 0; i < MENU_BUTTON_COUNT; i++) {
                if (!BlitImage(
                        layer->surface,
                        g_menuButtonImages[i].up,
                        g_menuButtonX[i],
                        MENU_BAR_TOP
                    )) {
                    return false;
                }
            }
            return true;
        case SCREEN_LAYER_ICON:
            if (!BlitImage(layer->surface, g_iconLayerImages[0], 0, 0)) {
                return false;
            }
            break;
        case SCREEN_LAYER_MOON_PHASE:
        case SCREEN_LAYER_LOCATION:
        case SCREEN_LAYER_CURRENCY:
        case SCREEN_LAYER_AUTOMAP:
        case SCREEN_LAYER_TEXT:
            if (!BlitImage(layer->surface, g_layerImages[slot], 0, 0)) {
                return false;
            }
            break;
        case SCREEN_LAYER_FIRST_PANEL:
        case SCREEN_LAYER_FIRST_PANEL + 1:
        case SCREEN_LAYER_FIRST_PANEL + 2:
        case SCREEN_LAYER_FIRST_PANEL + 3:
        case SCREEN_LAYER_FIRST_PANEL + 4:
        case SCREEN_LAYER_FIRST_PANEL + 5:
            if (!BlitImage(layer->surface, g_panelImages[0], 0, 0)) {
                return false;
            }
            break;
        case SCREEN_LAYER_NAVIGATION:
            DrawPadButton(layer->surface, PAD_FORWARD, false);
            DrawPadButton(layer->surface, PAD_BACK, false);
            DrawPadButton(layer->surface, PAD_LEFT, false);
            DrawPadButton(layer->surface, PAD_RIGHT, false);
            if (!BlitImage(layer->surface, g_compassImages[VIEW_NORTH], 32, 32)) {
                return false;
            }
            break;
    }
    return true;
}

i32 LayerIndexAtPoint(u32 x, u32 y) {
    i32 i;

    for (i = 0; i < SCREEN_LAYER_COUNT - 1; i++) {
        if (LAYER_HIT(g_layerStack[i], x, y)) {
            break;
        }
    }
    if (i >= SCREEN_LAYER_COUNT - 1) {
        i = -1;
    }
    return i;
}

void UpdateLayers(void) {}

i16 GetShownPanelCharacter(void) {
    if (g_screenLayers[SCREEN_LAYER_PANEL]->visible == true) {
        return s_shownCharacter;
    }
    return -1;
}

b32 ClickPanelCommand(u32 y) {
    i32 line;
    u32 top;

    y -= g_screenLayers[SCREEN_LAYER_PANEL]->y;
    for (line = 0, top = 0; top < PANEL_LINES * PANEL_LINE_HEIGHT;
         line++, top += PANEL_LINE_HEIGHT) {
        if (y >= top && y < top + PANEL_LINE_HEIGHT) {
            if (s_panelCommandIds[line] < 0) {
                return false;
            }
            BlitImage(
                g_screenLayers[SCREEN_LAYER_PANEL]->surface,
                g_commandImages[s_panelCommandIds[line]].pressed,
                0,
                line * PANEL_LINE_HEIGHT
            );
            s_panelCommands[s_panelCommandIds[line]](s_shownCharacter);
            return true;
        }
    }
    return false;
}

void ReleasePartyPanel(GZ_ENUM_PARAM(ScreenLayerSlot, i32) slot, b32 dragged) {
    ScreenLayer* layer = g_screenLayers[slot];
    i32 line;
    i32 x;
    i32 y;
    i32 target;

    if (!dragged) {
        if (GetFieldBattleActive() && !GetTickElapsed()) {
            return;
        }
        if (PickPartyMember(slot - SCREEN_LAYER_FIRST_PANEL) <= PARTY_MEMBER_NOT_READY_LAST) {
            return;
        }
        s_shownCharacter = GetPartyMemberId(slot - SCREEN_LAYER_FIRST_PANEL);
        FillCharacterCommands(s_panelCommandIds, s_shownCharacter);
        for (line = 0; line < PANEL_LINES && s_panelCommandIds[line] >= 0; line++) {
            BlitImage(
                g_screenLayers[SCREEN_LAYER_PANEL]->surface,
                g_commandImages[s_panelCommandIds[line]].up,
                0,
                line * PANEL_LINE_HEIGHT
            );
        }
        g_screenLayers[SCREEN_LAYER_PANEL]->visible = true;
        return;
    }
    if (g_dragRect.left < 0) {
        g_dragRect.left = 0;
    } else if (g_dragRect.left + layer->source.right > SCREEN_WIDTH) {
        g_dragRect.left = SCREEN_WIDTH - layer->source.right;
    }
    if (g_dragRect.top < VIEW_HEIGHT) {
        g_dragRect.top = VIEW_HEIGHT;
    } else if (g_dragRect.top + layer->source.bottom > SCREEN_HEIGHT) {
        g_dragRect.top = SCREEN_HEIGHT - layer->source.bottom;
    }
    x = g_dragRect.left + g_dragOffset.x;
    y = g_dragRect.top;
    y += g_dragOffset.y;
    if (y < PANEL_ROW_SPLIT) {
        if (x < PANEL_COLUMN_SPLIT) {
            target = 0;
        } else {
            target = (x >= PANEL_COLUMN_SPLIT2) + 1;
        }
    } else if (x < PANEL_COLUMN_SPLIT) {
        target = 3;
    } else {
        target = (x >= PANEL_COLUMN_SPLIT2) + 4;
    }
    SwapPartySlots(slot - SCREEN_LAYER_FIRST_PANEL, target);
    if (slot - SCREEN_LAYER_FIRST_PANEL != target) {
        RedrawPartyStatus();
    }
}

void PlaceDraggedLayer(GZ_ENUM_PARAM(ScreenLayerSlot, i32) slot) {
    ScreenLayer* layer = g_screenLayers[slot];
    i32 i;

    if (g_dragRect.left < 0) {
        g_dragRect.left = 0;
    } else if (g_dragRect.left + layer->source.right > SCREEN_WIDTH) {
        g_dragRect.left = SCREEN_WIDTH - layer->source.right;
    }
    if (g_dragRect.top < 0) {
        g_dragRect.top = 0;
    } else if (g_dragRect.top + layer->source.bottom > VIEW_HEIGHT) {
        g_dragRect.top = VIEW_HEIGHT - layer->source.bottom;
    }
    layer->x = g_dragRect.left;
    layer->y = g_dragRect.top;
    for (i = DRAGGED_LAYER_FIRST; i < DRAGGED_LAYER_END; i++) {
        if (g_layerStack[i]->slot == layer->slot) {
            break;
        }
    }
    for (; i > DRAGGED_LAYER_FIRST; i--) {
        g_layerStack[i] = g_layerStack[i - 1];
    }
    g_layerStack[DRAGGED_LAYER_FIRST] = layer;
}

void UpdateLayerPanels(void) {
    i32 i;
    i32 state;

    for (i = 0; i < PARTY_PANEL_COUNT; i++) {
        if (g_screenLayers[SCREEN_LAYER_FIRST_PANEL + i]->visible) {
            state = GetMemberPanelState(i);
            if (state >= 0 && s_panelStates[i] != state) {
                s_panelStates[i] = state;
                BlitImage(
                    g_screenLayers[SCREEN_LAYER_FIRST_PANEL + i]->surface,
                    g_panelImages[state],
                    0,
                    0
                );
            }
        }
    }
}
