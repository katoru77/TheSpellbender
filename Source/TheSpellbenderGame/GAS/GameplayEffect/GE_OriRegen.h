// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GE_OriRegen.generated.h"

/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UGE_OriRegen : public UGameplayEffect
{
	GENERATED_BODY()
public:

	UGE_OriRegen();

	// Map, Attribute first, Regen latter
	void Initialize(TMap<FGameplayAttribute, FGameplayAttribute> CurrentToRegenAttributeMap);
};
