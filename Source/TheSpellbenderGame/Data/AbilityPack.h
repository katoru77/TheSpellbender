// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "AbilityPack.generated.h"

/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UAbilityPack : public UDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<UQyGameplayAbility>> AbilityClasses;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UQyGameplayAbility> Ability_Attack;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UQyGameplayAbility> Ability_Block;
};
