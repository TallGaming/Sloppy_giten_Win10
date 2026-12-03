#ifndef GITEN_SCRIPT_SCRIPTBLOCK_H
#define GITEN_SCRIPT_SCRIPTBLOCK_H

#include <rva.h>

#include <Ints.h>

#include <stdio.h>

typedef struct ScriptBlock {
    i16 id;
    i32 code;
} ScriptBlock;

#define SCRIPT_BLOCK_OBJECT 0xff

static __inline i16 GetScriptBlockId(const ScriptBlock* block) {
    return block->id;
}

typedef struct ScriptEntry {
    u32 code;
    i16 pc;
} ScriptEntry;

static __inline void ClearScriptEntry(ScriptEntry* entry) {
    entry->code = 0;
    entry->pc = 0;
}

ScriptBlock* ReadScriptBlock(ScriptBlock* block, void* file);

ScriptBlock* FreeScriptBlock(ScriptBlock* block);

typedef struct ScriptRange {
    u16 offset;
    u16 length;
} ScriptRange;

#define SCRIPT_ENTRY_COUNT 256

typedef struct ScriptCode {
    ScriptRange ranges[SCRIPT_ENTRY_COUNT];
    u8 bytes[1];
} ScriptCode;

static __inline ScriptRange* GetScriptRange(ScriptCode* code, i16 entry) {
    return &code->ranges[entry];
}

ScriptBlock* NewScriptBlock(void);
u16 ReadScriptEntry(ScriptBlock* block, FILE* fp);
#if defined(GITEN_ENGLISH)
// D165: an English entry may be longer than 32767 bytes (ms006a entry 0, 34300): the length is
// unsigned and the change in size 32-bit, as the u16 ScriptRange fields already allow.
u8* ResizeScriptEntry(ScriptBlock* block, i16 entry, u16 length);
void ShiftScriptEntries(ScriptCode* code, i16 entry, i32 delta, u16 size);
#else
u8* ResizeScriptEntry(ScriptBlock* block, i16 entry, i16 length);
void ShiftScriptEntries(ScriptCode* code, i16 entry, i16 delta, u16 size);
#endif

ScriptBlock* LoadScriptBlock(ScriptBlock* block, i16 file);
ScriptEntry MakeScriptEntry(ScriptBlock* block, i16 entry);

#endif
