

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "TargetDataUnderMouse.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMouseTargetDataSignature, const FGameplayAbilityTargetDataHandle&, DataHandle);
/**
 * 
 */
UCLASS()
class AURA_API UTargetDataUnderMouse : public UAbilityTask
{
	GENERATED_BODY()
public:
	//这里的意思是，这个函数在蓝图中被称为TargetDataUnderMouse
	//会在蓝图中隐藏OwningAbility的传入引脚
	//OwningAbility默认设置为自身
	//BlueprintInternalUseOnly意为只能来蓝图内部调用
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (DisplayName = "TargetDataUnderMouse",HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "true"))
	static UTargetDataUnderMouse* CreateTargetDataUnderMouse(UGameplayAbility* OwningAbility);

	//这个宏是指在蓝图中将其注册到上面的静态函数中，使其拥有委托的引脚
	UPROPERTY(BlueprintAssignable)
	FMouseTargetDataSignature ValidData;

private:
	//它会在实例化时被调用，类似beginplay
	virtual void Activate() override;
	void SendMouseCursorData();

	void OnTargetDataReplicatedCallback(const FGameplayAbilityTargetDataHandle& DataHandle,FGameplayTag ActivationTag);
};
