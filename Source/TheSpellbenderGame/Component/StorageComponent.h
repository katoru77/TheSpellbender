// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "QyCharacterComponent.h"
#include "StorageComponent.generated.h"


class UStorage;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class THESPELLBENDERGAME_API UStorageComponent : public UQyCharacterComponent
{
	GENERATED_BODY()
public:
	
	UStorageComponent();
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	FIntPoint BaseStorageSize = FIntPoint(0, 0);
	UPROPERTY(BlueprintReadWrite, Transient)
	UStorage* Storage = nullptr;
};