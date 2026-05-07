// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GASBlueprintFunctionLibrary.generated.h"

class UCharacterASC;

DECLARE_DYNAMIC_DELEGATE_TwoParams(FMyOnAttributeChangedSignature, float, OldValue, float, NewValue);

UCLASS()
class THESPELLBENDERGAME_API UGASBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	static void GetTrioAttributeByTag(FGameplayTag AttributeTag, FGameplayAttribute& Attribute, FGameplayAttribute& MaxAttribute, FGameplayAttribute& RegenAttribute);
	UFUNCTION(BlueprintCallable, BlueprintPure)
	static FGameplayTag GetTagByAttribute(const FGameplayAttribute& Attribute);
	UFUNCTION(BlueprintCallable, BlueprintPure)
	static FGameplayTagContainer GetAllManaTypes();

	UFUNCTION(BlueprintCallable, meta=(DefaultToSelf="EventOwner"))
	static void AddOnAttributeChangedDelegate(UObject* EventOwner, UCharacterASC* CharacterASC, FGameplayAttribute GameplayAttribute, FMyOnAttributeChangedSignature BlueprintEvent);
	UFUNCTION(BlueprintCallable, meta=(DefaultToSelf="EventOwner"))
	static void RemoveOnAttributeChangedDelegate(UObject* EventOwner, UCharacterASC* CharacterASC, FGameplayAttribute GameplayAttribute);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	static bool TryGetAnimNotifyTimeByTag(UAnimMontage* Montage, FGameplayTag NotifyTag, float& NotifyTime);
};
