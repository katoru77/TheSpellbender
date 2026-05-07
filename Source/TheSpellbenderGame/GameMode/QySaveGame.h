// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "QySaveGame.generated.h"

/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UQySaveGame : public USaveGame
{
	GENERATED_BODY()
public:

	UPROPERTY()
	TMap<FString, float> FloatSaveData;
	UPROPERTY()
	TMap<FString, int> IntSaveData;
	UPROPERTY()
	TMap<FString, FString> StringSaveData;
	UPROPERTY()
	TMap<FString, FVector> VectorSaveData;
};
