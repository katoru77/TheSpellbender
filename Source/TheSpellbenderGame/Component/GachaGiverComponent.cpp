// Copyright Blade Afire Studio - All Rights Reserved.


#include "GachaGiverComponent.h"

#include "BlueprintLibrary/GenericBlueprintFunctionLibrary.h"
#include "Header/QyGameplayTag.h"
#include "ItemSystem/Item.h"
#include "ItemSystem/ItemData.h"

UGachaGiverComponent::UGachaGiverComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UGachaGiverComponent::BeginPlay()
{
	Super::BeginPlay();
	
}

bool UGachaGiverComponent::DoGacha(UItem*& OutItem)
{
	float RandomValue = FMath::FRandRange(0.f, 100.f);
	// Always have 100% chance to get common rarity
	TArray<FGameplayTag> PossibleRarities = { QyTag::TAG_Item_Rarity_Common };

	// Choose which rarity to drop
	for (TPair<FGameplayTag, float> Pair : DropRates)
	{
		if (RandomValue <= Pair.Value)
		{
			PossibleRarities.Add(Pair.Key);
		}
	}
	FGameplayTag HighestRarity = UGenericBlueprintFunctionLibrary::GetHighestRarityTag(PossibleRarities);

	// Get the item classes that has the highest rarity
	TArray<TSubclassOf<UItemData>> PossibleItemClasses;
	for (TSubclassOf<UItemData> ItemClass : DropItemClasses)
	{
		if (ItemClass.GetDefaultObject()->Rarity == HighestRarity)
		{
			PossibleItemClasses.Add(ItemClass);
		}
	}
	
	// Pick a random item class from the possible item classes
	if (PossibleItemClasses.Num() == 0)
	{
		OutItem = nullptr;
		return false;
	}
	if (TSubclassOf<UItemData> ItemClass = PossibleItemClasses[FMath::RandRange(0, PossibleItemClasses.Num() - 1)])
	{
		UItem* Item = NewObject<UItem>(this, UItem::StaticClass());
		UItemData* ItemData = NewObject<UItemData>(this, ItemClass);
		Item->Initialize(nullptr, ItemData, 1);
		OutItem = Item;
		return true;
	}

	OutItem = nullptr;
	return false;
}

