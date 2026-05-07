// Copyright Blade Afire Studio - All Rights Reserved.


#include "MainWidget.h"

#include "Character/QyCharacter.h"
#include "Character/QyPlayerController.h"
#include "Component/SkillInputComponent.h"
#include "Data/CharacterGASData.h"
#include "GAS/GameplayAbility/QyGameplayAbility.h"
#include "GAS/AbilitySystemComponent/CharacterASC.h"
#include "GAS/AttributeSet/QyAttributeSet.h"

void UMainWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	UCharacterASC* ASC = GetQyCharacter()->GetCharacterASC();
	if (!ASC)
	{
		return;
	}
	
	// Run this once in BeginPlay in case UI delegate binding run after the broadcast
    TArray<FGameplayAbilitySpecHandle> AbilitySpecHandles;
    ASC->GetAllAbilities(AbilitySpecHandles);
	TArray<UQyGameplayAbility*> GameplayAbilities;
	// Convert the array from spec handle to ability pointer
	for (auto SpecHandle : AbilitySpecHandles)
	{
		UQyGameplayAbility* Ability = Cast<UQyGameplayAbility>(ASC->FindAbilitySpecFromHandle(SpecHandle)->GetPrimaryInstance());
		GameplayAbilities.Add(Ability);
	}

	// Ability changed delegate binding
	ASC->OnGiveAbilityDelegate.AddWeakLambda(this, [this](UQyGameplayAbility* Ability)
	{
		BP_RefreshFromBackendData();
	});
	
	// Setting changed delegate binding
	GetQyPlayerController()->OnSettingChangedDelegate.AddDynamic(this, &ThisClass::BP_RefreshFromBackendData);
	
	BP_RefreshFromBackendData();
}
