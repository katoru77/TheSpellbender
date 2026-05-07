// Copyright Blade Afire Studio - All Rights Reserved.


#include "InventoryFunctionLibrary.h"

#include "Component/CharacterExtensionComponent.h"
#include "Header/QyMacro.h"
#include "ItemSystem/Item.h"
#include "ItemSystem/ItemData.h"
#include "ItemSystem/Storage.h"
#include "ItemSystem/StorageSlot.h"
#include "Logging/StructuredLog.h"


bool UInventoryFunctionLibrary::TryEquipItem(UItem* ItemToEquip, UCharacterExtensionComponent* TargetExtensionComponent, FGameplayTag EquipmentTag)
{
	TargetExtensionComponent->Equipments.Remove(EquipmentTag);
	TargetExtensionComponent->Equipments.Add(EquipmentTag, ItemToEquip);
	TargetExtensionComponent->OnEquipmentChangedDelegate.Broadcast();
	return true;
}

bool UInventoryFunctionLibrary::TryAddItemDataClassToStorage(TSubclassOf<UItemData> ItemDataClass, UStorage* TargetStorage, int Quantity)
{
	UItem* NewItem = NewObject<UItem>(TargetStorage, UItem::StaticClass());
	UItemData* ItemData = NewObject<UItemData>(TargetStorage, ItemDataClass);
	NewItem->Initialize(nullptr, ItemData, Quantity, FIntPoint(0, 0), false);
	return TryAddItemToStorage(NewItem, TargetStorage);
}

bool UInventoryFunctionLibrary::TryAddItemToStorage(UItem* ItemToAdd, UStorage* TargetStorage)
{
	// Not rotated
	const FIntPoint BlockSize = ItemToAdd->ItemData->BlockSize;
	
	for (int i = 0; i < TargetStorage->StorageSize.Y; i++)
	{
		for (int j = 0; j < TargetStorage->StorageSize.X; j++)
		{
			FIntPoint SlotLocation = FIntPoint(j, i);
			if (DoesStorageHasSpaceAtLocation(TargetStorage, SlotLocation, BlockSize))
			{
				// Change the target storage
				SetItemForSlotBlockInStorage(TargetStorage, SlotLocation, BlockSize, ItemToAdd);
				TargetStorage->Items.Add(ItemToAdd);
				
				// Change the item
				ItemToAdd->ParentStorage = TargetStorage;
				ItemToAdd->Location = SlotLocation;
				ItemToAdd->IsRotated = false;
				
				// Notify the UI that an item has been added
				TargetStorage->OnStorageChangedDelegate.Broadcast(false);
				return true;
			}
		}
	}
	// If target storage have no space, return false
	return false;
}

bool UInventoryFunctionLibrary::TryMoveItemToLocation(UItem* ItemToMove, UStorage* TargetStorage, FIntPoint TargetLocation)
{
	UStorage* CurrentStorage = ItemToMove->ParentStorage;
	// Not rotated
	const FIntPoint BlockSize = ItemToMove->ItemData->BlockSize;

	if (DoesStorageHasSpaceAtLocation(TargetStorage, TargetLocation, BlockSize, ItemToMove))
	{
		// Change the current storage
		SetItemForSlotBlockInStorage(CurrentStorage, ItemToMove->Location, BlockSize, nullptr);
		CurrentStorage->Items.Remove(ItemToMove);
		// Change the target storage
		SetItemForSlotBlockInStorage(TargetStorage, TargetLocation, BlockSize, ItemToMove);
		TargetStorage->Items.Add(ItemToMove);
		
		// Change the item
		ItemToMove->ParentStorage = TargetStorage;
		ItemToMove->Location = TargetLocation;
		ItemToMove->IsRotated = false;
		
		// Notify the UI that an item has been added
		CurrentStorage->OnStorageChangedDelegate.Broadcast(false);
		if (TargetStorage != CurrentStorage)
		{
			TargetStorage->OnStorageChangedDelegate.Broadcast(false);
		}
		return true;
	}
	// If target storage have no space, return false
	return false;
}

// Only return true if all target slots has space
bool UInventoryFunctionLibrary::DoesStorageHasSpaceAtLocation(UStorage* Storage, FIntPoint Location, FIntPoint BlockSize, UItem* ExcludedItem)
{
	// Return false if the whole block is not inside inventory
	if (!IsSlotInsideStorage(Storage, Location))
	{
		return false;
	}

	// Return false if the whole block is not inside storage
	if (!IsBlockInsideStorage(Storage, Location, BlockSize))
	{
		return false;
	}
	
	// Get occupy block
	TArray<UStorageSlot*> OccupySlots;
	GetSlotBlockInStorage(Storage, Location, BlockSize, OccupySlots);
	TArray<UStorageSlot*> CurrentItemSlots;
	if (ExcludedItem)
	{ GetSlotBlockInStorage(ExcludedItem->ParentStorage, ExcludedItem->Location, ExcludedItem->ItemData->BlockSize, CurrentItemSlots); }

	for (UStorageSlot* Slot : OccupySlots)
	{
		if (Slot->Item != nullptr && !CurrentItemSlots.Contains(Slot))
		{
			return false;
		}
	}
	return true;
}

// Return false if whole block is outside of inventory
// Return true if block is half-inside or all-inside
// Output all the tile it can get, even when not all-inside
bool UInventoryFunctionLibrary::GetSlotBlockInStorage(UStorage* Storage, FIntPoint InLocation, FIntPoint InBlockSize, TArray<UStorageSlot*>& OutArray)
{
	// Return false if whole block is outside of inventory
	if (InLocation.X  <= -InBlockSize.X || InLocation.X  >= Storage->StorageSize.X - 1 + InBlockSize.X
		|| InLocation.Y  <= -InBlockSize.Y || InLocation.Y  >= Storage->StorageSize.Y - 1 + InBlockSize.Y)
	{
		UE_LOGFMT(QyLog, Error, "InventoryFunctionLibrary, {Line}: Can't get any slot.", __LINE__);
		return false;
	}
	
	TArray<UStorageSlot*> ArrayToReturn;
	for (int i = 0; i < InBlockSize.X; i++)
	{
		for (int j = 0; j < InBlockSize.Y; j++)
		{
			const FIntPoint CurrentLocation = FIntPoint(InLocation.X + i, InLocation.Y + j);
			if (IsSlotInsideStorage(Storage, CurrentLocation))
			{
				ArrayToReturn.Add(GetSlotInStorage(Storage, CurrentLocation));
			}
		}
	}
	OutArray = ArrayToReturn;
	return true;
}

// Safe to use. Can use with any location
bool UInventoryFunctionLibrary::IsSlotInsideStorage(UStorage* Storage, FIntPoint InLocation)
{
	if (InLocation.X < 0 || InLocation.X > Storage->StorageSize.X - 1
		|| InLocation.Y < 0 || InLocation.Y > Storage->StorageSize.Y - 1)
	{
		return false;
	}
	return true;
}

// Careful when using. Will return FStorageSlot() if slot is outside
UStorageSlot* UInventoryFunctionLibrary::GetSlotInStorage(UStorage* Storage, FIntPoint InLocation)
{
	// Return default if out of index
	if (!IsSlotInsideStorage(Storage, InLocation))
	{
		UE_LOGFMT(QyLog, Error, "InventoryFunctionLibrary, {Line}: GetSlotInStorage out of index.", __LINE__);
		return nullptr;
	}

	for (UStorageSlot* Slot : Storage->StorageSlots)
	{
		if (Slot->Location == InLocation)
		{
			return Slot;
		}
	}
	return nullptr;
}

void UInventoryFunctionLibrary::SetItemForSlotBlockInStorage(UStorage* Storage, FIntPoint InLocation, FIntPoint InBlockSize, UItem* ItemToSet)
{
	TArray<UStorageSlot*> TargetSlots;
	GetSlotBlockInStorage(Storage, InLocation, InBlockSize, TargetSlots);

	for (UStorageSlot* Slot : TargetSlots)
	{
		Slot->Item = ItemToSet;
	}
}

bool UInventoryFunctionLibrary::IsBlockInsideStorage(UStorage* Storage, FIntPoint Location, FIntPoint BlockSize)
{
	if (Location.X < 0 || Location.X + BlockSize.X  - 1 > Storage->StorageSize.X - 1
	|| Location.Y < 0 || Location.Y + BlockSize.Y - 1 > Storage->StorageSize.Y - 1)
	{
		return false;
	}
	return true;
}