


#include "AbilitySystem/Abilities/AuraArcaneShards.h"

FString UAuraArcaneShards::GetDescription(int32 Level)
{
	const int32 ScaledDamage = Damage.GetValueAtLevel(Level);
	const float ManaCost = GetManaCost(Level);
	const float Cooldown = GetCooldown(Level);
	if (Level == 1)
	{
		return FString::Printf(TEXT(
			"<Title>晶簇崛起</>\n\n<Small>等级：</><Level>%d</>\n<Small>消耗法力：</><ManaCost>%.1f</>\n<Small>冷却时间：</><Cooldown>%.1f</>\n\n<Default>催化地底的1个奥术晶簇，使其快速生长并从地表崛起，对大范围的敌人造成伤害。命中时会击飞敌人，造成</><Damage>%d</><Default>点伤害</>\n"),
			Level,
			ManaCost,
			Cooldown,
			ScaledDamage);
	}
	else
	{
		return FString::Printf(TEXT(
			"<Title>晶簇崛起</>\n\n<Small>等级：</><Level>%d</>\n<Small>消耗法力：</><ManaCost>%.1f</>\n<Small>冷却时间：</><Cooldown>%.1f</>\n\n<Default>催化地底的%d个奥术晶簇，使其快速生长并从地表崛起，对大范围的敌人造成伤害。命中时会击飞敌人，造成</><Damage>%d</><Default>点伤害</>\n"),
			Level,
			ManaCost,
			Cooldown,
			FMath::Min(2*Level-1,MaxNumShards),
			ScaledDamage);
	}
}

FString UAuraArcaneShards::GetNextLevelDescription(int32 Level)
{
	const int32 ScaledDamage = Damage.GetValueAtLevel(Level+1);
	const float ManaCost = GetManaCost(Level+1);
	const float Cooldown = GetCooldown(Level+1);
	return FString::Printf(TEXT(
		"<Title>下一级：</>\n\n<Small>等级：</><Level>%d</>\n<Small>消耗法力：</><ManaCost>%.1f</>\n<Small>冷却时间：</><Cooldown>%.1f</>\n\n<Default>催化地底的%d个奥术晶簇，使其快速生长并从地表崛起，对大范围的敌人造成伤害。命中时会击飞敌人，造成</><Damage>%d</><Default>点伤害</>\n"),
		Level+1,
		ManaCost,
		Cooldown,
		FMath::Min(2*(Level+1)-1,MaxNumShards),
		ScaledDamage);
}
