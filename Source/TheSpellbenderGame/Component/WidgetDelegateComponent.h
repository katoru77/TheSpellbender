// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "Header/QyStruct.h"

#include "CoreMinimal.h"
#include "QyCharacterComponent.h"
#include "Header/QyEnum.h"
#include "Header/QyGameplayTag.h"
#include "WidgetDelegateComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMainWidgetRefreshSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPushWidgetClassesSignature, FWidgetClassesToPush, WidgetClasses);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPushWidgetsSignature, FWidgetsToPush, Widgets);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnClearSlot, FGameplayTag, SlotTag);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMainWidgetTabTypeChangedSignature, FGameplayTag, NewMainWidgetTabType);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class THESPELLBENDERGAME_API UWidgetDelegateComponent : public UQyCharacterComponent
{
	GENERATED_BODY()
public:

	UWidgetDelegateComponent();
private:
	UPROPERTY()
	FGameplayTag MainWidgetTabType = QyTag::TAG_UI_MainWidgetTabType_Gameplay;
public:
	
	// Call all RefreshFromBackendData blueprint functions
	UFUNCTION(BlueprintCallable)
	void RefreshMainWidget();
	
	UFUNCTION(BlueprintCallable)
	void PushWidgetClasses(FWidgetClassesToPush WidgetClasses);
	UFUNCTION(BlueprintCallable)
	void PushWidgets(FWidgetsToPush Widgets);
	UFUNCTION(BlueprintCallable, meta=(Categories="UI.MainWidgetSlot"))
	void ClearSlot(FGameplayTag SlotTag);
	UFUNCTION(BlueprintCallable, meta=(Categories="UI.MainWidgetTabType"))
	void SetMainWidgetTabType(FGameplayTag InMainWidgetTabType);
	UFUNCTION(BlueprintCallable)
	FGameplayTag GetMainWidgetTabType() const { return MainWidgetTabType; }
	
	UPROPERTY(BlueprintAssignable)
	FOnMainWidgetRefreshSignature OnMainWidgetRefreshDelegate;
	UPROPERTY(BlueprintAssignable)
	FOnPushWidgetClassesSignature OnPushWidgetClassesDelegate;
	UPROPERTY(BlueprintAssignable)
	FOnPushWidgetsSignature OnPushWidgetsDelegate;
	UPROPERTY(BlueprintAssignable)
	FOnClearSlot OnClearSlotDelegate;
	UPROPERTY(BlueprintAssignable)
	FOnMainWidgetTabTypeChangedSignature OnMainWidgetTabTypeChangedDelegate;
};
