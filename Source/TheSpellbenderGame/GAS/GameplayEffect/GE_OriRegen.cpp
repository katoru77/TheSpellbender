// Copyright Blade Afire Studio - All Rights Reserved.


#include "GE_OriRegen.h"

UGE_OriRegen::UGE_OriRegen()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = 0.1f; // hardcoded
}

void UGE_OriRegen::Initialize(TMap<FGameplayAttribute, FGameplayAttribute> CurrentToRegenAttributeMap)
{
	for (auto& Pair : CurrentToRegenAttributeMap)
	{
		FGameplayModifierInfo Modifier_Regen;
		
		// Attribute and operation
		Modifier_Regen.Attribute = Pair.Key;
		Modifier_Regen.ModifierOp = EGameplayModOp::Additive;
		
		// Magnitude and coefficient
		FAttributeBasedFloat AttributeBasedFloat;
		AttributeBasedFloat.Coefficient = 0.1f; // hardcoded
		// Backing attribute
		AttributeBasedFloat.BackingAttribute = FGameplayEffectAttributeCaptureDefinition(
			Pair.Value,
			EGameplayEffectAttributeCaptureSource::Target,
			false);
		
		Modifier_Regen.ModifierMagnitude = AttributeBasedFloat;

		// Add to Modifiers 
		Modifiers.Add(Modifier_Regen);
	}
}
