// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "InteractableActor.h"
#include "Actor_OriStorage.generated.h"

class UObjectASC;

UCLASS()
class THESPELLBENDERGAME_API AActor_OriStorage : public AInteractableActor
{
	GENERATED_BODY()
public:

	AActor_OriStorage();
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	UObjectASC* ObjectASC = nullptr;
	UPROPERTY(EditAnywhere, Category="CPP")
	FGameplayTag OriType;
};