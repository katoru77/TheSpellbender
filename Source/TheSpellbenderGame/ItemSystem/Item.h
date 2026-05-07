// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Item.generated.h"

class UItemData;
class UStorage;

UCLASS(BlueprintType)
class THESPELLBENDERGAME_API UItem : public UObject
{
	GENERATED_BODY()
public:

	void Initialize(UStorage* InParentStorage, UItemData* InItemData, int InQuantity, FIntPoint InLocation = FIntPoint(0,0), bool InIsRotated = false)
	{
		ParentStorage = InParentStorage;
		ItemData = InItemData;
		Quantity = InQuantity;
		Location = InLocation;
		IsRotated = InIsRotated;
	}

	// nullptr if this item is not in a storage
	UPROPERTY(BlueprintReadWrite)
	UStorage* ParentStorage = nullptr;
	
	UPROPERTY(BlueprintReadWrite)
	UItemData* ItemData = nullptr;
	UPROPERTY(BlueprintReadWrite)
	int Quantity = 0;
	UPROPERTY(BlueprintReadWrite)
	FIntPoint Location = FIntPoint();
	UPROPERTY(BlueprintReadWrite)
	bool IsRotated = false;
};
