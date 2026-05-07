// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "EC_AttributePush.generated.h"

UCLASS()
class THESPELLBENDERGAME_API UEC_AttributePush : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
public:

	float Period = 0.1f; //hardcoded
	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;
};
