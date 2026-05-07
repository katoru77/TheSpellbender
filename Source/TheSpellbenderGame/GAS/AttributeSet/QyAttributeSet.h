// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
// This include is for the children
#include "AbilitySystemComponent.h"
#include "QyAttributeSet.generated.h"

// Add a sum macro
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

class AQyCharacter;

UCLASS()
class THESPELLBENDERGAME_API UQyAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	
	UQyAttributeSet();
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	
	// Health attribute
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, Health)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxHealth)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData HealthRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, HealthRegen)

	// Movement
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MovementSpeed;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MovementSpeed)

	// Defense
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData Armor;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, Armor)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MagicResistance;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MagicResistance)

	// Attack
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData AttackSpeed;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, AttackSpeed)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData AttackWindup;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, AttackWindup)
	
	// Ori
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData Ori;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, Ori)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MaxOri;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxOri)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData OriRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, OriRegen)

	// Fire
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData FireOri;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, FireOri)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MaxFireOri;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxFireOri)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData FireOriRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, FireOriRegen)

	// Air
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData AirOri;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, AirOri)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MaxAirOri;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxAirOri)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData AirOriRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, AirOriRegen)
	
	// Earth
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData EarthOri;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, EarthOri)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MaxEarthOri;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxEarthOri)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData EarthOriRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, EarthOriRegen)

	// Dark
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData DarkOri;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, DarkOri)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MaxDarkOri;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxDarkOri)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData DarkOriRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, DarkOriRegen)
	
	// Ori multiplier
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData OriMultiplier;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, OriMultiplier)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MaxOriMultiplier;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxOriMultiplier)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData OriMultiplierRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, OriMultiplierRegen)

	// Ori push and pull rate
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData OriPullRate;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, OriPullRate)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData OriPushRate;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, OriPushRate)
	
	// Stamina attribute	
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, Stamina)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxStamina)
	UPROPERTY(BlueprintReadWrite)
	FGameplayAttributeData StaminaRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, StaminaRegen)

	UFUNCTION(BlueprintCallable)
	float GetWindupTime() const;
	UFUNCTION(BlueprintCallable)
	float GetAttackTimer() const;
	
	AQyCharacter* GetQyCharacter() const;
};