// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Skill.h"
#include "SkillInstance.generated.h"

/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API USkillInstance : public USkill
{
	GENERATED_BODY()
public:
	UPROPERTY()
	UQyGameplayAbility* GameplayAbility;
	
};
