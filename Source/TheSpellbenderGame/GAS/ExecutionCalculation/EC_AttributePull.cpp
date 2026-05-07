// Copyright Blade Afire Studio - All Rights Reserved.


#include "EC_AttributePull.h"

#include "BlueprintLibrary/GASBlueprintFunctionLibrary.h"
#include "GAS/AbilitySystemComponent/GenericASC.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "GAS/GameplayEffect/GE_DynamicAttributeGain.h"

// // Declare the attributes to capture and define how we want to capture them from the Source and Target.
// struct CaptureDef
// {
// 	DECLARE_ATTRIBUTE_CAPTUREDEF(Ori);
// 	DECLARE_ATTRIBUTE_CAPTUREDEF(OriPullRate);
//
// 	CaptureDef()
// 	{
// 		// Snapshot happens at time of GESpec creation
// 		DEFINE_ATTRIBUTE_CAPTUREDEF(UQyAttributeSet, Ori, Source, true);
// 		DEFINE_ATTRIBUTE_CAPTUREDEF(UQyAttributeSet, OriPullRate, Target, false);
// 	}
// };
//
// static const CaptureDef& CaptureDefStatic()
// {
// 	static CaptureDef CaptureDefinitionVariable;
// 	return CaptureDefinitionVariable;
// }
//
// UEC_AttributePull::UEC_AttributePull()
// {
// 	RelevantAttributesToCapture.Add(CaptureDefStatic().OriDef);
// 	RelevantAttributesToCapture.Add(CaptureDefStatic().OriPullRateDef);
// }

void UEC_AttributePull::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	Super::Execute_Implementation(ExecutionParams, OutExecutionOutput);
	
	// Snapshot
	// UQyAttributeSet* TargetAttributeSet = Cast<UGenericASC>(ExecutionParams.GetTargetAbilitySystemComponent())->QyAttributeSet;
	// FGameplayAttribute CurrentOriAttribute;
	// FGameplayAttribute MaxOriAttribute;
	// FGameplayAttribute OriRegenAttribute;
	// TargetAttributeSet->GetTrioAttributeByTag(OriType, CurrentOriAttribute, MaxOriAttribute, OriRegenAttribute);
	//
	// float OriPullRate;
	// float CurrentOri;
	//
	// FGameplayEffectAttributeCaptureDefinition OriAttributeCapture = FGameplayEffectAttributeCaptureDefinition(UQyAttributeSet::GetOriPullRateAttribute(),
	// 	EGameplayEffectAttributeCaptureSource::Source,
	// 	false);
	// FGameplayEffectAttributeCaptureDefinition CurrentOriAttributeCapture = FGameplayEffectAttributeCaptureDefinition(UQyAttributeSet::GetOriAttribute(),
	// 	EGameplayEffectAttributeCaptureSource::Target,
	// 	false);
	//
	// FAggregatorEvaluateParameters OriAggregatorEvaluateParameters;
	// ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(OriAttributeCapture, OriAggregatorEvaluateParameters, OriPullRate);
	// ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(CurrentOriAttributeCapture, OriAggregatorEvaluateParameters, CurrentOri);

	// if (CurrentOri <= 0.f)
	// {
	// 	return;
	// }
	// // Apply period
	// OriPullRate = OriPullRate * Period;
	// float PullAmount;
	// if (CurrentOri > OriPullRate)
	// {
	// 	PullAmount = OriPullRate;
	// }
	// if (CurrentOri <= OriPullRate)
	// {
	// 	PullAmount = CurrentOri;
	// }
	
	// Get ASCs
	UGenericASC* SourceASC = Cast<UGenericASC>(ExecutionParams.GetSourceAbilitySystemComponent());
	UGenericASC* TargetASC = Cast<UGenericASC>(ExecutionParams.GetTargetAbilitySystemComponent());

	// Get input
	FGameplayTag OriType = ExecutionParams.GetPassedInTags().GetGameplayTagArray()[0];
	FGameplayAttribute CurrentOriAttribute;
	FGameplayAttribute MaxOriAttribute;
	FGameplayAttribute OriRegenAttribute;
	UGASBlueprintFunctionLibrary::GetTrioAttributeByTag(OriType, CurrentOriAttribute, MaxOriAttribute, OriRegenAttribute);
	float PullRate = SourceASC->QyAttributeSet->GetOriPullRate();
	float TargetCurrentOri = CurrentOriAttribute.GetNumericValue(TargetASC->QyAttributeSet);
	float SourceCurrentOri = CurrentOriAttribute.GetNumericValue(SourceASC->QyAttributeSet);
	float SourceMaxOri = MaxOriAttribute.GetNumericValue(SourceASC->QyAttributeSet);

	if (TargetCurrentOri <= 0.f) { return; }
	// Apply period
	PullRate = PullRate * Period;
	
	// Clamp pull amount to max ori
	if (SourceMaxOri - SourceCurrentOri < PullRate)
	{
		PullRate = SourceMaxOri - SourceCurrentOri;
	}
	// If the target has less ori than pull amount
	if (TargetCurrentOri < PullRate)
	{
		PullRate = TargetCurrentOri;
	}

	// Target
	FGameplayModifierEvaluatedData TargetModifier = FGameplayModifierEvaluatedData(CurrentOriAttribute, EGameplayModOp::Additive, -PullRate);
	OutExecutionOutput.AddOutputModifier(TargetModifier);

	// Source
	UGE_DynamicAttributeGain* GameplayEffect = UGE_DynamicAttributeGain::MakeGameplayEffect(TargetASC, CurrentOriAttribute, PullRate, EGameplayEffectDurationType::Instant);
	SourceASC->ApplyGameplayEffectToSelf(GameplayEffect, 1.f, {});
}