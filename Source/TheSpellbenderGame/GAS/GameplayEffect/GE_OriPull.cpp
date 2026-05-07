// Copyright Blade Afire Studio - All Rights Reserved.


#include "GE_OriPull.h"

#include "GAS/ExecutionCalculation/EC_AttributePull.h"

UGE_OriPull::UGE_OriPull()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = 0.1f; //hardcoded
}

void UGE_OriPull::Initialize(FGameplayTag OriType)
{
	// // MODIFIERS
	// FGameplayModifierInfo Modifier_Gain;
	// 			
	// // Attribute
	// Modifier_Gain.Attribute = OriRegenAttribute;
	// 			
	// // Operation
	// Modifier_Gain.ModifierOp = EGameplayModOp::Additive;
	// 			
	// // Magnitude
	// FAttributeBasedFloat AttributeBasedFloat;
	// // Coefficient
	// AttributeBasedFloat.Coefficient = -0.1f;
	// // Backing attribute
	// AttributeBasedFloat.BackingAttribute = FGameplayEffectAttributeCaptureDefinition(
	// 	OriPullRateAttribute,
	// 	EGameplayEffectAttributeCaptureSource::Source,
	// 	false);
	// 			
	// Modifier_Gain.ModifierMagnitude = AttributeBasedFloat;
	//
	// // Add to Modifiers
	// Modifiers.Add(Modifier_Gain);

	// EXECUTION CALCULATIONS
	FGameplayEffectExecutionDefinition EC_AttributePull;
	
	EC_AttributePull.CalculationClass = UEC_AttributePull::StaticClass();
	EC_AttributePull.PassedInTags.AddTag(OriType);
	Executions.Add(EC_AttributePull);
}