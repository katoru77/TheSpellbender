// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "QyCharacterComponent.h"
#include "Header/QyGameplayTag.h"
#include "CharacterExtensionComponent.generated.h"

class UItem;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnManaTypeChangedSignature);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEquipmentChangedSignature);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class THESPELLBENDERGAME_API UCharacterExtensionComponent : public UQyCharacterComponent
{
	GENERATED_BODY()
public:
	
	UCharacterExtensionComponent();
	virtual void BeginPlay() override;

	// ORI
	UPROPERTY(BlueprintReadWrite)
	int MaxOriType = 2;
	UPROPERTY(BlueprintReadOnly)
	TArray<FGameplayTag> GrantedOri = {};
	UPROPERTY(BlueprintReadOnly)
	TArray<FGameplayTag> CurrentOri = {};

	UPROPERTY(BlueprintAssignable)
	FOnManaTypeChangedSignature OnManaTypeChangedDelegate;
	UPROPERTY(BlueprintAssignable)
	FOnEquipmentChangedSignature OnEquipmentChangedDelegate;
	
	bool TryAddOriType(FGameplayTag OriType);
	UFUNCTION(BlueprintCallable)
	void GrantManaType(FGameplayTag OriType);
	UFUNCTION(BlueprintCallable)
	void UngrantManaType(FGameplayTag OriType);

	// OBJECT HANDLE
	int MaxNumberOfObject = 2;
	UPROPERTY(BlueprintReadOnly)
	TArray<AActor*> Objects;

	// RESOURCE
	UPROPERTY(BlueprintReadWrite, SaveGame)
	int Gold = 0.f;
	TMap<FGameplayTag, int> OriShards = {};

	// EQUIPMENT
	UPROPERTY(BlueprintReadOnly)
	TMap<FGameplayTag, UItem*> Equipments = {};
};
