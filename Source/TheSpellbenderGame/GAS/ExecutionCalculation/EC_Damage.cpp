// Copyright Blade Afire Studio - All Rights Reserved.


#include "EC_Damage.h"

#include "GAS/AbilitySystemComponent/GenericASC.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "Header/QyGameplayTag.h"

void UEC_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	// Get ASCs
	UGenericASC* SourceASC = Cast<UGenericASC>(ExecutionParams.GetSourceAbilitySystemComponent());
	UGenericASC* TargetASC = Cast<UGenericASC>(ExecutionParams.GetTargetAbilitySystemComponent());
	
	// Get input
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	float PhysicalDamage = FMath::Max(Spec.GetSetByCallerMagnitude(QyTag::TAG_DamageType_Physical, false), 0.0f);
	float MagicalDamage = FMath::Max(Spec.GetSetByCallerMagnitude(QyTag::TAG_DamageType_Magical, false), 0.0f);
	float PureDamage = FMath::Max(Spec.GetSetByCallerMagnitude(QyTag::TAG_DamageType_Pure, false), 0.0f);
	float FireDamage = FMath::Max(Spec.GetSetByCallerMagnitude(QyTag::TAG_DamageType_Fire, false), 0.0f);

	float Armor = TargetASC->QyAttributeSet->GetArmor();
	float MagicResistance = TargetASC->QyAttributeSet->GetMagicResistance();

	float PostPhysicalDamage = PhysicalDamage * (1 - Armor / (Armor + 100));
	float PostMagicalDamage = MagicalDamage * (1 - MagicResistance / (MagicResistance + 100));
	float PostFireDamage = FireDamage * (1 - MagicResistance / (MagicResistance + 100));

	// Target
	FGameplayModifierEvaluatedData DamageModifier;
	
	DamageModifier = FGameplayModifierEvaluatedData(UQyAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, -PostPhysicalDamage);
	OutExecutionOutput.AddOutputModifier(DamageModifier);
	DamageModifier = FGameplayModifierEvaluatedData(UQyAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, -PostMagicalDamage);
	OutExecutionOutput.AddOutputModifier(DamageModifier);
	DamageModifier = FGameplayModifierEvaluatedData(UQyAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, -PostFireDamage);
	OutExecutionOutput.AddOutputModifier(DamageModifier);
	DamageModifier = FGameplayModifierEvaluatedData(UQyAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, -PureDamage);
	OutExecutionOutput.AddOutputModifier(DamageModifier);
}
