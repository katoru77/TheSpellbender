// Copyright Blade Afire Studio - All Rights Reserved.


#include "GE_Damage.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "BlueprintLibrary/GASBlueprintFunctionLibrary.h"
#include "GAS/AbilitySystemComponent/GenericASC.h"
#include "GAS/ExecutionCalculation/EC_Damage.h"

UGE_Damage::UGE_Damage()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
}

FGameplayEffectSpecHandle UGE_Damage::Initialize(UGenericASC* TargetASC, TMap<FGameplayTag, float> Damages)
{
	// Set SetByCaller to pass into EC
	FGameplayEffectSpecHandle SpecHandle = TargetASC->MakeDynamicGameplayEffectSpec(this, 0.f, {});
	FGameplayEffectSpec* Spec = SpecHandle.Data.Get();
	for (auto& Pair : Damages)
	{
		FGameplayTag DamageTag = Pair.Key;
		float DamageValue = Pair.Value;
		
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DamageTag, DamageValue);
	}
	
	// Execution calculation
	FGameplayEffectExecutionDefinition ExecutionDefinition;
	ExecutionDefinition.CalculationClass = UEC_Damage::StaticClass();
	Executions.Add(ExecutionDefinition);

	return SpecHandle;
}

bool UGE_Damage::ApplyDamageToTarget(UGenericASC* TargetASC, TMap<FGameplayTag, float> Damages)
{
	if (!TargetASC) {return false;}
	
	UGE_Damage* DamageGE = NewObject<UGE_Damage>();
	FGameplayEffectSpecHandle SpecHandle = DamageGE->Initialize(TargetASC, Damages);
	FActiveGameplayEffectHandle ActiveHandle = TargetASC->BP_ApplyGameplayEffectSpecToSelf(SpecHandle);
	
	if (ActiveHandle == FActiveGameplayEffectHandle()) {return false;}
	return true;
}

