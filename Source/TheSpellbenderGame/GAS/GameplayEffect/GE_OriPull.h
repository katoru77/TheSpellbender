// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GE_OriPull.generated.h"

UCLASS()
class THESPELLBENDERGAME_API UGE_OriPull : public UGameplayEffect
{
	GENERATED_BODY()
public:
	
	UGE_OriPull();
	void Initialize(FGameplayTag OriType);
	
};
