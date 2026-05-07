// Copyright Blade Afire Studio - All Rights Reserved.


#include "GA_PullOri.h"

#include "Actor/Actor_OriStorage.h"
#include "BlueprintLibrary/GASBlueprintFunctionLibrary.h"
#include "Character/QyCharacter.h"
#include "Component/AimComponent.h"
#include "Component/CharacterExtensionComponent.h"
#include "GAS/AbilitySystemComponent/CharacterASC.h"
#include "GAS/AbilitySystemComponent/ObjectASC.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "GAS/GameplayEffect/GE_OriPull.h"

void UGA_PullOri::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// If there isn't player character
	if (!GetQyCharacter())
	{
		K2_EndAbility();
		return;
	}

	// If there isn't a CurrentInteractableActor
	AActor_OriStorage* OriStorage = Cast<AActor_OriStorage>(GetQyCharacter()->AimComponent->CurrentInteractableActor);
	if (!OriStorage)
	{
		K2_EndAbility();
		return;
	}
	
	FGameplayTag OriTypeToPull = OriStorage->OriType;
	// If CharacterExtensionComponent doesn't have OriType
	if (!GetQyCharacter()->CharacterExtensionComponent->CurrentOri.Contains(OriTypeToPull))
	{
		// And also can't add OriType
		if (!GetQyCharacter()->CharacterExtensionComponent->TryAddOriType(OriTypeToPull))
		{
			// End ability
			K2_EndAbility();
			return;
		}
	}
	
	// Variable
	UQyAttributeSet* SourceAttributeSet = GetQyCharacter()->CharacterASC->QyAttributeSet;
	
	FGameplayAttribute CurrentOri;
	FGameplayAttribute MaxOri;
	FGameplayAttribute OriRegen;
	UGASBlueprintFunctionLibrary::GetTrioAttributeByTag(OriTypeToPull, CurrentOri, MaxOri, OriRegen);
	
	// Apply GE to Object
	UGE_OriPull* OriPullGE = NewObject<UGE_OriPull>();
	OriPullGE->Initialize(OriTypeToPull);
	FActiveGameplayEffectHandle OriPullGEHandle = GetASC()->ApplyGameplayEffectToTarget(OriPullGE, OriStorage->ObjectASC);

	// Add channel variable to remove later
	ChannelGameplayEffects.Add(OriPullGEHandle);
	TargetASCs.Add(OriStorage->ObjectASC);
	
	// Wait until Source's CurrentOri is full
	FOnGameplayAttributeValueChange& Delegate = GetASC()->GetGameplayAttributeValueChangeDelegate(CurrentOri);
	Delegate.AddWeakLambda(this, [this, SourceAttributeSet, MaxOri] (const FOnAttributeChangeData& Data)
	{
		if (Data.NewValue >= MaxOri.GetNumericValue(SourceAttributeSet))
		{
			K2_EndAbility();
		}
	});
	ChannelDelegates.Add(&Delegate);

	// Wait until Target's CurrentOri is empty
	FOnGameplayAttributeValueChange& OriStorageDelegate = OriStorage->ObjectASC->GetGameplayAttributeValueChangeDelegate(CurrentOri);
	OriStorageDelegate.AddWeakLambda(this, [this] (const FOnAttributeChangeData& Data)
	{
		if (Data.NewValue <= 0)
		{
			K2_EndAbility();
		}
	});
	ChannelDelegates.Add(&OriStorageDelegate);
}

void UGA_PullOri::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	// Unbind the attribute delegate from this class
	for (FOnGameplayAttributeValueChange* Delegate : ChannelDelegates)
	{
		Delegate->RemoveAll(this);
	}
	ChannelDelegates.Empty();

	// Remove all active gameplay effects from and targets
	for (UGenericASC* TargetASC : TargetASCs)
	{
		for (const FActiveGameplayEffectHandle& GameplayEffectHandle : ChannelGameplayEffects)
		{
			TargetASC->RemoveActiveGameplayEffect(GameplayEffectHandle);
		}
	}

}