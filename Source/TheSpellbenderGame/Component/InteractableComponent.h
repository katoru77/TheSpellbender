// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractableComponent.generated.h"

class UWidgetComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractSignature, ACharacter*, Interactor);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class THESPELLBENDERGAME_API UInteractableComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	
	UInteractableComponent();

	UPROPERTY(BlueprintAssignable)
	FOnInteractSignature OnInteractDelegate;
	
	UFUNCTION(BlueprintCallable)
	void OnInteract(ACharacter* Interactor);

	UFUNCTION(BlueprintCallable)
	void AddWidgetComponentToOwner(UWidgetComponent* WidgetComponent);
	UFUNCTION(BlueprintCallable)
	void TryRemoveWidgetComponentFromOwnerByClass(TSubclassOf<UWidgetComponent> WidgetComponentClass);
};
