

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Data/LootTiers.h"
#include "GameFramework/GameModeBase.h"
#include "AuraGameModeBase.generated.h"

class ULoadScreenSaveGame;
class USaveGame;
class UMVVM_LoadSlot;
class UAbilityInfo;
class UCharacterClassInfo;
/**
 * 
 */
UCLASS()
class AURA_API AAuraGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere,Category="Character Class Defaults")
	TObjectPtr<UCharacterClassInfo> CharacterClassInfo;

	UPROPERTY(EditDefaultsOnly,Category="Ability Info")
	TObjectPtr<UAbilityInfo> AbilityInfo;

	UPROPERTY(BlueprintReadWrite,EditDefaultsOnly, Category = "Combat")
	TObjectPtr<ULootTiers> LootTiers;
	
	void SaveSlotData(UMVVM_LoadSlot* LoadSlot,int32 SlotIndex);
	ULoadScreenSaveGame* GetSaveSlotData(const FString& SlotName,int32 SlotIndex);
	static void DeleteSlot(const FString& SlotName,int32 SlotIndex);
	ULoadScreenSaveGame* RetrieveInGameSaveData();
	void SaveInGameProgressData(ULoadScreenSaveGame* SaveObject);

	void SaveWorldState(UWorld* World,const FString& DestinationMapAssetName = FString());
	void LoadWorldState(UWorld* World);
	
	void TravelToLevel(UMVVM_LoadSlot* Slot);
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<USaveGame> LoadScreenSaveGameClass;

	UPROPERTY(EditAnywhere)
	FString DefaultMapName;

	UPROPERTY(EditAnywhere)
	FName DefaultPlayerStartTag;

	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UWorld> DefaultMap;

	UPROPERTY(EditAnywhere)
	TMap<FString,TSoftObjectPtr<UWorld>> Maps;

	FString GetMapNameFromMapAssetName(const FString& MapAssetName);

	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

	void PlayerDied(ACharacter* DeadCharacter);
protected:
	virtual void BeginPlay() override;
};
