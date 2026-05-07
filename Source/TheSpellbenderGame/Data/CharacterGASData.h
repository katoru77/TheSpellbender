// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CharacterGASData.generated.h"

class UAbilityPack;
class UGameplayEffectPack;
class UAttributeValuePack;
class USkillPack;
class UAbilitySet;
class UInitialAttributeValue;
class UQyAttributeSet;
class UAbilityTagRelationship;
class UInputConfiguration;

UCLASS(BlueprintType, Const)
class THESPELLBENDERGAME_API UCharacterGASData : public UDataAsset
{
	GENERATED_BODY()
public:

	// For player, AI
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	UAbilityPack* InitialAbilityPack = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	UGameplayEffectPack* InitialGameplayEffectPack = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	UAttributeValuePack* InitialAttributeValuePack = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	UAbilityTagRelationship* AbilityTagRelationship = nullptr;
};
