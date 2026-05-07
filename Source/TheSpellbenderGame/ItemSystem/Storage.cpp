// Copyright Blade Afire Studio - All Rights Reserved.


#include "Storage.h"

#include "Item.h"
#include "StorageSlot.h"

UStorage::UStorage()
{
}

void UStorage::Initialize(FIntPoint InStorageSize)
{
	// Clear all the nullptr. It seem like GC doesn't do that for me
	// StorageSlots.RemoveAll(nullptr);
	// Items.RemoveAll(nullptr);
	
	StorageSize = InStorageSize;

	// Populate the storage slots
	for (int i = 0; i < StorageSize.X; i++)
    {
        for (int j = 0; j < StorageSize.Y; j++)
        {
            FIntPoint Location = FIntPoint(i, j);
        	UStorageSlot* NewStorageSlot = NewObject<UStorageSlot>();
        	NewStorageSlot->Initialize(nullptr, Location);
            StorageSlots.Add(NewStorageSlot);
        }
    }
	
	OnStorageChangedDelegate.Broadcast(true);
}