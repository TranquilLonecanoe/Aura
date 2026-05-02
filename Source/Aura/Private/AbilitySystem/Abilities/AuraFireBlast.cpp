


#include "AbilitySystem/Abilities/AuraFireBlast.h"

#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "Actor/AuraFireBall.h"

FString UAuraFireBlast::GetDescription(int32 Level)
{
	const int32 ScaledDamage = Damage.GetValueAtLevel(Level);
	const float ManaCost = GetManaCost(Level);
	const float Cooldown = GetCooldown(Level);
	if (Level == 1)
	{
		return FString::Printf(TEXT(
			"<Title>火焰风暴</>\n\n<Small>等级：</><Level>%d</>\n<Small>消耗法力：</><ManaCost>%.1f</>\n<Small>冷却时间：</><Cooldown>%.1f</>\n\n<Default>发射大量火球，命中时产生爆炸，每发火球造成</><Damage>%d</><Default>点伤害，有几率持续造成燃烧伤害</>\n"),
			Level,
			ManaCost,
			Cooldown,
			ScaledDamage);
	}
	else
	{
		return FString::Printf(TEXT(
			"<Title>火焰风暴</>\n\n<Small>等级：</><Level>%d</>\n<Small>消耗法力：</><ManaCost>%.1f</>\n<Small>冷却时间：</><Cooldown>%.1f</>\n\n<Default>发射%d个火球，命中时产生爆炸，每发火球造成</><Damage>%d</><Default>点伤害，有几率持续造成燃烧伤害</>\n"),
			Level,
			ManaCost,
			Cooldown,
			FMath::Min(Level,MaxNumFireBalls),
			ScaledDamage);
	}
}

FString UAuraFireBlast::GetNextLevelDescription(int32 Level)
{
	const int32 ScaledDamage = Damage.GetValueAtLevel(Level+1);
	const float ManaCost = GetManaCost(Level+1);
	const float Cooldown = GetCooldown(Level+1);
	return FString::Printf(TEXT(
		"<Title>下一级：</>\n\n<Small>等级：</><Level>%d</>\n<Small>消耗法力：</><ManaCost>%.1f</>\n<Small>冷却时间：</><Cooldown>%.1f</>\n\n<Default>发射%d个火球，命中时产生爆炸，每发火球造成</><Damage>%d</><Default>点伤害，有几率持续造成燃烧伤害</>\n"),
		Level+1,
		ManaCost,
		Cooldown,
		FMath::Min(Level+1,MaxNumFireBalls),
		ScaledDamage);
}

TArray<AAuraFireBall*> UAuraFireBlast::SpawnBalls()
{
	TArray<AAuraFireBall*> FireBalls;
	const FVector Forward = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	const FVector Location = GetAvatarActorFromActorInfo()->GetActorLocation();
	TArray<FRotator> Rotations = UAuraAbilitySystemLibrary::EvenlySpacedRotators(Forward,FVector::UpVector,360.f,MaxNumFireBalls);

	for (const FRotator& Rotation : Rotations)
	{
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(Location);
		SpawnTransform.SetRotation(Rotation.Quaternion());
		AAuraFireBall* FireBall = GetWorld()->SpawnActorDeferred<AAuraFireBall>(
			FireBallClass,
			SpawnTransform,
			GetOwningActorFromActorInfo(),
			CurrentActorInfo->PlayerController->GetPawn(),
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn
			);
		FireBall->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults();
		FireBall->ReturnToActor = GetAvatarActorFromActorInfo();

		FireBall->ExplosionDamageParams = MakeDamageEffectParamsFromClassDefaults();
		FireBall->SetOwner(GetAvatarActorFromActorInfo());
		
		FireBalls.Add(FireBall);
		
		FireBall->FinishSpawning(SpawnTransform);
	}
	return FireBalls;
}