// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once


#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CharacterData.generated.h"

class UInputAction;
class UInputConfiguration;
class UCharacterGASData;
class UQyGameplayAbility;

UCLASS()
class THESPELLBENDERGAME_API UCharacterData : public UDataAsset
{
	GENERATED_BODY()
public:
	
	// PLAYER AND AI
	
	// GAS
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PlayerAndAI")
	UCharacterGASData* GASData = nullptr;

	// temporary
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PlayerAndAI")
	TSubclassOf<UQyGameplayAbility> MainAttackAbility = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PlayerAndAI")
	TSubclassOf<UQyGameplayAbility> SecondaryAttackAbility = nullptr;

	// Aim Component
	UPROPERTY(EditDefaultsOnly, Category="PlayerAndAI")
	TEnumAsByte<ECollisionChannel> InteractableTraceChannel;
	UPROPERTY(EditDefaultsOnly, Category="PlayerAndAI")
	int InteractRange = 400;
	UPROPERTY(EditDefaultsOnly, Category="PlayerAndAI")
	bool Debugging = false;
	UPROPERTY(EditDefaultsOnly, Category="PlayerAndAI")
	int VeryFarAwayAimDistance = 1000000;
	
	// PLAYER
	
	// Data
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player")
	UInputConfiguration* InputConfiguration;
	UPROPERTY(EditDefaultsOnly, Category = "Player")
	TArray<TSubclassOf<UUserWidget>> WidgetToAdd;
	// Be careful with this data table, there's a lot of hardcode in UPrimaryInputComponent
	UPROPERTY(EditDefaultsOnly, Category = "Player", meta = (RequiredAssetDataTags = "RowStructure=/Script/TheSpellbenderGame.MainWidgetTabData"))
	UDataTable* MainWidgetTabData;
};
