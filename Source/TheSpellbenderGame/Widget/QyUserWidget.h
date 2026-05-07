// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "QyUserWidget.generated.h"

class UInputAction;
class AQyPlayerController;
class UEnhancedPlayerMappableKeyProfile;

UCLASS()
class THESPELLBENDERGAME_API UQyUserWidget : public UCommonUserWidget
{
	GENERATED_BODY()
public:

	UFUNCTION(BlueprintCallable)
	AQyPlayerController* GetQyPlayerController() const;
	UFUNCTION(BlueprintCallable)
	AQyCharacter* GetQyCharacter() const;
	UFUNCTION(BlueprintCallable)
	UCharacterASC* GetCharacterASC() const;
	UFUNCTION(BlueprintCallable)
	USkillInputComponent* GetSkillInputComponent() const;
	UFUNCTION(BlueprintCallable)
	UEnhancedPlayerMappableKeyProfile* GetCurrentKeyProfile() const;
	
	UFUNCTION(BlueprintCallable)
	void BroadcastSettingChanged();

	UFUNCTION(BlueprintCallable)
	FKey GetKeyFromInputAction(UInputAction* InputAction) const;
	UFUNCTION(BlueprintCallable)
	FText GetKeyNameFromInputAction(UInputAction* InputAction) const;
};
