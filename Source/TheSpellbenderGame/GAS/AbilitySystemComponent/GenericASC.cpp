// Copyright Blade Afire Studio - All Rights Reserved.


#include "GenericASC.h"

#include "AbilitySystemStats.h"
#include "BlueprintLibrary/GASBlueprintFunctionLibrary.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "GAS/GameplayAbility/SkillGameplayAbility.h"
#include "GAS/GameplayEffect/GE_OriRegen.h"


class UDataSubsystem;

UGenericASC::UGenericASC()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UGenericASC::Reset()
{
	// Initialize actor info
	InitAbilityActorInfo(GetOwner(), GetOwner());

	// Initialize attribute set
	// Create this by NewObject instead of CreateSubobject to set the outer. Outer have to do with GetOwner and
	// GetAbilitySystemComponent in the parent class, and it lead to many other functions.
	QyAttributeSet = NewObject<UQyAttributeSet>(GetOwner());
	// Manually add attribute set because it will only auto add if AS is put on owner actor.
	// I want things to be modular, so I don't put anything on PlayerCharacter.
	AddAttributeSetSubobject(QyAttributeSet);
	
	// Dynamic gameplay effects

	// Ori regen
	
	// Get CurrentToRegenAttributeMap
	TArray<FGameplayTag> AllOriTypes = UGASBlueprintFunctionLibrary::GetAllManaTypes().GetGameplayTagArray();
	TMap<FGameplayAttribute, FGameplayAttribute> CurrentToRegenAttributeMap;
	
	for (FGameplayTag OriType : AllOriTypes)
	{
		FGameplayAttribute CurrentOriAttribute;
		FGameplayAttribute MaxOriAttribute;
		FGameplayAttribute OriRegenAttribute;
		UGASBlueprintFunctionLibrary::GetTrioAttributeByTag(OriType, CurrentOriAttribute, MaxOriAttribute, OriRegenAttribute);
		CurrentToRegenAttributeMap.Add(CurrentOriAttribute, OriRegenAttribute);
	}

	// Create new dynamic gameplay effect and initialize
	UGE_OriRegen* GE_OriRegen = NewObject<UGE_OriRegen>();
	GE_OriRegen->Initialize(CurrentToRegenAttributeMap);
	ApplyGameplayEffectToSelf(GE_OriRegen, 0.f, {});

	// Broadcast to blueprint
	AbilityActivatedCallbacks.AddLambda([this](UGameplayAbility* Ability)
	{
		MyOnAbilityActivated.Broadcast(Ability);
	});
}

FActiveGameplayEffectHandle UGenericASC::ApplyDynamicGameplayEffectToSelf(UGameplayEffect* GameplayEffect)
{
	return ApplyGameplayEffectToSelf(GameplayEffect, 1.f, {});
}

USkillGameplayAbility* UGenericASC::GetSkillAbilityInstanceFromClass(TSubclassOf<UGameplayAbility> AbilityClass) const
{
	if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromClass(AbilityClass))
	{
		return Cast<USkillGameplayAbility>(AbilitySpec->GetPrimaryInstance());
	}
	return nullptr;
}

FGameplayEffectSpecHandle UGenericASC::MakeDynamicGameplayEffectSpec(UGameplayEffect* GameplayEffect, float Level, FGameplayEffectContextHandle Context)
{
	// SCOPE_CYCLE_COUNTER(STAT_GetOutgoingSpec);
	if (Context.IsValid() == false)
	{
		Context = MakeEffectContext();
	}

	if (GameplayEffect)
	{
		FGameplayEffectSpec* NewSpec = new FGameplayEffectSpec(GameplayEffect, Context, Level);
		return FGameplayEffectSpecHandle(NewSpec);
	}
	
	return FGameplayEffectSpecHandle(nullptr);
}
