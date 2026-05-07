// Copyright Blade Afire Studio - All Rights Reserved.


#include "GE_DynamicAttributeGain.h"

UGE_DynamicAttributeGain* UGE_DynamicAttributeGain::MakeGameplayEffect(UObject* Outer, FGameplayAttribute Attribute, float Magnitude, EGameplayEffectDurationType DurationType, float Duration)
{
	UGE_DynamicAttributeGain* ThisGE = NewObject<UGE_DynamicAttributeGain>(Outer);
	
	ThisGE->DurationPolicy = DurationType;
	if (ThisGE->DurationPolicy == EGameplayEffectDurationType::HasDuration)
	{
		ThisGE->DurationMagnitude = FScalableFloat(Duration);
	}
	
	FGameplayModifierInfo Modifier;
	// Attribute and operation
	Modifier.Attribute = Attribute;
	Modifier.ModifierOp = EGameplayModOp::Additive;
	// Magnitude
	Modifier.ModifierMagnitude = FScalableFloat(Magnitude);

	// Add to Modifiers 
	ThisGE->Modifiers.Add(Modifier);

	return ThisGE;
}
