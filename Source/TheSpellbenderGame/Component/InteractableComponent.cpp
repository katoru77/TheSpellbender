// Copyright Blade Afire Studio - All Rights Reserved.


#include "InteractableComponent.h"

#include "Components/WidgetComponent.h"

UInteractableComponent::UInteractableComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UInteractableComponent::OnInteract(ACharacter* Interactor)
{
	OnInteractDelegate.Broadcast(Interactor);
}

void UInteractableComponent::AddWidgetComponentToOwner(UWidgetComponent* WidgetComponent)
{
	WidgetComponent->AttachToComponent(GetOwner()->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
}

void UInteractableComponent::TryRemoveWidgetComponentFromOwnerByClass(TSubclassOf<UWidgetComponent> WidgetComponentClass)
{
	if (GetOwner()->GetComponentByClass(WidgetComponentClass))
	{
		GetOwner()->GetComponentByClass(WidgetComponentClass)->DestroyComponent();
	}
}