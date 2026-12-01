#ifndef GITEN_GAME_SKILLUSE_H
#define GITEN_GAME_SKILLUSE_H

#include <rva.h>

#include <EnumDomain.h>
#include <Enums.h>
#include <Game/ActionOutcome.h>
#include <Game/Character.h>
#include <Game/GameState.h>
#include <Game/Skill.h>
#include <Game/TargetArea.h>
#include <Ints.h>

#include <string.h>

CharacterCore* GetCombatant(i16 id);
i16 CountUsableMemberSkills(CharacterCore* character, i16 checkCost);

b16 FlashHitObject(i16 object, i32 change);

MapCoord GetCombatantCoord(i16 id);

i16 ResolveCombatAction(void);

void ResolveKnockout(i16 previousHp, i16 id);

i16 RemoveCombatTarget(i16 id);
i16 AddCombatTarget(i16 id, i16 allowDuplicate);
i16 CountCombatTargets(void);

void SetActionOutcome(GZ_ENUM_PARAM(ActionOutcome, i16) outcome);
b32 CannotPaySkill(CharacterCore* character, SkillParameters* skill);
b32 IsSkillBlocked(CharacterCore* character, SkillParameters* skill);
b32 IsSkillIdBlocked(CharacterCore* character, i16 id);
void PaySkillCost(i16 who, i16 skill);

#define TARGET_LIST_END (-0x8000)

void PrepareSkillAction(void);

i16 NextTarget(void);

i16 CollectTargets(
    GZ_ENUM_PARAM(TargetArea, i16) area,
    i16 flags,
    i16 range,
    i16 target,
    i16 actor
);

i16 CollectTargetsAlongLine(
    GZ_ENUM_PARAM(TargetArea, i16) area,
    i16 flags,
    i16 range,
    i16 target,
    i16 actor
);
i16 CollectTargetsInView(
    GZ_ENUM_PARAM(TargetArea, i16) area,
    i16 flags,
    i16 range,
    i16 target,
    i16 actor
);
i16 CollectTargetsAtCell(
    GZ_ENUM_PARAM(TargetArea, i16) area,
    i16 flags,
    i16 range,
    i16 target,
    i16 actor,
    i16 x,
    i16 y
);
i16 AddRelatedCombatTargets(i16 x, i16 y, i16 flags, i16 target, i16 actor);
i16 AddObjectTargetsAtCell(i16 x, i16 y);
i16 AddPartyTargetsAtCell(i16 x, i16 y);

extern char g_emptySkillMenuLabel[];

void UseAttackSkill(CharacterCore* user, CharacterCore* target);
void UseRestoreSkill(CharacterCore* user, CharacterCore* target);
void UseBattleTallySkill(CharacterCore* user, CharacterCore* target);
typedef enum BattleStatEffectKind {
    BATTLE_STAT_EFFECT_WEAPON_GUN_POWER = 0,
    BATTLE_STAT_EFFECT_WEAPON_GUN_ACCURACY = 1,
    BATTLE_STAT_EFFECT_WEAPON_GUN_DEFENSE = 2,
    BATTLE_STAT_EFFECT_MAGIC_ATTACK = 3,
    BATTLE_STAT_EFFECT_MAGIC_DEFENSE = 4,
    BATTLE_STAT_EFFECT_MAGIC_ALL = 5
} BattleStatEffectKind;

GZ_ENUM_CONST_BEGIN(BattleStatEffectEncoding)
BATTLE_STAT_EFFECT_LOWER = 0x80,
    BATTLE_STAT_EFFECT_KIND_MASK = 0x7f GZ_ENUM_CONST_END(BattleStatEffectEncoding)

        void
        UseBattleStatSkill(CharacterCore * user, CharacterCore* target);
i16 ChangeBattleStat(i16* value, i16 amount, i16 base);

#define ChangeCharacterBattleStat(character, stat, amount)                                         \
    ChangeBattleStat(                                                                              \
        &(character)->battleStatsShown[(stat)],                                                    \
        (amount),                                                                                  \
        GetBattleStatBase(character, stat)                                                         \
    )

void UseClearBattleTallySkill(CharacterCore* user, CharacterCore* target);
void UseResetBattleStatsSkill(CharacterCore* user, CharacterCore* target);

void UseKind12Skill(CharacterCore* user, CharacterCore* target);
void UseKind13Skill(CharacterCore* user, CharacterCore* target);
void UseKind14Skill(CharacterCore* user, CharacterCore* target);
void UseFieldEffectSkill(CharacterCore* user, CharacterCore* target);
void UseInertSkill(CharacterCore* user, CharacterCore* target);

void PlayActionEffect(i16 stage);

void DropFlaggedMember(i16 id);

// clang-format off
typedef enum BattleTallyIndex {
    BATTLE_TALLY_NONE = -1,
    BATTLE_TALLY_MAGIC_SEAL = 0,
    BATTLE_TALLY_MAGIC_REFLECT = 1,
    BATTLE_TALLY_MAGIC_REFLECT_HALF = 2,
    BATTLE_TALLY_MAGIC_MP_ABSORB = 3,
    BATTLE_TALLY_INCURABLE_CURSE = 4,
    BATTLE_TALLY_TETRAKARN = 5,
    BATTLE_TALLY_PHYSICAL_REFLECT = 6,
    BATTLE_TALLY_GUN_BLOCK = 7,
    BATTLE_TALLY_FIRE_BLOCK = 8,
    BATTLE_TALLY_ICE_BLOCK = 9,
    BATTLE_TALLY_ELECTRIC_BLOCK = 10,
    BATTLE_TALLY_EXPEL_BLOCK = 11,
    BATTLE_TALLY_DARK_BLOCK = 12,
    BATTLE_TALLY_ALL_BLOCK = 13,
    BATTLE_TALLY_MAGIC_GUN_BLOCK = 14
} BattleTallyIndex;
// clang-format on

typedef enum BattleTallyReportMode {
    BATTLE_TALLY_TEST_REMEMBERED = -1,
    BATTLE_TALLY_TEST_INDEX = 0,
    BATTLE_TALLY_REMEMBER = 1
} BattleTallyReportMode;

i16 ReportBattleTally(
    CharacterCore* combatant,
    GZ_ENUM_PARAM(BattleTallyIndex, i16) index,
    GZ_ENUM_PARAM(BattleTallyReportMode, i16) mode
);

void ClearBattleTally(CharacterCore* combatant);

static __inline void ClearAllBattleTallies(CharacterCore* combatant) {
    i16 index;
    for (index = 0; index < sizeof(combatant->battleTally); index++) {
        SetCharacterBattleTally(combatant, index, 0);
    }
}

#define ResetBattleTally(combatant)                                                                \
    do {                                                                                           \
        ClearBattleTally(combatant);                                                               \
        (combatant)->shield = 0;                                                                   \
    } while (0)

void ShowKnockoutMessage(void);

typedef enum BattleActionPhase {
    BATTLE_ACTION_PHASE_COLLECT_TARGETS = 0,
    BATTLE_ACTION_PHASE_PROMPT = 1,
    BATTLE_ACTION_PHASE_RESOLVE = 2,
    BATTLE_ACTION_PHASE_APPLY_EFFECT = 3,
    BATTLE_ACTION_PHASE_APPLY_CONDITIONS = 4,
    BATTLE_ACTION_PHASE_SHOW_KNOCKOUTS = 5,
    BATTLE_ACTION_PHASE_REPORT = 6,
    BATTLE_ACTION_PHASE_NEXT_TARGET = 7,
    BATTLE_ACTION_PHASE_END = 8
} BattleActionPhase;

b16 RunBattleAction(void);

#endif
