// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SkillGameplayAbility.h"
#include "GA_BaseAttack.generated.h"

/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UGA_BaseAttack : public USkillGameplayAbility
{
	GENERATED_BODY()
public:

	void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UAnimMontage* AttackMontage = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName StartSection = FName();
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> EffectApplyWhenCasting = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="AnimNotify"))
	FGameplayTag EndWindupNotifyTag = FGameplayTag::EmptyTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="AttackState"))
	FGameplayTag AttackTimerTag = FGameplayTag::EmptyTag;

	// Local
	FActiveGameplayEffectHandle EffectApplyWhenCastingHandle;

	UFUNCTION()
	void OnAttack(FGameplayEventData Payload);
	UFUNCTION(BlueprintImplementableEvent)
	void K2_OnAttack();
};