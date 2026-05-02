

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GameFramework/Actor.h"
#include "AuraEffectActor.generated.h"

class UGameplayEffect;
class USphereComponent;
class UAbilitySystemComponent;

UENUM(BlueprintType)
enum class EEffectApplicationPolicy
{
	ApplyOnOverlap,
	ApplyOnEndOverlap,
	DoNotApply
};

UENUM(BlueprintType)
enum class EEffectRemovalPolicy
{
	RemoveOnEndOverlap,
	DoNotRemove
};

UCLASS()
class AURA_API AAuraEffectActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AAuraEffectActor();

protected:
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable)
	void ApplyEffectToTarget(AActor* TargetActor,TSubclassOf<UGameplayEffect> GameplayEffectClass);

	UFUNCTION(BlueprintCallable)
	void InitialEffectActorMovement();

	UFUNCTION(BlueprintCallable)
	void EffectActorMovement(float DeltaTime);

	UFUNCTION(BlueprintCallable)
	void OnOverlap(AActor* TargetActor);

	UFUNCTION(BlueprintCallable)
	void OnEndOverlap(AActor* TargetActor);
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Applied Effects")
	bool bDestroyOnEffectApplication = false;

	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Applied Effects")
	bool bApplyEffectToEnemies = false;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Applied Effects")
	TSubclassOf<UGameplayEffect> InstantGameplayEffectClass;

	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Applied Effects")
	EEffectApplicationPolicy InstantEffectApplicationPolicy = EEffectApplicationPolicy::DoNotApply;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Applied Effects")
	TSubclassOf<UGameplayEffect> DurationGameplayEffectClass;

	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Applied Effects")
	EEffectApplicationPolicy DurationEffectApplicationPolicy = EEffectApplicationPolicy::DoNotApply;
	
	UPROPERTY(Editanywhere,BlueprintReadOnly, Category = "Applied Effects")
	TSubclassOf<UGameplayEffect> InfiniteGameplayEffectClass;

	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Applied Effects")
	EEffectApplicationPolicy InfiniteEffectApplicationPolicy = EEffectApplicationPolicy::DoNotApply;

	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Applied Effects")
	EEffectRemovalPolicy InfiniteEffectRemovalPolicy = EEffectRemovalPolicy::RemoveOnEndOverlap;

	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Applied Effects")
	TMap<FActiveGameplayEffectHandle,UAbilitySystemComponent*> ActiveEffectHandles;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Applied Effects")
	float ActorLevel = 1.0f;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Applied Effects")
	bool bRotate = true;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Applied Effects")
	bool bSinMovement = true;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Movements")
	FVector CalculateLocation;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Movements")
	FRotator CalculateRotation;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Movements")
	FVector InitialLocation;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Movements")
	FRotator InitialRotation;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Movements")
	float RotationRate = 10.f;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Movements")
	float SinAmplitude = 10.f;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Movements")
	float SinRate = 1.f;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Movements")
	float RunningTime = 0.f;
};
