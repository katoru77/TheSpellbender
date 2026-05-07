// Fill out your copyright notice in the Description page of Project Settings.

#include "QyGameplayAbility.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "BlueprintLibrary/GenericBlueprintFunctionLibrary.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "Character/QyCharacter.h"
#include "Character/QyPlayerController.h"
#include "Data/AbilityTagRelationship.h"
#include "Data/CharacterData.h"
#include "Data/CharacterGASData.h"
#include "GAS/AbilitySystemComponent/CharacterASC.h"
#include "Header/QyGameplayTag.h"
#include "Header/QyMacro.h"
#include "Logging/StructuredLog.h"
#include "Tasks/GameplayTask_WaitDelay.h"

UQyGameplayAbility::UQyGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UQyGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	OnGameplayAbilityEnded.AddLambda([this](UGameplayAbility* Ability)
	{
		OnMyGameplayAbilityEndedDelegate.Broadcast(Ability);
	});
}

FPrimaryAssetId UQyGameplayAbility::GetPrimaryAssetId() const
{
	FPrimaryAssetId PrimaryAssetId = FPrimaryAssetId("Skill", GetFName());
	return PrimaryAssetId;
}

// Straight copy from Kaos
bool UQyGameplayAbility::DoesAbilitySatisfyTagRequirements(const UAbilitySystemComponent& AbilitySystemComponent, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	return Super::DoesAbilitySatisfyTagRequirements(AbilitySystemComponent, SourceTags, TargetTags, OptionalRelevantTags);
	
}

void UQyGameplayAbility::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);
	
	// Set up Bindings for Enhanced Input.
	FTimerHandle TimerHandle;

	ActorInfo->AvatarActor->GetWorld()->GetTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateUObject(this, &ThisClass::SetupEnhancedInputBindings, ActorInfo, Spec), 0.1f, true);
	// SetupEnhancedInputBindings(ActorInfo, Spec);
	// Try to Activate immediately if "Activate Ability On Granted" is true.
	if (ActivateAbilityOnGranted)
	{
		ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
	}
}

void UQyGameplayAbility::SetupEnhancedInputBindings(const FGameplayAbilityActorInfo* ActorInfo, FGameplayAbilitySpec Spec)
{
	TimeWaitedForController += 0.1f;
	if (TimeWaitedForController >= 10.f)
	{
		TimeWaitedForController = 0.f;
		ActorInfo->AvatarActor->GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
		return;
	}
	
	const APawn* AvatarPawn = Cast<APawn>(GetValid(ActorInfo->AvatarActor.Get()));
	// Has to be local player, so enhanced input component exist.
	if (!AvatarPawn || !AvatarPawn->IsLocallyControlled())
	{
		return;
	}
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(GetValid(AvatarPawn->GetController()->InputComponent));
	if (!EnhancedInputComponent)
	{
		return;
	}
	
	if (UQyGameplayAbility* AbilityInstance = Cast<UQyGameplayAbility>(Spec.Ability.Get()))
	{
		// Check to see if the "Activation Input Action" is valid.
		if (IsValid(AbilityInstance->ActivationInputAction))
		{
			// If we have a valid "Input Pressed Trigger" type bind the pressed event.
			if (InputPressedTriggerType != ETriggerEvent::None)
			{
				EnhancedInputComponent->BindAction(AbilityInstance->ActivationInputAction, AbilityInstance->InputPressedTriggerType, AbilityInstance, &ThisClass::HandleInputPressedEvent, ActorInfo, Spec.Handle);
			}

			// If we have a valid "Input Released Trigger" type bind the released event.
			if (InputReleasedTriggerType != ETriggerEvent::None)
			{
				EnhancedInputComponent->BindAction(AbilityInstance->ActivationInputAction, AbilityInstance->InputReleasedTriggerType, AbilityInstance, &ThisClass::HandleInputReleasedEvent, ActorInfo, Spec.Handle);
			}
		}
	}

	// Now that we have Controller, clear the timer.
	TimeWaitedForController = 0.f;
	ActorInfo->AvatarActor->GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
}

void UQyGameplayAbility::HandleInputPressedEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpecHandle SpecHandle)
{
	if (!ActorInfo || ActorInfo->OwnerActor == nullptr || ActorInfo->AvatarActor == nullptr || ActorInfo->AbilitySystemComponent == nullptr)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: ActorInfo is nullptr.", GetClass()->GetName(), __LINE__);
		return;
	}
	// Find the Ability Spec based on the passed in information and set a reference.
	if (FGameplayAbilitySpec* Spec = ActorInfo->AbilitySystemComponent->FindAbilitySpecFromHandle(SpecHandle))
	{
		if (UAbilitySystemComponent* AbilitySystemComponent = ActorInfo->AbilitySystemComponent.Get())
		{
			Spec->InputPressed = true;
			
			if (!Spec->IsActive())
			{
				// Ability is not active, so try to activate it
				AbilitySystemComponent->TryActivateAbility(SpecHandle);
			}

			// Copy from https://www.reddit.com/r/unrealengine/comments/1gs5qyg/wait_input_release_blueprint_node_not_triggering/?rdt=55899
			TArray<UGameplayAbility*> Instances = Spec->GetAbilityInstances();
			const FGameplayAbilityActivationInfo& ActivationInfo = Instances.Last()->GetCurrentActivationInfoRef();
			
			// Invoke the InputPressed event. This is not replicated here. If someone is listening, they may replicate the InputPressed event to the server.
			AbilitySystemComponent->InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, SpecHandle, ActivationInfo.GetActivationPredictionKey());
			QY_OnInputPressed();
		}
	}
}

void UQyGameplayAbility::HandleInputReleasedEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpecHandle SpecHandle)
{
	if (!ActorInfo || ActorInfo->OwnerActor == nullptr || ActorInfo->AvatarActor == nullptr || ActorInfo->AbilitySystemComponent == nullptr)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: ActorInfo is nullptr.", GetClass()->GetName(), __LINE__);
		return;
	}
	// Find the Ability Spec based on the passed in information and set a reference.
	if (FGameplayAbilitySpec* Spec = ActorInfo->AbilitySystemComponent->FindAbilitySpecFromHandle(SpecHandle))
	{
		if (UAbilitySystemComponent* AbilitySystemComponent = ActorInfo->AbilitySystemComponent.Get())
		{
			Spec->InputPressed = false;
			
			// Copy from https://www.reddit.com/r/unrealengine/comments/1gs5qyg/wait_input_release_blueprint_node_not_triggering/?rdt=55899
			TArray<UGameplayAbility*> Instances = Spec->GetAbilityInstances();
			const FGameplayAbilityActivationInfo& ActivationInfo = Instances.Last()->GetCurrentActivationInfoRef();
			// Invoke the InputPressed event. This is not replicated here. If someone is listening, they may replicate the InputPressed event to the server.
			AbilitySystemComponent->InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, SpecHandle, ActivationInfo.GetActivationPredictionKey());
			QY_OnInputReleased();
		}
	}
}

void UQyGameplayAbility::OnRemoveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	// const APawn* AvatarPawn = Cast<APawn>(ActorInfo->AvatarActor);
	// if (!AvatarPawn || !AvatarPawn->GetController())
	// {
	// 	UE_LOGFMT(FiaLog, Warning, "{Class}, {Line}: Can't clear input because there is no controller.", GetClass()->GetName(), __LINE__);
	// 	return;
	// }
	// UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(AvatarPawn->GetController()->InputComponent);
	// if (!EnhancedInputComponent)
	// {
	// 	UE_LOGFMT(FiaLog, Warning, "{Class}, {Line}: Can't clear input because controller have no enhanced input.", GetClass()->GetName(), __LINE__);
	// 	return;
	// }
	// 	
	// // We need to clear the bindings from the Enhanced Input Component when the Ability is removed.
	// EnhancedInputComponent->ClearBindingsForObject(Spec.Ability.Get());
	//
	// Super::OnRemoveAbility(ActorInfo, Spec);
}

FActiveGameplayEffectHandle UQyGameplayAbility::ApplyDynamicGameplayEffectToOwner(UGameplayEffect* GameplayEffect) const
{
	return GetGenericASC()->ApplyGameplayEffectToSelf(GameplayEffect, 1.f, {});
}

AQyCharacter* UQyGameplayAbility::GetQyCharacter() const
{
	return Cast<AQyCharacter>(GetOwningActorFromActorInfo());
}

AQyPlayerController* UQyGameplayAbility::GetQyPlayerController() const
{
	return Cast<AQyPlayerController>(GetQyCharacter()->GetQyPlayerController());
}

const UQyAttributeSet* UQyGameplayAbility::GetAttributeSet() const
{
	if (auto ASC = GetQyCharacter()->GetCharacterASC())
	{
		return ASC->GetSet<UQyAttributeSet>();
	}
	return nullptr;
}

UAbilitySystemComponent* UQyGameplayAbility::GetASC() const
{
	return GetAbilitySystemComponentFromActorInfo();
}

UGenericASC* UQyGameplayAbility::GetGenericASC() const
{
	return Cast<UGenericASC>(GetASC());
}
