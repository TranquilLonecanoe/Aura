


#include "AbilitySystem/Abilities/AuraElectrocute.h"

#include "AbilitySystem/AuraAbilitySystemLibrary.h"

FString UAuraElectrocute::GetDescription(int32 Level)
{
	const int32 ScaledDamage = Damage.GetValueAtLevel(Level);
	const float ManaCost = GetManaCost(Level);
	const float Cooldown = GetCooldown(Level);
	if (Level == 1)
	{
		return FString::Printf(TEXT(
			"<Title>闪电链</>\n\n<Small>等级：</><Level>%d</>\n<Small>消耗法力：</><ManaCost>%.1f</>\n<Small>冷却时间：</><Cooldown>%.1f</>\n\n<Default>长按持续制造一道闪电链，产生高频跳动的伤害，每跳造成</><Damage>%d</><Default>点伤害且使敌人晕眩，结束后有几率使敌人持续眩晕</>\n"),
			Level,
			ManaCost,
			Cooldown,
			ScaledDamage);
	}
	else
	{
		return FString::Printf(TEXT(
			"<Title>闪电链</>\n\n<Small>等级：</><Level>%d</>\n<Small>消耗法力：</><ManaCost>%.1f</>\n<Small>冷却时间：</><Cooldown>%.1f</>\n\n<Default>长按持续制造一道闪电链，能够额外连锁%d个敌人，产生高频跳动的伤害，每跳造成</><Damage>%d</><Default>点伤害且使敌人晕眩，结束后有几率使敌人持续眩晕</>\n"),
			Level,
			ManaCost,
			Cooldown,
			FMath::Min(Level-1,MaxNumShockTargets),
			ScaledDamage);
	}
}

FString UAuraElectrocute::GetNextLevelDescription(int32 Level)
{
	const int32 ScaledDamage = Damage.GetValueAtLevel(Level+1);
	const float ManaCost = GetManaCost(Level+1);
	const float Cooldown = GetCooldown(Level+1);
	return FString::Printf(TEXT(
		"<Title>下一级：</>\n\n<Small>等级：</><Level>%d</>\n<Small>消耗法力：</><ManaCost>%.1f</>\n<Small>冷却时间：</><Cooldown>%.1f</>\n\n<Default>长按持续制造一道闪电链，能够额外连锁%d个敌人，产生高频跳动的伤害，每跳造成</><Damage>%d</><Default>点伤害且使敌人晕眩，结束后有几率使敌人持续眩晕</>\n"),
		Level+1,
		ManaCost,
		Cooldown,
		FMath::Min(Level+1-1,MaxNumShockTargets),
		ScaledDamage);
}

void UAuraElectrocute::StoreAdditionalTargets(TArray<AActor*>& OutAdditionalTarget)
{
	TArray<AActor*> ActorToIgnore;
	ActorToIgnore.Add(GetAvatarActorFromActorInfo());
	ActorToIgnore.Add(MouseHitActor);
	TArray<AActor*> OverlappingActors;
	UAuraAbilitySystemLibrary::GetLivePlayersWithinRadius(
		GetAvatarActorFromActorInfo(),
		OverlappingActors,
		ActorToIgnore,
		850.f,
		MouseHitActor->GetActorLocation());

	int32 NumAdditionalTargets = FMath::Min(GetAbilityLevel() - 1,MaxNumShockTargets);

	UAuraAbilitySystemLibrary::GetClosestTarget(NumAdditionalTargets,OverlappingActors,OutAdditionalTarget,MouseHitActor->GetActorLocation());

	for (AActor* Target : OutAdditionalTarget)
	{
		if (ICombatInterface* CombatInterface = Cast<ICombatInterface>(Target))
		{
			CombatInterface->GetOnDeathDelegate().AddDynamic(this,&UAuraElectrocute::AdditionalTargetDied);
		}
	}
}
