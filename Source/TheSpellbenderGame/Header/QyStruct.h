#pragma once

#include "GameplayTagContainer.h"
#include "InputCoreTypes.h"

#include "CoreMinimal.h"
#include "QyStruct.generated.h"

// Wrapper for FGameplayTag TMap so Categories works
USTRUCT(BlueprintType)
struct FWidgetClassesToPush
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta=(ForceInLineRow, Categories="UI.MainWidgetSlot"))
	TMap<FGameplayTag, TSubclassOf<UUserWidget>> WidgetClasses;

	bool IsEmpty() const
	{
		return WidgetClasses.Num() == 0;
	}
};

// Wrapper for FGameplayTag TMap so Categories works
USTRUCT(BlueprintType)
struct FWidgetsToPush
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta=(ForceInLineRow, Categories="UI.MainWidgetSlot"))
	TMap<FGameplayTag, UUserWidget*> Widgets;
};

USTRUCT(BlueprintType)
struct FMainWidgetTabData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="Input"))
    FGameplayTag InputTag = FGameplayTag::EmptyTag;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="UI.MainWidgetTabType"))
	FGameplayTag TabType = FGameplayTag::EmptyTag;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta=(ForceInLineRow, Categories="UI.MainWidgetSlot"))
	TMap<FGameplayTag, TSubclassOf<UUserWidget>> WidgetClasses;
};

USTRUCT(BlueprintType)
struct FAudioData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag SoundTag;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	USoundWave* Sound;
};

USTRUCT(BlueprintType)
struct FIconData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="UI.Icon"))
	FGameplayTag IconTag;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UTexture2D* Icon;
};

USTRUCT(BlueprintType)
struct FWidgetFloatValue : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="UI.WidgetFloatValue"))
	FGameplayTag GameplayTag;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Value;
};

USTRUCT(BlueprintType)
struct FKeyboardIcon : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FKey Key;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UTexture2D* Icon;
};