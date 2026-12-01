#include <rva.h>

#include <Text/TextAttr.h>

void SpreadLowNibble(TextAttr* attr) {
    attr->fg = attr->bg;
    attr->dim = attr->bg;
}

u16 SwapOuterNibbles(u16 value) {
    TextAttr attr;
    TextAttr swapped;
    u16 fg;

    attr.value = value;
    swapped = attr;
    fg = attr.fg;
    swapped.fg = attr.bg;
    swapped.bg = fg;
    return swapped.value;
}

u16 SwapMiddleNibbles(u16 value) {
    TextAttr attr;
    TextAttr swapped;

    attr.value = value;
    swapped = attr;
    swapped.fg = attr.dim;
    swapped.dim = attr.fg;
    return swapped.value;
}

u16 SwapLowNibbles(u16 value) {
    TextAttr attr;
    TextAttr swapped;

    attr.value = value;
    swapped = attr;
    swapped.dim = attr.bg;
    swapped.bg = attr.dim;
    return swapped.value;
}
