// Copyright Blade Afire Studio - All Rights Reserved.


#include "GE_OriPush.h"

#include "GAS/ExecutionCalculation/EC_AttributePush.h"

UGE_OriPush::UGE_OriPush()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = 0.1f; //hardcoded
}

void UGE_OriPush::Initialize(FGameplayTag OriType)
{
	// EXECUTION CALCULATIONS
	FGameplayEffectExecutionDefinition EC_AttributePush;
	
	EC_AttributePush.CalculationClass = UEC_AttributePush::StaticClass();
	EC_AttributePush.PassedInTags.AddTag(OriType);
	Executions.Add(EC_AttributePush);
}