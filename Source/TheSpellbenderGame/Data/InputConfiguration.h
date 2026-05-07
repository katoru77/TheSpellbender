// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "GameplayTagContainer.h"

#include "CoreMinimal.h"
#include "InputConfiguration.generated.h"

class UInputMappingContext;
class UInputAction;

/*
 * Primary actions for configuration:
 * - Move
 * - Look
 */
USTRUCT(BlueprintType)
struct FIMCArray
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UInputMappingContext*> MappingContextArray;
};

UCLASS()
class THESPELLBENDERGAME_API UInputConfiguration : public UDataAsset
{
	GENERATED_BODY()

public:
	// Hardcode Input.IMCState.Global to be global IMC array
	UPROPERTY(EditDefaultsOnly, meta=(ForceInlineRow, Categories="Input.IMCState"))
	TMap<FGameplayTag, FIMCArray> MappingContextMap;
	UPROPERTY(EditDefaultsOnly, meta=(ForceInlineRow, Categories="Input"))
	TMap<FGameplayTag, UInputAction*> InputActionMap;

	UInputAction* FindActionFromTag(const FGameplayTag& Tag);
	UFUNCTION(BlueprintCallable)
	UInputAction* FindActionFromSkillIndex(int SkillIndex) const;
};