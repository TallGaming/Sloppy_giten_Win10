#include <rva.h>

#include <File/DataFile.h>
#include <File/DataFileKind.h>
#include <File/DataTableId.h>
#include <Game/ActorFlag.h>
#include <Game/Alignment.h>
#include <Game/Character.h>
#include <Game/CharacterStat.h>
#include <Game/CharInfo.h>
#include <Game/Clock.h>
#include <Game/Condition.h>
#include <Game/ConditionAge.h>
#include <Game/DemonTable.h>
#include <Game/EquipEffect.h>
#include <Game/EquipMagicDefense.h>
#include <Game/EquipScreen.h>
#include <Game/EquipSlotIndex.h>
#include <Game/FieldHud.h>
#include <Game/FieldMain.h>
#include <Game/FieldObject.h>
#include <Game/FieldSupport.h>
#include <Game/GameState.h>
#include <Game/Guest.h>
#include <Game/InfoBar.h>
#include <Game/ItemBag.h>
#include <Game/ItemBonus.h>
#include <Game/ItemEffect.h>
#include <Game/ItemId.h>
#include <Game/ItemRecord.h>
#include <Game/LevelUp.h>
#include <Game/ModeFlags.h>
#include <Game/ObjectRecord.h>
#include <Game/ObjectRecordId.h>
#include <Game/Party.h>
#include <Game/PartyPick.h>
#include <Game/PartyStatus.h>
#include <Game/Pool.h>
#include <Game/SaveGame.h>
#include <Game/SkillList.h>
#include <Game/SkillUse.h>
#include <Game/Stats.h>
#include <Game/StatUpdate.h>
#include <Game/StatusDraw.h>
#include <Game/StatusScreen.h>
#include <Game/WorldMap.h>
#include <Gfx/ScreenLayer.h>
#include <Input/Mouse.h>
#include <Ints.h>
#include <Mem/Alloc.h>
#include <Mem/Handle.h>
#include <Platform/GameCalls.h>
#include <Script/EventFlags.h>
#include <Script/ScenarioFlag.h>
#include <Script/Script.h>
#include <Text/Font.h>
#include <Text/TextPlane.h>
#include <Text/TextWindow.h>
#include <Ui/Menu.h>
#include <Ui/PartySlotSelection.h>
#include <Util/BitSet.h>
#include <Util/CurMax.h>
#include <Util/Level.h>
#include <Util/Range.h>
#include <Util/Scratch.h>
#include <Util/WordList.h>

#if defined(GITEN_ENGLISH)
#include <ctype.h> // isalnum in FormatFullName (the N64 build gets it from its prefix header)
#endif
#include <math.h>
#include <memory.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct ConditionName {
    u8 bit;
    char name[7];
} ConditionName;

static const i16 s_fatalConditions[] =
    {CONDITION_ASH, CONDITION_DEAD, CONDITION_DYING, CONDITION_LIST_END};

static const i16 s_pickBlockingConditions[] = {
    CONDITION_ICE,
    CONDITION_FREEZE,
    CONDITION_DOZE,
    CONDITION_SLEEP,
    CONDITION_STUN,
    CONDITION_COLLAPSE,
    CONDITION_DYING,
    CONDITION_DEAD,
    CONDITION_ASH,
    CONDITION_SHOCK,
    CONDITION_BIND,
    CONDITION_PARALYSIS,
    CONDITION_STONE,
    CONDITION_DANCE,
    CONDITION_LIST_END
};

static const i16 s_fieldRestrictedConditions[] = {
    CONDITION_ASH,    CONDITION_DEAD,          CONDITION_DYING,   CONDITION_COLLAPSE,
    CONDITION_STONE,  CONDITION_PARALYSIS,     CONDITION_FREEZE,  CONDITION_POSSESSION,
    CONDITION_ZOMBIE, CONDITION_CURSE,         CONDITION_STUN,    CONDITION_SUFFOCATION,
    CONDITION_BIND,   CONDITION_SLEEP,         CONDITION_PANIC,   CONDITION_POISON,
    CONDITION_CHARM,  CONDITION_DANCE,         CONDITION_ICE,     CONDITION_DRUNK,
    CONDITION_SLIME,  CONDITION_SEVERE_POISON, CONDITION_VAMPIRE, CONDITION_LIST_END,
};

static const i16 s_disablingConditions[] = {
    CONDITION_DYING,
    CONDITION_DEAD,
    CONDITION_ASH,
    CONDITION_COLLAPSE,
    CONDITION_STONE,
    CONDITION_PARALYSIS,
    CONDITION_FREEZE,
    CONDITION_LIST_END
};

static const i16 s_battleConditions[] = {
    CONDITION_CHARM,
    CONDITION_SHOCK,
    CONDITION_ICE,
    CONDITION_BURN,
    CONDITION_DOZE,
    CONDITION_BERSERK,
    CONDITION_HIGH,
    CONDITION_HAPPY,
    CONDITION_LIST_END
};

static const i16 s_leaveConditions[] = {
    CONDITION_STUN,
    CONDITION_SUFFOCATION,
    CONDITION_SLEEP,
    CONDITION_PANIC,
    CONDITION_HALLUCINATION,
    CONDITION_CONFUSION,
    CONDITION_DANCE,
    CONDITION_SHOCK,
    CONDITION_ICE,
    CONDITION_BURN,
    CONDITION_BLIND,
    CONDITION_DOZE,
    CONDITION_BERSERK,
    CONDITION_HIGH,
    CONDITION_HAPPY,
    CONDITION_TIPSY,
    CONDITION_SLIME,
    CONDITION_LIST_END,
};

static const i16 s_allConditions[] = {
    CONDITION_ASH,    CONDITION_DEAD,          CONDITION_DYING,  CONDITION_COLLAPSE,
    CONDITION_STONE,  CONDITION_PARALYSIS,     CONDITION_FREEZE, CONDITION_POSSESSION,
    CONDITION_ZOMBIE, CONDITION_CURSE,         CONDITION_STUN,   CONDITION_SUFFOCATION,
    CONDITION_BIND,   CONDITION_SLEEP,         CONDITION_PANIC,  CONDITION_SEVERE_POISON,
    CONDITION_POISON, CONDITION_HALLUCINATION, CONDITION_CHARM,  CONDITION_CONFUSION,
    CONDITION_DANCE,  CONDITION_SHOCK,         CONDITION_ICE,    CONDITION_BURN,
    CONDITION_BLIND,  CONDITION_MAGIC_SEAL,    CONDITION_DOZE,   CONDITION_BERSERK,
    CONDITION_HIGH,   CONDITION_DRUNK,         CONDITION_TIPSY,  CONDITION_HAPPY,
    CONDITION_SLIME,  CONDITION_VAMPIRE,       CONDITION_INJURY, CONDITION_LIST_END,
};

static char* const s_noConditionName = "\201@\201@\201@";

static const ConditionName s_conditionNames[] = {
    {CONDITION_ASH, "\212D"},                      // 灰
    {CONDITION_DEAD, "\216\200"},                  // 死
    {CONDITION_DYING, "\225m\216\200"},            // 瀕死
    {CONDITION_COLLAPSE, "\215\250\223|"},         // 昏倒
    {CONDITION_STONE, "\220\316\211\273"},         // 石化
    {CONDITION_PARALYSIS, "\226\203\341\203"},     // 麻痺
    {CONDITION_FREEZE, "\223\200\214\213"},        // 凍結
    {CONDITION_POSSESSION, "\234\337\210\313"},    // 憑依
    {CONDITION_ZOMBIE, "\203]\203\223\203r"},      // ゾンビ
    {CONDITION_CURSE, "\216\364\202\242"},         // 呪い
    {CONDITION_STUN, "\213C\220\342"},             // 気絶
    {CONDITION_SUFFOCATION, "\222\202\221\247"},   // 窒息
    {CONDITION_BIND, "\213\326\224\233"},          // 禁縛
    {CONDITION_SLEEP, "\226\260\202\350"},         // 眠り
    {CONDITION_PANIC, "\213\260\215Q"},            // 恐慌
    {CONDITION_SEVERE_POISON, "\226\322\223\305"}, // 猛毒
    {CONDITION_POISON, "\223\305"},                // 毒
    {CONDITION_HALLUCINATION, "\214\266\212o"},    // 幻覚
    {CONDITION_CHARM, "\226\243\227\271"},         // 魅了
    {CONDITION_CONFUSION, "\215\254\227\220"},     // 混乱
    {CONDITION_DANCE, "\225\221\223\245"},         // 舞踏
    {CONDITION_SHOCK, "\212\264\223d"},            // 感電
    {CONDITION_ICE, "\225X\214\213"},              // 氷結
    {CONDITION_BURN, "\211\212\217\343"},          // 炎上
    {CONDITION_BLIND, "\226\323\226\332"},         // 盲目
    {CONDITION_MAGIC_SEAL, "\225\225\226\202"},    // 封魔
    {CONDITION_DOZE, "\213\217\226\260\202\350"},  // 居眠り
    {CONDITION_BERSERK, "\213\266\220\355\216m"},  // 狂戦士
    {CONDITION_HIGH, "\203n\203C"},                // ハイ
    {CONDITION_DRUNK, "\223D\220\214"},            // 泥酔
    {CONDITION_TIPSY, "\202\331\202\353\220\214"}, // ほろ酔
    {CONDITION_HAPPY, "\215K\225\237"},            // 幸福
    {CONDITION_SLIME, "\275\327\262\321"},         // ｽﾗｲﾑ
    {CONDITION_VAMPIRE, "\213z\214\214"},          // 吸血
    {CONDITION_INJURY, "\212O\217\235"},           // 外傷
};

static const i16 s_itemCountSlots[9] = {0, 1, -1, 4, 3, 4, 5, 6, 7};

static const char s_alignmentLetters[2][3] = {{'C', 'N', 'L'}, {'D', 'N', 'L'}};

static i16 s_affinity[5][3] = {
    {3, 0, 0},
    {2, 1, 0},
    {1, 0, 1},
    {0, 1, 2},
    {0, 0, 3},
};

static i16 s_selectedPartySlot = PARTY_POSITION_NONE;

static i16 s_recoveryChance[CONDITION_COUNT] = {
    0,  0,  0,   0,  0,  0,  0,  0,  0,  0,  15, 40, 30, 40, 40, 0, 60, 10,
    50, 50, 128, 60, 50, 50, 10, 80, 10, 70, 80, 50, 10, 0,  0,  0, 0,
};

static FieldObject s_characterLoadObject = {0};

Character g_characters[CHARACTER_SLOT_COUNT] = {0};

i16 g_statusSlots[32] = {0};

static i16 s_statusRedrawLocked = 0;

static b16 s_statusRedrawPending = false;

CharacterCore* g_panelMembers[6] = {NULL};

static i32 s_equipTable = 0;

static MenuBox* s_statusListMenu = NULL;

static i16 s_statusColumn = STATUS_LIST_ALL;

i16 g_statusSlotCount = 0;

static u32 s_timerMinutes = 0;

static char s_emptyCharacterName[1] = "";

i16 ComputeActionSpeed(CharacterCore* character) {
    double base = sqrt(GetStatTotal(character, STAT_AGILITY)) * 4.0;
    double burden = (u16)SumArmorDefenseBonus(character);
    double root = sqrt(GetStatTotal(character, STAT_VITALITY));
    u16 speed;
    if (root < 1.0) {
        root = 1.0;
    }
    burden /= root;
    burden *= 0.25;
    base -= burden;
    speed = RoundToShort(base);
    if (speed < 1) {
        speed = 1;
    }
    return speed;
}

void RecalcCharacterStats(CharacterCore* character) {
    RecalcEquippedStatTotals(&character->stats, GetCharacterEquipment(character));
    ApplyEquipmentEffects(character, EQUIP_EFFECT_STAT_UPDATE);
    character->pools.hp.max = CalcMaxHp(character);
    character->pools.mp.max = CalcMaxMp(character);
    if (HasCondition(GetCharacterConditions(character), CONDITION_ZOMBIE)) {
        UpdateStatTotals(&character->stats);
    }
    RecalcDerivedStats(character);
    ResetBattleStatsToBase(character);
    ApplyStatFlags(character);
    character->actionSpeed = ComputeActionSpeed(character);
}

void FullyRestoreCharacter(CharacterCore* character) {
    RecalcCharacterStats(character);
    character->pools.hp.cur = character->pools.hp.max;
    character->pools.mp.cur = character->pools.mp.max;
}

Character* CopyCharacterCore(CharacterCore* source, Character* destination) {
    if (!destination) {
        destination = AllocCleared(sizeof(Character), 1);
    } else {
        FreeWordList(GetCharacterSkills(GetCharacterCore(destination)));
    }
    destination->core = *source;
    destination->core.skills.words = CopyWordArray(
        GetWordArray(GetCharacterSkills(source)),
        GetWordCount(GetCharacterSkills(source))
    );
    destination->core.skills.count = GetWordCount(GetCharacterSkills(source));
    destination->core.actionSpeed = ComputeActionSpeed(GetCharacterCore(destination));
    return destination;
}

Character* LoadCharacterCore(i16 id, Character* destination) {
    LoadObjectRecord(id, &s_characterLoadObject);
    return CopyCharacterCore(&s_characterLoadObject.actor.core, destination);
}

static __inline void CopyCharacterWithoutSkills(Character* destination, const Character* source) {
    *destination = *source;
    InitEmptyWordList(&destination->core.skills);
}

void InitCharacters(void) {
    i16 i;
    for (i = 0; i < CHARACTER_SLOT_COUNT; i++) {
        InitEmptyWordList(&g_characters[i].core.skills);
    }
    InitCharacterSlot(0, HUMAN_KATSURAGI, "\212\213\217\351", "\216\152\220\154", GENDER_MALE);
    InitCharacterSlot(1, HUMAN_TACHIBANA, "\213\153", "\227\122\211\106\215\201", GENDER_FEMALE);
    InitCharacterSlot(2, HUMAN_ASUKA, "\224\362\222\271", "\237\243", GENDER_FEMALE);
    InitCharacterSlot(3, HUMAN_NISHINO, "\220\274\226\354", "\213\140\227\131", GENDER_MALE);
    InitCharacterSlot(4, HUMAN_HAYASAKA, "\221\201\215\342", "\222\102\226\347", GENDER_MALE);
    InitCharacterSlot(5, HUMAN_YAMASE, "\216\122\220\243", "\227\105", GENDER_MALE);
    InitCharacterSlot(6, HUMAN_KIRISHIMA, "\213\313\223\207", "\211\160\224\374", GENDER_FEMALE);
    InitCharacterSlot(
        7,
        HUMAN_NEWTON,
        "\203\152\203\205\201\133\203\147\203\223",
        s_emptyCharacterName,
        GENDER_NONE
    );
    InitCharacterSlot(8, HUMAN_YAMADA, "\216\122\223\143", "\203\112\203\131\203\176", GENDER_MALE);
    InitCharacterSlot(9, HUMAN_TACHIKAWA, "\227\247\220\354", "\221\171\214\265", GENDER_MALE);
    InitCharacterSlot(10, HUMAN_SONODA, "\211\200\223\143", "\223\116\226\347", GENDER_MALE);
    InitCharacterSlot(11, HUMAN_KAMIKAWA, "\217\343\211\315", "\214\366\213\120", GENDER_MALE);
    InitCharacterSlot(12, HUMAN_SOUMA, "\221\212\224\156", "\216\117\216\154\230\131", GENDER_MALE);
    CopyCharacterWithoutSkills(&g_characters[13], &g_characters[0]);
    CopyCharacterWithoutSkills(&g_characters[14], &g_characters[0]);
    CopyCharacterWithoutSkills(&g_characters[15], &g_characters[0]);
}

void InitCharacterSlot(
    i16 slot,
    i16 id,
    const char* prefix,
    const char* name,
    GZ_ENUM_PARAM(Gender, i16) gender
) {
    LoadCharacterCore(id, &g_characters[slot]);
    NormalizeAffiliations(&g_characters[slot].core);
    g_characters[slot].core.unknownIdentityByte = gender;
    g_characters[slot].core.gender = gender;
    g_characters[slot].core.id = id;
    memset(g_characters[slot].core.namePrefix, 0, sizeof(g_characters[slot].core.namePrefix));
    memset(g_characters[slot].core.name, 0, sizeof(g_characters[slot].core.name));
    memset(g_characters[slot].core.ammoCounts, 0, sizeof(g_characters[slot].core.ammoCounts));
    memset(
        &g_characters[slot].core.returnPosition,
        0,
        sizeof(g_characters[slot].core.returnPosition)
    );
    memset(&g_characters[slot].core.markPosition, 0, sizeof(g_characters[slot].core.markPosition));
    strcpy(g_characters[slot].core.namePrefix, prefix);
    strcpy(g_characters[slot].core.name, name);
    FullyRestoreCharacter(&g_characters[slot].core);
    g_characters[slot].unusedValue = 10000;
    g_characters[slot].unusedBytes[0] = 0;
    g_characters[slot].unusedBytes[1] = 1;
    InitAlignmentInfo(&g_characters[slot].alignmentA);
    InitAlignmentInfo(&g_characters[slot].alignmentB);
    StripZeroWords(GetCharacterSkills(&g_characters[slot].core));
}

Character* GetCharacter(i16 slot) {
    if (slot < 0 || slot >= CHARACTER_SLOT_COUNT) {
        slot = CHARACTER_SLOT_COUNT - 1;
    }
    return &g_characters[slot];
}

i16 GetCharacterId(i16 slot) {
    CharacterCore* character = GetCharacterCore(GetCharacter(slot));
    if (character == NULL) {
        return CHARACTER_ID_NONE;
    }
    return character->id;
}

i16 FindCharacter(i16 id) {
    i16 slot;
    for (slot = 0; slot < CHARACTER_SLOT_COUNT; slot++) {
        if (g_characters[slot].core.id == id) {
            return slot;
        }
    }
    return -1;
}

Character* FindCharacterById(i16 id) {
    i16 slot = FindCharacter(id);
    if (slot == -1) {
        return NULL;
    }
    return &g_characters[slot];
}

Character* GetCharacters(void) {
    return g_characters;
}

void ResetRosterStatModifiers(void) {
    i16 slot;
    CharacterCore* character;
    for (slot = 0; slot < ROSTER_SIZE; slot++) {
        character = GetRosterCharacter(slot);
        if (character) {
            ClearStatModifiers(&character->stats);
            RecalcEquippedStatTotals(&character->stats, GetCharacterEquipment(character));
            ApplyEquipmentEffects(character, EQUIP_EFFECT_STAT_UPDATE);
            if (HasCondition(GetCharacterConditions(character), CONDITION_ZOMBIE)) {
                UpdateStatTotals(&character->stats);
            }
            RecalcDerivedStats(character);
            memcpy(
                character->battleStatsShown,
                character->battleStats,
                sizeof(character->battleStats)
            );
        }
    }
}

i32 CalcMaxHp(CharacterCore* character) {
    double value = character->level;
    value *= GetStatTotal(character, STAT_VITALITY);
    value *= 0.5;
    value += GetStatTotal(character, STAT_PROTECTION) + GetStatTotal(character, STAT_FORTUNE) + 5;
    if (TestCharacterFlag(character, ACTOR_FLAG_MAX_HP_DOUBLE_WEAPON_BOOST) == true) {
        value += value;
    }
    if (TestCharacterFlag(character, ACTOR_FLAG_MAX_POOLS_DOUBLE_ASH_PENDING) == true) {
        value += value;
    }
    if (value > 9999.0) {
        value = 9999.0;
    }
    return (i32)value;
}

i32 CalcMaxMp(CharacterCore* character) {
    double scaled = sqrt(character->level);
    double value =
        GetStatTotal(character, STAT_CHARM) + GetStatTotal(character, STAT_MENTAL_STRENGTH);
    value *= 0.5;
    scaled *= GetStatTotal(character, STAT_MAGIC);
    scaled *= 1.5;
    value += scaled;
    if (TestCharacterFlag(character, ACTOR_FLAG_MAX_POOLS_DOUBLE_ASH_PENDING) == true) {
        value += value;
    }
    if (value > 999.0) {
        value = 999.0;
    }
    return (i32)value;
}

i16 LowPoolMask(CharacterPools* pools) {
    i16 mask = pools->hp.cur < pools->hp.max / 2;
    mask |= pools->mp.cur < pools->mp.max / 2 ? POOL_MASK_MP : POOL_MASK_NONE;
    return mask;
}

GZ_ENUM_RETURN(PoolStateKind, i16) PoolState(CurMax* pool) {
    if (pool->max <= pool->cur) {
        return POOL_STATE_FULL;
    }
    return pool->cur > 0;
}

i16 EmptyPoolMask(CharacterPools* pools) {
    i16 mask = pools->hp.cur == 0;
    mask |= pools->mp.cur == 0 ? POOL_MASK_MP : POOL_MASK_NONE;
    return mask;
}

#ifdef GITEN_AUTOPLAY
/* TEST-ONLY(AUTOPLAY), docs/TEST_ONLY_CODE.md: the autoplayer's invincible party
 * (autoplay.c g_autoplayInvincible, D110). Damage still lands, with its numbers and effects,
 * but a party member's HP stops at 1, and a knockout of one is undone (AutoplaySparesMember,
 * skilluse.c ResolveKnockout), so long soaks never end on a GAME OVER. Only while the
 * autoplayer drives the game, so replays and GAME OVER tests (g_autoplayInvincible 0) are
 * unchanged. */
extern volatile int g_autoplay;
extern volatile int g_autoplayInvincible;
#define AUTOPLAY_INVINCIBLE() (g_autoplay && g_autoplayInvincible)

static b16 IsPartyHpPool(const CurMax* pool) {
    i16 i;
    for (i = 0; i < PARTY_SIZE; i++) {
        if (PartySlotAt(i) >= 0 && GetPartyCharacter(i) != NULL
            && pool == GetCharacterHpPool(GetPartyCharacter(i))) {
            return true;
        }
    }
    return false;
}

/* D114: in a battle the autoplayer has fought for too long (g_autoplayLongBattle), a party
 * member's hit takes all the target's HP, so the battle ends and the soak moves on. */
extern volatile int g_autoplayLongBattle;

b16 AutoplayFinishesTarget(CharacterCore* attacker, CharacterCore* target) {
    return AUTOPLAY_INVINCIBLE() && g_autoplayLongBattle && attacker != NULL && target != NULL
           && IsPartyHpPool(GetCharacterHpPool(attacker))
           && !IsPartyHpPool(GetCharacterHpPool(target));
}

/* TEST-ONLY(AUTOPLAY), D117: in a battle over two minutes (g_autoplayLongBattle), the
 * conditions that stop a member acting are cleared each poll (autoplay.c), so the party can
 * hit and D114 finishes the battle. An arena soak sat in one battle at 1 HP with the leader
 * under a condition (ISSUES.md I-025). */
static const i16 s_autoplayActingConditions[] = {
    CONDITION_COLLAPSE, CONDITION_STONE, CONDITION_PARALYSIS, CONDITION_FREEZE,
    CONDITION_POSSESSION, CONDITION_STUN, CONDITION_BIND, CONDITION_SLEEP,
    CONDITION_PANIC, CONDITION_CHARM, CONDITION_CONFUSION, CONDITION_DANCE,
    CONDITION_SHOCK, CONDITION_ICE, CONDITION_DOZE, CONDITION_LIST_END};

/* TEST-ONLY(AUTOPLAY), D117: whether a condition set is a party member's, and whether an
 * invincible party refuses a condition there (AddCondition): those that kill or stop a member
 * acting. With HP held at 1 the party still lost: an arena soak reached GAME OVER twice in
 * 30 minutes, most likely a lone member under stone or paralysis (no member can act). */
static b16 AutoplayRefusesCondition(const ConditionSet* conditions, i16 condition) {
    i16 i;
    const i16* c;
    if (!AUTOPLAY_INVINCIBLE()) {
        return false;
    }
    for (c = s_fatalConditions; *c != CONDITION_LIST_END && *c != condition; c++) {
    }
    if (*c == CONDITION_LIST_END) {
        for (c = s_autoplayActingConditions; *c != CONDITION_LIST_END && *c != condition; c++) {
        }
        if (*c == CONDITION_LIST_END) {
            return false;
        }
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        if (PartySlotAt(i) >= 0 && GetPartyCharacter(i) != NULL
            && conditions == GetCharacterConditions(GetPartyCharacter(i))) {
            return true;
        }
    }
    return false;
}

void AutoplayFreeParty(void) {
    i16 slot;
    CharacterCore* member;
    if (!AUTOPLAY_INVINCIBLE() || !g_autoplayLongBattle) {
        return;
    }
    for (slot = 0; slot < ROSTER_SIZE; slot++) {
        member = GetRosterCharacter(slot);
        if (member != NULL) {
            ClearConditionList(GetCharacterConditions(member), s_autoplayActingConditions);
        }
    }
}

b16 AutoplaySparesMember(CharacterCore* member) {
    if (!AUTOPLAY_INVINCIBLE() || member == NULL || !IsPartyHpPool(GetCharacterHpPool(member))) {
        return false;
    }
    ClearConditionList(GetCharacterConditions(member), s_fatalConditions);
    if (member->pools.hp.cur == 0) {
        member->pools.hp.cur = 1;
    }
    return true;
}
#endif

void DrainPool(CurMax* pool, i32 amount) {
#ifdef GITEN_AUTOPLAY
    if (AUTOPLAY_INVINCIBLE() && pool->cur > 0 && amount >= pool->cur && IsPartyHpPool(pool)) {
        amount = pool->cur - 1; /* TEST-ONLY(AUTOPLAY): never below 1 HP (D110) */
    }
#endif
    SubCapped(&pool->cur, ClampToUShort(amount), 0);
}

i16 FillPool(CurMax* pool, i32 amount, GZ_ENUM_PARAM(PoolFillMode, i16) mode) {
    u16 limit;
    switch (mode) {
        case POOL_FILL_TO_MAX:
            AddCapped(&pool->cur, ClampToUShort(amount), pool->max);
            break;
        case POOL_FILL_TO_USHORT_MAX:
            AddCapped(&pool->cur, ClampToUShort(amount), 0xffff);
            break;
        case POOL_FILL_TO_DOUBLE_MAX:
            limit = pool->max;
            AddCapped(&limit, pool->max, 0xffff);
            AddCapped(&pool->cur, ClampToUShort(amount), limit);
            break;
        default:
            return 0;
    }
}

void ChangePool(CurMax* pool, i32 amount) {
    if (amount < 0) {
        DrainPool(pool, -amount);
    } else {
        FillPool(pool, amount, POOL_FILL_TO_MAX);
    }
}

i32 ClampTo999(i16 value) {
    return max(min(value, 999), 1);
}

i32 StatBlend80(i16* stats, i16 level) {
    double value = stats[STAT_DEXTERITY] * 0.5;
    value -= stats[STAT_INTUITION] * -0.25;
    value *= sqrt(level);
    return ClampTo999(RoundToShort(value));
}

i32 StatBlend57(i16* stats, i16 level) {
    double value = stats[STAT_STRENGTH] * 0.25;
    value *= sqrt(level);
    value += stats[STAT_AGILITY];
    return ClampTo999(RoundToShort(value));
}

i32 CalcPhysicalDefenseStat(i16* stats, i16 bonus) {
    double value = stats[STAT_PROTECTION] * 0.2;
    value -= stats[STAT_STRENGTH] * -0.25;
    value -= stats[STAT_MENTAL_STRENGTH] * -0.1;
    value += bonus;
    return ClampTo999(RoundToShort(value));
}

i32 CalcGunAccuracyStat(i16* stats, i16 bonus, i16 extra) {
    double value = stats[STAT_DEXTERITY];
    value -= stats[STAT_INTUITION] * -0.2;
    value += bonus;
    if (extra > 0) {
        value += extra * 2 + 10;
    }
    return ClampTo999(RoundToShort(value));
}

i32 CalcGunEvasionStat(i16* stats) {
    double value = stats[STAT_PROTECTION] + stats[STAT_INTUITION];
    value *= 0.4;
    return ClampTo999(RoundToShort(value));
}

i32 CalcWeaponAccuracyStat(i16* stats, i16 bonus) {
    double value = stats[STAT_AGILITY];
    value *= 0.5;
    value += bonus;
    value += stats[STAT_STRENGTH];
    return ClampTo999(RoundToShort(value));
}

i32 CalcWeaponPowerStat(i16* stats, i16 bonus, i16 level, i16 penalty) {
    double value = stats[STAT_STRENGTH];
    value += stats[STAT_VITALITY];
    value *= 0.2;
    value += bonus;
    if (level >= 0x20) {
        value -= penalty * -0.15;
    }
    return ClampTo999(RoundToShort(value));
}

i32 CalcWeaponEvasionStat(i16* stats, i16 bonus) {
    double value = stats[STAT_INTUITION];
    value *= 0.4;
    value += stats[STAT_AGILITY];
    value += bonus;
    return ClampTo999(RoundToShort(value));
}

i32 CalcMagicAccuracyStat(i16* stats, i16 bonus) {
    i16 sum = stats[STAT_INTELLIGENCE] + stats[STAT_MAGIC];
    return ClampTo999(sum / 2);
}

i32 CalcMagicPowerStat(i16* stats, i16 amount) {
    return ClampTo999(stats[STAT_MAGIC] + amount);
}

i32 CalcMagicEvasionStat(i16* stats, i16 bonus) {
    i16 sum = stats[STAT_PROTECTION] + stats[STAT_INTELLIGENCE];
    return ClampTo999(sum / 2);
}

i32 CalcMagicDefenseStat(i16* stats, i32 amount) {
    i16 sum = stats[STAT_MENTAL_STRENGTH] + stats[STAT_PROTECTION];
    i32 average = sum / 2;
    return ClampTo999(average + amount);
}

void RecalcDerivedStats(CharacterCore* character) {
    i16 kept12 = GetBattleStatBase(character, BATTLE_STAT_MAGIC_LEVEL);
    i16 kept18 = GetBattleStatBase(character, BATTLE_STAT_DEMON_INTERACTION_LEVEL);
    i16 level = GetBattleStatBase(character, BATTLE_STAT_WEAPON_LEVEL);
    i16 kept6 = GetBattleStatBase(character, BATTLE_STAT_GUN_LEVEL);
    i16 bonuses[24];
    i16* stats;

    memset(bonuses, 0, sizeof(bonuses));
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_HEAD].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_BODY].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_ARMS].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_LEGS].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_ACCESSORY].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_WEAPON].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_GUN].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_AMMO].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_HEAD].attachment, bonuses, true);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_BODY].attachment, bonuses, true);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_ARMS].attachment, bonuses, true);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_LEGS].attachment, bonuses, true);
    AddItemStatBonuses(
        GetCharacterEquipment(character)[EQUIP_SLOT_ACCESSORY].attachment,
        bonuses,
        true
    );
    AddItemStatBonuses(
        GetCharacterEquipment(character)[EQUIP_SLOT_WEAPON].attachment,
        bonuses,
        true
    );
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_GUN].attachment, bonuses, true);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_AMMO].attachment, bonuses, true);

    stats = character->stats.total;
    character->battleStats[BATTLE_STAT_WEAPON_LEVEL] = level;
    character->battleStats[1] = StatBlend57(stats, level);
    character->battleStats[BATTLE_STAT_WEAPON_ACCURACY] =
        CalcWeaponAccuracyStat(stats, bonuses[BATTLE_STAT_WEAPON_ACCURACY]);
    character->battleStats[BATTLE_STAT_WEAPON_POWER] =
        CalcWeaponPowerStat(stats, bonuses[BATTLE_STAT_WEAPON_POWER], character->id, level);
    character->battleStats[BATTLE_STAT_WEAPON_EVASION] =
        CalcWeaponEvasionStat(stats, bonuses[BATTLE_STAT_WEAPON_EVASION]);
    character->battleStats[BATTLE_STAT_WEAPON_DEFENSE] =
        CalcPhysicalDefenseStat(stats, bonuses[BATTLE_STAT_WEAPON_DEFENSE]);
    character->battleStats[BATTLE_STAT_GUN_LEVEL] = kept6;
    character->battleStats[7] = StatBlend80(stats, kept6);
    character->battleStats[BATTLE_STAT_GUN_ACCURACY] = CalcGunAccuracyStat(
        stats,
        bonuses[BATTLE_STAT_GUN_ACCURACY],
        GetBattleStatBase(character, BATTLE_STAT_GUN_LEVEL)
    );
    character->battleStats[BATTLE_STAT_GUN_POWER] = ClampTo999(bonuses[BATTLE_STAT_GUN_POWER]);
    character->battleStats[BATTLE_STAT_GUN_EVASION] = CalcGunEvasionStat(stats);
    character->battleStats[BATTLE_STAT_GUN_DEFENSE] =
        GetBattleStatBase(character, BATTLE_STAT_WEAPON_DEFENSE);
    character->battleStats[BATTLE_STAT_MAGIC_LEVEL] = kept12;
    character->battleStats[13] = 1;
    character->battleStats[BATTLE_STAT_MAGIC_POWER] = CalcMagicPowerStat(
        stats,
        GetItemMagicPowerBonus(GetCharacterEquipment(character)[EQUIP_SLOT_WEAPON].item)
    );
    character->battleStats[BATTLE_STAT_MAGIC_ACCURACY] = CalcMagicAccuracyStat(
        stats,
        GetItemMagicAccuracyBonus(GetCharacterEquipment(character)[EQUIP_SLOT_WEAPON].item)
    );
    character->battleStats[BATTLE_STAT_MAGIC_EVASION] = CalcMagicEvasionStat(
        stats,
        GetItemPhysicalEvasionBonus(GetCharacterEquipment(character)[EQUIP_SLOT_ACCESSORY].item)
    );
    character->battleStats[BATTLE_STAT_MAGIC_DEFENSE] =
        CalcMagicDefenseStat(stats, SumEquippedMagicDefenseBonus(character, 3));
    character->battleStats[BATTLE_STAT_DEMON_INTERACTION_LEVEL] = kept18;
    character->battleStats[19] = 1;
    character->battleStats[21] = 1;
    character->battleStats[20] = 1;
    character->battleStats[22] = 1;
    character->battleStats[23] = 1;
}

i16 SumArmorDefenseBonus(CharacterCore* character) {
    i16 bonuses[24];

    memset(bonuses, 0, sizeof(bonuses));
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_HEAD].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_BODY].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_ARMS].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_LEGS].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_ACCESSORY].item, bonuses, false);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_HEAD].attachment, bonuses, true);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_BODY].attachment, bonuses, true);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_ARMS].attachment, bonuses, true);
    AddItemStatBonuses(GetCharacterEquipment(character)[EQUIP_SLOT_LEGS].attachment, bonuses, true);
    AddItemStatBonuses(
        GetCharacterEquipment(character)[EQUIP_SLOT_ACCESSORY].attachment,
        bonuses,
        true
    );
    return bonuses[BATTLE_STAT_WEAPON_DEFENSE];
}

void ApplyStatFlags(CharacterCore* character) {
    if (TestCharacterFlag(character, ACTOR_FLAG_MOON_ACCURACY_EVASION_DOWN) == true) {
        SetBattleStatShown(
            character,
            BATTLE_STAT_WEAPON_ACCURACY,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_WEAPON_ACCURACY), 50)
        );
        SetBattleStatShown(
            character,
            BATTLE_STAT_WEAPON_EVASION,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_WEAPON_EVASION), 50)
        );
        SetBattleStatShown(
            character,
            BATTLE_STAT_GUN_ACCURACY,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_GUN_ACCURACY), 50)
        );
        SetBattleStatShown(
            character,
            BATTLE_STAT_GUN_EVASION,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_GUN_EVASION), 50)
        );
    }
    if (TestCharacterFlag(character, ACTOR_FLAG_MOON_ACCURACY_EVASION_UP) == true) {
        SetBattleStatShown(
            character,
            BATTLE_STAT_WEAPON_ACCURACY,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_WEAPON_ACCURACY), 150)
        );
        SetBattleStatShown(
            character,
            BATTLE_STAT_WEAPON_EVASION,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_WEAPON_EVASION), 150)
        );
        SetBattleStatShown(
            character,
            BATTLE_STAT_GUN_ACCURACY,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_GUN_ACCURACY), 150)
        );
        SetBattleStatShown(
            character,
            BATTLE_STAT_GUN_EVASION,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_GUN_EVASION), 150)
        );
    }
    if (TestCharacterFlag(character, ACTOR_FLAG_MAX_HP_DOUBLE_WEAPON_BOOST) == true) {
        SetBattleStatShown(
            character,
            BATTLE_STAT_WEAPON_POWER,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_WEAPON_POWER), 150)
        );
        SetBattleStatShown(
            character,
            BATTLE_STAT_WEAPON_DEFENSE,
            ScalePercent999(GetBattleStatShown(character, BATTLE_STAT_WEAPON_DEFENSE), 150)
        );
    }
}

i32 ScalePercent999(i16 value, i16 percent) {
    return ClampTo999(value * percent / 100);
}

i32 ClampTo100(i16 value) {
    return max(min(value, 100), 1);
}

i32 ClampSum100(i16 a, i16 b, i16 c) {
    return ClampTo100(c + b + a);
}

i16 RecalcStatTotals(StatBlock* stats) {
    i16 changed = 0;
    i16 i;
    i16 total;
    for (i = 0; i < STAT_COUNT; i++) {
        total =
            ClampSum100(stats->base[i], stats->equipment[i] + stats->bonus[i], stats->modifiers[i]);
        if (total != stats->total[i]) {
            changed++;
        }
        stats->total[i] = total;
    }
    return changed;
}

i16 ClearStatModifiers(StatBlock* stats) {
    i16 count = 0;
    i16 i;
    for (i = 0; i < STAT_COUNT; i++) {
        if (stats->modifiers[i] != 0) {
            count++;
        }
        stats->modifiers[i] = 0;
    }
    return count;
}

b16 ApplyItemStatBonuses(StatBlock* stats, ItemSlot* slots) {
    i16 i;

    for (i = 0; i < STAT_COUNT; i++) {
        stats->bonus[i] = 0;
        stats->equipment[i] = 0;
    }
    AddItemStatPoints(slots[EQUIP_SLOT_HEAD].item, stats->bonus);
    AddItemStatPoints(slots[EQUIP_SLOT_BODY].item, stats->bonus);
    AddItemStatPoints(slots[EQUIP_SLOT_ARMS].item, stats->bonus);
    AddItemStatPoints(slots[EQUIP_SLOT_LEGS].item, stats->bonus);
    AddItemStatPoints(slots[EQUIP_SLOT_ACCESSORY].item, stats->bonus);
    AddItemStatPoints(slots[EQUIP_SLOT_WEAPON].item, stats->bonus);
    AddItemStatPoints(slots[EQUIP_SLOT_GUN].item, stats->bonus);
    AddItemStatPoints(slots[EQUIP_SLOT_AMMO].item, stats->bonus);
    AddItemStatPoints(GemItemId(slots[EQUIP_SLOT_HEAD].attachment), stats->equipment);
    AddItemStatPoints(GemItemId(slots[EQUIP_SLOT_BODY].attachment), stats->equipment);
    AddItemStatPoints(GemItemId(slots[EQUIP_SLOT_ARMS].attachment), stats->equipment);
    AddItemStatPoints(GemItemId(slots[EQUIP_SLOT_LEGS].attachment), stats->equipment);
    AddItemStatPoints(GemItemId(slots[EQUIP_SLOT_ACCESSORY].attachment), stats->equipment);
    AddItemStatPoints(GemItemId(slots[EQUIP_SLOT_WEAPON].attachment), stats->equipment);
    AddItemStatPoints(GemItemId(slots[EQUIP_SLOT_GUN].attachment), stats->equipment);
    AddItemStatPoints(GemItemId(slots[EQUIP_SLOT_AMMO].attachment), stats->equipment);
    return false;
}

i16 GemItemId(i16 index) {
    if (index == -1) {
        return -1;
    }
    return index + GetGemItemBase();
}

i32 ClampLevel(i16 level) {
    return min(level, 99);
}

void UpdateStatTotals(StatBlock* stats) {
    i16 i;
    i16 sum;
    for (i = 0; i < STAT_COUNT; i++) {
        sum = stats->base[i] + stats->bonus[i] + stats->modifiers[i] + stats->equipment[i];
        stats->total[i] = ClampTo100(sum / 2);
    }
}

i16 GetAlignmentAffinity(AlignmentInfo* info, GZ_ENUM_PARAM(AlignmentSide, i16) side) {
    i16 sum = info->last1 + info->last0;
    if (sum == 0 && info->last0 == ALIGNMENT_NEUTRAL && side == ALIGNMENT_NEUTRAL) {
        return 2;
    }
    sum += 2;
    side++;
    return s_affinity[sum][side];
}

GZ_ENUM_RETURN(AlignmentSide, i16)
MoveAlignment(AlignmentInfo* info, i16 weight, GZ_ENUM_PARAM(AlignmentSide, i16) side) {
    i16 delta = GetAlignmentAffinity(info, side) * weight;
    switch (side) {
        case ALIGNMENT_NEGATIVE:
            info->negativeMoves++;
            delta = -delta;
            break;
        case ALIGNMENT_NEUTRAL:
            info->neutralMoves++;
            if (delta > abs(info->value)) {
                delta = abs(info->value);
            }
            if (info->value > 0) {
                delta = -delta;
            }
            break;
        case ALIGNMENT_POSITIVE:
            info->positiveMoves++;
            break;
        default:
            return AlignmentClass(info->value);
    }
    info->value += delta;
    info->value = ClampShort(info->value, -127, 127);
    info->last7 = info->last6;
    info->last6 = info->last5;
    info->last5 = info->last4;
    info->last4 = info->last3;
    info->last3 = info->last2;
    info->last2 = info->last1;
    info->last1 = info->last0;
    info->last0 = side;
    return AlignmentClass(info->value);
}

GZ_ENUM_RETURN(AlignmentSide, i16) AlignmentClass(i16 value) {
    if (value <= -42) {
        return ALIGNMENT_NEGATIVE;
    }
    return value >= 42;
}

void ShiftAlignmentB(Character* character, i16 amount, GZ_ENUM_PARAM(AlignmentSide, i16) step) {
    AlignmentInfo* alignment = &character->alignmentB;
    MoveAlignment(alignment, amount, step);
    character->core.alignmentLevelB = GetAlignmentValue(alignment);
}

void ShiftAlignmentA(Character* character, i16 amount, GZ_ENUM_PARAM(AlignmentSide, i16) step) {
    AlignmentInfo* alignment = &character->alignmentA;
    MoveAlignment(alignment, amount, step);
    character->core.alignmentLevelA = GetAlignmentValue(alignment);
}

i16 PartyAlignmentClass(i16 axis) {
    i32 sum = 0;
    i16 count = 0;
    i16 i;
    Character* member;
    for (i = 0; i < PARTY_SIZE; i++) {
        member = GetPartyEntry(i);
        if (member != NULL) {
            if (axis == 0) {
                sum += GetAlignmentValue(&member->alignmentB);
            } else {
                sum += GetAlignmentValue(&member->alignmentA);
            }
            count++;
        }
    }
    if (count != 0) {
        return AlignmentClass(sum / count);
    }
    return 0;
}

static __inline i32 GetSelectedPartySlot(void) {
    i16 slot;
    if (s_selectedPartySlot == PARTY_POSITION_NONE) {
        slot = PARTY_POSITION_NONE;
    } else {
        slot = s_selectedPartySlot;
    }
    return slot;
}

static __inline void CommitPartySlotSelection(void) {
    g_hoveredObjectId = GetSelectedPartySlot();
    g_selectedObjectId = g_hoveredObjectId;
}

void RedrawPartyStatus(void) {
    i16 slot;
    i16 swapped;
    ClearTextPlane(g_infoPlane);
    for (slot = 0; slot < PARTY_SIZE; slot++) {
        if (PartySlotAt(slot) == PARTY_SLOT_EMPTY) {
            DrawPartyStatusSlot(slot, NULL);
        } else {
            swapped = GetSwappedMember(slot);
            if (swapped == -1) {
                DrawPartyStatusSlot(slot, NULL);
            } else if (swapped == -2) {
                DrawPartyStatusSlot(slot, GetCharacterCore(GetPartyEntry(slot)));
            } else {
                DrawPartyStatusSlot(slot, GetRosterCharacter(swapped));
            }
        }
    }
    ResetTextPlaneHighlight(g_infoPlane);
    s_selectedPartySlot = PARTY_POSITION_NONE;
    s_statusRedrawPending = false;
}

#ifdef GITEN_N64
// The game redraws every party panel after each step and turn (TickPartySteps calls
// RedrawPartyStatus), about 3 ms of text and gauges, and the changed panels then have to be
// converted again for the RDP. What each panel last showed is kept here: the texts as
// formatted, the gauge values, and the panel surface's content number right after drawing
// (GetLayerGeneration). When all of it is the same, the surface still holds exactly that
// picture and the drawing is skipped. Anything else drawing on the panel changes the
// number, and the panel is drawn again.
unsigned int GetLayerGeneration(i16 layer); // fontwin32.cpp
typedef struct PanelShown {
    unsigned int generation; // 0 until the panel has been drawn this way
    u16 hp;
    u16 hpMax;
    u16 mp;
    u16 mpMax;
    char name[64];      // as drawn, "%-16s"
    char hpText[16];    // "%5d"
    char mpText[16];    // "%5d"
    char condition[32]; // "%6s"
} PanelShown;
static PanelShown s_panelShown[PARTY_SIZE];
#endif

void DrawPartyStatusSlot(i16 slot, CharacterCore* character) {
    char name[36];
    i16 partySlot = slot;
    slot += SCREEN_LAYER_FIRST_PANEL;
    if (character == NULL) {
        g_panelMembers[partySlot] = NULL;
        ClearLayerSurface(slot);
        HideScreenLayer(slot);
#ifdef GITEN_N64
        s_panelShown[partySlot].generation = 0;
#endif
        return;
    }
    g_panelMembers[partySlot] = character;
    ShowScreenLayer(slot);
#ifdef GITEN_N64
    {
        PanelShown now;
        PanelShown* shown = &s_panelShown[partySlot];
        memset(&now, 0, sizeof(now));
        snprintf(now.name, sizeof(now.name), "%-16s", FormatFullName(name, character));
        snprintf(now.hpText, sizeof(now.hpText), "%5d", character->pools.hp.cur);
        snprintf(now.mpText, sizeof(now.mpText), "%5d", character->pools.mp.cur);
        snprintf(now.condition, sizeof(now.condition), "%6s",
                 GetFirstConditionName(GetCharacterConditions(character)));
        now.hp = character->pools.hp.cur;
        now.hpMax = character->pools.hp.max;
        now.mp = character->pools.mp.cur;
        now.mpMax = character->pools.mp.max;
        now.generation = shown->generation;
        if (shown->generation != 0 && shown->generation == GetLayerGeneration(slot)
            && memcmp(&now, shown, sizeof(now)) == 0) {
            // The game's own drawing leaves the last text in the scratch buffer.
            strcpy(g_scratchBuffer, now.condition);
            return;
        }
        // Drawn below as the game draws it; then the result is remembered.
        DrawLayerText(slot, 8, 8, now.name,
                      TEXT_ATTR_OPAQUE | TEXT_ATTR_FLAG1
                          | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_BLACK));
        DrawLayerText(slot, 144, 24, now.hpText,
                      TEXT_ATTR_OPAQUE | TEXT_ATTR_HALF_WIDTH
                          | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_BLACK));
        DrawLayerText(slot, 144, 40, now.mpText,
                      TEXT_ATTR_OPAQUE | TEXT_ATTR_HALF_WIDTH
                          | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_BLACK));
        DrawLayerGauge(slot, character->pools.hp.cur, character->pools.hp.max, 1);
        DrawLayerGauge(slot, character->pools.mp.cur, character->pools.mp.max, 0);
        DrawLayerText(slot, 8, 44, now.condition,
                      TEXT_ATTR_OPAQUE | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_BLACK));
        strcpy(g_scratchBuffer, now.condition);
        now.generation = GetLayerGeneration(slot);
        *shown = now;
        return;
    }
#endif
    sprintf(g_scratchBuffer, "%-16s", FormatFullName(name, character));
    DrawLayerText(
        slot,
        8,
        8,
        g_scratchBuffer,
        TEXT_ATTR_OPAQUE | TEXT_ATTR_FLAG1
            | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_BLACK)
    );
    sprintf(g_scratchBuffer, "%5d", character->pools.hp.cur);
    DrawLayerText(
        slot,
        144,
        24,
        g_scratchBuffer,
        TEXT_ATTR_OPAQUE | TEXT_ATTR_HALF_WIDTH
            | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_BLACK)
    );
    sprintf(g_scratchBuffer, "%5d", character->pools.mp.cur);
    DrawLayerText(
        slot,
        144,
        40,
        g_scratchBuffer,
        TEXT_ATTR_OPAQUE | TEXT_ATTR_HALF_WIDTH
            | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_BLACK)
    );
    DrawLayerGauge(slot, character->pools.hp.cur, character->pools.hp.max, 1);
    DrawLayerGauge(slot, character->pools.mp.cur, character->pools.mp.max, 0);
    sprintf(g_scratchBuffer, "%6s", GetFirstConditionName(GetCharacterConditions(character)));
    DrawLayerText(
        slot,
        8,
        44,
        g_scratchBuffer,
        TEXT_ATTR_OPAQUE | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_BLACK)
    );
}

static __inline void RefreshPartyStatusIfNeeded(i16 force) {
    if (!s_statusRedrawLocked) {
        if (force || s_statusRedrawPending) {
            RedrawPartyStatus();
        }
        s_statusRedrawPending = false;
    }
}

void FlushStatusRedraw(i16 force) {
    RefreshPartyStatusIfNeeded(force);
}

void RefreshStatusPanel(i16 force) {
    RefreshPartyStatusIfNeeded(force);
}

GZ_ENUM_RETURN(PartySlotPollResult, i16) PollTextPartySlotSelection(GZ_ENUM_PARAM(PartySlotSelectionMode, i16) mode) {
    const i16 oldStep = ResetTextPlaneLineStep(g_infoPlane, 3);
    i16 cellColumn;
    i16 row;
    i16 wordColumn;
    i16 slot;
    SetTextPlaneHighlightMode(0, TEXT_HIGHLIGHT_OUTER);
    if (g_mouseLeftClick) {
        CommitPartySlotSelection();
        ClearMouseClicks();
        ResetTextPlaneLineStep(g_infoPlane, oldStep);
        return PARTY_SLOT_POLL_CONFIRMED;
    }
    if (g_mouseRightClick) {
        ClearMouseSelection();
        ClearMouseClicks();
        ResetTextPlaneLineStep(g_infoPlane, oldStep);
        return PARTY_SLOT_POLL_CANCELLED;
    }
    wordColumn =
        TextPlaneCellAt(g_infoPlane, g_mousePosition.x, g_mousePosition.y, &cellColumn, &row);
    if (wordColumn == 0 || wordColumn == 39) {
        i16 lineStep = GetTextPlaneLineStep(g_infoPlane);
        slot = row / lineStep + (wordColumn ? 3 : 0);
        FilterPartySlotSelection(slot, mode);
    } else {
        slot = PARTY_POSITION_NONE;
    }
    if (s_selectedPartySlot == slot) {
        ResetTextPlaneLineStep(g_infoPlane, oldStep);
        return PARTY_SLOT_POLL_WAITING;
    }
    s_selectedPartySlot = slot;
    ClearTextPlaneHighlight(g_infoPlane);
    if (slot == PARTY_POSITION_NONE) {
        ResetTextPlaneLineStep(g_infoPlane, oldStep);
        return PARTY_SLOT_POLL_WAITING;
    }
    SetTextPlaneHighlight(g_infoPlane, wordColumn, row);
    ResetTextPlaneLineStep(g_infoPlane, oldStep);
    return PARTY_SLOT_POLL_WAITING;
}

GZ_ENUM_RETURN(PartySlotPollResult, i16) PollPartySlotSelection(GZ_ENUM_PARAM(PartySlotSelectionMode, i16) mode) {
    i16 slot;
    if (g_mouseLeftClick) {
        CommitPartySlotSelection();
        ClearMouseClicks();
        return PARTY_SLOT_POLL_CONFIRMED;
    }
    if (g_mouseRightClick) {
        ClearMouseSelection();
        ClearMouseClicks();
        return PARTY_SLOT_POLL_CANCELLED;
    }
    slot = PartyPanelAtPoint(g_mousePosition.x, g_mousePosition.y);
    FilterPartySlotSelection(slot, mode);
    s_selectedPartySlot = slot;
    return PARTY_SLOT_POLL_WAITING;
}

void ClearPartySlotSelection(void) {
    s_selectedPartySlot = PARTY_POSITION_NONE;
    ClearTextPlaneHighlight(g_infoPlane);
}

i16 LockStatusRedraw(i16 lock) {
    i16 prev = s_statusRedrawLocked;
    s_statusRedrawLocked = lock;
    return prev;
}

void RequestStatusRedraw(void) {
    s_statusRedrawPending = true;
}

b16 HasCondition(ConditionSet* conditions, GZ_ENUM_PARAM(ConditionId, i16) condition) {
    return TestBit(GetConditionBits(conditions), condition);
}

#define AccumulateCollapseOrPetrification(blocked, conditions)                                     \
    do {                                                                                           \
        (blocked) |= HasCondition((conditions), CONDITION_COLLAPSE);                               \
        (blocked) |= HasCondition((conditions), CONDITION_STONE);                                  \
    } while (0)

GZ_ENUM_RETURN(ConditionAddResult, i16) AddCondition(ConditionSet* conditions, GZ_ENUM_PARAM(ConditionId, i16) condition) {
    i16 i;

#ifdef GITEN_AUTOPLAY
    if (AutoplayRefusesCondition(conditions, condition)) {
        return CONDITION_ADD_BLOCKED; /* TEST-ONLY(AUTOPLAY): D117 */
    }
#endif
    HasCondition(conditions, CONDITION_ZOMBIE);
    for (;;) {
        b16 blocked;
        blocked = 0;
        switch (condition) {
            case CONDITION_POISON:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                blocked |= HasCondition(conditions, CONDITION_STONE);
                blocked |= HasCondition(conditions, CONDITION_SEVERE_POISON);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                if (!HasCondition(conditions, CONDITION_POISON)) {
                    break;
                }
                condition = CONDITION_SEVERE_POISON;
                continue;
            case CONDITION_ICE:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                blocked |= HasCondition(conditions, CONDITION_STONE);
                blocked |= HasCondition(conditions, CONDITION_FREEZE);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                if (!HasCondition(conditions, CONDITION_ICE)) {
                    break;
                }
                condition = CONDITION_FREEZE;
                continue;
            case CONDITION_DOZE:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                AccumulateCollapseOrPetrification(blocked, conditions);
                blocked |= HasCondition(conditions, CONDITION_STUN);
                blocked |= HasCondition(conditions, CONDITION_SLEEP);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                if (!HasCondition(conditions, CONDITION_DOZE)) {
                    break;
                }
                condition = CONDITION_SLEEP;
                continue;
            case CONDITION_TIPSY:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                AccumulateCollapseOrPetrification(blocked, conditions);
                blocked |= HasCondition(conditions, CONDITION_DRUNK);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                if (!HasCondition(conditions, CONDITION_TIPSY)) {
                    break;
                }
                condition = CONDITION_DRUNK;
                continue;
            case CONDITION_ASH:
                if (HasCondition(conditions, condition)) {
                    return CONDITION_ADD_ALREADY_HELD;
                }
                for (i = 0; i < CONDITION_COUNT; i++) {
                    ClearCondition(conditions, i);
                }
                break;
            case CONDITION_DEAD:
            case CONDITION_DYING:
                if (HasCondition(conditions, condition)) {
                    return CONDITION_ADD_ALREADY_HELD;
                }
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                for (i = 0; i < CONDITION_COUNT; i++) {
                    ClearCondition(conditions, i);
                }
                break;
            case CONDITION_COLLAPSE:
                if (HasCondition(conditions, condition)) {
                    return CONDITION_ADD_ALREADY_HELD;
                }
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                if (HasCondition(conditions, CONDITION_BERSERK)) {
                    return CONDITION_ADD_BLOCKED;
                }
                ClearCondition(conditions, CONDITION_STUN);
                ClearCondition(conditions, CONDITION_SLEEP);
                ClearCondition(conditions, CONDITION_CONFUSION);
                ClearCondition(conditions, CONDITION_SHOCK);
                ClearCondition(conditions, CONDITION_DOZE);
                ClearCondition(conditions, CONDITION_HIGH);
                ClearCondition(conditions, CONDITION_HAPPY);
                ClearCondition(conditions, CONDITION_TIPSY);
                ClearCondition(conditions, CONDITION_DRUNK);
                break;
            case CONDITION_STONE:
            case CONDITION_CURSE:
            case CONDITION_MAGIC_SEAL:
                if (HasCondition(conditions, condition)) {
                    return CONDITION_ADD_ALREADY_HELD;
                }
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                break;
            case CONDITION_PARALYSIS:
            case CONDITION_BIND:
            case CONDITION_CHARM:
            case CONDITION_DANCE:
            case CONDITION_SHOCK:
            case CONDITION_HAPPY:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                AccumulateCollapseOrPetrification(blocked, conditions);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                break;
            case CONDITION_BERSERK:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                AccumulateCollapseOrPetrification(blocked, conditions);
                blocked |= HasCondition(conditions, CONDITION_PARALYSIS);
                blocked |= HasCondition(conditions, CONDITION_POSSESSION);
                blocked |= HasCondition(conditions, CONDITION_ZOMBIE);
                blocked |= HasCondition(conditions, CONDITION_STUN);
                blocked |= HasCondition(conditions, CONDITION_SLEEP);
                blocked |= HasCondition(conditions, CONDITION_DOZE);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                break;
            case CONDITION_DRUNK:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                AccumulateCollapseOrPetrification(blocked, conditions);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                ClearCondition(conditions, CONDITION_TIPSY);
                break;
            case CONDITION_SEVERE_POISON:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                AccumulateCollapseOrPetrification(blocked, conditions);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                ClearCondition(conditions, CONDITION_POISON);
                break;
            case CONDITION_VAMPIRE:
            case CONDITION_INJURY:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                break;
            case CONDITION_FREEZE:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                blocked |= HasCondition(conditions, CONDITION_STONE);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                if (HasCondition(conditions, CONDITION_BURN)) {
                    ClearCondition(conditions, CONDITION_BURN);
                    return CONDITION_ADD_CANCELLED_OPPOSITE;
                }
                ClearCondition(conditions, CONDITION_ICE);
                break;
            case CONDITION_POSSESSION:
            case CONDITION_ZOMBIE:
            case CONDITION_SUFFOCATION:
            case CONDITION_SLIME:
                if (HasCondition(conditions, condition)) {
                    return CONDITION_ADD_ALREADY_HELD;
                }
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                if (HasCondition(conditions, CONDITION_STONE)) {
                    return CONDITION_ADD_BLOCKED;
                }
                break;
            case CONDITION_STUN:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                AccumulateCollapseOrPetrification(blocked, conditions);
                blocked |= HasCondition(conditions, CONDITION_BERSERK);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                ClearCondition(conditions, CONDITION_SLEEP);
                ClearCondition(conditions, CONDITION_DOZE);
                break;
            case CONDITION_SLEEP:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                AccumulateCollapseOrPetrification(blocked, conditions);
                blocked |= HasCondition(conditions, CONDITION_STUN);
                blocked |= HasCondition(conditions, CONDITION_BERSERK);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                ClearCondition(conditions, CONDITION_DOZE);
                break;
            case CONDITION_PANIC:
            case CONDITION_HALLUCINATION:
            case CONDITION_CONFUSION:
            case CONDITION_HIGH:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                AccumulateCollapseOrPetrification(blocked, conditions);
                blocked |= HasCondition(conditions, CONDITION_BERSERK);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                ClearCondition(conditions, CONDITION_DOZE);
                break;
            case CONDITION_BURN:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                blocked |= HasCondition(conditions, CONDITION_STONE);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                if (HasCondition(conditions, CONDITION_FREEZE)) {
                    ClearCondition(conditions, CONDITION_FREEZE);
                    return CONDITION_ADD_CANCELLED_OPPOSITE;
                }
                break;
            case CONDITION_BLIND:
                if (GetFatalCondition(conditions)) {
                    return CONDITION_ADD_BLOCKED;
                }
                blocked |= HasCondition(conditions, CONDITION_STONE);
                if (blocked) {
                    return CONDITION_ADD_BLOCKED;
                }
                break;
        }
        break;
    }
    SetBit(GetConditionBits(conditions), condition);
    SetConditionAge(conditions, condition, 0);
    return CONDITION_ADD_ADDED;
}

GZ_ENUM_RETURN(ConditionId, i16) GetFatalCondition(ConditionSet* conditions) {
    return LastConditionIn(conditions, s_fatalConditions);
}

GZ_ENUM_RETURN(ConditionId, i16) LastConditionIn(ConditionSet* conditions, const i16* list) {
    GZ_ENUM_LOCAL(ConditionId, i16) found = 0;
    i16 i;
    for (i = 0; list[i] != CONDITION_LIST_END; i++) {
        if (HasCondition(conditions, list[i])) {
            found = list[i];
        }
    }
    return found;
}

void ClearConditionList(ConditionSet* conditions, const i16* list) {
    i16 i;
    for (i = 0; list[i] != CONDITION_LIST_END; i++) {
        ClearCondition(conditions, list[i]);
    }
}

GZ_ENUM_RETURN(ConditionId, i16) GetPickBlockingCondition(ConditionSet* conditions) {
    return LastConditionIn(conditions, s_pickBlockingConditions);
}

b16 IsFieldConditionRestricted(GZ_ENUM_PARAM(ConditionId, i16) condition) {
    i16 i;
    for (i = 0; s_fieldRestrictedConditions[i] != CONDITION_LIST_END; i++) {
        if (s_fieldRestrictedConditions[i] == condition) {
            return true;
        }
    }
    return false;
}

GZ_ENUM_RETURN(ConditionId, i16) GetDisablingCondition(ConditionSet* conditions) {
    return LastConditionIn(conditions, s_disablingConditions);
}

void ClearBattleConditions(ConditionSet* conditions) {
    ClearConditionList(conditions, s_battleConditions);
}

void ClearLeaveConditions(ConditionSet* conditions) {
    ClearConditionList(conditions, s_leaveConditions);
}

void ClearAllConditions(ConditionSet* conditions) {
    ClearConditionList(conditions, s_allConditions);
}

i16 AgeConditions(ConditionSet* conditions, i16 amount) {
    i16 aged = 0;
    GZ_ENUM_LOCAL(ConditionId, i16) i;
    if (!amount) {
        return 0;
    }
    for (i = 0; i < CONDITION_COUNT; i++) {
        aged |= AgeCondition(amount, conditions, i);
    }
    return aged;
}

b16 AgeCondition(i16 amount, ConditionSet* conditions, GZ_ENUM_PARAM(ConditionId, i16) condition) {
    if (!HasCondition(conditions, condition)) {
        return false;
    }
    if (s_recoveryChance[condition] == 0) {
        return false;
    }
    SetConditionAge(
        conditions,
        condition,
        ClampUShort(GetConditionAge(conditions, condition) + amount, 0, 0xff)
    );
    return true;
}

i16 RecoverConditions(CharacterCore* character) {
    i16 recovered = 0;
    i16 i;
    for (i = 0; i < CONDITION_COUNT; i++) {
        recovered |= RecoverCondition(character, i);
    }
    return recovered;
}

b16 RecoverCondition(CharacterCore* character, GZ_ENUM_PARAM(ConditionId, i16) condition) {
    i16 chance;
    if (!HasCondition(GetCharacterConditions(character), condition)) {
        return false;
    }
    if (s_recoveryChance[condition] == 0) {
        return false;
    }
    chance = (GetConditionAge(GetCharacterConditions(character), condition) >> 3)
             + s_recoveryChance[condition];
    if (chance <= RandomUpTo(0xff)) {
        if (condition == CONDITION_DANCE) {
            DrainPool(GetCharacterHpPool(character), RandomUpTo(4) + 1);
        } else if (condition == CONDITION_SUFFOCATION) {
            DrainPool(GetCharacterHpPool(character), RandomUpTo(0x20) + 1);
        }
        return false;
    }
    ClearCondition(GetCharacterConditions(character), condition);
    return true;
}

GZ_ENUM_RETURN(EmptyPoolOutcome, i16) ApplyEmptyPools(CharacterCore* character) {
    switch (EmptyPoolMask(&character->pools)) {
        case POOL_MASK_NONE:
            break;
        case POOL_MASK_BOTH:
            if (!HasCondition(GetCharacterConditions(character), CONDITION_DYING)) {
                AddCondition(GetCharacterConditions(character), CONDITION_DYING);
                return EMPTY_POOL_CONDITION_ADDED;
            }
            return EMPTY_POOL_BOTH_ALREADY_DYING;
        case POOL_MASK_MP:
            if (HasCondition(GetCharacterConditions(character), CONDITION_ZOMBIE)) {
                AddCondition(GetCharacterConditions(character), CONDITION_DEAD);
                return EMPTY_POOL_CONDITION_ADDED;
            }
            break;
        case POOL_MASK_HP:
            if (!HasCondition(GetCharacterConditions(character), CONDITION_DYING)) {
                if (HasCondition(GetCharacterConditions(character), CONDITION_ZOMBIE)) {
                    break;
                }
                AddCondition(GetCharacterConditions(character), CONDITION_DYING);
                return EMPTY_POOL_HP_DYING_ADDED;
            }
            return EMPTY_POOL_HP_ALREADY_DYING;
    }
    return EMPTY_POOL_UNCHANGED;
}

GZ_ENUM_RETURN(ConditionChangeResult, i16) EscalateCondition(
    ConditionSet* conditions,
    GZ_ENUM_PARAM(ConditionId, i16) mild,
    GZ_ENUM_PARAM(ConditionId, i16) severe
) {
    if (HasCondition(conditions, severe)) {
        return CONDITION_CHANGE_NONE;
    }
    if (!HasCondition(conditions, mild)) {
        AddCondition(conditions, mild);
        return CONDITION_CHANGE_MILD;
    }
    ClearCondition(conditions, mild);
    AddCondition(conditions, severe);
    return CONDITION_CHANGE_SEVERE;
}

GZ_ENUM_RETURN(ConditionChangeResult, i16) EaseCondition(
    ConditionSet* conditions,
    GZ_ENUM_PARAM(ConditionId, i16) mild,
    GZ_ENUM_PARAM(ConditionId, i16) severe
) {
    if (HasCondition(conditions, severe)) {
        ClearCondition(conditions, severe);
        ClearCondition(conditions, mild);
        AddCondition(conditions, mild);
        return CONDITION_CHANGE_SEVERE;
    }
    if (HasCondition(conditions, mild)) {
        ClearCondition(conditions, mild);
        return CONDITION_CHANGE_MILD;
    }
    return CONDITION_CHANGE_NONE;
}

GZ_ENUM_RETURN(ConditionChangeResult, i16) EaseSleep(ConditionSet* conditions) {
    return EaseCondition(conditions, CONDITION_DOZE, CONDITION_SLEEP);
}

const char* GetFirstConditionName(ConditionSet* conditions) {
    i16 i;
    for (i = 0; i < sizeof(s_conditionNames) / sizeof(s_conditionNames[0]); i++) {
        if (TestBit(GetConditionBits(conditions), s_conditionNames[i].bit)) {
            return s_conditionNames[i].name;
        }
    }
    return s_noConditionName;
}

const char* NextConditionName(ConditionSet* conditions, i16* cursor) {
    for (; *cursor < sizeof(s_conditionNames) / sizeof(s_conditionNames[0]); (*cursor)++) {
        if (TestBit(GetConditionBits(conditions), s_conditionNames[*cursor].bit)) {
            return s_conditionNames[*cursor].name;
        }
    }
    *cursor = -1;
    return s_noConditionName;
}

#if defined(GITEN_ENGLISH)
// D150 (translation code-side item 11): GetConditionName serves the script's condition token,
// which prints a condition inside a sentence (the battle messages). There the English build
// prints the whole name; the status columns keep the short form of s_conditionNames. The
// table pairs each short program string with its whole form (build/text/gen/whole_texts.inc,
// written by tools/text/giten_code_en.py; English text is never committed, D132).
static const char* const s_wholeTexts[][2] = {
#include "whole_texts.inc"
    {NULL, NULL},
};

static const char* WholeText(const char* text) {
    i16 i; // declared here: the Windows build's MSVC 5 compiles C89 (no for-loop declarations)
    for (i = 0; s_wholeTexts[i][0] != NULL; i++) {
        if (strcmp(text, s_wholeTexts[i][0]) == 0) {
            return s_wholeTexts[i][1];
        }
    }
    return text;
}
#endif

const char* GetConditionName(GZ_ENUM_PARAM(ConditionId, i16) bit) {
    i16 i;
    for (i = 0; i < sizeof(s_conditionNames) / sizeof(s_conditionNames[0]); i++) {
        if (s_conditionNames[i].bit == bit) {
#if defined(GITEN_ENGLISH)
            return WholeText(s_conditionNames[i].name);
#else
            return s_conditionNames[i].name;
#endif
        }
    }
    return s_noConditionName;
}

i16 GetFirstConditionIndex(CharacterCore* character) {
    i16 i;
    for (i = 0; i < sizeof(s_conditionNames) / sizeof(s_conditionNames[0]); i++) {
        if (TestBit(GetConditionBits(GetCharacterConditions(character)), s_conditionNames[i].bit)) {
            return i;
        }
    }
    return -1;
}

Character* FreeCharacterRecord(Character* character) {
    if (character && !IsHumanCharacter(GetCharacterCore(character))) {
        FreeWordList(GetCharacterSkills(GetCharacterCore(character)));
        FreeBlock(character);
    }
    return NULL;
}

i16 FindRosterSlotIn(i16 id, i16 inParty) {
    i16 slot = FindRosterSlotById(id);
    if (inParty && FindPartySlot(slot) == PARTY_POSITION_NONE) {
        return ROSTER_SLOT_NONE;
    }
    return slot;
}

CharacterCore* GetRosterCharacterById(i16 id, i16 inParty) {
    return GetRosterCharacter(FindRosterSlotIn(id, inParty));
}

i16 FindEmptySlot(b16 inParty) {
    if (inParty) {
        return FindPartySlot(-1);
    }
    return FindRosterSlotById(-1);
}

i32 GetRankScore(CharacterCore* character) {
    return character->level * 10;
}

i16 CountRosterEntries(i16 all) {
    i16 count = 0;
    i16 i;
    for (i = 0; i < ROSTER_SIZE; i++) {
        if (RosterMemberAt(i) != NULL
            && (all || !IsHumanCharacter(GetCharacterCore(RosterMemberAt(i))))) {
            count++;
        }
    }
    return count;
}

#if defined(GITEN_ENGLISH)
// D148 (translation code-side item 9): whole English names that the 17-byte name field cannot
// hold, by the short form the field holds (build/text/gen/full_names.inc, written by
// tools/text/giten_names.py; English text is never committed, D132). Shown wherever a name
// goes through FormatFullName; records and saves keep the short form.
static const char* const s_wholeNames[][2] = {
#include "full_names.inc"
    {NULL, NULL},
};
#endif

char* FormatFullName(char* buf, CharacterCore* character) {
    strcpy(buf, character->namePrefix);
#if defined(GITEN_ENGLISH)
    if (buf[0] == '\0') {
        i16 i; // C89 for the Windows build's MSVC 5, as in WholeText
        for (i = 0; s_wholeNames[i][0] != NULL; i++) {
            if (strcmp(character->name, s_wholeNames[i][0]) == 0) {
                return strcpy(buf, s_wholeNames[i][1]);
            }
        }
    }
    // D143 (translation code-side item 4): Japanese family and given names run together; half-
    // width (English) ones need a space between them. Full-width names never match the test.
    if (buf[0] != '\0' && isalnum((u8)buf[strlen(buf) - 1]) && isalnum((u8)character->name[0])) {
        strcat(buf, " ");
    }
#endif
    strcat(buf, character->name);
    return buf;
}

i16 TickActionWait(ActionWait* wait, i16 speed) {
    u16 amount;
    if (!IsActionWaitPending(wait)) {
        return 0;
    }
    amount = RandomAverage(1, speed, 0) * 2 + 5;
    if (wait->remaining < amount) {
        wait->remaining = 0;
    } else {
        wait->remaining -= amount;
    }
    return IsActionWaitPending(wait);
}

i16 TickPartyActionWaits(void) {
    i16 count = 0;
    i16 index;
    CharacterCore* actor;
    for (index = 0; index < PARTY_SIZE; index++) {
        if (GetPartySlot(index) >= 0) {
            actor = GetCharacterCore(GetPartyEntry(index));
            if (actor) {
                if (!TickActionWait(GetCharacterActionWait(actor), actor->actionSpeed)) {
                    CheckPickTarget(index);
                }
                count++;
            }
        }
    }
    return count;
}

GZ_ENUM_RETURN(MemberPickState, i16) GetPickState(CharacterCore* character) {
    if (GetPickBlockingCondition(GetCharacterConditions(character))) {
        return MEMBER_PICK_CONDITION_BLOCKED;
    }
    return IsActionWaitPending(GetCharacterActionWait(character)) ? MEMBER_PICK_ACTION_PENDING
                                                                  : MEMBER_PICK_READY;
}

i16 FindReadyMember(i16 needMark) {
    i16 i;
    CharacterCore* character;
    for (i = 0; i < PARTY_SIZE; i++) {
        character = GetPartyCharacter(i);
        if (character && !GetPickState(character)) {
            if (!needMark || IsActionWaitMarked(GetCharacterActionWait(character))) {
                return i;
            }
        }
    }
    return PARTY_POSITION_NONE;
}

PartyMemberList* ListPickableMembers(PartyMemberList* list, i16 max, i16 idleOnly) {
    i16 i;
    CharacterCore* character;
    if (!list) {
        list = AllocCleared(1, max * sizeof(list->ids[0]) + offsetof(PartyMemberList, ids));
    }
    list->count = 0;
    for (i = 0; i < PARTY_SIZE; i++) {
        if (list->count >= max) {
            break;
        }
        character = GetPartyCharacter(i);
        if (character && !GetPickBlockingCondition(GetCharacterConditions(character))) {
            if (!idleOnly
                || (!IsActionWaitPending(GetCharacterActionWait(character))
                    && !IsActionWaitMarked(GetCharacterActionWait(character)))) {
                list->ids[list->count++] = character->id;
            }
        }
    }
    return list;
}

i16 FindMemberByPoolState(i16 start, i16 mode, GZ_ENUM_PARAM(PoolStateKind, i16) state, u8 pools) {
    i16 slot;
    CharacterCore* character;
    GZ_ENUM_LOCAL(PoolStateKind, i16) pool;
    for (slot = start; slot < ROSTER_SIZE; slot++) {
        character = GetCharacterCore(RosterMemberAt(slot));
        if (character && FilterPartyMember(slot, mode) != ROSTER_SLOT_NONE) {
            if (pools & POOL_MASK_HP) {
                pool = PoolState(GetCharacterHpPool(character));
                if (pool == state) {
                    return slot;
                }
                if (state == POOL_STATE_PARTIAL && pool == POOL_STATE_EMPTY) {
                    return slot;
                }
            }
            if (pools & POOL_MASK_MP) {
                pool = PoolState(GetCharacterMpPool(character));
                if (pool == state) {
                    return slot;
                }
                if (state == POOL_STATE_PARTIAL && pool == POOL_STATE_EMPTY) {
                    return slot;
                }
            }
        }
    }
    return ROSTER_SLOT_NONE;
}

i16 FilterPartyMember(i16 slot, GZ_ENUM_PARAM(RosterMemberFilter, i16) mode) {
    i16 index = FindPartySlot(slot);
    if (index != PARTY_POSITION_NONE && (mode & ROSTER_FILTER_PARTY)) {
        return slot;
    }
    if (index == PARTY_POSITION_NONE && (mode & ROSTER_FILTER_RESERVE)) {
        return slot;
    }
    return ROSTER_SLOT_NONE;
}

i16 AddToRoster(Character* character) {
    i16 slot;
    if (!IsHumanCharacter(GetCharacterCore(character)) && CountRosterEntries(false) >= 26) {
        return ROSTER_SLOT_NONE;
    }
    slot = FindEmptySlot(false);
    if (slot != -1) {
        SetRosterEntry(slot, character);
        if (IsHumanCharacter(GetCharacterCore(character))) {
            StripZeroWords(GetCharacterSkills(GetCharacterCore(character)));
            AddToParty(slot);
            RaiseExperienceToLevel(GetCharacterCore(character));
            return slot;
        }
        KeepFirstSixWords(GetCharacterSkills(GetCharacterCore(character)));
        RaiseExperienceToLevel(GetCharacterCore(character));
    }
    return slot;
}

i16 RemoveFromRoster(i16 slot) {
    i16 index;
    Character* character = GetRosterEntry(slot);
    if (!character) {
        return ROSTER_SLOT_NONE;
    }
    index = FindPartySlot(slot);
    SetPartySlot(index, PARTY_SLOT_EMPTY);
    if (!IsHumanCharacter(GetCharacterCore(character))) {
        FreeWordList(GetCharacterSkills(GetCharacterCore(character)));
        FreeBlock(character);
    }
    SetRosterEntry(slot, NULL);
    return slot;
}

i16 AddToParty(i16 slot) {
    i16 index = FindEmptySlot(true);
    if (index == -1) {
        i16 id = GetRosterId(slot);
        if (id >= 0 && id < HUMAN_ID_LIMIT) {
            for (index = 0; index < PARTY_SIZE; index++) {
                if (GetPartyRosterId(index) >= HUMAN_ID_LIMIT) {
                    break;
                }
            }
            if (index == PARTY_SIZE) {
                index = -1;
            }
        } else {
            index = -1;
        }
    }
    return ExchangePartySlot(index, slot);
}

i16 ExchangePartySlot(i16 index, i16 slot) {
    i16 prev = GetPartySlot(index);
    SetPartySlot(index, slot);
    return prev;
}

void ClearPartyPosition(i16 index) {
    SetPartySlot(index, PARTY_SLOT_EMPTY);
}

void RemoveFromParty(i16 slot) {
    ClearPartyPosition(FindPartySlot(slot));
}

i16 CountPartyMembers(i16 skipDisabled) {
    i16 count = 0;
    i16 i;
    CharacterCore* character;
    for (i = 0; i < PARTY_SIZE; i++) {
        character = GetPartyCharacter(i);
        if (character) {
            if (!skipDisabled || !GetDisablingCondition(GetCharacterConditions(character))) {
                count++;
            }
        }
    }
    return count;
}

i16 TickPartyConditions(void) {
    i16 recovered = 0;
    i16 i;
    CharacterCore* character;
    for (i = 0; i < PARTY_SIZE; i++) {
        character = GetPartyCharacter(i);
        if (character) {
            AgeConditions(GetCharacterConditions(character), 1);
            recovered |= RecoverConditions(character);
        }
    }
    return recovered;
}

static __inline i32 PoolPercentAmount(const CurMax* pool, i16 percent) {
    i32 amount = pool->max * percent / 100;
    amount = max(1, amount);
    return amount;
}

i16 DamageParty(i16 percent, b16 skipNewton) {
    i16 hit = 0;
    i16 i;
    i32 amount;
    CharacterCore* character;
    for (i = 0; i < PARTY_SIZE; i++) {
        character = GetPartyCharacter(i);
        if (character && !GetFatalCondition(GetCharacterConditions(character))) {
            if (skipNewton && character->id == HUMAN_NEWTON) {
                continue;
            }
            if (percent < 0) {
                ChangePool(GetCharacterHpPool(character), percent);
            } else {
                amount = PoolPercentAmount(GetCharacterHpPool(character), percent);
                ChangePool(GetCharacterHpPool(character), -amount);
            }
            ApplyEmptyPools(character);
            hit++;
        }
    }
    return hit;
}

i16 HealParty(i16 percent) {
    i16 healed = 0;
    i16 i;
    i32 amount;
    CharacterCore* character;
    for (i = 0; i < PARTY_SIZE; i++) {
        character = GetPartyCharacter(i);
        if (character && !GetFatalCondition(GetCharacterConditions(character))) {
            if (percent < 0) {
                ChangePool(GetCharacterHpPool(character), -percent);
            } else {
                amount = PoolPercentAmount(GetCharacterHpPool(character), percent);
                ChangePool(GetCharacterHpPool(character), amount);
            }
            ApplyEmptyPools(character);
            healed++;
        }
    }
    return healed;
}

void ResetRosterBattleState(void) {
    i16 slot;
    CharacterCore* character;
    for (slot = 0; slot < ROSTER_SIZE; slot++) {
        character = GetRosterCharacter(slot);
        if (character) {
            ClearBattleConditions(GetCharacterConditions(character));
            ResetBattleTally(character);
            ClearActionWait(GetCharacterActionWait(character));
        }
    }
}

void ClearRosterConditions(void) {
    i16 slot;
    CharacterCore* character;
    for (slot = 0; slot < ROSTER_SIZE; slot++) {
        character = GetRosterCharacter(slot);
        if (character) {
            ClearAllConditions(GetCharacterConditions(character));
            RecalcCharacterStats(character);
        }
    }
}

Character* CopyCharacter(Character* src, Character* dst) {
    if (!src) {
        return dst;
    }
    if (!dst) {
        dst = AllocCleared(1, sizeof(Character));
    } else {
        FreeWordList(GetCharacterSkills(GetCharacterCore(dst)));
    }
    *dst = *src;
    InitEmptyWordList(&dst->core.skills);
    CopySkillList(GetCharacterCore(src), GetCharacterSkills(GetCharacterCore(dst)));
    return dst;
}

i16 CountFallenHumans(void) {
    i16 shown = GetShownPanelCharacter();
    i16 fallen = 0;
    b16 found = false;
    i16 i;
    CharacterCore* character;
    for (i = 0; i < PARTY_SIZE; i++) {
        character = GetPartyCharacter(i);
        if (character) {
            if (!GetFatalCondition(GetCharacterConditions(character))) {
                if (character->id == shown) {
                    found = true;
                }
            } else if (IsHumanCharacter(character)) {
                fallen++;
            }
        }
    }
    if (shown != -1 && !found) {
        HideScreenLayer(SCREEN_LAYER_PANEL);
    }
    return fallen;
}

i16 IsPartyMemberFallen(i16 index) {
    CharacterCore* character = GetPartyCharacter(index);
    if (!character) {
        return -1;
    }
    return GetFatalCondition(GetCharacterConditions(character)) != 0;
}

i16 ProcessPartyCasualties(void) {
    i16 count = 0;
    i16 i;
    CharacterCore* character;
    for (i = 0; i < PARTY_SIZE; i++) {
        character = GetPartyCharacter(i);
        if (!character) {
            continue;
        }
        if (GetFatalCondition(GetCharacterConditions(character))) {
            if (IsHumanCharacter(character) || IsGuestIndex(i) >= 0) {
                continue;
            }
            CheckPickTarget(i);
            SetPartySlot(i, PARTY_SLOT_EMPTY);
        } else {
            if (!ApplyEmptyPools(character) || IsGuestIndex(i) >= 0) {
                continue;
            }
            CheckPickTarget(i);
            if (!IsHumanCharacter(character)) {
                SetPartySlot(i, PARTY_SLOT_EMPTY);
            }
        }
        count++;
    }
    return count;
}

i16 TickPartySteps(void) {
    i16 changed = 0;
    i16 index;
    CharacterCore* character;
    for (index = 0; index < PARTY_SIZE; index++) {
        character = GetPartyCharacter(index);
        if (character) {
            ApplyEquipmentRegen(character);
            ApplyEquipmentEffects(character, EQUIP_EFFECT_STEP_TICK);
            if (character->id != HUMAN_NEWTON) {
                if (HasCondition(GetCharacterConditions(character), CONDITION_SEVERE_POISON)
                    && !IsConditionResisted(character, CONDITION_SEVERE_POISON)) {
                    changed |= 1;
                    DrainPool(GetCharacterHpPool(character), 4);
                }
                if (HasCondition(GetCharacterConditions(character), CONDITION_POISON)
                    && !IsConditionResisted(character, CONDITION_POISON)) {
                    changed |= 1;
                    DrainPool(GetCharacterHpPool(character), 1);
                }
            }
        }
    }
    RedrawPartyStatus();
    return changed;
}

CharacterCore* AsCharacter(Character* character) {
    return GetCharacterCore(character);
}

Character* GetRosterLeader(void) {
    return RosterMemberAt(ROSTER_LEADER);
}

Character* GetRosterEntry(i16 slot) {
    if (slot >= 0 && slot < ROSTER_SIZE) {
        return RosterMemberAt(slot);
    }
    return NULL;
}

CharacterCore* GetRosterCharacter(i16 slot) {
    return AsCharacter(GetRosterEntry(slot));
}

i16 FindPartySlot(i16 slot) {
    i16 i;
    for (i = 0; i < PARTY_SIZE; i++) {
        if (PartySlotAt(i) == slot) {
            return i;
        }
    }
    return PARTY_POSITION_NONE;
}

i16 GetRosterId(i16 slot) {
    CharacterCore* character = GetRosterCharacter(slot);
    if (character == NULL) {
        return CHARACTER_ID_NONE;
    }
    return character->id;
}

Character* SetRosterEntry(i16 slot, Character* character) {
    Character* prev = GetRosterEntry(slot);
    g_party.roster[slot] = character;
    return prev;
}

i16 GetPartySlot(i16 index) {
    if (index >= 0 && index < PARTY_SIZE) {
        return PartySlotAt(index);
    }
    return -1;
}

Character* GetPartyEntry(i16 index) {
    return GetRosterEntry(GetPartySlot(index));
}

CharacterCore* GetPartyCharacter(i16 index) {
    return AsCharacter(GetPartyEntry(index));
}

void SetPartySlot(i16 index, i16 slot) {
    CharacterCore* character;
    if (index < 0 || index >= PARTY_SIZE) {
        return;
    }
    if (slot < -1 || slot >= ROSTER_SIZE) {
        return;
    }
    if (PartySlotAt(index) != PARTY_SLOT_EMPTY) {
        character = GetPartyCharacter(index);
        if (character != NULL && IsGuestIndex(index) < 0) {
            ClearLeaveConditions(GetCharacterConditions(character));
        }
    }
    g_party.slots[index] = slot;
}

i16 GetPartyRosterId(i16 index) {
    return GetRosterId(GetPartySlot(index));
}

i16 FindRosterSlotById(i16 id) {
    i16 slot;
    for (slot = 0; slot < ROSTER_SIZE; slot++) {
        if (GetRosterId(slot) == id) {
            return slot;
        }
    }
    return ROSTER_SLOT_NONE;
}

i16 RosterSlotOfId(i16 id) {
    if (id == -1) {
        return id;
    }
    return FindRosterSlotById(id);
}

Character* GetCharacterById(i16 id) {
    return GetRosterEntry(RosterSlotOfId(id));
}

i16 FindPartyPositionOfId(i16 id) {
    i16 slot = RosterSlotOfId(id);
    if (slot == -1) {
        return slot;
    }
    return FindPartySlot(slot);
}

b16 SortRoster(void) {
    i16 ids[PARTY_SIZE];
    i16 i;
    i16 j;
    i16 id;
    i16 other;
    for (i = 0; i < PARTY_SIZE; i++) {
        ids[i] = GetPartyRosterId(i);
    }
    for (i = 0; i < ROSTER_SIZE; i++) {
        id = GetRosterId(i);
        while (id >= 0 && id < HUMAN_ID_LIMIT) {
            j = 0;
            while (1) {
                if (j >= i) {
                    goto next;
                }
                other = GetRosterId(j);
                if (other < 0 || other >= 32 || other > id) {
                    break;
                }
                j++;
            }
            SetRosterEntry(i, SetRosterEntry(j, GetRosterEntry(i)));
            i = j;
            id = GetRosterId(i);
        }
    next:;
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        if (ids[i] == PARTY_SLOT_EMPTY) {
            SetPartySlot(i, PARTY_SLOT_EMPTY);
        } else {
            SetPartySlot(i, FindRosterSlotById(ids[i]));
        }
    }
    return false;
}

i16 GetPartyMemberId(i16 index) {
    return GetRosterId(PartySlotAt(index));
}

void SwapPartySlots(i16 a, i16 b) {
    i16 slot;
    if (a != b) {
        slot = PartySlotAt(a);
        g_party.slots[a] = PartySlotAt(b);
        g_party.slots[b] = slot;
        if (PartySlotAt(0) == PARTY_SLOT_EMPTY && PartySlotAt(1) == PARTY_SLOT_EMPTY
            && PartySlotAt(2) == PARTY_SLOT_EMPTY) {
            g_party.slots[0] = PartySlotAt(3);
            g_party.slots[1] = PartySlotAt(4);
            g_party.slots[2] = PartySlotAt(5);
            g_party.slots[3] = PARTY_SLOT_EMPTY;
            g_party.slots[4] = PARTY_SLOT_EMPTY;
            g_party.slots[5] = PARTY_SLOT_EMPTY;
        }
    }
}

void LoadEquipTable(void) {
    FILE* fp = OpenDataFile(DATA_TABLE_EQUIPMENT_RULES, DATA_FILE_TABLE, 0);
    s_equipTable = ReadRawHandle(fp);
    CloseDataFile(fp);
}

b16 CanGroupEquip(i16 group, i16 item) {
    u8* table;
    if (item < 0) {
        return false;
    }
    table = HandleReadPtr(s_equipTable);
    return TestBit(table + group * 5, item) != false;
}

GZ_ENUM_RETURN(EquipPart, i16) EquipPartOfItem(const ItemRecord* item) {
    GZ_ENUM_LOCAL(EquipPart, i16) part;
    i16 kind = GetItemRecordKind(item);
    kind -= ITEM_KIND_WEAPON;
    switch (kind) {
        case ITEM_KIND_WEAPON - ITEM_KIND_WEAPON:
            part = EQUIP_PART_WEAPON;
            break;
        case ITEM_KIND_GUN - ITEM_KIND_WEAPON:
            part = EQUIP_PART_GUN;
            break;
        case ITEM_KIND_AMMO - ITEM_KIND_WEAPON:
            part = EQUIP_PART_AMMO;
            break;
        case ITEM_KIND_HEAD_ARMOR - ITEM_KIND_WEAPON:
            part = EQUIP_PART_HEAD;
            break;
        case ITEM_KIND_FULL_BODY_ARMOR - ITEM_KIND_WEAPON:
        case ITEM_KIND_BODY_ARMOR - ITEM_KIND_WEAPON:
            part = EQUIP_PART_BODY;
            break;
        case ITEM_KIND_ARM_ARMOR - ITEM_KIND_WEAPON:
            part = EQUIP_PART_ARMS;
            break;
        case ITEM_KIND_LEG_ARMOR - ITEM_KIND_WEAPON:
            part = EQUIP_PART_LEGS;
            break;
        case ITEM_KIND_ACCESSORY - ITEM_KIND_WEAPON:
            part = EQUIP_PART_ACCESSORY;
            break;
    }
    return part;
}

ItemSlot GetEquipSlot(const CharacterCore* character, GZ_ENUM_PARAM(EquipPart, i16) part) {
    ItemSlot none = {ITEM_ID_EMPTY, GEM_ITEM_INDEX_NONE, 0};
    if (character != NULL) {
        switch (part) {
            case EQUIP_PART_WEAPON:
                return GetCharacterEquipment(character)[EQUIP_SLOT_WEAPON];
            case EQUIP_PART_GUN:
                return GetCharacterEquipment(character)[EQUIP_SLOT_GUN];
            case EQUIP_PART_AMMO:
                return GetCharacterEquipment(character)[EQUIP_SLOT_AMMO];
            case EQUIP_PART_HEAD:
                return GetCharacterEquipment(character)[EQUIP_SLOT_HEAD];
            case EQUIP_PART_BODY:
                return GetCharacterEquipment(character)[EQUIP_SLOT_BODY];
            case EQUIP_PART_ARMS:
                return GetCharacterEquipment(character)[EQUIP_SLOT_ARMS];
            case EQUIP_PART_LEGS:
                return GetCharacterEquipment(character)[EQUIP_SLOT_LEGS];
            case EQUIP_PART_ACCESSORY:
                return GetCharacterEquipment(character)[EQUIP_SLOT_ACCESSORY];
        }
    }
    return none;
}

ItemSlot GetRosterEquipSlot(i16 slot, GZ_ENUM_PARAM(EquipPart, i16) part) {
    return GetEquipSlot(GetRosterCharacter(slot), part);
}

i16 GetEquipItem(const CharacterCore* character, GZ_ENUM_PARAM(EquipPart, i16) part) {
    return GetEquipSlot(character, part).item;
}

GZ_ENUM_RETURN(EquipPart, i16) SetEquipSlot(i16 slot, GZ_ENUM_PARAM(EquipPart, i16) part, ItemSlot item, i16 check) {
    CharacterCore* character = GetRosterCharacter(slot);
    if (!character) {
        return EQUIP_PART_NONE;
    }
    switch (part) {
        case EQUIP_PART_WEAPON:
            GetCharacterEquipment(character)[EQUIP_SLOT_WEAPON] = item;
            break;
        case EQUIP_PART_GUN:
            GetCharacterEquipment(character)[EQUIP_SLOT_GUN] = item;
            if (check
                && CanEquipItem(character, GetCharacterEquipment(character)[EQUIP_SLOT_AMMO].item)
                       < 1) {
                UnequipPart(slot, EQUIP_PART_AMMO);
            }
            break;
        case EQUIP_PART_AMMO:
            GetCharacterEquipment(character)[EQUIP_SLOT_AMMO] = item;
            break;
        case EQUIP_PART_HEAD:
            GetCharacterEquipment(character)[EQUIP_SLOT_HEAD] = item;
            break;
        case EQUIP_PART_BODY:
            GetCharacterEquipment(character)[EQUIP_SLOT_BODY] = item;
            break;
        case EQUIP_PART_ARMS:
            GetCharacterEquipment(character)[EQUIP_SLOT_ARMS] = item;
            break;
        case EQUIP_PART_LEGS:
            GetCharacterEquipment(character)[EQUIP_SLOT_LEGS] = item;
            break;
        case EQUIP_PART_ACCESSORY:
            GetCharacterEquipment(character)[EQUIP_SLOT_ACCESSORY] = item;
            break;
        default:
            part = EQUIP_PART_NONE;
    }
    return part;
}

void UnequipPart(i16 slot, GZ_ENUM_PARAM(EquipPart, i16) part) {
    ItemSlot empty;
    ItemSlot item;
    ClearItemSlot(&empty);
    item = GetRosterEquipSlot(slot, part);
    SetEquipSlot(slot, part, empty, 1);
    if (item.item != ITEM_ID_EMPTY && item.item != ITEM_ID_NONE) {
        NormalizeReturnedItemSlot(&item);
        StoreBagItem(item.item, item.quantity, item.attachment);
    }
}

i16 AttachEquipItem(i16 member, GZ_ENUM_PARAM(EquipPart, i16) part, i16 index) {
    ItemSlot item = GetRosterEquipSlot(member, part);
    i16 previous = item.attachment;
    item.attachment = index;
    SetEquipSlot(member, part, item, 0);
    return previous;
}

i16 GetGunAmmoType(const CharacterCore* character) {
    if (!character) {
        return -1;
    }
    if (GetCharacterEquipment(character)[EQUIP_SLOT_GUN].item < 1) {
        return -1;
    }
    return GetItemAmmoType(GetLoadedRecord(GetCharacterEquipment(character)[EQUIP_SLOT_GUN].item));
}

GZ_ENUM_RETURN(EquipPart, i16) CanEquipItem(const CharacterCore* character, i16 item) {
    const ItemRecord* record;
    i16 part;
    if (item < 1) {
        return EQUIP_PART_NONE;
    }
    record = GetLoadedRecord(item);
    part = EquipPartOfItem(record);
    if (part < 0) {
        return EQUIP_PART_NONE;
    }
    if (GetItemRecordKind(record) != ITEM_KIND_AMMO) {
        if (!CanGroupEquip(character->equipGroup, GetItemEquipCode(record))) {
            return EQUIP_PART_NONE;
        }
    } else {
        i16 ammo = GetItemAmmoType(record);
        if (GetGunAmmoType(character) != ammo) {
            return EQUIP_PART_NONE;
        }
    }
    return part;
}

ItemSlot SwapEquipSlot(i16 slot, ItemSlot item, i16* result) {
    GZ_ENUM_LOCAL(EquipPart, i16) part = EquipPartOfItem(GetLoadedRecord(item.item));
    ItemSlot old = GetRosterEquipSlot(slot, part);
    *result = SetEquipSlot(slot, part, item, 1);
    return old;
}

ItemSlot EquipItem(i16 slot, ItemSlot item, i16 count, i16 index) {
    i16 result;
    ItemSlot old = SwapEquipSlot(slot, item, &result);
    if (result != EQUIP_PART_NONE) {
        CharacterCore* character = GetRosterCharacter(slot);
        if (item.item != ITEM_ID_EMPTY) {
            GZ_ENUM_LOCAL(ItemKind, i16) kind = GetItemKind(item.item);
            if (kind != ITEM_KIND_AMMO) {
                TakeBagItemsAt(index, item.item, item.quantity);
                if (kind == ITEM_KIND_FULL_BODY_ARMOR) {
                    UnequipPart(slot, EQUIP_PART_HEAD);
                    UnequipPart(slot, EQUIP_PART_ARMS);
                    UnequipPart(slot, EQUIP_PART_LEGS);
                }
            } else {
                TakeBagItems(item.item, item.quantity);
                if (character && s_itemCountSlots[ITEM_KIND_AMMO - ITEM_KIND_WEAPON] >= 0) {
                    i16 at = s_itemCountSlots[ITEM_KIND_AMMO - ITEM_KIND_WEAPON];
                    character->ammoCounts[at] = (u8)count;
                }
            }
        }
        if (old.item != ITEM_ID_EMPTY) {
            NormalizeReturnedItemSlot(&old);
            StoreBagItem(old.item, old.quantity, old.attachment);
        }
        CompactBag();
    }
    return old;
}

void NormalizeEquipSlots(CharacterCore* character) {
    NormalizeItemSlot(&GetCharacterEquipment(character)[EQUIP_SLOT_HEAD]);
    NormalizeItemSlot(&GetCharacterEquipment(character)[EQUIP_SLOT_BODY]);
    NormalizeItemSlot(&GetCharacterEquipment(character)[EQUIP_SLOT_ARMS]);
    NormalizeItemSlot(&GetCharacterEquipment(character)[EQUIP_SLOT_LEGS]);
    NormalizeItemSlot(&GetCharacterEquipment(character)[EQUIP_SLOT_ACCESSORY]);
    NormalizeItemSlot(&GetCharacterEquipment(character)[EQUIP_SLOT_WEAPON]);
    NormalizeItemSlot(&GetCharacterEquipment(character)[EQUIP_SLOT_GUN]);
    NormalizeItemSlot(&GetCharacterEquipment(character)[EQUIP_SLOT_AMMO]);
}

void NormalizeItemSlot(ItemSlot* slot) {
    if (slot->item < 1) {
        ClearItemSlot(slot);
        return;
    }
    if (GetItemKind(slot->item) != ITEM_KIND_AMMO) {
        slot->quantity = 1;
    }
}

i32 AddMacca(CharacterCore* character, i32 amount) {
    if (!character) {
        return 0;
    }
    return character->macca = AddClampInt(character->macca, amount, 0, 9999999);
}

i32 AddMagnetite(CharacterCore* character, i32 amount) {
    if (!character) {
        return 0;
    }
    return character->magnetite = AddClampInt(character->magnetite, amount, 0, 9999999);
}

i16 CompareMacca(i16 who, i32 amount) {
    i32 macca = ResolveScriptObject(who)->macca;
    if (macca < amount) {
        return -1;
    }
    return macca != amount;
}

GZ_ENUM_RETURN(StatusListColumn, i16) SetStatusColumn(GZ_ENUM_PARAM(StatusListColumn, i16) column) {
    GZ_ENUM_LOCAL(StatusListColumn, i16) prev = s_statusColumn;
    s_statusColumn = column;
    return prev;
}

i16 RunStatusListPicker(i16 close) {
    i16 result = LIST_MENU_CANCELLED;
    if (!close) {
        if (!s_statusListMenu) {
            s_statusListMenu = CreateStatusListMenu(NULL);
        }
        result = RunListMenu(s_statusListMenu);
        if (result == LIST_MENU_OPEN) {
            return LIST_MENU_OPEN;
        }
        if (result != LIST_MENU_CANCELLED) {
            result = g_selectedObjectId;
        }
    }
    s_statusListMenu = CloseListMenu(s_statusListMenu);
    return result;
}

MenuBox* CreateStatusListMenu(MenuBox* parent) {
    MenuBox* menu;
    BuildStatusSlots();
    menu = CreateMenuBox(parent, 26, 2);
    MoveMenuBox(menu, 45, 86);
    SetMenuItems(menu, 16, g_statusSlots, g_statusSlotCount, StatusListMenuHandler);
    SetTextPlaneFirstSelectableRow(menu->plane, 0, true);
    return menu;
}

void StatusListMenuHandler(MenuBox* menu, i16 index, GZ_ENUM_PARAM(MenuEvent, i16) event) {
    i16 slot = g_statusSlots[index];
    i16 result;
    switch (event) {
        case MENU_EVENT_DESTROY:
            menu->items.entries = NULL;
            menu->itemCount = 0;
            break;
        case MENU_EVENT_ADD_ROW:
            result = FormatStatusLine(slot, index);
            if (result == -1) {
                AddMenuLine(
                    menu->plane,
                    g_scratchBuffer,
                    TEXT_ATTR_FLAG1 | TEXT_ATTR(TEXT_COLOR_RED, TEXT_COLOR_BLACK, TEXT_COLOR_BLACK),
                    slot,
                    MENU_LINE_DISABLED
                );
            } else if (result >= 0) {
                AddMenuLine(
                    menu->plane,
                    g_scratchBuffer,
                    TEXT_ATTR_FLAG1 | TEXT_ATTR(TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_BLACK),
                    slot,
                    MENU_LINE_NORMAL
                );
            } else {
                AddMenuLine(
                    menu->plane,
                    g_scratchBuffer,
                    TEXT_ATTR_FLAG1 | TEXT_ATTR(TEXT_COLOR_RED, TEXT_COLOR_BLACK, TEXT_COLOR_BLACK),
                    slot,
                    MENU_LINE_DISABLED
                );
            }
            break;
    }
}

i16 FormatStatusLine(i16 slot, i16 row) {
    char text[36];
    CharacterCore* member;
    i32 cost;

    member = GetRosterCharacter(slot);
    if (member == NULL) {
        sprintf(g_scratchBuffer, " %2d", row + 1);
        return -1;
    }
    sprintf(
        g_scratchBuffer,
#if defined(GITEN_ENGLISH)
        "%c%2d %-20.20s ", // D148: whole demon names
#else
        "%c%2d %-17.17s ",
#endif
        FindPartySlot(slot) != PARTY_POSITION_NONE ? '*' : ' ',
        row + 1,
        FormatFullName(text, member)
    );
    strcat(g_scratchBuffer, FormatAlignmentLetter(1, GetAlignmentLevelA(member), text));
    strcat(g_scratchBuffer, "/");
    strcat(g_scratchBuffer, FormatAlignmentLetter(0, GetAlignmentLevelB(member), text));
    sprintf(text, " %2d ", member->level);
    strcat(g_scratchBuffer, text);
    strcat(g_scratchBuffer, FormatCurMax(member->pools.hp, text, 4));
    strcat(g_scratchBuffer, FormatCurMax(member->pools.mp, text, 3));
    strcat(g_scratchBuffer, " ");
    sprintf(text, "%-6.6s", GetFirstConditionName(GetCharacterConditions(member)));
    strcat(g_scratchBuffer, text);
    switch (s_statusColumn) {
        case STATUS_LIST_ALL:
            break;
        case STATUS_LIST_SUMMONABLE:
            cost = GetSummonMagnetiteCost(member);
            sprintf(text, " %6ld", cost);
            strcat(g_scratchBuffer, text);
            if (FindPartySlot(slot) != PARTY_POSITION_NONE) {
                return -1;
            }
            if (GetFatalCondition(GetCharacterConditions(member))) {
                return -1;
            }
            if (GetRosterCharacter(ROSTER_LEADER)->magnetite < cost) {
                return -2;
            }
            break;
        case STATUS_LIST_RESERVE_UNFLAGGED:
            if (FindPartySlot(slot) != PARTY_POSITION_NONE) {
                return -1;
            }
            if (TestCharacterFlag(member, 0x40)) {
                return -1;
            }
            break;
        case STATUS_LIST_UNFLAGGED:
            if (TestCharacterFlag(member, 0x40)) {
                return -1;
            }
            break;
        case STATUS_LIST_RESERVE:
            if (FindPartySlot(slot) != PARTY_POSITION_NONE) {
                return -1;
            }
            break;
    }
    return member->id;
}

char* FormatAlignmentLetter(i16 axis, i16 value, char* out) {
    i16 column = AlignmentClass(value) + 1;
    out[0] = s_alignmentLetters[axis][column];
    out[1] = '\0';
    return out;
}

char* FormatCurMax(CurMax value, char* buf, i16 width) {
    sprintf(buf, " %*d/%*d", width, value.cur, width, value.max);
    return buf;
}

i16 BuildStatusSlots(void) {
    i16 slot;
    CharacterCore* character;
    g_statusSlotCount = 0;
    for (slot = 0; slot < ROSTER_SIZE; slot++) {
        if (s_statusColumn != STATUS_LIST_ALL) {
            character = GetRosterCharacter(slot);
            if (character == NULL || IsHumanCharacter(character)) {
                continue;
            }
        }
        g_statusSlots[g_statusSlotCount++] = slot;
    }
    return g_statusSlotCount;
}

i16 PayStepUpkeep(void) {
    i16 died = 0;
    CharacterCore* hero = GetRosterCharacter(ROSTER_LEADER);
    i16 i;
    for (i = 0; i < PARTY_SIZE; i++) {
        CharacterCore* member = GetPartyCharacter(i);
        i16 whole;
        GZ_ENUM_LOCAL(DemonClass, i16) class;
        i16 rate;
        if (member == NULL || GetFatalCondition(GetCharacterConditions(member))) {
            continue;
        }
        if (GetDemonClass(member->id) == DEMON_CLASS_JAREI) {
            whole = AddHundredths(member, member->levelBonus);
            if (whole == 0) {
                continue;
            }
            FillPool(GetCharacterHpPool(member), whole * 2, POOL_FILL_TO_MAX);
            died += DrainUpkeep(hero, member, whole * 8, i);
        } else if (HasCondition(GetCharacterConditions(member), CONDITION_ZOMBIE)) {
            class = GetDemonClass(member->id);
            if (class == DEMON_CLASS_HITO || class == DEMON_CLASS_MAJIN) {
                rate = member->level;
            } else {
                rate = member->levelBonus;
            }
            whole = AddHundredths(member, rate);
            if (whole == 0) {
                continue;
            }
            FillPool(GetCharacterHpPool(member), whole * 2, POOL_FILL_TO_MAX);
            died += DrainUpkeep(hero, member, whole * 8, i);
        } else {
            class = GetDemonClass(member->id);
            if (class == DEMON_CLASS_HITO || class == DEMON_CLASS_MAJIN) {
                continue;
            }
            whole = AddHundredths(member, member->levelBonus);
            if (whole == 0 || HasCondition(GetCharacterConditions(member), CONDITION_ZOMBIE)) {
                continue;
            }
            died += DrainUpkeep(hero, member, whole, i);
        }
    }
    DrawMoneyCounters(1);
    return died;
}

i16 AddHundredths(CharacterCore* character, i16 amount) {
    u16 total = amount + character->hundredths;
    i16 whole = total / 100;
    character->hundredths = total % 100;
    return whole;
}

#define PayPoolCost(pool, cost)                                                                    \
    do {                                                                                           \
        u16 costWord = (cost);                                                                     \
        if ((pool)->cur >= costWord) {                                                             \
            (pool)->cur -= (cost);                                                                 \
            (cost) = 0;                                                                            \
        } else {                                                                                   \
            (cost) -= (pool)->cur;                                                                 \
            (pool)->cur = 0;                                                                       \
        }                                                                                          \
    } while (0)

b16 DrainUpkeep(CharacterCore* hero, CharacterCore* member, i16 cost, i16 position) {
    b16 died = false;
    if (hero->magnetite >= cost) {
        hero->magnetite -= cost;
        cost = 0;
    } else {
        cost -= hero->magnetite;
        hero->magnetite = 0;
    }
    if (cost < 1) {
        return false;
    }
    PayPoolCost(GetCharacterMpPool(hero), cost);
    if (cost < 1) {
        return false;
    }
    PayPoolCost(GetCharacterMpPool(member), cost);
    if (cost < 1) {
        return false;
    }
    if (member->pools.hp.cur > (u16)cost) {
        member->pools.hp.cur -= cost;
    } else {
        died = true;
        member->pools.hp.cur = 0;
        AddCondition(GetCharacterConditions(member), CONDITION_DYING);
        if (!IsHumanCharacter(member)) {
            ClearPartyPosition(position);
        }
    }
    return died;
}

GZ_ENUM_RETURN(PartyTimerOutcome, i16) TickPartyTimers(u16 minutes) {
    CharacterCore* character;
    i16 i;
    i16 count;
    if (IsEventFlagSet(EVENT_FLAG_BANK_SCENARIO_2, SCENARIO_2_HEROINE_REVIVAL_1)
        || GetGameState() == GAME_STATE_SCRIPT_SCENE) {
        return PARTY_TIMER_INACTIVE;
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        if (PartySlotAt(i) != PARTY_SLOT_EMPTY
            && (character = GetCharacterCore(RosterMemberAt(PartySlotAt(i)))) != NULL
            && character->id == HUMAN_TACHIBANA) {
            if (TestModeFlags(MODE_WORLD_MAP)) {
                s_timerMinutes += minutes;
                count = s_timerMinutes / 240;
                s_timerMinutes %= 240;
            } else {
                s_timerMinutes += minutes;
                count = s_timerMinutes / 60;
                s_timerMinutes %= 60;
            }
            if (count == 0) {
                return PARTY_TIMER_UNCHANGED;
            }
            if (GetFatalCondition(GetCharacterConditions(character))) {
                return PARTY_TIMER_UNCHANGED;
            }
            ChangePool(GetCharacterMpPool(character), -count);
            ChangePool(GetCharacterHpPool(character), -count);
            ApplyEmptyPools(character);
            RequestStatusRedraw();
            if (g_clock.moonPhase <= 14) {
                ClearCondition(GetCharacterConditions(character), CONDITION_COLLAPSE);
            } else {
                AddCondition(GetCharacterConditions(character), CONDITION_COLLAPSE);
            }
            return PARTY_TIMER_APPLIED;
        }
    }
    return PARTY_TIMER_INACTIVE;
}

i16 ApplyMoonPhase(CharacterCore* character, const GZ_ENUM_PARAM(MoonPhase, i16) moonPhase) {
    i16 changed = 0;
    if (character == NULL) {
        return 0;
    }
    if (TestCharacterFlag(character, ACTOR_FLAG_MOON_ACCURACY_EVASION_DOWN) == true) {
        changed = 1;
        ClearCharacterFlag(character, ACTOR_FLAG_MOON_ACCURACY_EVASION_DOWN);
    }
    if (TestCharacterFlag(character, ACTOR_FLAG_MOON_ACCURACY_EVASION_UP) == true) {
        changed++;
        ClearCharacterFlag(character, ACTOR_FLAG_MOON_ACCURACY_EVASION_UP);
        SetCharacterFlag(character, ACTOR_FLAG_MOON_ACCURACY_EVASION_DOWN);
    }
    if (moonPhase == MOON_PHASE_NEW) {
        if (TestCharacterFlag(character, ACTOR_FLAG_MAX_HP_DOUBLE_WEAPON_BOOST) == true) {
            changed++;
            ClearCharacterFlag(character, ACTOR_FLAG_MAX_HP_DOUBLE_WEAPON_BOOST);
        }
        if (TestCharacterFlag(character, ACTOR_FLAG_MAX_POOLS_DOUBLE_ASH_PENDING) == true) {
            changed++;
            ClearCharacterFlag(character, ACTOR_FLAG_MAX_POOLS_DOUBLE_ASH_PENDING);
            AddCondition(GetCharacterConditions(character), CONDITION_ASH);
        }
    }
    return changed;
}

i16 WriteFieldState(FILE* fp) {
    i16 failed;
    Character** slot;
    i32 i;
    i16 id;
    SortRoster();
    failed = 1 - fwrite(&g_party.field, 0x10, 1, fp);
    failed |= 1 - fwrite(&g_party.savedDirection, 2, 1, fp);
    failed |= 6 - fwrite(g_party.slots, 2, 6, fp);
    failed |= 1 - fwrite(&g_party.status, 2, 1, fp);
    slot = g_party.roster;
    for (i = 32; i != 0; i--) {
        id = -1;
        if (*slot == NULL) {
            failed |= 1 - fwrite(&id, 2, 1, fp);
        } else {
            id = (*slot)->core.id;
            failed |= 1 - fwrite(&id, 2, 1, fp);
            if (id >= 0x20) {
                failed |= WriteCharacter(fp, *slot);
            }
        }
        slot++;
    }
    return failed;
}

i16 WriteCharacter(FILE* fp, Character* character) {
    i16 failed = 1 - fwrite(character, sizeof(Character), 1, fp);
    i16 count = GetWordCount(GetCharacterSkills(GetCharacterCore(character)));
    if (count > 0) {
        failed |=
            count
            - fwrite(GetWordArray(GetCharacterSkills(GetCharacterCore(character))), 2, count, fp);
    }
    return failed;
}

i16 WriteCharacters(FILE* fp) {
    i16 count = 16;
    i16 i;
    i16 failed = 1 - fwrite(&count, 2, 1, fp);
    for (i = 0; i < CHARACTER_SLOT_COUNT; i++) {
        failed |= WriteCharacter(fp, &g_characters[i]);
    }
    return failed;
}

i16 LoadFieldState(FILE* fp) {
    i16 failed = 1 - fread(&g_party.field, 0x10, 1, fp);
    Character** slot;
    i32 i;
    i16 id;
    failed |= 1 - fread(&g_party.savedDirection, 2, 1, fp);
    failed |= 6 - fread(g_party.slots, 2, 6, fp);
    failed |= 1 - fread(&g_party.status, 2, 1, fp);
    slot = g_party.roster;
    for (i = 32; i != 0; i--) {
        *slot = FreeCharacterRecord(*slot);
        failed |= 1 - fread(&id, 2, 1, fp);
        if (id != -1) {
            if (id >= 0x20) {
                *slot = AllocCleared(1, sizeof(Character));
                failed |= LoadCharacter(fp, *slot);
            } else {
                *slot = FindCharacterById(id);
            }
        }
        slot++;
    }
    return failed;
}

static __inline void ClearLoadedNameTail(char* name, i16 size) {
    strcpy(g_scratchBuffer, name);
    memset(name, 0, size);
    strcpy(name, g_scratchBuffer);
}

i16 LoadCharacter(FILE* fp, Character* character) {
    i16 failed = 1 - fread(character, sizeof(Character), 1, fp);
    i16 count = GetWordCount(GetCharacterSkills(GetCharacterCore(character)));
    character->core.clearedOnLoad[0] = 0;
    character->core.clearedOnLoad[1] = 0;
    character->core.skills.words = NULL;
    if (count > 0) {
        character->core.skills.words = AllocCleared(count, 2);
        failed |=
            count
            - fread(GetWordArray(GetCharacterSkills(GetCharacterCore(character))), 2, count, fp);
        StripZeroWords(GetCharacterSkills(GetCharacterCore(character)));
    }
    character->core.actionSpeed = ComputeActionSpeed(GetCharacterCore(character));
    ClearLoadedNameTail(character->core.namePrefix, sizeof(character->core.namePrefix));
    ClearLoadedNameTail(character->core.name, sizeof(character->core.name));
    return failed;
}

i16 LoadCharacters(FILE* fp) {
    i16 count;
    i16 failed = 1 - fread(&count, 2, 1, fp);
    i16 i;
    for (i = 0; i < count; i++) {
        FreeWordList(GetCharacterSkills(&g_characters[i].core));
        failed |= LoadCharacter(fp, &g_characters[i]);
        NormalizeAffiliations(&g_characters[i].core);
    }
    return failed;
}
