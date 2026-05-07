// Copyright Blade Afire Studio - All Rights Reserved.


#include "InteractableActor.h"

#include "Component/InteractableComponent.h"

AInteractableActor::AInteractableActor()
{
	PrimaryActorTick.bCanEverTick = true;

	InteractableComponent = CreateDefaultSubobject<UInteractableComponent>(TEXT("InteractableComponent"));
}