// Copyright Blade Afire Studio - All Rights Reserved.


#include "QyPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "QyCharacter.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "BlueprintLibrary/GenericBlueprintFunctionLibrary.h"
#include "Component/PrimaryInputComponent.h"
#include "Component/SkillInputComponent.h"
#include "Component/WidgetDelegateComponent.h"
#include "Data/CharacterData.h"
#include "Data/InputConfiguration.h"
#include "GameMode/QyGameMode.h"
#include "Header/QyGameplayTag.h"
#include "Widgets/SViewport.h"
#include "Templates/SharedPointer.h"

class UEnhancedInputLocalPlayerSubsystem;

AQyPlayerController::AQyPlayerController()
{
	// Actor component
	PrimaryInputComponent = CreateDefaultSubobject<UPrimaryInputComponent>(TEXT("QyCharacterInputComponent"));
	SkillInputComponent = CreateDefaultSubobject<USkillInputComponent>(TEXT("SkillInputComponent"));
	WidgetDelegateComponent = CreateDefaultSubobject<UWidgetDelegateComponent>(TEXT("WidgetDelegateComponent"));
}

void AQyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	PrimaryInputComponent->InitializeCharacterInput();
	SkillInputComponent->InitializeSpellInput();
}

void AQyPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	// Input
	SkillInputComponent->Reset(InputComponent);
	
	// Widget
	// Remove all
	for (UUserWidget* Widget : CurrentWidgets)
	{
		Widget->RemoveFromParent();
	}
	CurrentWidgets.Empty();
	// Then add again to trigger OnInitialize
	for (TSubclassOf<UUserWidget> WidgetClass : GETCHARACTERDATA()->WidgetToAdd)
	{
		UUserWidget* Widget = CreateWidget(this, WidgetClass);
		Widget->AddToViewport();
		CurrentWidgets.Add(Widget);
	}
}

void AQyPlayerController::CPP_ActorLoaded()
{
	IEMSActorSaveInterface::CPP_ActorLoaded();
	int i = 0;
}



bool AQyPlayerController::SetIMCState(FGameplayTag NewState)
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		FIMCArray* IMCArray_Global = GETCHARACTERDATA()->InputConfiguration->MappingContextMap.Find(QyTag::TAG_Input_IMCState_Global);
		FIMCArray* IMCArray_Current = GETCHARACTERDATA()->InputConfiguration->MappingContextMap.Find(NewState);

		FModifyContextOptions Opts = {};
		Opts.bNotifyUserSettings = true;
		if (IMCArray_Global && IMCArray_Current)
		{
			Subsystem->ClearAllMappings();
			// Add global IMC
			for (UInputMappingContext* MappingContext : IMCArray_Global->MappingContextArray)
			{
				if (!Subsystem->HasMappingContext(MappingContext))
				{
					Subsystem->AddMappingContext(MappingContext, 0, Opts);
				}
			}
			// Add current IMC
			for (UInputMappingContext* MappingContext : IMCArray_Current->MappingContextArray)
			{
				if (!Subsystem->HasMappingContext(MappingContext))
				{
					Subsystem->AddMappingContext(MappingContext, 0, Opts);
				}
			}
			return true;
		}
	}
	return false;
}

FString AQyPlayerController::GetInputModeString() const
{
	return GetCurrentInputModeDebugString();
}

void AQyPlayerController::SimulateMouseClick()
{

	UGameViewportClient* GameViewportClient = GetWorld()->GetGameViewport();
	TSharedPtr<SViewport> ViewportWidget = GameViewportClient->GetGameViewportWidget();
	
	FSlateApplication& SlateApp = FSlateApplication::Get();
	if (TSharedPtr<SWindow> SlateWindow = SlateApp.GetActiveTopLevelWindow())
	{
		TSharedPtr<FGenericWindow> PlatformWindow = SlateWindow->GetNativeWindow();
		
		FVector2D MousePosition;
		GameViewportClient->GetViewportSize(MousePosition);
		MousePosition /= 2.f;
		
		auto debug = SlateApp.OnMouseDown(PlatformWindow, EMouseButtons::Left, MousePosition);
		auto debug2 = SlateApp.OnMouseUp(EMouseButtons::Left, MousePosition);
		bool me = true;
	}

	
	// ULocalPlayer* LocalPlayer = Cast< ULocalPlayer >( Player );
	// FReply SlateOperations = LocalPlayer->GetSlateOperations(); 
	//
	// EMouseLockMode MouseLockMode = EMouseLockMode::LockAlways;
	// const bool bLockMouseToViewport = MouseLockMode == EMouseLockMode::LockAlways
	// 										 || (MouseLockMode == EMouseLockMode::LockInFullscreen && GameViewportClient->IsExclusiveFullscreenViewport());
	
	// SlateOperations.ReleaseMouseCapture();
	// GameViewportClient->SetMouseLockMode(MouseLockMode);
	// GameViewportClient->SetIgnoreInput(true);
	// GameViewportClient->SetMouseCaptureMode(EMouseCaptureMode::NoCapture);

	
	// UWidgetBlueprintLibrary::SetInputMode_UIOnlyEx(this, nullptr, MouseLockMode, false);


	// FInputModeUIOnly InputMode;
	// InputMode.SetLockMouseToViewportBehavior(MouseLockMode);
	//
	// if ( GameViewportClient && LocalPlayer )
	// {
	// 	GameViewportClient->SetMouseLockMode(MouseLockMode);
	// 	GameViewportClient->SetIgnoreInput(true);
	// 	GameViewportClient->SetMouseCaptureMode(EMouseCaptureMode::CapturePermanently);
	// 	// bShouldFlushInputWhenViewportFocusChanges = InputMode.ShouldFlushInputOnViewportFocus();
	// 	
	// 	if (bLockMouseToViewport)
	// 	{	
	// 		SlateOperations.LockMouseToWidget(ViewportWidget.ToSharedRef());
	// 	}
	// 	else
	// 	{
	// 		SlateOperations.ReleaseMouseLock();
	// 	}
	// 	
	// 	SlateOperations.ReleaseMouseCapture();

		
	//}
}

void AQyPlayerController::ReleaseMouseCapture()
{
	UGameViewportClient* GameViewportClient = GetWorld()->GetGameViewport();
	TSharedPtr<SViewport> ViewportWidget = GameViewportClient->GetGameViewportWidget();
	FSlateApplication& SlateApp = FSlateApplication::Get();
	
	SlateApp.ReleaseAllPointerCapture();
}

bool AQyPlayerController::ViewportHasMouseCapture() const
{
	FViewport* Viewport = GEngine->GameViewport->Viewport;
	return Viewport->HasMouseCapture();
}

bool AQyPlayerController::ViewportHasFocus() const
{
	FViewport* Viewport = GEngine->GameViewport->Viewport;
	return Viewport->HasFocus();
}

AQyCharacter* AQyPlayerController::GetQyCharacter() const
{
	return Cast<AQyCharacter>(GetPawn());
}
