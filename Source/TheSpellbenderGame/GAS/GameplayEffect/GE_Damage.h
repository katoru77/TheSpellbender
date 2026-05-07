// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GE_Damage.generated.h"

class UGenericASC;

UCLASS()
class THESPELLBENDERGAME_API UGE_Damage : public UGameplayEffect
{
	GENERATED_BODY()
public:
	
	UGE_Damage();
	
	FGameplayEffectSpecHandle Initialize(UGenericASC* TargetASC, TMap<FGameplayTag, float> Damages);
	
	UFUNCTION(BlueprintCallable, Category="QyGameplayEffect", meta=(GameplayTagFilter="DamageType"))
	static bool ApplyDamageToTarget(UGenericASC* TargetASC, UPARAM(meta=(Categories="DamageType")) TMap<UPARAM(meta=(Categories="DamageType")) FGameplayTag, float> Damages);
};