// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMeshActor.h"
#include "WorldItem.generated.h"

class UInteractableComponent;
class UItemData;
class UItem;

UCLASS()
class THESPELLBENDERGAME_API AWorldItem : public AStaticMeshActor
{
	GENERATED_BODY()
public:

	AWorldItem();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY()
	UInteractableComponent* InteractableComponent = nullptr;

	UFUNCTION()
	void OnInteract(ACharacter* Interactor);
	
	// Set ItemClass for static-spawned items, leave nullptr for dynamic-spawned items
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UItemData> ItemDataClass = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(UIMin=0, UIMax=50))
	int ItemQuantity = 1;
	UPROPERTY()
	UItem* Item = nullptr;
};
