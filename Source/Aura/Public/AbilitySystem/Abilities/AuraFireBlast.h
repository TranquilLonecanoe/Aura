

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/AuraDamageGameplayAbility.h"
#include "AuraFireBlast.generated.h"

class AAuraFireBall;
/**
 * 
 */
UCLASS()
class AURA_API UAuraFireBlast : public UAuraDamageGameplayAbility
{
	GENERATED_BODY()
public:
	virtual FString GetDescription(int32 Level) override;
	virtual FString GetNextLevelDescription(int32 Level) override;
	UFUNCTION(BlueprintCallable)
	TArray<AAuraFireBall*> SpawnBalls();
protected:
	UPROPERTY(EditDefaultsOnly,Category = "FireBolt")
	int32 MaxNumFireBalls = 12;

	UPROPERTY(EditDefaultsOnly,Category = "FireBolt")
	TSubclassOf<AAuraFireBall> FireBallClass;
};
