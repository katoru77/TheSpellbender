// Copyright Blade Afire Studio - All Rights Reserved.


#include "PrimaryInputComponent.h"

#include "AimComponent.h"
#include "EnhancedInputComponent.h"
#include "Character/QyCharacter.h"
#include "InputMappingContext.h"
#include "WidgetDelegateComponent.h"
#include "BlueprintLibrary/GenericBlueprintFunctionLibrary.h"
#include "Character/QyPlayerController.h"
#include "Data/CharacterData.h"
#include "Header/QyGameplayTag.h"
#include "Data/InputConfiguration.h"
#include "Header/QyMacro.h"
#include "Logging/StructuredLog.h"

void UPrimaryInputComponent::InitializeCharacterInput()
{
	if (!GETCHARACTERDATA()->InputConfiguration)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: InputConfiguration is nullptr.", GetClass()->GetName(), __LINE__);
		return;
	}
	UInputConfiguration* InputConfiguration = GETCHARACTERDATA()->InputConfiguration;
	
	// Third person project's binding
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(GetPlayerController()->InputComponent);
	
	EnhancedInputComponent->BindAction(InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Primary_Move), ETriggerEvent::Triggered, this, &ThisClass::Move);
	EnhancedInputComponent->BindAction(InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Primary_Look), ETriggerEvent::Triggered, this, &ThisClass::Look);
	EnhancedInputComponent->BindAction(InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Primary_Interact), ETriggerEvent::Started, this, &ThisClass::Interact);
	EnhancedInputComponent->BindAction(InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Primary_Close), ETriggerEvent::Started, this, &ThisClass::Close);

	// Bind input action to push widgets
	// Example: "Input.Widget.Inventory" will create "W_Inventory" + "W_Equipment"
	UDataTable* DataTable = GETCHARACTERDATA()->MainWidgetTabData;
	TArray<FMainWidgetTabData*> AllTableRows;
	DataTable->GetAllRows<FMainWidgetTabData>({}, AllTableRows);
	
	// Loop through all rows in the table
	for (FMainWidgetTabData* MainWidgetTabData : AllTableRows)
	{
		FGameplayTag InputTag = MainWidgetTabData->InputTag;

		// Changed MainWidgetTabType first
		if (InputTag != FGameplayTag::EmptyTag)
		{
			EnhancedInputComponent->BindAction(InputConfiguration->FindActionFromTag(InputTag), ETriggerEvent::Started,
			   this, &ThisClass::OnTabTypeChanged, MainWidgetTabData);
		}

		// Trigger once at BeginPlay
		if (MainWidgetTabData->TabType == QyTag::TAG_UI_MainWidgetTabType_Gameplay)
		{
			OnTabTypeChanged(MainWidgetTabData);
		}
	}
}

void UPrimaryInputComponent::OnTabTypeChanged(FMainWidgetTabData* NewMainWidgetTabData)
{
	if (NewMainWidgetTabData->WidgetClasses.IsEmpty())
	{
		return;
	}
		
	// INITIALIZATION
	
	// Variable
	UWidgetDelegateComponent* WidgetDelegateComponent = GetQyPlayerController()->WidgetDelegateComponent;
	FGameplayTag CurrentTabType = WidgetDelegateComponent->GetMainWidgetTabType();
	// Data table from GameMode
	UDataTable* DataTable = GETCHARACTERDATA()->MainWidgetTabData;
	TArray<FMainWidgetTabData*> AllTableRows;
	DataTable->GetAllRows<FMainWidgetTabData>({}, AllTableRows);

	// FMainWidgetTabData - current (AI code)
	FMainWidgetTabData** CurrentMainWidgetDataPtr = AllTableRows.FindByPredicate([WidgetDelegateComponent](const FMainWidgetTabData* Row)
	{ return Row->TabType == WidgetDelegateComponent->GetMainWidgetTabType(); });
	if (!CurrentMainWidgetDataPtr) { return; }
	FMainWidgetTabData* CurrentMainWidgetData = *CurrentMainWidgetDataPtr;
	
	// FMainWidgetTabData - gameplay (AI code)
	FMainWidgetTabData* GameplayWidgetData = *AllTableRows.FindByPredicate([](const FMainWidgetTabData* Row)
	{ return Row->TabType == QyTag::TAG_UI_MainWidgetTabType_Gameplay; });
	// FMainWidgetTabData - setting (AI code)
	FMainWidgetTabData* SettingWidgetData = *AllTableRows.FindByPredicate([](const FMainWidgetTabData* Row)
	{ return Row->TabType == QyTag::TAG_UI_MainWidgetTabType_Setting; });

	// REAL LOGIC CODE BEGIN
	
	// If press close when a tab is existing, close tab and back to gameplay
	if (CurrentTabType != QyTag::TAG_UI_MainWidgetTabType_Gameplay && NewMainWidgetTabData->InputTag == QyTag::TAG_Input_Primary_Close)
	{
		if (GameplayWidgetData)
		{
			WidgetDelegateComponent->SetMainWidgetTabType(QyTag::TAG_UI_MainWidgetTabType_Gameplay);
			WidgetDelegateComponent->PushWidgetClasses(FWidgetClassesToPush(GameplayWidgetData->WidgetClasses));
		}
		return;
	}
	
	// If press the same button, close tab and back to gameplay
	if (CurrentMainWidgetData->InputTag == NewMainWidgetTabData->InputTag)
	{
		if (GameplayWidgetData)
		{
			WidgetDelegateComponent->SetMainWidgetTabType(QyTag::TAG_UI_MainWidgetTabType_Gameplay);
			WidgetDelegateComponent->PushWidgetClasses(FWidgetClassesToPush(GameplayWidgetData->WidgetClasses));
		}
		return;
	}

	// If pressed close when gameplay, open setting
	if (NewMainWidgetTabData->InputTag == QyTag::TAG_Input_Primary_Close && CurrentTabType == QyTag::TAG_UI_MainWidgetTabType_Gameplay)
	{
		if (SettingWidgetData)
		{
			WidgetDelegateComponent->SetMainWidgetTabType(QyTag::TAG_UI_MainWidgetTabType_Setting);
			WidgetDelegateComponent->PushWidgetClasses(FWidgetClassesToPush(SettingWidgetData->WidgetClasses));
		}
		return;
	}

	// If pressed tab A when gameplay or when tab B, open tab A
	if (CurrentTabType != NewMainWidgetTabData->TabType)
	{
		WidgetDelegateComponent->SetMainWidgetTabType(NewMainWidgetTabData->TabType);
		WidgetDelegateComponent->PushWidgetClasses(FWidgetClassesToPush(NewMainWidgetTabData->WidgetClasses));
		return;
	}
}

void UPrimaryInputComponent::Look(const FInputActionValue& Value)
{
	// If the controller is not possessed or the character is on dead timer
	if (!GetQyCharacter()) { return; }
	
	// input is a Vector2D
	const FVector2D LookAxisVector = Value.Get<FVector2D>();
	
	GetQyCharacter()->AddControllerYawInput(LookAxisVector.X);
	GetQyCharacter()->AddControllerPitchInput(LookAxisVector.Y);
}

void UPrimaryInputComponent::Move(const FInputActionValue& Value)
{
	// If the controller is not possessed or the character is on dead timer
	if (!GetQyCharacter()) { return; }
	
	// Set X and Y input from action data
	const FVector2D InputVector = Value.Get<FVector2D>();
	const float XInput = InputVector.X;
	const float YInput = InputVector.Y;
	// Set controller rotation to MovementRotation
	const FRotator MovementRotation = FRotator(0, GetQyCharacter()->GetControlRotation().Yaw, 0);

	// Add movement input based on MovementRotation
	// I have no fucking idea why i don't have to move the character on the server and it still works
	// But hey, if the thing worked, don't touch it.
	FVector MovementDirection = MovementRotation.RotateVector(FVector(0, 1, 0));
	GetQyCharacter()->AddMovementInput(MovementDirection, XInput);
	MovementDirection = MovementRotation.RotateVector(FVector(1, 0, 0));
	GetQyCharacter()->AddMovementInput(MovementDirection, YInput);
}

void UPrimaryInputComponent::Interact(const FInputActionValue& Value)
{
	// If the controller is not possessed or the character is on dead timer
	if (!GetQyCharacter()) { return; }
	
	// Do something
	GetQyCharacter()->AimComponent->InteractWithCurrentActor();
}

void UPrimaryInputComponent::Close(const FInputActionValue& Value)
{
}