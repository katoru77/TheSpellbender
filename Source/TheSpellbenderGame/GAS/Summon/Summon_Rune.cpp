// Fill out your copyright notice in the Description page of Project Settings.


#include "Summon_Rune.h"

ASummon_Rune::ASummon_Rune()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASummon_Rune::BindRuneRemovedToDelegate(FOnActiveGameplayEffectRemoved_Info* GameplayEffectRemovedDelegate)
{
	GameplayEffectRemovedDelegate->AddUObject(this, &ThisClass::OnGameplayEffectRemoved);
}

void ASummon_Rune::OnGameplayEffectRemoved(const FGameplayEffectRemovalInfo& GameplayEffectRemovalInfo)
{
	Destroy();
}

