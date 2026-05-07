// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "InventoryFunctionLibrary.generated.h"

class UCharacterExtensionComponent;
class UItem;
class UStorageSlot;
class UItemData;
class UStorage;

UCLASS()
class THESPELLBENDERGAME_API UInventoryFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	static bool TryEquipItem(UItem* ItemToEquip, UCharacterExtensionComponent* TargetExtensionComponent, FGameplayTag EquipmentTag);
	
	UFUNCTION(BlueprintCallable)
	static bool TryAddItemDataClassToStorage(TSubclassOf<UItemData> ItemDataClass, UStorage* TargetStorage, int Quantity = 1);
	UFUNCTION(BlueprintCallable)
	static bool TryAddItemToStorage(UItem* ItemToAdd, UStorage* TargetStorage);
	UFUNCTION(BlueprintCallable)
	static bool TryMoveItemToLocation(UItem* ItemToMove, UStorage* TargetStorage, FIntPoint TargetLocation);
	UFUNCTION(BlueprintCallable)
	static bool DoesStorageHasSpaceAtLocation(UStorage* Storage, FIntPoint Location, FIntPoint BlockSize, UItem* ExcludedItem = nullptr);
	UFUNCTION(BlueprintCallable)
	static bool GetSlotBlockInStorage(UStorage* Storage, FIntPoint InLocation, FIntPoint InBlockSize, TArray<UStorageSlot*>& OutArray);
	UFUNCTION(BlueprintCallable)
	static bool IsSlotInsideStorage(UStorage* Storage, FIntPoint InLocation);
	UFUNCTION(BlueprintCallable)
	static UStorageSlot* GetSlotInStorage(UStorage* Storage, FIntPoint InLocation);
	UFUNCTION(BlueprintCallable)
	static void SetItemForSlotBlockInStorage(UStorage* Storage, FIntPoint InLocation, FIntPoint InBlockSize, UItem* ItemToSet);
	UFUNCTION(BlueprintCallable)
	static bool IsBlockInsideStorage(UStorage* Storage, FIntPoint Location, FIntPoint BlockSize);
};
