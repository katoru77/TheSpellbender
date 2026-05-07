// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AttributeSet.h"

#include "Engine/DataAsset.h"
#include "CoreMinimal.h"
#include "AttributeValuePack.generated.h"

UCLASS()
class THESPELLBENDERGAME_API UAttributeValuePack : public UDataAsset
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditDefaultsOnly, meta=(ForceInlineRow))
	TMap<FGameplayAttribute, float> AttributeValues;
};
