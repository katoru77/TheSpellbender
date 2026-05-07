// Copyright Blade Afire Studio - All Rights Reserved.


#include "WorldItem.h"

#include "Item.h"
#include "ItemData.h"
#include "BlueprintLibrary/InventoryFunctionLibrary.h"
#include "Character/QyCharacter.h"
#include "Component/InteractableComponent.h"
#include "Component/StorageComponent.h"


// Sets default values
AWorldItem::AWorldItem()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	InteractableComponent = CreateDefaultSubobject<UInteractableComponent>(TEXT("InteractableComponent"));
}

// Called when the game starts or when spawned
void AWorldItem::BeginPlay()
{
	Super::BeginPlay();

	InteractableComponent->OnInteractDelegate.AddDynamic(this, &ThisClass::OnInteract);
}

// Called every frame
void AWorldItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWorldItem::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (ItemDataClass && ItemDataClass.GetDefaultObject()->ItemMesh)
	{
		Item = NewObject<UItem>(this);
		UItemData* ItemData = NewObject<UItemData>(this, ItemDataClass);
		Item->Initialize(nullptr, ItemData, ItemQuantity, FIntPoint(0, 0), false);
		GetStaticMeshComponent()->SetStaticMesh(Item->ItemData->ItemMesh);
	}
}

void AWorldItem::OnInteract(ACharacter* Interactor)
{
	if (AQyCharacter* QyCharacter = Cast<AQyCharacter>(Interactor))
	{
		if (UInventoryFunctionLibrary::TryAddItemDataClassToStorage(ItemDataClass, QyCharacter->StorageComponent->Storage, ItemQuantity))
		{
			Destroy();
		}
	}
}