


#include "Actor/AuraEffectActor.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "Components/SphereComponent.h"

AAuraEffectActor::AAuraEffectActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(FName("SceneRoot")));
}

void AAuraEffectActor::BeginPlay()
{
	Super::BeginPlay();

}

void AAuraEffectActor::ApplyEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect> GameplayEffectClass)
{

	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (TargetASC == nullptr) return;
	
	checkf(GameplayEffectClass,TEXT("not initialize GameplayEffectClass"));
	FGameplayEffectContextHandle EffectContextHandle = TargetASC->MakeEffectContext();//游戏效果上下文处理器，作用像增强输入上下文一样，可以在里面写伤害类型，伤害大小
	EffectContextHandle.AddSourceObject(this);
	const FGameplayEffectSpecHandle EffectSpecHandle = TargetASC->MakeOutgoingSpec(GameplayEffectClass,1.f,EffectContextHandle);//游戏效果简易处理器，比游戏效果处理器功能少，但性能好，创建需要接收游戏效果类，等级设定，游戏效果上下文处理器
	TargetASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());//这里需要一个FGameplayEffectSpec类型，使用了FGameplayEffectSpecHandle的函数来获取
	//解引用与指针化：引用和指针都是指针,都是 int* xxx = & x 方式。所以如果参数要求为int& x，那么就要传入一个常量，反之要求为int* xxx，就要传入一个指针。可以通过在指针前面加一个*将指针转为常量，在常量前加一个&将常量转为指针
	
}

void AAuraEffectActor::OnOverlap(AActor* TargetActor)
{
}

void AAuraEffectActor::OnEndOverlap(AActor* TargetActor)
{
}


