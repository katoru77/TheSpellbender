// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GE_DynamicAttributeGain.generated.h"

UCLASS()
class THESPELLBENDERGAME_API UGE_DynamicAttributeGain : public UGameplayEffect
{
	GENERATED_BODY()
public:
	
	UFUNCTION(BlueprintCallable, DisplayName="MakeDynamicGE_AttributeGain", meta=(DefaultToSelf="Outer"))
	static UGE_DynamicAttributeGain* MakeGameplayEffect(UObject* Outer, FGameplayAttribute Attribute, float Magnitude, EGameplayEffectDurationType DurationType, float Duration = -1.f);
};
