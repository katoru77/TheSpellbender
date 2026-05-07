// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "GameFramework/Actor.h"
#include "Summon_Rune.generated.h"

UCLASS()
class THESPELLBENDERGAME_API ASummon_Rune : public AActor
{
	GENERATED_BODY()
public:
	
	ASummon_Rune();
	
	void BindRuneRemovedToDelegate(FOnActiveGameplayEffectRemoved_Info* GameplayEffectRemovedDelegate);
	void OnGameplayEffectRemoved(const FGameplayEffectRemovalInfo& GameplayEffectRemovalInfo);
};
