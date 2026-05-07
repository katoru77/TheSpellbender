// Copyright Blade Afire Studio - All Rights Reserved.


#include "QyGameInstance.h"

#include "Header/QyStruct.h"

USoundWave* UQyGameInstance::GetSoundWaveFromGameInstance(const UObject* WorldContextObject, FGameplayTag SoundTag)
{
	if (UDataTable* AudioDataTable = WorldContextObject->GetWorld()->GetGameInstance<UQyGameInstance>()->AudioDataTable)
	{
		TArray<FAudioData*> AllAudioData;
		AudioDataTable->GetAllRows<FAudioData>({}, AllAudioData);
		// Return fist matched result
		for (FAudioData* AudioData : AllAudioData)
		{
			if (AudioData->SoundTag == SoundTag)
			{
				return AudioData->Sound;
			}
		}
	}
	return nullptr;
}

UTexture2D* UQyGameInstance::GetIconFromGameInstance(const UObject* WorldContextObject, FGameplayTag IconTag)
{
	if (UDataTable* IconDataTable = WorldContextObject->GetWorld()->GetGameInstance<UQyGameInstance>()->IconDataTable)
	{
		TArray<FIconData*> AllIconData;
		IconDataTable->GetAllRows<FIconData>({}, AllIconData);
		// Return fist matched result
		for (FIconData* IconData : AllIconData)
		{
			if (IconData->IconTag == IconTag)
			{
				return IconData->Icon;
			}
		}
	}
	return nullptr;
}

float UQyGameInstance::GetWidgetFloatValueFromGameInstance(const UObject* WorldContextObject, FGameplayTag GameplayTag)
{
	if (UDataTable* WidgetFloatValueDataTable = WorldContextObject->GetWorld()->GetGameInstance<UQyGameInstance>()->WidgetFloatValueDataTable)
	{
		TArray<FWidgetFloatValue*> AllWidgetFloatValues;
		WidgetFloatValueDataTable->GetAllRows<FWidgetFloatValue>({}, AllWidgetFloatValues);
		// Return fist matched result
		for (FWidgetFloatValue* WidgetFloatValue : AllWidgetFloatValues)
		{
			if (WidgetFloatValue->GameplayTag == GameplayTag)
			{
				return WidgetFloatValue->Value;
			}
		}
	}
	return 0.0f;
}

bool UQyGameInstance::GetKeyboardIconFromGameInstance(const UObject* WorldContextObject, FKey Key, UTexture2D*& OutIcon)
{
	if (UDataTable* KeyboardIcons = WorldContextObject->GetWorld()->GetGameInstance<UQyGameInstance>()->KeyboardIcons)
	{
		TArray<FKeyboardIcon*> KeyboardIconArray;
		KeyboardIcons->GetAllRows<FKeyboardIcon>({}, KeyboardIconArray);
		// Return fist matched result
		for (FKeyboardIcon* WidgetFloatValue : KeyboardIconArray)
		{
			if (WidgetFloatValue->Key == Key)
			{
				OutIcon = WidgetFloatValue->Icon;
				return true;
			}
		}
	}
	OutIcon = nullptr;
	return false;
}
