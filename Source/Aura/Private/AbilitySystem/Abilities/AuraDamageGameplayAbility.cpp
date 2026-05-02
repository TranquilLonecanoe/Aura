


#include "AbilitySystem/Abilities/AuraDamageGameplayAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AuraAbilityTypes.h"

void UAuraDamageGameplayAbility::CauseDamage(AActor* TargetActor)
{
	FGameplayEffectSpecHandle DamageSpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffectClass,1.f);
	float ScaleDamage = Damage.GetValueAtLevel(GetAbilityLevel());
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle,DamageType,ScaleDamage);
	GetAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(*DamageSpecHandle.Data.Get(),UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor));
	
}

FDamageEffectParams UAuraDamageGameplayAbility::MakeDamageEffectParamsFromClassDefaults(AActor* TargetActor,
	FVector InRadialDamageOrigin, bool bOverrideKnockBack, FVector KnockbackDirectionOverride,
	bool bOverrideDeathImpulse, FVector DeathImpulseDirectionOverride, bool bOverridePitch,
	float PitchOverride) const
{
	FDamageEffectParams Params;
	Params.WorldContextObject = GetAvatarActorFromActorInfo();
	Params.DamageGameplayEffectClass = DamageEffectClass;
	Params.SourceAbilitySystemComponent = GetAbilitySystemComponentFromActorInfo();
	Params.TargetAbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	Params.BaseDamage = Damage.GetValueAtLevel(GetAbilityLevel());
	Params.AbilityLevel = GetAbilityLevel();
	Params.DamageType = DamageType;
	Params.DebuffChance = DebuffChance;
	Params.DebuffDamage = DebuffDamage;
	Params.DebuffDuration = DebuffDuration;
	Params.DebuffFrequency = DebuffFrequency;
	Params.DeathImpulseMagnitude = DeathImpulseMagnitude;
	Params.KnockbackImpulseMagnitude = KnockBackImpulseMagnitude;
	Params.KnockBackChance = KnockBackChance;

	if (bOverrideKnockBack || bOverrideDeathImpulse)
	{
		if (bOverrideKnockBack)
		{
			KnockbackDirectionOverride.Normalize();
			Params.KnockbackForce = KnockbackDirectionOverride * KnockBackImpulseMagnitude;
			if (bOverridePitch)
			{
				FRotator KnockbackRotation = KnockbackDirectionOverride.Rotation();
				KnockbackRotation.Pitch = PitchOverride;
				Params.KnockbackForce = KnockbackRotation.Vector() * KnockBackImpulseMagnitude;
			}
		}
		if (bOverrideDeathImpulse)
		{
			DeathImpulseDirectionOverride.Normalize();
			Params.DeathImpulse = DeathImpulseDirectionOverride * DeathImpulseMagnitude;
			if (bOverridePitch)
			{
				FRotator DeathImpulseRotation = DeathImpulseDirectionOverride.Rotation();
				DeathImpulseRotation.Pitch = PitchOverride;
				Params.DeathImpulse =DeathImpulseRotation.Vector() * DeathImpulseMagnitude;
			}
		}
	}
	else if (TargetActor)
	{
		FRotator Rotation = (TargetActor->GetActorLocation() - GetAvatarActorFromActorInfo()->GetActorLocation()).Rotation();
		Rotation.Pitch = 60.f;
		FVector ToTarget = Rotation.Vector();
		bool bKnockback = FMath::RandRange(1,100)<Params.KnockBackChance;
		if (bKnockback)
		{
			Params.KnockbackForce = ToTarget * Params.KnockbackImpulseMagnitude;
		}
		Params.DeathImpulse = ToTarget * Params.DeathImpulseMagnitude;
	}
	
	if (bIsRadialDamage)
	{
		Params.bIsRadialDamage = bIsRadialDamage;
		Params.RadialDamageOrigin = InRadialDamageOrigin;
		Params.RadialDamageInnerRadius = RadialDamageInnerRadius;
		Params.RadialDamageOuterRadius = RadialDamageOuterRadius;
	}
	return Params;
}

float UAuraDamageGameplayAbility::GetDamageAtLevel()
{
	return Damage.GetValueAtLevel(GetAbilityLevel());
}

FTaggedMontage UAuraDamageGameplayAbility::GetRandomTaggedMontageFromArray(const TArray<FTaggedMontage>& TaggedMontages) const
{
	if (TaggedMontages.Num() > 0)
	{
		const int32 Selection = FMath::RandRange(0,TaggedMontages.Num()-1);
		return TaggedMontages[Selection];
	}
	return FTaggedMontage();
}
