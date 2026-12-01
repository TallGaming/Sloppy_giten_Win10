#ifndef GITEN_GAME_ITEMEFFECT_H
#define GITEN_GAME_ITEMEFFECT_H

#include <rva.h>

#include <EnumDomain.h>
#include <Game/AttackAttribute.h>
#include <Game/BattleEffect.h>
#include <Game/Character.h>
#include <Game/Condition.h>
#include <Game/InflictCode.h>
#include <Game/RestoreEffect.h>
#include <Ints.h>

extern i16 g_pendingCondition;

void UseRestoreItem(CharacterCore* user, CharacterCore* target);
void UseAttackItem(CharacterCore* user, CharacterCore* target);
void UseKind5Item(CharacterCore* user, CharacterCore* target);
void UseInertItem(CharacterCore* user, CharacterCore* target);

i16 ComputeRestoreAmount(i16 code, CharacterCore* user, u16 max);

GZ_ENUM_RETURN(RestoreResult, i16)
ApplyRestoreEffect(GZ_ENUM_PARAM(RestoreEffect, i16) kind, i16 hp, CharacterCore* target, i16 mp);

#define RestoreEffectAllowsCondition(result)                                                       \
    ((result) >= RESTORE_RESULT_EFFECT_REPORTED                                                    \
     && (result) <= (RESTORE_RESULT_NO_EFFECT_REPORTED - 1))

static __inline void ClearEffectConditions(ConditionSet* conditions, const i16* list) {
    g_effectCondition = LastConditionIn(conditions, list);
    ClearConditionList(conditions, list);
}

GZ_ENUM_RETURN(ConditionId, i16) ResolveInflictedCondition(GZ_ENUM_PARAM(InflictCode, i16) code, CharacterCore* target);

void InflictCondition(GZ_ENUM_PARAM(InflictCode, i16) code, CharacterCore* target);

i16 IsConditionResisted(CharacterCore* target, i16 code);
b16 ItemResistsCondition(i16 item, GZ_ENUM_PARAM(ConditionId, i16) condition);

b16 ResolveItemAttack(CharacterCore* user, CharacterCore* target, i16 sameSide);
i32 ComputeItemDamage(CharacterCore* attacker, CharacterCore* target, i16 hit);
b16 RollItemCondition(
    CharacterCore* attacker,
    CharacterCore* target,
    i16 resistance,
    i16 condition
);

b16 RunItemAttack(CharacterCore* user, CharacterCore* target);

void ApplyItemDamageRatio(i16 item, i16* ratios);
i16 ScaleDamageByEquipment(CharacterCore* character, i16 damage, i16 element);

b16 IsItemGuardingElement(i16 item, i16 element);
i16 CountElementGuards(CharacterCore* character, i16 element);

typedef struct PoolRegen {
    i16 hp;
    i16 mp;
} PoolRegen;

void AddItemRegen(i16 item, PoolRegen* regen);

PoolRegen ApplyEquipmentRegen(CharacterCore* character);

void RecalcDerivedStats(CharacterCore* character);

b16 IsFieldConditionRestricted(GZ_ENUM_PARAM(ConditionId, i16) condition);

#endif
