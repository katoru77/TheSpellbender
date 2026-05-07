// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AttributeSet/QyAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "BlueprintLibrary/GASBlueprintFunctionLibrary.h"
#include "Character/QyCharacter.h"
#include "Component/CharacterExtensionComponent.h"
#include "GameMode/QyGameMode.h"

UQyAttributeSet::UQyAttributeSet()
{
}

void UQyAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	FGameplayTag AttributeTag = UGASBlueprintFunctionLibrary::GetTagByAttribute(Attribute);

	if (AttributeTag == FGameplayTag())
	{
		return;
	}
	
	FGameplayAttribute CurrentAttribute;
	FGameplayAttribute MaxAttribute;
	FGameplayAttribute AttributeRegen;
	UGASBlueprintFunctionLibrary::GetTrioAttributeByTag(AttributeTag, CurrentAttribute, MaxAttribute, AttributeRegen);
	
	// Clamp all attribute that have trio to max value
	if (MaxAttribute.GetNumericValue(this) != 0.f)
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, MaxAttribute.GetNumericValue(this));
	}

	// Set all Ori types that is not current to 0
	if (GetQyCharacter())
	{
		FGameplayTagContainer AllOriTypes = UGASBlueprintFunctionLibrary::GetAllManaTypes();
		// Check if the Tag is an Ori Tag
		if (AllOriTypes.HasTag(AttributeTag))
		{
			// Only terminate the Current and Regen, leave out the Max
			if (Attribute == CurrentAttribute || Attribute == AttributeRegen)
			{
				// Check if attribute is current in CharacterExtensionComponent
				if (!GetQyCharacter()->CharacterExtensionComponent->CurrentOri.Contains(AttributeTag))
				{
					NewValue = 0.f;
				}
			}
		}
	}
}

void UQyAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		if (NewValue <= 0.f)
		{
			// This is where the character dies
			Cast<AQyGameMode>(GetWorld()->GetAuthGameMode())->OnCharacterDie(GetQyCharacter());
		}
	}
}

float UQyAttributeSet::GetWindupTime() const
{
	return (1 / GetAttackSpeed()) * GetAttackWindup();
}

float UQyAttributeSet::GetAttackTimer() const
{
	return (1 / GetAttackSpeed()) * (1 - GetAttackWindup());
}

AQyCharacter* UQyAttributeSet::GetQyCharacter() const
{
	if (!GetOwningAbilitySystemComponent()) { return nullptr; }
	return Cast<AQyCharacter>(GetOwningAbilitySystemComponent()->GetOwnerActor());
}
