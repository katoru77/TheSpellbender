// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Skill.generated.h"

class UQyGameplayAbility;
/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API USkill : public UObject
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	TSubclassOf<UQyGameplayAbility> GameplayAbilityClass;
	UPROPERTY()
	AActor* SkillOwner;
};
