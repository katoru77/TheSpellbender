 // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GenericASC.h"
#include "Header/QyGameplayTag.h"
#include "CharacterASC.generated.h"

 class USkillGameplayAbility;
 class AQyCharacter;
 class IGASInterface;
class UQyAttributeSet;
class UQyAttributeSet;
class UAttributeValuePack;
class UAbilityPack;
class AFiaCharacterBase;
class AFiaCharacter;
class UAbilityTagRelationship;
class UQyGameplayAbility;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnGiveSkillSignature, UQyGameplayAbility*);

UCLASS()
class THESPELLBENDERGAME_API UCharacterASC : public UGenericASC
{
	GENERATED_BODY()
	
public:

	UCharacterASC();
	virtual void BeginPlay() override;
	virtual void Reset() override;

//~MY CODE
	// Delegate
	FOnGiveSkillSignature OnGiveAbilityDelegate;
	UFUNCTION(BlueprintCallable)
	FGameplayAbilitySpecHandle GiveAbilityUnique(TSubclassOf<UGameplayAbility> AbilityClass);

	// CASTING
protected:
	UPROPERTY()
	FGameplayTag CastingState = QyTag::TAG_CastingState_NotCasting;
public:
	UPROPERTY()
	TSubclassOf<USkillGameplayAbility> CastingAbility = nullptr;
	// If new state is NotCasting, input ability is automatically set to nullptr
	UFUNCTION(BlueprintCallable)
	void SetCastingState(FGameplayTag NewState, TSubclassOf<UGameplayAbility> NewAbility = nullptr);
	UFUNCTION(BlueprintCallable)
	FGameplayTag GetCastingState() const { return CastingState; }
	bool TryActivateCastingAbility();
	USkillGameplayAbility* GetCastingAbilityInstance() const;

	// WRAPPER
	// Just a wrapper for CancelAbilities
	UFUNCTION(BlueprintCallable)
	void K2_CancelAbilities(FGameplayTagContainer WithTags, FGameplayTagContainer WithoutTags, UGameplayAbility* Ignore=nullptr);
//~END MY CODE

//~SOMEONE ELSE'S CODE
	// Copy from Kaos. Use to manage AbilityTag relationship
	// For block and cancel tag
	virtual void ApplyAbilityBlockAndCancelTags(const FGameplayTagContainer& AbilityTags, UGameplayAbility* RequestingAbility, bool bEnableBlockTags, const FGameplayTagContainer& BlockTags, bool bExecuteCancelTags, const FGameplayTagContainer& CancelTags) override;

	// Copy from Lyra or somewhere
	// Trigger each UQyGameplayAbility::OnRemoveAbility to clean up Enhanced Input Bindings
	virtual void OnUnregister() override;
//~END SOMEONE ELSE'S CODE
	
//~MY-BUNCH-OF-GETTERS
	AQyCharacter* GetQyCharacter() const;
};
