// Copyright Blade Afire Studio - All Rights Reserved.


#include "WidgetDelegateComponent.h"

#include "Header/QyEnum.h"

UWidgetDelegateComponent::UWidgetDelegateComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWidgetDelegateComponent::RefreshMainWidget()
{
	OnMainWidgetRefreshDelegate.Broadcast();
}

void UWidgetDelegateComponent::PushWidgetClasses(FWidgetClassesToPush WidgetClasses)
{
	OnPushWidgetClassesDelegate.Broadcast(WidgetClasses);
}

void UWidgetDelegateComponent::PushWidgets(FWidgetsToPush Widgets)
{
	OnPushWidgetsDelegate.Broadcast(Widgets);
}

void UWidgetDelegateComponent::ClearSlot(FGameplayTag SlotTag)
{
	OnClearSlotDelegate.Broadcast(SlotTag);
}

void UWidgetDelegateComponent::SetMainWidgetTabType(FGameplayTag InMainWidgetTabType)
{
	MainWidgetTabType = InMainWidgetTabType;
	OnMainWidgetTabTypeChangedDelegate.Broadcast(InMainWidgetTabType);
}
