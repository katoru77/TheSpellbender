// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GameplayTagContainer.h"
#include "Header/QyGameplayTag.h"
#include "QyAIController.generated.h"

class UAIData;

UCLASS()
class THESPELLBENDERGAME_API AQyAIController : public AAIController
{
	GENERATED_BODY()
public:

	AQyAIController();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(BlueprintReadWrite, Category="CPP", meta=(ExposeOnSpawn="true", Categories="AI.Data.SmartLevel"))
	FGameplayTag SmartLevel = QyTag::TAG_AI_Data_SmartLevel_1;
};
