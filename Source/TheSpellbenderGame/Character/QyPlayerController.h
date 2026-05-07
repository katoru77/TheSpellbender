// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "EMSActorSaveInterface.h"

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/PlayerController.h"
#include "QyPlayerController.generated.h"

class AQyCharacter;
class USkillInputComponent;
class UPrimaryInputComponent;
class UWidgetDelegateComponent;
class UCharacterData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSettingChangedSignature);

UCLASS()
class THESPELLBENDERGAME_API AQyPlayerController : public APlayerController, public IEMSActorSaveInterface
{
	GENERATED_BODY()
public:
	
	AQyPlayerController();
	void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void CPP_ActorLoaded() override;

	UPROPERTY(BlueprintAssignable, Category = "CPP|Delegate")
	FOnSettingChangedSignature OnSettingChangedDelegate;

	// Component
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	UWidgetDelegateComponent* WidgetDelegateComponent;
	UPROPERTY(VisibleAnywhere)
	UPrimaryInputComponent* PrimaryInputComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USkillInputComponent* SkillInputComponent;

	// Widget
	TArray<UUserWidget*> CurrentWidgets;

	UFUNCTION(BlueprintCallable, meta=(Categories="Input.IMCState"))
	bool SetIMCState(FGameplayTag NewState);
	UFUNCTION(BlueprintCallable)
	FString GetInputModeString() const;
	
	UFUNCTION(BlueprintCallable)
	void SimulateMouseClick();
	UFUNCTION(BlueprintCallable)
	void ReleaseMouseCapture();

	
	UFUNCTION(BlueprintCallable)
	bool ViewportHasMouseCapture() const;
	UFUNCTION(BlueprintCallable)
	bool ViewportHasFocus() const;

	UFUNCTION(BlueprintCallable)
	AQyCharacter* GetQyCharacter() const;
};
