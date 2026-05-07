// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "GameplayTagContainer.h"

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ItemData.generated.h"

UCLASS(BlueprintType, Blueprintable)
class THESPELLBENDERGAME_API UItemData : public UObject
{
	GENERATED_BODY()
public:

	UItemData();

	// Icon
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CPP|Icon")
	UMaterialInstance* Icon = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CPP|Icon")
	UMaterialInstance* QuickBarIcon = nullptr;

	// Property
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Property")
	FName ItemName = FName();
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Property")
	UStaticMesh* ItemMesh = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Property", meta=(Categories="Item.Type"))
	FGameplayTag Type = FGameplayTag();
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Property", meta=(Categories="Item.Rarity"))
	FGameplayTag Rarity = FGameplayTag();
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Property")
	FIntPoint BlockSize = FIntPoint();
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Property")
	int StackLimit = 1;
};
