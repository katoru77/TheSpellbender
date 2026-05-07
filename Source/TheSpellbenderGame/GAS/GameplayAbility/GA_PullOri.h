// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "GA_PullOri.generated.h"

class UGenericASC;

UCLASS()
class THESPELLBENDERGAME_API UGA_PullOri : public UQyGameplayAbility
{
	GENERATED_BODY()
public:

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	TArray<FActiveGameplayEffectHandle> ChannelGameplayEffects;
	TArray<FOnGameplayAttributeValueChange*> ChannelDelegates;
	TArray<UGenericASC*> TargetASCs;
};
