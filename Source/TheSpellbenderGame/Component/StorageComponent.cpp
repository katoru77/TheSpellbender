// Copyright Blade Afire Studio - All Rights Reserved.


#include "StorageComponent.h"

#include "Character/QyCharacter.h"
#include "ItemSystem/Storage.h"

UStorageComponent::UStorageComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	Storage = CreateDefaultSubobject<UStorage>(TEXT("Storage"));
}


void UStorageComponent::BeginPlay()
{
	Super::BeginPlay();

	Storage = NewObject<UStorage>(this, UStorage::StaticClass());
	Storage->Initialize(BaseStorageSize);
}

