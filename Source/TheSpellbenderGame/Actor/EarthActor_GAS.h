// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EarthActor.h"
#include "GameFramework/Actor.h"
#include "EarthActor_GAS.generated.h"

class UCharacterGASData;
class UCharacterASC;
class UObjectAttributeSet;

UCLASS()
class THESPELLBENDERGAME_API AEarthActor_GAS : public AEarthActor
{
	GENERATED_BODY()
public:
	
	AEarthActor_GAS();
	virtual void BeginPlay() override;

	// Data
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	UCharacterGASData* GASData = nullptr;
	
	// Component
	UPROPERTY()
	UCharacterASC* QyAbilitySystemComponent;
};
