// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Header/QyGameplayTag.h"
#include "UObject/Object.h"
#include "AIData.generated.h"


UCLASS()
class THESPELLBENDERGAME_API UAIData : public UObject
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CPP", meta = (Categories = "AI.Data.SmartLevel"))
	FGameplayTag SmartLevel = QyTag::TAG_AI_Data_SmartLevel_1;
};