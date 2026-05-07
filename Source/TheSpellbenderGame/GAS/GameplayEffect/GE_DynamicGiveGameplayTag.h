// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GE_DynamicGiveGameplayTag.generated.h"

/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UGE_DynamicGiveGameplayTag : public UGameplayEffect
{
	GENERATED_BODY()
public:

	UFUNCTION(BlueprintCallable, DisplayName="MakeDynamicGE_GiveGameplayTag", meta=(DefaultToSelf="Outer"))
	static UGE_DynamicGiveGameplayTag* MakeGameplayEffect(UObject* Outer, FGameplayTag TagToGive, EGameplayEffectDurationType DurationType, float Duration = -1.f);
};
