// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "Abilities/GameplayAbilityTypes.h"

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GenericASC.generated.h"


class USkillGameplayAbility;
class UQyGameplayAbility;
class UQyAttributeSet;

// Copied from GameplayAbilityTypes.h, named "my" because FGenericAbilityDelegate and AbilityActivatedCallbacks is somewhat a version of OnAbilityActivated
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMyOnAbilityActivatedSignature, UGameplayAbility*, Ability);

// Generic ASC class for both character and object
UCLASS(BlueprintType)
class THESPELLBENDERGAME_API UGenericASC : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:
	
	UGenericASC();
	virtual void Reset();
	
	// Attribute set
	UPROPERTY(BlueprintReadOnly)
	UQyAttributeSet* QyAttributeSet = nullptr;

	UFUNCTION(BlueprintCallable)
	FActiveGameplayEffectHandle ApplyDynamicGameplayEffectToSelf(UGameplayEffect* GameplayEffect);

	UPROPERTY(BlueprintAssignable)
	FMyOnAbilityActivatedSignature MyOnAbilityActivated;
	
//~GETTER
	UFUNCTION(BlueprintCallable)
	USkillGameplayAbility* GetSkillAbilityInstanceFromClass(TSubclassOf<UGameplayAbility> AbilityClass) const;
	UFUNCTION()
	FGameplayEffectSpecHandle MakeDynamicGameplayEffectSpec(UGameplayEffect* GameplayEffect, float Level, FGameplayEffectContextHandle Context);
};
