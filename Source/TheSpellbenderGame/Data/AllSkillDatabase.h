// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AllSkillDatabase.generated.h"

class UQyGameplayAbility;
/**
 * 
 */
UCLASS(BlueprintType)
class THESPELLBENDERGAME_API UAllSkillDatabase : public UDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	TArray<TSubclassOf<UQyGameplayAbility>> AllSkillArray;
};
