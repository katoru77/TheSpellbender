// Copyright Blade Afire Studio - All Rights Reserved.


#include "GE_ManaCost.h"

#include "BlueprintLibrary/GASBlueprintFunctionLibrary.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "GAS/GameplayAbility/SkillGameplayAbility.h"

UGE_ManaCost::UGE_ManaCost()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
}

void UGE_ManaCost::Initialize(const USkillGameplayAbility* ParentAbility)
{
	for (TPair<FGameplayTag, float> Pair : ParentAbility->OriCost)
	{
		FGameplayTag ManaTag = Pair.Key;
		float ManaCost = ParentAbility->GetOriCost(ManaTag);
		
		FGameplayAttribute Attribute;
		FGameplayAttribute MaxAttribute;
		FGameplayAttribute RegenAttribute;
		UGASBlueprintFunctionLibrary::GetTrioAttributeByTag(ManaTag, Attribute, MaxAttribute, RegenAttribute);
		
		FGameplayModifierInfo Modifier;
		// Attribute and operation
		Modifier.Attribute = Attribute;
		Modifier.ModifierOp = EGameplayModOp::Additive;

		// Magnitude
		Modifier.ModifierMagnitude = FScalableFloat(-1.f * ManaCost);

		// Add to Modifiers 
		Modifiers.Add(Modifier);
	}
}
