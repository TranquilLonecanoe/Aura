

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LootTiers.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FLootItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TSubclassOf<AActor> LootClass;
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float ChanceToSpawn = 0.f;
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	int32 MaxNumToSpawn = 0;
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	bool bLootLevelOverride = true;
};

UCLASS()
class AURA_API ULootTiers : public UDataAsset
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	TArray<FLootItem> GetLootItems();
protected:
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TArray<FLootItem> LootItems;
};
