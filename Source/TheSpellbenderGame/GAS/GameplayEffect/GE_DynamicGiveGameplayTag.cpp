// Copyright Blade Afire Studio - All Rights Reserved.


#include "GE_DynamicGiveGameplayTag.h"

#include "GameplayEffectComponent.h"
#include "GameplayEffectComponents/TargetTagsGameplayEffectComponent.h"


UGE_DynamicGiveGameplayTag* UGE_DynamicGiveGameplayTag::MakeGameplayEffect(UObject* Outer, FGameplayTag TagToGive, EGameplayEffectDurationType DurationType, float Duration)
{
	UGE_DynamicGiveGameplayTag* ThisGE = NewObject<UGE_DynamicGiveGameplayTag>(Outer);
	
	ThisGE->DurationPolicy = DurationType;
	if (ThisGE->DurationPolicy == EGameplayEffectDurationType::HasDuration)
	{
		ThisGE->DurationMagnitude = FScalableFloat(Duration);
	}

	TObjectPtr<UTargetTagsGameplayEffectComponent> GEComponent = NewObject<UTargetTagsGameplayEffectComponent>(ThisGE);

	// Create new inherited tag container, then apply it to "Grant Tags to Target Actor" component
	FInheritedTagContainer NewInheritedTagContainer;
	NewInheritedTagContainer.Added.AddTag(TagToGive);
	GEComponent->SetAndApplyTargetTagChanges(NewInheritedTagContainer);

	ThisGE->GEComponents.Add(GEComponent);

	return ThisGE;
}

