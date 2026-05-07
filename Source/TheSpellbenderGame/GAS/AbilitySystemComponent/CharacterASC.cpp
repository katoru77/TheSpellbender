// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterASC.h"

#include "BlueprintLibrary/GenericBlueprintFunctionLibrary.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "Character/QyCharacter.h"
#include "Data/AbilityPack.h"
#include "Data/AbilityTagRelationship.h"
#include "Data/AttributeValuePack.h"
#include "Data/GameplayEffectPack.h"
#include "Data/CharacterGASData.h"
#include "Data/CharacterData.h"
#include "Header/QyMacro.h"
#include "Logging/StructuredLog.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "GAS/GameplayAbility/SkillGameplayAbility.h"
#include "GAS/GameplayEffect/GE_OriRegen.h"
#include "Header/QyGameplayTag.h"

UCharacterASC::UCharacterASC()
{
	SetIsReplicated(true);
	
}

void UCharacterASC::BeginPlay()
{
	Super::BeginPlay();
}

void UCharacterASC::Reset()
{
	Super::Reset();
	
	// Initialize GAS data
	
	// Check
	UCharacterGASData* GASData = GETCHARACTERDATA()->GASData;
	if (!GASData)
	{
		return;
	}
	if (!GASData->InitialAbilityPack
		|| GASData->InitialAbilityPack->AbilityClasses.IsEmpty()
		|| GASData->InitialGameplayEffectPack->GameplayEffects.IsEmpty()
		|| !GASData->InitialAttributeValuePack)
	{
		UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: Missing data required to initialize.", GetClass()->GetName(), __LINE__);
	}
	
	// Give abilities
	if (GASData->InitialAbilityPack)
	{
		for (TSubclassOf<UQyGameplayAbility> AbilityClass : GASData->InitialAbilityPack->AbilityClasses)
		{
			FGameplayAbilitySpecHandle SpecHandle = GiveAbilityUnique(AbilityClass);
			if (SpecHandle.IsValid())
			{ OnGiveAbilityDelegate.Broadcast(Cast<UQyGameplayAbility>(FindAbilitySpecFromHandle(SpecHandle)->GetPrimaryInstance())); }
		}
		// Give the default attack ability
		if (GASData->InitialAbilityPack->Ability_Attack)
		{
			FGameplayAbilitySpecHandle SpecHandle = GiveAbilityUnique(GASData->InitialAbilityPack->Ability_Attack);
			if (SpecHandle.IsValid()) { OnGiveAbilityDelegate.Broadcast(Cast<UQyGameplayAbility>(FindAbilitySpecFromHandle(SpecHandle)->GetPrimaryInstance())); }
		}
		// Give the default block ability
		if (GASData->InitialAbilityPack->Ability_Block)
		{
			FGameplayAbilitySpecHandle SpecHandle = GiveAbilityUnique(GASData->InitialAbilityPack->Ability_Block);
			if (SpecHandle.IsValid()) { OnGiveAbilityDelegate.Broadcast(Cast<UQyGameplayAbility>(FindAbilitySpecFromHandle(SpecHandle)->GetPrimaryInstance())); }
		}
	}
	
	// Give gameplay effects
	if (GASData->InitialGameplayEffectPack)
	{
		for (TSubclassOf<UGameplayEffect> GameplayEffect: GASData->InitialGameplayEffectPack->GameplayEffects)
		{
			ApplyGameplayEffectToSelf(GameplayEffect.GetDefaultObject(), 0.f, {});
		}
	}

	// Set base attribute values
	if (GASData->InitialAttributeValuePack)
	{
		for (const TPair<FGameplayAttribute, float>& AttributePair : GASData->InitialAttributeValuePack->AttributeValues)
		{
			FGameplayAttribute Attribute = AttributePair.Key;
			float AttributeValue = AttributePair.Value;
			if (HasAttributeSetForAttribute(Attribute))
			{
				SetNumericAttributeBase(Attribute, AttributeValue);
			}
			// Broadcast delegate for UI changes at BeginPlay
			// Aww, this doesn't work :( It relies on which event run first, this or the bind in the widget
			// Nice try though
			FOnAttributeChangeData Data = FOnAttributeChangeData();
			Data.Attribute = Attribute;
			Data.OldValue = 0.f;
			Data.NewValue = AttributeValue;
			GetGameplayAttributeValueChangeDelegate(Attribute).Broadcast(Data);
		}
	}
}

void UCharacterASC::SetCastingState(FGameplayTag NewState, TSubclassOf<UGameplayAbility> NewAbility)
{
	CastingState = NewState;
	if (CastingState == QyTag::TAG_CastingState_NotCasting)
	{
		CastingAbility = nullptr;
		return;
	}
	if (CastingState == QyTag::TAG_CastingState_Casting)
	{
		if (NewAbility != nullptr)
		{
			CastingAbility = NewAbility;
			return;
		}
		CastingAbility = nullptr;
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: Casting ability is nullptr.", GetClass()->GetName(), __LINE__);
	}
}

bool UCharacterASC::TryActivateCastingAbility()
{
	return TryActivateAbilityByClass(CastingAbility);
}

USkillGameplayAbility* UCharacterASC::GetCastingAbilityInstance() const
{
	return Cast<USkillGameplayAbility>(GetSkillAbilityInstanceFromClass(CastingAbility));
}

void UCharacterASC::K2_CancelAbilities(FGameplayTagContainer WithTags, FGameplayTagContainer WithoutTags, UGameplayAbility* Ignore)
{
	CancelAbilities(&WithTags, &WithoutTags, Ignore);
}

FGameplayAbilitySpecHandle UCharacterASC::GiveAbilityUnique(TSubclassOf<UGameplayAbility> AbilityClass)
{
	if (!FindAbilitySpecFromClass(AbilityClass))
	{
		// build and validate the ability spec
		FGameplayAbilitySpec AbilitySpec = BuildAbilitySpecFromClass(AbilityClass);
		// grant the ability and return the handle. This will run validation and authority checks
		return GiveAbility(AbilitySpec);
	}
	return FGameplayAbilitySpecHandle();
}

void UCharacterASC::ApplyAbilityBlockAndCancelTags(const FGameplayTagContainer& AbilityTags,UGameplayAbility* RequestingAbility, bool bEnableBlockTags, const FGameplayTagContainer& BlockTags, bool bExecuteCancelTags, const FGameplayTagContainer& CancelTags)
{
	// Use copied version because const reference doesn't allow to append
	FGameplayTagContainer CopiedBlockTags = BlockTags;
	FGameplayTagContainer CopiedCancelTags = CancelTags;
     
	if (UCharacterGASData* GASData = GetValid(GETCHARACTERDATA()->GASData))
	{				
		GASData->AbilityTagRelationship->GetAbilityTagsToBlockAndCancel(AbilityTags, &CopiedBlockTags, &CopiedCancelTags);
	}
 
	Super::ApplyAbilityBlockAndCancelTags(AbilityTags, RequestingAbility, bEnableBlockTags, CopiedBlockTags, bExecuteCancelTags, CopiedCancelTags);
}

void UCharacterASC::OnUnregister()
{
	if (GetOwner()->HasAuthority())
	{
		// This will trigger each UQyGameplayAbility::OnRemoveAbility to clean up Enhanced Input Bindings
		ClearAllAbilities();
	}
	
	// Uninitialize the ASC if we're still the avatar actor (otherwise another pawn already did it when they became the avatar actor)
	if (GetAvatarActor() == GetOwner())
	{
		RemoveAllGameplayCues();
		CancelAllAbilities();

		if (GetOwnerActor() != nullptr)
		{
			SetAvatarActor(nullptr);
		}
		else
		{
			// If the ASC doesn't have a valid owner, we need to clear *all* actor info, not just the avatar pairing
			ClearActorInfo();
		}
	}
	Super::OnUnregister();
}

AQyCharacter* UCharacterASC::GetQyCharacter() const
{
	return Cast<AQyCharacter>(GetOwner());
}
