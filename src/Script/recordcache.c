#include <rva.h>
#include <Platform/ByteOrder.h>

#include <File/DataFile.h>
#include <File/DataFileKind.h>
#include <File/DataTableId.h>
#include <Game/CharacterCore.h>
#include <Game/Field.h>
#include <Game/GameState.h>
#include <Game/Skill.h>
#include <Game/SkillId.h>
#include <Game/SkillList.h>
#include <Mem/Alloc.h>
#include <Mem/Handle.h>
#include <Script/Script.h>
#include <Script/ScriptState.h>
#include <Script/TextState.h>
#include <Util/Range.h>
#include <Util/WordList.h>

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

i16 g_cachedRecordId = SKILL_ID_NONE;

static char s_skillViewName[0x100] = {0};

static SkillHeader s_cachedSkill = {0};

static i16 s_wordScratch[64] = {0};

static SkillView s_skillView = {0};

static char s_skillViewDescription[0x100] = {0};

static SavedScriptState* s_savedScripts = NULL;

static i32 s_skillTable = 0;

static u8* s_areaSkillFlags = NULL;

static i16 s_skillCount = 0;

static i16 s_valueA = 0;

static i16 s_valueB = 0;

i16 g_recordBaseValue = 0;

i16 g_recordValue = 0;

static i16 s_skillUses = 0;

#ifdef GITEN_N64
typedef i16* GITEN_UNALIGNED WordArraySlot;
#else
#define WordArraySlot i16*
#endif

static __inline void AllocWordArray(WordArraySlot* words, i16 count) {
    if (count < 1) {
        *words = NULL;
        return;
    }
    *words = AllocCleared(count, sizeof(i16));
}

void InitWordList(WordList* list, i16 count) {
    list->count = count;
    AllocWordArray(&list->words, count);
}

void FreeWordList(WordList* list) {
    if (list->words != NULL) {
        list->words = FreeBlock(list->words);
    }
    list->count = 0;
}

void ResetWordList(WordList* list, i16 count) {
    FreeWordList(list);
    InitWordList(list, count);
}

i16* CopyWordArray(const i16* words, i16 count) {
    i16* copy;
    i16 i;
    AllocWordArray(&copy, count);
    for (i = 0; i < count; i++) {
        copy[i] = words[i];
    }
    return copy;
}

i16 FindWord(const WordList* list, i16 word) {
    i16 i;
    if (list) {
        for (i = 0; i < list->count; i++) {
            if (GetWord(list, i) == word) {
                return i;
            }
        }
    }
    return WORD_NONE;
}

i16 AddSkill(WordList* list, i16 skill) {
    i16 i;
    if (!list) {
        return WORD_NONE;
    }
    if (ContainsWord(list, skill)) {
        return WORD_NONE;
    }
    for (i = 0; i < list->count; i++) {
        s_wordScratch[i] = GetWord(list, i);
    }
    list->count++;
    ResetWordList(list, list->count);
    for (i = 0; i < list->count - 1; i++) {
        SetWord(list, i, s_wordScratch[i]);
    }
    SetWord(list, list->count - 1, skill);
    return list->count;
}

void MoveWord(WordList* list, i16 from, i16 to) {
    i16 value = list->words[from];
    i16 i;
    if (to == WORD_LAST) {
        to = list->count - 1;
    }
    if (from <= to) {
        for (i = from; i < to; i++) {
            SetWord(list, i, list->words[i + 1]);
        }
    } else {
        for (i = from; i > to; i--) {
            SetWord(list, i, list->words[i - 1]);
        }
    }
    SetWord(list, i, value);
}

i16 RemoveWord(WordList* list, i16 word) {
    i16 index;
    i16 i;
    if (!list) {
        return WORD_NONE;
    }
    index = FindWord(list, word);
    if (index < 0) {
        return WORD_NONE;
    }
    MoveWord(list, index, WORD_LAST);
    list->count--;
    for (i = 0; i < list->count; i++) {
        s_wordScratch[i] = GetWord(list, i);
    }
    ResetWordList(list, list->count);
    for (i = 0; i < list->count; i++) {
        SetWord(list, i, s_wordScratch[i]);
    }
    return list->count;
}

void StripZeroWords(WordList* list) {
    while (ContainsWord(list, 0)) {
        RemoveWord(list, 0);
    }
}

i16 KeepFirstSixWords(WordList* list) {
    i16 words[6];
    i16 i;
    if (!list) {
        return -1;
    }
    if (list->count <= 6) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        words[i] = GetWord(list, i);
    }
    ResetWordList(list, 6);
    for (i = 0; i < 6; i++) {
        SetWord(list, i, words[i]);
    }
    StripZeroWords(list);
    return list->count;
}

void CopySkillList(CharacterCore* from, WordList* to) {
    i16 i;
    if (from) {
        ResetWordList(to, GetWordCount(GetCharacterSkills(from)));
        for (i = 0; i < GetWordCount(GetCharacterSkills(from)); i++) {
            SetWord(to, i, GetWord(GetCharacterSkills(from), i));
        }
    }
}

b16 RollSkillLearning(const CharacterCore* character, i16 skill) {
    i16 chance = character->level;
    chance = (chance - GetSkillLevel(skill)) * 10 + GetStatTotal(character, STAT_INTELLIGENCE);
    return chance > RandomAverage(10, 60, 2);
}

i16 LearnLevelSkill(CharacterCore* character) {
    i16 skill = -1;
    i32 handle = BuildLearnableSkillRanks(character);
    WordList* skills;
    SkillRankList* ranks;
    i16 count;
    i16 i;
    if (!handle) {
        return 0;
    }
    skills = GetCharacterSkills(character);
    if (IsSkillListFull(skills)) {
        skill = HighestAffiliatedSkillLevel(character);
    }
    ranks = HandleReadPtr(handle);
    count = ranks->count;
    for (i = 0; i < count; i++) {
        if (GetSkillRank(ranks, i)->level >= skill) {
            break;
        }
    }
    if (i < count) {
        i16 index;
        for (index = i;; index++) {
            if (index >= count) {
                skill = 0;
                break;
            }
            ranks = HandleReadPtr(handle);
            skill = GetSkillRank(ranks, index)->skill;
            if (!ContainsWord(skills, skill) && RollSkillLearning(character, skill)) {
                if (IsSkillListFull(skills)) {
                    RemoveLowestAffiliatedSkill(character);
                }
                AddSkill(skills, skill);
                break;
            }
        }
    } else {
        skill = 0;
    }
    FreeHandle(handle);
    return skill;
}

i16 RemoveLowestAffiliatedSkill(CharacterCore* character) {
    i16 lowestLevel = 1000;
    i16 lowestSkill = SKILL_ID_NONE;
    WordList* list = GetCharacterSkills(character);
    i16 i;
    for (i = 0; i < GetWordCount(GetCharacterSkills(character)); i++) {
        i16 skill = GetWord(GetCharacterSkills(character), i);
        if (FindSkillAffiliation(character, skill) >= 0) {
            i16 level = GetSkillLevel(skill);
            if (level < lowestLevel) {
                lowestSkill = skill;
                lowestLevel = level;
            }
        }
    }
    if (lowestSkill >= 0) {
        RemoveWord(list, lowestSkill);
    }
    return lowestSkill;
}

i16 FindSkillAffiliation(const CharacterCore* character, i16 skill) {
    GZ_ENUM_LOCAL(SkillFamily, i16) family = GetSkillFamily(skill);
    i16 i;
    for (i = 0; i < AFFILIATION_COUNT; i++) {
        if (GetCharacterAffiliation(character, i)
            && family == GetCharacterAffiliation(character, i)) {
            return i;
        }
    }
    return -1;
}

i16 HighestAffiliatedSkillLevel(CharacterCore* character) {
    i16 best = -1;
    i16 i;
    for (i = 0; i < GetWordCount(GetCharacterSkills(character)); i++) {
        i16 skill = GetWord(GetCharacterSkills(character), i);
        if (FindSkillAffiliation(character, skill) >= 0) {
            i16 level = GetSkillLevel(skill);
            if (level > best) {
                best = level;
            }
        }
    }
    return best;
}

i32 BuildLearnableSkillRanks(CharacterCore* character) {
    i16 count = 0;
    i16 skill;
    i32 handle;
    SkillRankList* ranks;
    for (skill = 1; skill > 0; skill++) {
        if (!ContainsWord(GetCharacterSkills(character), skill)) {
            skill = FindSkill(
                skill,
                GetCharacterAffiliation(character, 0),
                GetCharacterAffiliation(character, 1),
                GetCharacterAffiliation(character, 2),
                character->level
            );
            if (skill != SKILL_ID_NONE) {
                count++;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    handle = AllocHandle(offsetof(SkillRankList, entries) + count * sizeof(SkillRank));
    ranks = HandleWritePtr(handle);
    ranks->count = count;
    count = 0;
    for (skill = 1; skill > 0; skill++) {
        if (!ContainsWord(GetCharacterSkills(character), skill)) {
            i16 level;
            skill = FindSkill(
                skill,
                GetCharacterAffiliation(character, 0),
                GetCharacterAffiliation(character, 1),
                GetCharacterAffiliation(character, 2),
                character->level
            );
            if (skill == SKILL_ID_NONE) {
                break;
            }
            level = GetSkillLevel(skill);
            ranks = HandleWritePtr(handle);
            GetSkillRank(ranks, count)->skill = skill;
            GetSkillRank(ranks, count)->level = level;
            count++;
        }
    }
    if (count == 0) {
        FreeHandle(handle);
        return 0;
    }
    ranks = HandleWritePtr(handle);
    ranks->count = count;
    qsort(GetSkillRank(ranks, 0), count, sizeof(SkillRank), CompareSkillRanks);
    return handle;
}

int CompareSkillRanks(const void* left, const void* right) {
    const SkillRank* b = right;
    const SkillRank* a = left;
    return a->level - b->level;
}

void LoadSkillFiles(void) {
    SkillTable* table;
    FILE* fp = OpenDataFile(DATA_TABLE_SKILLS, DATA_FILE_TABLE, 0);
    s_skillTable = ReadCryptHandle(fp);
    CloseDataFile(fp);
    table = HandleReadPtr(s_skillTable);
    FixLe16Table(*table);
    s_skillCount = table->count;
    fp = OpenDataFile(DATA_TABLE_AREA_SKILL_FLAGS, DATA_FILE_TABLE, 0);
    s_areaSkillFlags = ReadRawAlloc(fp);
    CloseDataFile(fp);
}

char* GetSkillName(i16 id) {
    return GetSkillRecordText(GetSkill(id));
}

SkillHeader* GetSkill(i16 id) {
    SkillTable* table = HandleReadPtr(s_skillTable);
    if (id < 0 || id >= table->count) {
        table = HandleReadPtr(s_skillTable);
        id = SKILL_AGI;
    }
    return OffsetBy(table, table->offsets[id]);
}

char* GetSkillDescription(i16 id) {
    char* name = GetSkillRecordText(GetSkill(id));
    name += strlen(name) + 1;
    return name;
}

SkillHeader* GetCachedSkill(i16 id) {
    if (g_cachedRecordId >= 0 && g_cachedRecordId == id) {
        return &s_cachedSkill;
    }
    return GetSkill(id);
}

SkillMessage* GetSkillMessage(i16 id, i16 after) {
    SkillHeader* skill = GetCachedSkill(id);
    if (!after) {
        return &skill->parameters.beforeMessage;
    }
    return &skill->afterMessage;
}

i16 GetSkillCost(i16 id) {
    return GetSkillParameterCost(&GetCachedSkill(id)->parameters);
}

i16 GetSkillCount(void) {
    SkillTable* table = HandleReadPtr(s_skillTable);
    return table->count;
}

SkillHeader* CopySkillHeader(i16 id, SkillHeader* dst) {
    if (!dst) {
        dst = AllocCleared(1, sizeof(SkillHeader));
    }
    *dst = *GetCachedSkill(id);
    return dst;
}

GZ_ENUM_RETURN(SkillAreaAvailability, i16) CheckSkillArea(i16 id) {
    if (id != SKILL_TRAESTO && id != SKILL_TRAPORT && id != SKILL_TRAFURI) {
        return SKILL_AREA_ALLOWED;
    }
    if (GetFieldMarker()) {
        return SKILL_AREA_FIELD_MARKED;
    }
    return (s_areaSkillFlags[g_party.field.pos.area] & 1) * 2 - 1;
}

i16 HpMpLeftAfterCost(i16 cost, CharacterCore* character) {
    i16 pool;
    if (cost < 0) {
        cost = -cost;
        pool = character->pools.hp.cur;
        if (pool == 0) {
            return -1;
        }
        if (cost == SKILL_COST_WHOLE_HP) {
            return 0;
        }
        return pool - cost - 1;
    }
    pool = character->pools.mp.cur;
    if (pool == 0) {
        return -1;
    }
    if (cost == SKILL_COST_WHOLE_MP) {
        return 0;
    }
    return pool - cost;
}

i16 CanUseSkill(i16 id, CharacterCore* character) {
    if (IsSkillUsableNow(GetSkillUseModes(GetCachedSkill(id))) < 0) {
        return -1;
    }
    if (HpMpLeftAfterCost(GetSkillCost(id), character) < 0) {
        return 0;
    }
    return CheckSkillArea(id);
}

SkillView* GetSkillView(i16 id) {
    memcpy(&s_skillView, GetCachedSkill(id), sizeof(s_skillView));
    s_skillView.name = strcpy(s_skillViewName, GetSkillName(id));
    s_skillView.description = strcpy(s_skillViewDescription, GetSkillDescription(id));
    return &s_skillView;
}

GZ_ENUM_RETURN(SkillKind, i32) GetSkillKind(i16 id) {
    return GetCachedSkill(id)->parameters.kind;
}

GZ_ENUM_RETURN(AttackMode, u16) GetSkillMode(i16 id) {
    return GetCachedSkill(id)->parameters.mode;
}

GZ_ENUM_RETURN(SkillFamily, u16) GetSkillFamily(i16 id) {
    return GetCachedSkill(id)->parameters.family;
}

u16 GetSkillLevel(i16 id) {
    return GetCachedSkill(id)->parameters.level;
}

i16 FindSkill(i16 start, u16 a, u16 b, u16 c, i16 maxLevel) {
    i16 id;
    SkillHeader* skill;
    GZ_ENUM_LOCAL(SkillFamily, u16) family;
    for (id = start; id < s_skillCount; id++) {
        skill = GetCachedSkill(id);
        if (skill->parameters.family != SKILL_FAMILY_NONE) {
            family = skill->parameters.family;
            if ((family == a || family == b || family == c)
                && skill->parameters.level <= maxLevel) {
                return id;
            }
        }
    }
    return SKILL_ID_NONE;
}

void ResetRecordCache(void) {
    g_cachedRecordId = SKILL_ID_NONE;
    g_recordValue = g_recordBaseValue;
}

void CacheSkill(i16 id, i16 value) {
    ResetRecordCache();
    CopySkillHeader(id, &s_cachedSkill);
    s_valueA = GetSkillValueA(&s_cachedSkill);
    s_valueB = GetSkillValueB(&s_cachedSkill);
    g_cachedRecordId = id;
    g_recordBaseValue = value;
    g_recordValue = value;
    s_skillUses = 1;
}

static __inline i16 RollCachedSkillWearPercent(void) {
    i16 wear = s_skillUses * s_cachedSkill.parameters.wear;
    i16 percent = RandomPercent(wear, -20, 20);
    return min(percent, 100);
}

void WearCachedSkill(void) {
    i16 percent;
    volatile i32 worn;
    if (g_cachedRecordId == SKILL_ID_NONE) {
        return;
    }
    percent = RollCachedSkillWearPercent();
    worn = (i16)((100 - percent) * s_valueA) / 100;
    worn = (i16)((100 - percent) * s_valueB) / 100;
    worn = (i16)((100 - percent) * g_recordBaseValue) / 100;
    s_skillUses++;
}

i16 GetRecordValue(void) {
    return g_recordValue;
}

i32 WearSkillValue(i16 value) {
    i16 percent = RollCachedSkillWearPercent();
    i32 result;
    result = (100 - percent) * value / 100;
    if (result < 0) {
        return 1;
    }
    if (result > 30000) {
        return 30000;
    }
    return result;
}

void SaveScriptState(void) {
    SavedScriptState* saved = AllocCleared(1, sizeof(SavedScriptState));
    saved->script = g_curScript;
    saved->textState = g_textState;
    saved->next = s_savedScripts;
    s_savedScripts = saved;
    g_curScript = NULL;
}

void RestoreScriptState(void) {
    SavedScriptState* saved = s_savedScripts;
    s_savedScripts = saved->next;
    g_curScript = saved->script;
    g_textState = saved->textState;
    FreeBlock(saved);
}
