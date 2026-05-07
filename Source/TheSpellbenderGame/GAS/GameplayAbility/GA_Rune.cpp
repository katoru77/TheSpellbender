// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_Rune.h"

#include "AbilitySystemComponent.h"
#include "GAS/Summon/Summon_Rune.h"

void UGA_Rune::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UAnimMontage* MyMontage = NewObject<UAnimMontage>();
	MyMontage->BlendIn = 0.2f;
	
	FActiveGameplayEffectHandle GameplayEffectHandle = ApplyGameplayEffectToOwner(Handle, ActorInfo, ActivationInfo, RuneGameplayEffectClass.GetDefaultObject(), 1.f);

	FOnActiveGameplayEffectRemoved_Info* GameplayEffectRemovedDelegate = GetAbilitySystemComponentFromActorInfo()->OnGameplayEffectRemoved_InfoDelegate(GameplayEffectHandle);
	ASummon_Rune* Summon_Rune = GetAvatarActorFromActorInfo()->GetWorld()->SpawnActorDeferred<ASummon_Rune>(Summon_RuneClass, FTransform());
	Summon_Rune->BindRuneRemovedToDelegate(GameplayEffectRemovedDelegate);
	Summon_Rune->FinishSpawning(FTransform());
	OnRuneSummoned(Summon_Rune);
}
