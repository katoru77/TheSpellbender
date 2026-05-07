// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayEffectPack.generated.h"

class UGameplayEffect;
/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UGameplayEffectPack : public UDataAsset
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<UGameplayEffect>> GameplayEffects;
	
};
