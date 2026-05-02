


#include "AbilitySystem/Abilities/AuraProjectileSpell.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Actor/AuraProjectile.h"
#include "Interaction/CombatInterface.h"
#include "Aura/Public/AuraGameplayTags.h"


FString UAuraProjectileSpell::GetDescription(int32 Level)
{
	const int32 Damages = Damage.GetValueAtLevel(Level);
	
	if (Level == 1)
	{
		return FString::Printf(TEXT("<Title>火球术</>\n\n<Default>发射一个火球，命中时产生爆炸，造成</><Damage>%d</><Default>点伤害，有几率持续造成燃烧伤害</>\n\n<Small>等级：</><Level>%d</>"),Damages,Level);
	}
	else
	{
		return FString::Printf(TEXT("<Title>火球术</>\n\n<Default>发射%d个火球，命中时产生爆炸，造成</><Damage>%d</><Default>点伤害，有几率持续造成燃烧伤害</>\n\n<Small>等级：</><Level>%d</>"),FMath::Min(Level,NumProjectiles),Damages,Level);
	}
}

FString UAuraProjectileSpell::GetNextLevelDescription(int32 Level)
{
	const int32 Damages = Damage.GetValueAtLevel(Level+1);
	return FString::Printf(TEXT("<Title>下一级：</>\n\n<Default>发射%d个火球，命中时产生爆炸，造成</><Damage>%d</><Default>点伤害，有几率持续造成燃烧伤害</>\n\n<Small>等级：</><Level>%d</>"),FMath::Min(Level,NumProjectiles),Damages,Level);
}

void UAuraProjectileSpell::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                           const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                           const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UAuraProjectileSpell::SpawnProjectile(const FVector& ProjectileTargetLocation,const FGameplayTag& SocketTag,bool bOverridePitch,float PitchOverride)
{
	const bool bIsServer = GetAvatarActorFromActorInfo()->HasAuthority();
	if (!bIsServer) return;

	ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo());
	if (CombatInterface)
	{
		const FVector SocketLocation = ICombatInterface::Execute_GetCombatSocketLocation(
			GetAvatarActorFromActorInfo(),
			SocketTag);
		FRotator Rotation = (ProjectileTargetLocation - SocketLocation).Rotation();
		if (bOverridePitch)
		{
			Rotation.Pitch += PitchOverride;
		}
		
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(SocketLocation);
		SpawnTransform.SetRotation(Rotation.Quaternion());
		
		AAuraProjectile* Projectile = GetWorld()->SpawnActorDeferred<AAuraProjectile>(
			ProjectileClass,
			SpawnTransform,
			GetOwningActorFromActorInfo(),
			Cast<APawn>(GetOwningActorFromActorInfo()),
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		
		// //这里也可以使用GetAvatarActorFromActorInfo->GetAbilitySystem();
		// const UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo());
		//
		// FGameplayEffectContextHandle EffectContextHandle = SourceASC->MakeEffectContext();
		// EffectContextHandle.SetAbility(this);
		// EffectContextHandle.AddSourceObject(Projectile);
		// TArray<TWeakObjectPtr<AActor>> Actors;
		// Actors.Add(Projectile);
		// EffectContextHandle.AddActors(Actors);
		// FHitResult HitResult;
		// HitResult.Location = ProjectileTargetLocation;
		// EffectContextHandle.AddHitResult(HitResult);
		//
		// const FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass,GetAbilityLevel(),EffectContextHandle);
		//
		// const FAuraGameplayTags GameplayTags = FAuraGameplayTags::Get();
		//
		// const float ScaledDamage = Damage.GetValueAtLevel(GetAbilityLevel());
		// UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle,DamageType,ScaledDamage);
		
		Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults();
		
		Projectile->FinishSpawning(SpawnTransform);
	}
}
