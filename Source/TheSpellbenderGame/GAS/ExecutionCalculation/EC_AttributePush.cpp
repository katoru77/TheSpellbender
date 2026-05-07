// Copyright Blade Afire Studio - All Rights Reserved.


#include "EC_AttributePush.h"

#include "BlueprintLibrary/GASBlueprintFunctionLibrary.h"
#include "GAS/AbilitySystemComponent/GenericASC.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "GAS/GameplayEffect/GE_DynamicAttributeGain.h"

void UEC_AttributePush::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	Super::Execute_Implementation(ExecutionParams, OutExecutionOutput);

	// Get ASCs
	UGenericASC* SourceASC = Cast<UGenericASC>(ExecutionParams.GetSourceAbilitySystemComponent());
	UGenericASC* TargetASC = Cast<UGenericASC>(ExecutionParams.GetTargetAbilitySystemComponent());
	
	// Get input
	FGameplayTag OriType = ExecutionParams.GetPassedInTags().GetGameplayTagArray()[0];
	FGameplayAttribute CurrentOriAttribute;
	FGameplayAttribute MaxOriAttribute;
	FGameplayAttribute OriRegenAttribute;
	UGASBlueprintFunctionLibrary::GetTrioAttributeByTag(OriType, CurrentOriAttribute, MaxOriAttribute, OriRegenAttribute);
	float PushRate = SourceASC->QyAttributeSet->GetOriPushRate();
	float SourceCurrentOri = CurrentOriAttribute.GetNumericValue(SourceASC->QyAttributeSet);
	float TargetCurrentOri = CurrentOriAttribute.GetNumericValue(TargetASC->QyAttributeSet);
	float TargetMaxOri = MaxOriAttribute.GetNumericValue(TargetASC->QyAttributeSet);
	
	if (SourceCurrentOri <= 0.f) { return; }
	// Apply period
	PushRate = PushRate * Period;
	
	// Clamp pull amount to max ori
	if (TargetMaxOri - TargetCurrentOri < PushRate)
	{
		PushRate = TargetMaxOri - TargetCurrentOri;
	}
	// If the target has less ori than pull amount
	if (SourceCurrentOri < PushRate)
	{
		PushRate = SourceCurrentOri;
	}

	// Target
	FGameplayModifierEvaluatedData TargetModifier = FGameplayModifierEvaluatedData(CurrentOriAttribute, EGameplayModOp::Additive, PushRate);
	OutExecutionOutput.AddOutputModifier(TargetModifier);

	// Source
	UGE_DynamicAttributeGain* InstantGainGE = UGE_DynamicAttributeGain::MakeGameplayEffect(TargetASC, CurrentOriAttribute, -PushRate, EGameplayEffectDurationType::Instant);
	SourceASC->ApplyGameplayEffectToSelf(InstantGainGE, 1.f, {});
}