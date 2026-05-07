// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableActor.generated.h"

class UInteractableComponent;

UCLASS()
class THESPELLBENDERGAME_API AInteractableActor : public AActor
{
	GENERATED_BODY()
public:

	AInteractableActor();

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	UInteractableComponent* InteractableComponent = nullptr;
};