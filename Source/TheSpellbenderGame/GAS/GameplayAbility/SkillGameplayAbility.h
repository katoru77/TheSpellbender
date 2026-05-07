// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "SkillGameplayAbility.generated.h"

// Subclass of QyGameplayAbility, for my casting system specific stuff
UCLASS()
class THESPELLBENDERGAME_API USkillGameplayAbility : public UQyGameplayAbility
{
	GENERATED_BODY()
public:

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const override;
	virtual void ApplyCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const override;
	virtual bool CheckCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, FGameplayTagContainer* OptionalRelevantTags) const override;
	
	// Input events
	UFUNCTION()
	void OnInputTriggered();
	UFUNCTION()
	void OnInputPressed();
	UFUNCTION()
	void OnInputReleased();
	UFUNCTION(BlueprintImplementableEvent)
	void K2_OnInputTriggered();
	UFUNCTION(BlueprintImplementableEvent)
	void K2_OnInputPressed();
	UFUNCTION(BlueprintImplementableEvent)
	void K2_OnInputReleased();
	
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void OnCastSkill();
	
    // Property
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="CPP|Property")
    FName SkillName;
    UPROPERTY(EditDefaultsOnly, meta=(ForceInlineRow), BlueprintReadOnly, Category = "CPP|Property")
    TMap<FGameplayTag, float> OriCost;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="CPP|Property")
	float CooldownDuration;
	// Display
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="CPP|Display")
	UTexture2D* SkillIcon;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="CPP|Display")
	TSubclassOf<UUserWidget> SkillDescriptionWidget;

	// Variable
	UPROPERTY()
	mutable FActiveGameplayEffectHandle CooldownHandle;

//~GETTER
	UFUNCTION(BlueprintCallable)
	FGameplayTag GetBaseDominantOriType() const;
	UFUNCTION(BlueprintCallable)
	virtual UGameplayEffect* GetCostGameplayEffect() const override;
	UFUNCTION(BlueprintCallable)
	float GetBaseOriCost(FGameplayTag OriType) const;
	UFUNCTION(BlueprintCallable)
	float GetOriCost(FGameplayTag OriType) const;
	// Override this in child blueprint to provide stat for description widget
	UFUNCTION(BlueprintNativeEvent)
	float GetFloatStat(const FName& FloatStatName);
};
