#ifndef GITEN_SCRIPT_EVENTFLAGS_H
#define GITEN_SCRIPT_EVENTFLAGS_H

#include <rva.h>

#include <EnumDomain.h>
#include <Ints.h>
#include <Platform/ByteOrder.h>
#include <Util/BitChangeMode.h>

#include <stdio.h>

typedef union FlagBank {
    u8 bits[32];
    u32 words[8];
    struct {
        u32 packed;
        u8 tag[5];
    } sys;
} FlagBank;

#define EVENT_FLAG_BANK_COUNT 16
#define EVENT_FLAG_BANK_WORDS 8
typedef enum EventFlagBank {
    EVENT_FLAG_BANK_SCENARIO = 0,
    EVENT_FLAG_BANK_SCENARIO_2 = 1,
    EVENT_FLAG_BANK_OWNED = 2,
    EVENT_FLAG_BANK_BOXES = 4,
    EVENT_FLAG_BANK_ITEM_EFFECTS = 7,
    EVENT_FLAG_BANK_LEVEL = 8,
    EVENT_FLAG_BANK_AREA = 9,
    EVENT_FLAG_BANK_SCRATCH = 12,
    EVENT_FLAG_BANK_LEVEL_SCRATCH = 13,
    EVENT_FLAG_BANK_ACTOR = 14,
    EVENT_FLAG_BANK_SYSTEM = 15
} EventFlagBank;

#define LEVEL_FLAG_NO_ENEMIES 0
GZ_ENUM_CONST_BEGIN(AreaFlag)
AREA_FIXED_BACKGROUND =
    0x7b GZ_ENUM_CONST_END(AreaFlag) extern FlagBank g_eventFlags[EVENT_FLAG_BANK_COUNT];

typedef enum ItemEffectFlag {
    ITEM_EFFECT_CORE_SHIELD = 0xfd,
    ITEM_EFFECT_SOMA_CUP_USED = 0xfe,
    ITEM_EFFECT_KUSHINADA_JAR_USED = 0xff
} ItemEffectFlag;

#define FLAG_BANK_MASK 0x7f
#define FLAG_NEGATE 0x80
#define FLAG_INDEX_MASK 0xff00

typedef enum FlagOperandNegation {
    FLAG_OPERAND_NEGATED = -1,
    FLAG_OPERAND_NORMAL = 0
} FlagOperandNegation;

i16 CheckFlagWord(UnalignedU16* condition);
b16 MatchFlagWord(UnalignedU16* condition);

void SetFlagBank(i16 bank);
void ClearFlagBank(i16 bank);
b32 ChangeEventFlag(u16 bank, u16 index, GZ_ENUM_PARAM(BitChangeMode, i16) op);
b32 ClearEventFlag(u16 bank, u16 index);
b32 SetEventFlag(u16 bank, u16 index);
b32 ToggleEventFlag(u16 bank, u16 index);
b32 IsEventFlagSet(u16 bank, u16 index);
b32 ModifyEventFlag(u16 bank, u16 index, GZ_ENUM_PARAM(BitChangeMode, i16) op);
b32 TestEventFlag(u16 bank, u16 index);
u32 GetFlagSettings(void);
void SetFlagSettings(u32 packed);
void SetFlagTag(u8* tag);

void OpModifyEventFlagByValue(void);

void OpTestEventFlagByValue(void);

void OpStoreScriptVar(void);

void OpLoadScriptVar(void);

void OpModifyEventFlag(void);

void OpTestEventFlag(void);

i16 ReadEventFlags(FILE* fp);
i16 WriteEventFlags(FILE* fp);
i16 ReadScriptVars(FILE* fp);
i16 WriteScriptVars(FILE* fp);

b16 MatchEventFlag(u16 bank, u16 index);
b16 ReadAndMatchEventFlag(void);
i16 ReadFlagOperand(u16* bank, u16* index);

void ResetEventFlags(void);

#endif
