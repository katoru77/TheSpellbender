// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "EMSActorSaveInterface.h"

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "QyCharacterComponent.h"
#include "Components/ActorComponent.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "SkillInputComponent.generated.h"

class USkillGameplayAbility;
class UCharacterASC;
class UGenericASC;
class UInputAction;
class AQyPlayerCharacter;
class UQyGameplayAbility;
class AQyCharacter;
struct FInputActionValue;

USTRUCT(BlueprintType)
struct FSkillLayerPosition
{
	GENERATED_BODY()

	// Constructor
	FSkillLayerPosition() {}
	FSkillLayerPosition(FGameplayTag InLayer1, int InLayer2, int InLayer3) : Layer1(InLayer1), Layer2(InLayer2), Layer3(InLayer3) {}
	
	UPROPERTY(BlueprintReadWrite, SaveGame)
	FGameplayTag Layer1 = FGameplayTag::EmptyTag;
	UPROPERTY(BlueprintReadWrite, SaveGame)
	int Layer2 = 0;
	UPROPERTY(BlueprintReadWrite, SaveGame)
	int Layer3 = 0;

	int GetCurrentLayer() const
	{
		if (Layer1 == FGameplayTag::EmptyTag) { return 0; }
		if (Layer2 == 0) { return 1; }
		if (Layer3 == 0) { return 2; }
		return 0;
	}
	
	bool operator==(const FSkillLayerPosition&) const = default;
};


// AI code
FORCEINLINE uint32 GetTypeHash(const FSkillLayerPosition& SkillPosition)
{
	return HashCombine(HashCombine(GetTypeHash(SkillPosition.Layer1), GetTypeHash(SkillPosition.Layer2)), GetTypeHash(SkillPosition.Layer3));
}

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSkillLayerPositionChangedSignature, FSkillLayerPosition, SkillPosition);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSkillInputMapChangedSignature);

UCLASS()
class THESPELLBENDERGAME_API USkillInputComponent : public UQyCharacterComponent, public IEMSCompSaveInterface
{
	GENERATED_BODY()
public:	
	
	USkillInputComponent();
	void InitializeSpellInput();
	void BindAbilityToInputAction(UInputAction* InputAction, USkillGameplayAbility* GameplayAbility);
	
	void Reset(UInputComponent* PlayerInputComponent);
	
	virtual void CPP_ComponentLoaded() override;

	// Delegate
	UPROPERTY(BlueprintAssignable)
	FOnSkillLayerPositionChangedSignature OnSkillLayerPositionChangedDelegate;
	UPROPERTY(BlueprintAssignable)
	FOnSkillInputMapChangedSignature OnSkillInputMapChangedDelegate;
	
	// Properties
	UPROPERTY(BlueprintReadWrite, SaveGame)
	TMap <int, FGameplayTag> OriInputMap;
	UPROPERTY(BlueprintReadOnly, SaveGame)
	TMap<FSkillLayerPosition, TSubclassOf<USkillGameplayAbility>> SkillInputMap;
	
	// Bug: if FSkillLayerPosition is not marked as SaveGame, the above TMap's FSkillLayerPosition key won't be saved
	// The bug is fixed. I just have to mark all property in FSkillLayerPosition with SaveGame.
	// I guess normal USTRUCT variable doesn't need the mark, but struct variable inside TMap does.
	// From now, I will just mark all property in USTRUCT with SaveGame.
	UPROPERTY(BlueprintReadOnly)
	FSkillLayerPosition SkillLayerPosition = FSkillLayerPosition();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int LayerCount = 5;
	UFUNCTION()
	FSkillLayerPosition FindNextEmptyLayer(FGameplayTag OriType) const;
	
	void SpellInputPressed(const FInputActionValue& Value, int KeyPressed);
	void CancelSpell(const FInputActionValue& Value);
	
	// void MainAttackPressed(const FInputActionValue& Value);
	// void MainAttackReleased(const FInputActionValue& Value);
	// void MainAttackTriggered(const FInputActionValue& Value);
	// void SecondaryAttackTriggered(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable)
	void AddSkillClassToLayer(TSubclassOf<USkillGameplayAbility> AbilityClass, FSkillLayerPosition LayerPosition);
	UFUNCTION(BlueprintCallable)
	void RemoveSkillClassFromLayer(FSkillLayerPosition LayerPosition);
	
	// Blueprint utility
	UFUNCTION(BlueprintCallable)
	int FindHighestLayer2() const;

	UCharacterASC* GetCharacterASC() const;
};
