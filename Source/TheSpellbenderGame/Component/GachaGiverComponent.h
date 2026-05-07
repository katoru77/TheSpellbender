// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "GachaGiverComponent.generated.h"


class UItem;
class UItemData;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class THESPELLBENDERGAME_API UGachaGiverComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	
	UGachaGiverComponent();
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	int CurrentPity = 0;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	int PityThreshold = 0;
	// Drop rate is in percentage
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP", meta=(ForceInLineRow, Categories="Item.Rarity"))
	TMap <FGameplayTag, float> DropRates;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	TArray <TSubclassOf<UItemData>> DropItemClasses;
	UFUNCTION(BlueprintCallable)
	bool DoGacha(UItem*& OutItem);
};