#ifndef GITEN_TEXT_WINDOWTEXT_H
#define GITEN_TEXT_WINDOWTEXT_H

#include <rva.h>

void PrintWindowText(i16 window, const char* text, u16 attr, i16 style, i16 noKinsoku);

#if defined(GITEN_ENGLISH)
// D143 (translation code-side item 7): the English build breaks lines between words. Called
// before a character is put: when ch starts a half-width word (the cell before the cursor holds
// a space), the word (ch and the half-width characters at next, at most avail bytes) moves to
// the next line if it does not fit on this one.
void BreakBeforeWord(i16 plane, u16 ch, const u8* next, i32 avail, i16 choosing);
#endif

#endif
