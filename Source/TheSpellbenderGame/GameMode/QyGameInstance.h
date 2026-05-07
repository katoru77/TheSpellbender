// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/GameInstance.h"
#include "QyGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UQyGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "General", meta = (RequiredAssetDataTags = "RowStructure=/Script/TheSpellbenderGame.AudioData"))
	UDataTable* AudioDataTable = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "General", meta = (RequiredAssetDataTags = "RowStructure=/Script/TheSpellbenderGame.IconData"))
	UDataTable* IconDataTable = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "General", meta = (RequiredAssetDataTags = "RowStructure=/Script/TheSpellbenderGame.WidgetFloatValue"))
	UDataTable* WidgetFloatValueDataTable = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "General", meta = (RequiredAssetDataTags = "RowStructure=/Script/TheSpellbenderGame.KeyboardIcon"))
	UDataTable* KeyboardIcons = nullptr;
	

	UFUNCTION(BlueprintCallable, BlueprintPure, meta=(WorldContext="WorldContextObject"))
	static USoundWave* GetSoundWaveFromGameInstance(const UObject* WorldContextObject, FGameplayTag SoundTag);
	UFUNCTION(BlueprintCallable, BlueprintPure, meta=(WorldContext="WorldContextObject", Categories="UI.Icon"))
	static UTexture2D* GetIconFromGameInstance(const UObject* WorldContextObject, FGameplayTag IconTag);
	UFUNCTION(BlueprintCallable, BlueprintPure, meta=(WorldContext="WorldContextObject", Categories="UI.WidgetFloatValue"))
	static float GetWidgetFloatValueFromGameInstance(const UObject* WorldContextObject, FGameplayTag GameplayTag);
	UFUNCTION(BlueprintCallable, BlueprintPure, meta=(WorldContext="WorldContextObject"))
	static bool GetKeyboardIconFromGameInstance(const UObject* WorldContextObject, FKey Key, UTexture2D*& OutIcon);
};
