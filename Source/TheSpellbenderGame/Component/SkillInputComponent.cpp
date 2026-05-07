// Copyright Blade Afire Studio - All Rights Reserved.


#include "SkillInputComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "PlayerMappableKeySettings.h"
#include "BlueprintLibrary/GenericBlueprintFunctionLibrary.h"
#include "Character/QyCharacter.h"
#include "Character/QyPlayerController.h"
#include "Data/CharacterData.h"
#include "Data/InputConfiguration.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "GAS/AbilitySystemComponent/CharacterASC.h"
#include "GAS/GameplayAbility/SkillGameplayAbility.h"
#include "Header/QyGameplayTag.h"
#include "Header/QyMacro.h"
#include "Logging/StructuredLog.h"

class UInputMappingContext;
class UEnhancedInputLocalPlayerSubsystem;

USkillInputComponent::USkillInputComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void USkillInputComponent::InitializeSpellInput()
{
	if (!GETCHARACTERDATA()->InputConfiguration)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: InputConfiguration is nullptr.", GetClass()->GetName(), __LINE__);
		return;
	}
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(GetPlayerController()->InputComponent);
	// Bind spell inputs
	EnhancedInputComponent->BindAction(GETCHARACTERDATA()->InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Skill_1), ETriggerEvent::Started, this, &ThisClass::SpellInputPressed, 1);
	EnhancedInputComponent->BindAction(GETCHARACTERDATA()->InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Skill_2), ETriggerEvent::Started, this, &ThisClass::SpellInputPressed, 2);
	EnhancedInputComponent->BindAction(GETCHARACTERDATA()->InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Skill_3), ETriggerEvent::Started, this, &ThisClass::SpellInputPressed, 3);
	EnhancedInputComponent->BindAction(GETCHARACTERDATA()->InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Skill_4), ETriggerEvent::Started, this, &ThisClass::SpellInputPressed, 4);
	EnhancedInputComponent->BindAction(GETCHARACTERDATA()->InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Skill_5), ETriggerEvent::Started, this, &ThisClass::SpellInputPressed, 5);
	EnhancedInputComponent->BindAction(GETCHARACTERDATA()->InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Skill_Cancel), ETriggerEvent::Started, this, &ThisClass::CancelSpell);

	// Bind attack and block as MainAttack and SecondaryAttack defaults, can be dynamically changed to spells later
	// Called CancelSpell because it does the same thing
	CancelSpell({});

	// // For now, just assign a key to each OriType
	// for (auto OriTag : GetQyPlayerCharacter()->GetCharacterASC()->AllOriTypes.GetGameplayTagArray())
	// {
	// 	OriInputMap.Add(OriInputMap.Num() + 1, OriTag);
	// }
}

void USkillInputComponent::BindAbilityToInputAction(UInputAction* InputAction, USkillGameplayAbility* GameplayAbility)
{
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(GetPlayerController()->InputComponent);
	
	// Remove all existing bindings for InputAction
	// "You must not mutate the container while you’re iterating over it." GPT said
	TArray<uint32> HandleToRemove;
	for (const TUniquePtr<FEnhancedInputActionEventBinding>& Event : EnhancedInputComponent->GetActionEventBindings())
	{
		if (Event->GetAction() == InputAction)
			HandleToRemove.Add(Event->GetHandle());
	}
	for (uint32 Handle : HandleToRemove)
	{
		EnhancedInputComponent->RemoveBindingByHandle(Handle);
	}
	
	// Add InputAction's bindings for the GameplayAbility
	EnhancedInputComponent->BindAction(InputAction, ETriggerEvent::Triggered, GameplayAbility, &USkillGameplayAbility::OnInputTriggered);
	EnhancedInputComponent->BindAction(InputAction, ETriggerEvent::Started, GameplayAbility, &USkillGameplayAbility::OnInputPressed);
	EnhancedInputComponent->BindAction(InputAction, ETriggerEvent::Completed, GameplayAbility, &USkillGameplayAbility::OnInputReleased);
}

void USkillInputComponent::Reset(UInputComponent* PlayerInputComponent)
{
	// UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	// EnhancedInputComponent->ClearBindingsForObject(this);
	
	FInputActionValue Value;
	CancelSpell({});
}

void USkillInputComponent::CPP_ComponentLoaded()
{
	// Remove all the pair with empty key
	for (int i = 1; i <= 99; i++) { SkillInputMap.Remove(FSkillLayerPosition()); }
	
	// Add this to reset the SkillLayerPosition to 0, can't remove SaveGame specifier because of the bug
	SkillLayerPosition = FSkillLayerPosition();
}

FSkillLayerPosition USkillInputComponent::FindNextEmptyLayer(FGameplayTag OriType) const
{
	// Find the next empty layer
	for (int i = 1; i <= LayerCount; i++)
	{
		for (int j = 1; j <= LayerCount; j++)
		{
			if (SkillInputMap.Find(FSkillLayerPosition(OriType, i, j)) == nullptr)
			{
				return FSkillLayerPosition(OriType, i, j);
			}
		}
	}
	return FSkillLayerPosition();
}

void USkillInputComponent::SpellInputPressed(const FInputActionValue& Value, int KeyPressed)
{
	// If the controller is not possessed or the character is on dead timer
	if (!GetQyCharacter()) { return; }
	
	// if (GetCharacterASC()->GetCastingState() != QyTag::TAG_CastingState_NotCasting)
	// {
	// 	// pass value in just for the parameter
	// 	CancelSpell({});
	// }
	
	// If 
	if (SkillLayerPosition.GetCurrentLayer() == 0)
	{
		if (GetCharacterASC()->GetCastingState() == QyTag::TAG_CastingState_Casting)
		{
			CancelSpell({});
		}
		
		if (OriInputMap.Find(KeyPressed) != nullptr)
		{
			SkillLayerPosition.Layer1 = *OriInputMap.Find(KeyPressed);
		}
		
		// Update the UI
		OnSkillLayerPositionChangedDelegate.Broadcast(SkillLayerPosition);
	}
	
	// If not trigger any skill, move to the next layer
	else if (SkillLayerPosition.GetCurrentLayer() == 1)
	{
		SkillLayerPosition.Layer2 = KeyPressed;
		
		// Update the UI
		OnSkillLayerPositionChangedDelegate.Broadcast(SkillLayerPosition);
	}

	// If trigger a skill, go back to layer 0
	else if (SkillLayerPosition.GetCurrentLayer() == 2)
	{
		SkillLayerPosition.Layer3 = KeyPressed;
		// Trigger the skill
		if (!SkillInputMap.Find(SkillLayerPosition))
		{
			UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: No ability found in the layer map.", GetClass()->GetName(), __LINE__);
			// Update the UI
			CancelSpell({});
			return;
		}
		TSubclassOf<UQyGameplayAbility> AbilityClass = *SkillInputMap.Find(SkillLayerPosition);
		// GetQyCharacter()->GetCharacterASC()->TryActivateAbility(QyGameplayAbility->GetCurrentAbilitySpecHandle());
		// // Update the UI
		// CancelSpell({}});

		// Bind casting ability to MainAttack input action
		BindAbilityToInputAction(GETCHARACTERDATA()->InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Skill_MainAttack),
			GetCharacterASC()->GetSkillAbilityInstanceFromClass(AbilityClass));
		
		GetCharacterASC()->SetCastingState(QyTag::TAG_CastingState_Casting, AbilityClass);
		// Update the UI
		OnSkillLayerPositionChangedDelegate.Broadcast(SkillLayerPosition);
	}
}  

void USkillInputComponent::CancelSpell(const FInputActionValue& Value)
{
	// If the controller is not possessed or the character is on dead timer
	if (!GetQyCharacter()) { return; }

	// Bind attack and block as MainAttack and SecondaryAttack defaults, can be dynamically changed to spells later
	BindAbilityToInputAction(GETCHARACTERDATA()->InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Skill_MainAttack),
		GetCharacterASC()->GetSkillAbilityInstanceFromClass(GETCHARACTERDATA()->MainAttackAbility));
	BindAbilityToInputAction(GETCHARACTERDATA()->InputConfiguration->FindActionFromTag(QyTag::TAG_Input_Skill_SecondaryAttack),
		GetCharacterASC()->GetSkillAbilityInstanceFromClass(GETCHARACTERDATA()->SecondaryAttackAbility));
	
	SkillLayerPosition = FSkillLayerPosition();
	OnSkillLayerPositionChangedDelegate.Broadcast(SkillLayerPosition);
	GetCharacterASC()->SetCastingState(QyTag::TAG_CastingState_NotCasting);
}

// void USkillInputComponent::MainAttackPressed(const FInputActionValue& Value)
// {
// 	// If the controller is not possessed or the character is on dead timer
// 	if (!GetQyCharacter()) { return; }
// 	if (GetCharacterASC()->GetCastingState() != QyTag::TAG_CastingState_Casting)
// 	{
// 		return;
// 	}
//
// 	// Activating the ability for GAS purpose, but not actually using it, the real code should be in OnMainAttackPressed
// 	// Can fail if can't activate the ability
// 	if (GetCharacterASC()->TryActivateCastingAbility())
// 	{
// 		// Trigger OnMainAttackPressed in casting ability
// 		if (USkillGameplayAbility* SkillAbility = GetCharacterASC()->GetCastingAbilityInstance())
// 		{ SkillAbility->K2_OnInputPressed(); }
// 	}
// }
//
// void USkillInputComponent::MainAttackReleased(const FInputActionValue& Value)
// {
// 	// If the controller is not possessed or the character is on dead timer
// 	if (!GetQyCharacter()) { return; }
// 	if (GetCharacterASC()->GetCastingState() != QyTag::TAG_CastingState_Casting) { return; }
//
// 	// Trigger OnMainAttackReleased in casting ability
// 	if (USkillGameplayAbility* SkillAbility = GetCharacterASC()->GetCastingAbilityInstance())
// 	{ SkillAbility->K2_OnInputReleased(); }
// }
//
// void USkillInputComponent::MainAttackTriggered(const FInputActionValue& Value)
// {
// 	// If the controller is not possessed or the character is on dead timer
// 	if (!GetQyCharacter()) { return; }
// 	if (GetCharacterASC()->GetCastingState() == QyTag::TAG_CastingState_Casting) { return; }
//
// 	if (GETCHARACTERDATA()->MainAttackAbility)
// 	{
// 		GetCharacterASC()->TryActivateAbilityByClass(GETCHARACTERDATA()->MainAttackAbility);
// 	}
// }
//
// void USkillInputComponent::SecondaryAttackTriggered(const FInputActionValue& Value)
// {
// 	// If the controller is not possessed or the character is on dead timer
// 	if (!GetQyCharacter()) { return; }
// 	if (GetCharacterASC()->GetCastingState() == QyTag::TAG_CastingState_Casting) { return; }
//
// 	if (GETCHARACTERDATA()->SecondaryAttackAbility)
// 	{
// 		GetCharacterASC()->TryActivateAbilityByClass(GETCHARACTERDATA()->SecondaryAttackAbility);
// 	}
// }

void USkillInputComponent::AddSkillClassToLayer(TSubclassOf<USkillGameplayAbility> AbilityClass, FSkillLayerPosition LayerPosition)
{
	SkillInputMap.Add(LayerPosition, AbilityClass);
	OnSkillInputMapChangedDelegate.Broadcast();
}

void USkillInputComponent::RemoveSkillClassFromLayer(FSkillLayerPosition LayerPosition)
{
	SkillInputMap.Remove(LayerPosition);
	OnSkillInputMapChangedDelegate.Broadcast();
}

int USkillInputComponent::FindHighestLayer2() const
{
	int HighestLayer2 = 0;
	for (TPair<FSkillLayerPosition, TSubclassOf<UQyGameplayAbility>> Pair : SkillInputMap)
	{
		if (Pair.Key.Layer2 > HighestLayer2)
		{
			HighestLayer2 = Pair.Key.Layer2;
		}
	}
	return HighestLayer2;
}

UCharacterASC* USkillInputComponent::GetCharacterASC() const
{
	return Cast<UCharacterASC>(GetQyCharacter()->GetCharacterASC());
}


