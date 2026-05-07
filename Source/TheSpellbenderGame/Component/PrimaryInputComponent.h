// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "InputActionValue.h"
#include "QyCharacterComponent.h"
#include "Components/ActorComponent.h"
#include "Header/QyStruct.h"
#include "PrimaryInputComponent.generated.h"

class AQyPlayerCharacter;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class THESPELLBENDERGAME_API UPrimaryInputComponent : public UQyCharacterComponent
{
	GENERATED_BODY()

public:
	
	void InitializeCharacterInput();
	void OnTabTypeChanged(FMainWidgetTabData* NewMainWidgetTabData);
	void Look(const FInputActionValue& Value);
	void Move(const FInputActionValue& Value);
	void Interact(const FInputActionValue& Value);
	void Close(const FInputActionValue& Value);
};