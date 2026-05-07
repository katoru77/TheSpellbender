// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GenericASC.h"
#include "ObjectASC.generated.h"

UCLASS()
class THESPELLBENDERGAME_API UObjectASC : public UGenericASC
{
	GENERATED_BODY()
public:
	
	UObjectASC();
	virtual void BeginPlay() override;
	virtual void Reset() override;

	UPROPERTY(EditAnywhere, meta=(ForceInlineRow), Category="CPP")
	TMap<FGameplayAttribute, float> AttributeValues;
};
