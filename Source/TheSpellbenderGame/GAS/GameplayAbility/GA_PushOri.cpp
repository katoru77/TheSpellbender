// Copyright Blade Afire Studio - All Rights Reserved.


#include "GA_PushOri.h"

#include "Actor/Actor_OriStorage.h"
#include "BlueprintLibrary/GASBlueprintFunctionLibrary.h"
#include "Character/QyCharacter.h"
#include "Component/AimComponent.h"
#include "Component/CharacterExtensionComponent.h"
#include "GAS/AbilitySystemComponent/CharacterASC.h"
#include "GAS/AbilitySystemComponent/ObjectASC.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "GAS/GameplayEffect/GE_OriPull.h"
#include "GAS/GameplayEffect/GE_OriPush.h"

void UGA_PushOri::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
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
	
	// If CharacterExtensionComponent doesn't have OriType
	FGameplayTag OriTypeToPush = OriStorage->OriType;
	if (!GetQyCharacter()->CharacterExtensionComponent->CurrentOri.Contains(OriTypeToPush))
	{
		K2_EndAbility();
		return;
	}
	
	// Variable
	UQyAttributeSet* SourceAttributeSet = GetQyCharacter()->CharacterASC->QyAttributeSet;
	UQyAttributeSet* TargetAttributeSet = OriStorage->ObjectASC->QyAttributeSet;
	
	FGameplayAttribute CurrentOri;
	FGameplayAttribute MaxOri;
	FGameplayAttribute OriRegen;
	UGASBlueprintFunctionLibrary::GetTrioAttributeByTag(OriTypeToPush, CurrentOri, MaxOri, OriRegen);
	
	// Apply GE to Object
	UGE_OriPush* OriPushGE = NewObject<UGE_OriPush>();
	OriPushGE->Initialize(OriTypeToPush);
	FActiveGameplayEffectHandle OriPullGEHandle = GetASC()->ApplyGameplayEffectToTarget(OriPushGE, OriStorage->ObjectASC);

	// Add channel variable to remove later
	ChannelGameplayEffects.Add(OriPullGEHandle);
	TargetASCs.Add(OriStorage->ObjectASC);
	
	// Wait until Source's CurrentOri is empty
	FOnGameplayAttributeValueChange& Delegate = GetASC()->GetGameplayAttributeValueChangeDelegate(CurrentOri);
	Delegate.AddWeakLambda(this, [this] (const FOnAttributeChangeData& Data)
	{
		if (Data.NewValue <= 0)
		{
			K2_EndAbility();
		}
	});
	ChannelDelegates.Add(&Delegate);

	// Wait until Target's CurrentOri is full
	FOnGameplayAttributeValueChange& OriStorageDelegate = OriStorage->ObjectASC->GetGameplayAttributeValueChangeDelegate(CurrentOri);
	OriStorageDelegate.AddWeakLambda(this, [this, MaxOri, TargetAttributeSet] (const FOnAttributeChangeData& Data)
	{
		if (Data.NewValue >= MaxOri.GetNumericValue(TargetAttributeSet))
		{
			K2_EndAbility();
		}
	});
	ChannelDelegates.Add(&OriStorageDelegate);
}

void UGA_PushOri::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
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