// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GE_Cooldown.generated.h"

/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UGE_Cooldown : public UGameplayEffect
{
	GENERATED_BODY()
public:
	
	void Initialize(float CooldownDuration);
};
