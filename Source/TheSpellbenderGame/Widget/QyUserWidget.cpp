// Copyright Blade Afire Studio - All Rights Reserved.


#include "QyUserWidget.h"

#include "EnhancedInputSubsystems.h"
#include "PlayerMappableKeySettings.h"
#include "Character/QyCharacter.h"
#include "Character/QyPlayerController.h"
#include "UserSettings/EnhancedInputUserSettings.h"

struct FKeyMappingRow;
struct FGameplayTag;
class UEnhancedPlayerMappableKeyProfile;
class UEnhancedInputUserSettings;
class UEnhancedInputLocalPlayerSubsystem;

AQyPlayerController* UQyUserWidget::GetQyPlayerController() const
{
	return GetOwningPlayer<AQyPlayerController>();
}

AQyCharacter* UQyUserWidget::GetQyCharacter() const
{
	return GetOwningPlayerPawn<AQyCharacter>();
}

UCharacterASC* UQyUserWidget::GetCharacterASC() const
{
	if (!GetQyCharacter()) { return nullptr; }
	return GetQyCharacter()->GetCharacterASC();
}

USkillInputComponent* UQyUserWidget::GetSkillInputComponent() const
{
	if (!GetQyCharacter()) { return nullptr; }
	return GetQyPlayerController()->SkillInputComponent;
}

UEnhancedPlayerMappableKeyProfile* UQyUserWidget::GetCurrentKeyProfile() const
{
	if (!GetOwningLocalPlayer()) { return nullptr; }
	const UEnhancedInputLocalPlayerSubsystem* EISubsystem = GetOwningLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	const UEnhancedInputUserSettings* UserSettings = EISubsystem->GetUserSettings();
	auto debug = UserSettings->GetCurrentKeyProfile();
	return UserSettings->GetCurrentKeyProfile();
}

void UQyUserWidget::BroadcastSettingChanged()
{
	GetQyPlayerController()->OnSettingChangedDelegate.Broadcast();
}

FKey UQyUserWidget::GetKeyFromInputAction(UInputAction* InputAction) const
{
	if (!InputAction) { return FKey(); }
	if (!GetOwningLocalPlayer()) { return FKey(); }
	
	const UEnhancedInputLocalPlayerSubsystem* EISubsystem = GetOwningLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	const UEnhancedInputUserSettings* UserSettings = EISubsystem->GetUserSettings();
	const auto CurrentKeyProfile = UserSettings->GetCurrentKeyProfile(); //debug
	const TMap<FName, FKeyMappingRow>& PlayerMappingRows = UserSettings->GetCurrentKeyProfile()->GetPlayerMappingRows();
	if (PlayerMappingRows.IsEmpty())
	{
		return FKey();
	}
	if (!PlayerMappingRows.Find(InputAction->GetPlayerMappableKeySettings()->GetMappingName()))
	{
		return FKey();
	}
	FKeyMappingRow KeyMappingRow = *PlayerMappingRows.Find(InputAction->GetPlayerMappableKeySettings()->GetMappingName());
	TArray <FPlayerKeyMapping> PlayerKeyMappings = KeyMappingRow.Mappings.Array();
	if (PlayerKeyMappings.Num() == 0) { return FKey(); }
	return PlayerKeyMappings[0].GetCurrentKey();
}

FText UQyUserWidget::GetKeyNameFromInputAction(UInputAction* InputAction) const
{
	if (GetKeyFromInputAction(InputAction) != FKey())
	{
		return GetKeyFromInputAction(InputAction).GetDisplayName();
	}
	return FText();
}
