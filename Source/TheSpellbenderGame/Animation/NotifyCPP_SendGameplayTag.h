// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "NotifyCPP_SendGameplayTag.generated.h"

/**
 * 
 */
UCLASS()
class THESPELLBENDERGAME_API UNotifyCPP_SendGameplayTag : public UAnimNotify
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="CPP", meta=(Categories="AnimNotify"))
	FGameplayTag TagToSend;
};
