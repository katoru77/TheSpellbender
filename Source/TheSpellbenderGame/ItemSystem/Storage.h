// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "BlueprintLibrary/InventoryFunctionLibrary.h"

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Storage.generated.h"

class UItem;
class UItemData;
class UStorageSlot;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStorageChangedSignature, bool, IsStorageSizeChanged);

UCLASS(BlueprintType)
class THESPELLBENDERGAME_API UStorage : public UObject
{
	GENERATED_BODY()
public:
	
	UStorage();
	void Initialize(FIntPoint InStorageSize);

	// Delegate to notify to UI
	UPROPERTY(BlueprintAssignable)
	FOnStorageChangedSignature OnStorageChangedDelegate;
	
	UPROPERTY(BlueprintReadOnly)
	FIntPoint StorageSize = FIntPoint(0, 0);
	UPROPERTY(BlueprintReadOnly, Transient)
	TArray<UStorageSlot*> StorageSlots = TArray<UStorageSlot*>();
	UPROPERTY(BlueprintReadOnly, Transient)
	TArray<UItem*> Items = TArray<UItem*>();
};
