// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "StorageSlot.generated.h"


class UItem;

UCLASS(BlueprintType)
class THESPELLBENDERGAME_API UStorageSlot : public UObject
{
	GENERATED_BODY()
public:

	void Initialize(UItem* InItem, FIntPoint InLocation)
	{
		Item = InItem;
		Location = InLocation;
	}
	
	UPROPERTY(BlueprintReadWrite)
	FIntPoint Location = FIntPoint();
	UPROPERTY(BlueprintReadWrite)
	UItem* Item = nullptr;
};
