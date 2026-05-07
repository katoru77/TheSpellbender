// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "GammaConverter.generated.h"

UCLASS()
class THESPELLBENDERGAME_API AGammaConverter : public AActor
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CPP")
	FColor InputColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CPP")
	FColor OutputColor;
	
	UFUNCTION(CallInEditor, DisplayName="Inverse Gamma Correction", Category="CPP")
	void InverseGammaCorrection();
};
