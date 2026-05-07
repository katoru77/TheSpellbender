// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GE_OriPush.generated.h"

UCLASS()
class THESPELLBENDERGAME_API UGE_OriPush : public UGameplayEffect
{
	GENERATED_BODY()
public:
	
	UGE_OriPush();
	void Initialize(FGameplayTag OriType);
	
};
