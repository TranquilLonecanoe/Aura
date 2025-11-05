

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AuraGameplayAbility.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API UAuraGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Input")
	FGameplayTag StartupInputTag;

	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Damage")
	FScalableFloat Damage;
};
