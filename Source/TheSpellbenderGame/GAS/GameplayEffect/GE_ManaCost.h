// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GE_ManaCost.generated.h"

class USkillGameplayAbility;
class UQyGameplayAbility;
/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UGE_ManaCost : public UGameplayEffect
{
	GENERATED_BODY()
public:

	UGE_ManaCost();
	void Initialize(const USkillGameplayAbility* ParentAbility);
};