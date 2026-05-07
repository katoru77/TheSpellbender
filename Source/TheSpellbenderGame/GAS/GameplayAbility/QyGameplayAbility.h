// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Abilities/GameplayAbility.h"

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "Header/QyEnum.h"
#include "QyGameplayAbility.generated.h"

class UGenericASC;
class AQyPlayerController;
class AQyAICharacter;
class AQyPlayerCharacter;
class UQyAttributeSet;
class UWidget;
class AQyCharacter;
class UCharacterASC;
class AFiaCharacterBase;
class AFiaPlayerController;
class AFiaCharacter;
class AFiaPlayerState;
class UQyAnimInstance;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMyOnGameplayAbilityEndedSignature, UGameplayAbility*, Ability);

UCLASS()
class THESPELLBENDERGAME_API UQyGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	// OVERRIDE
	UQyGameplayAbility();
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
	virtual bool DoesAbilitySatisfyTagRequirements(const UAbilitySystemComponent& AbilitySystemComponent, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const override;

	// DELEGATE
	UPROPERTY(BlueprintAssignable)
	FMyOnGameplayAbilityEndedSignature OnMyGameplayAbilityEndedDelegate;
	
	// Now I don't use this, so put private temporarily
private:
	// COPY FROM NARXIM
	// Tells an ability to activate immediately when it's granted. (Useful for passive abilities and abilities forced on others)
	UPROPERTY()
	bool ActivateAbilityOnGranted = false;
	// Which Input Action to bind the activation event to.
	UPROPERTY()
	UInputAction* ActivationInputAction = nullptr;
	// What Input Action trigger type to listen to for input pressed events.
	UPROPERTY()
	ETriggerEvent InputPressedTriggerType = ETriggerEvent::Started;
	// What Input Action trigger type to listen to for input released events.
	UPROPERTY()
	ETriggerEvent InputReleasedTriggerType = ETriggerEvent::Completed;

protected:
	// Think of this as "BeginPlay".
	// Add logic here that should run when the Ability is first initialized.
	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	float TimeWaitedForController = 0.f;

	/* Called to bind Input Pressed and Input Released events to the Avatar Actor's Enhanced Input Component if it is reachable.
	 * Run on both client and server, but only trigger on client, because client would have input component.
	 * Wait for 10s, if actor doesn't have Controller by then, cancel the setup. This timer usually take 0.3 though.
	 * Don't use const ref here because it will fuck up FTimerDelegate::CreateUObject function */
	void SetupEnhancedInputBindings(const FGameplayAbilityActorInfo* ActorInfo, FGameplayAbilitySpec Spec);

	// Called when the "Activation Input Action" is triggered.
	void HandleInputPressedEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpecHandle SpecHandle);
	UFUNCTION(BlueprintImplementableEvent)
	void QY_OnInputPressed();
	
	// Called when the "Activation Input Action" is completed.
	void HandleInputReleasedEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpecHandle SpecHandle);
	UFUNCTION(BlueprintImplementableEvent)
	void QY_OnInputReleased();
	
	/* Override "OnRemoveAbility" to clean up Enhanced Input Bindings.
	 * This call is pretty unstable because it required PlayerController on Pawn, but sometimes when Pawn is deleted, PlayerController
	 * is also gone, so the call just return. Should manually call EnhancedInput clear on somewhere else. */
	virtual void OnRemoveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	

	// My dynamic gameplay effect system
	UFUNCTION(BlueprintCallable)
	FActiveGameplayEffectHandle ApplyDynamicGameplayEffectToOwner(UGameplayEffect* GameplayEffect) const;

	
	// MY A-BUNCH-OF-GETTER
	UFUNCTION(BlueprintCallable)
	AQyCharacter* GetQyCharacter() const;
	UFUNCTION(BlueprintCallable)
	AQyPlayerController* GetQyPlayerController() const;
	UFUNCTION(BlueprintCallable)
	const UQyAttributeSet* GetAttributeSet() const;
	// Just a wrapper for GetAbilitySystemComponentFromActorInfo
	UFUNCTION(BlueprintCallable)
	UAbilitySystemComponent* GetASC() const;
	UFUNCTION(BlueprintCallable)
	UGenericASC* GetGenericASC() const;
};