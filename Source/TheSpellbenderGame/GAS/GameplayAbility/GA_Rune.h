// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "GA_Rune.generated.h"

class ASummon_Rune;
/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UGA_Rune : public UQyGameplayAbility
{
	GENERATED_BODY()
public:
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	UPROPERTY(EditDefaultsOnly, Category="CPP")
	TSubclassOf<UGameplayEffect> RuneGameplayEffectClass;
	UPROPERTY(EditDefaultsOnly, Category="CPP")
	TSubclassOf<ASummon_Rune> Summon_RuneClass;

	UFUNCTION(BlueprintImplementableEvent)
	void OnRuneSummoned(ASummon_Rune* RuneActor);
};
