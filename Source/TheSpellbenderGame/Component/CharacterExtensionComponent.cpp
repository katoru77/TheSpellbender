// Copyright Blade Afire Studio - All Rights Reserved.


#include "CharacterExtensionComponent.h"

UCharacterExtensionComponent::UCharacterExtensionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	
	CurrentOri = { QyTag::TAG_OriType_Ori, QyTag::TAG_OriType_Fire, QyTag::TAG_OriType_Earth };
}


void UCharacterExtensionComponent::BeginPlay()
{
	Super::BeginPlay();

	GrantManaType(QyTag::TAG_OriType_Ori);
	GrantManaType(QyTag::TAG_OriType_Fire);
	GrantManaType(QyTag::TAG_OriType_Earth);
}

bool UCharacterExtensionComponent::TryAddOriType(FGameplayTag OriType)
{
	// +1 because base Ori doesn't count
	if (CurrentOri.Num() >= MaxOriType + 1)
	{
		return false;
	}
	CurrentOri.Add(OriType);
	OnManaTypeChangedDelegate.Broadcast();
	return true;
}

void UCharacterExtensionComponent::GrantManaType(FGameplayTag OriType)
{
	GrantedOri.AddUnique(OriType);
	OnManaTypeChangedDelegate.Broadcast();
}

void UCharacterExtensionComponent::UngrantManaType(FGameplayTag OriType)
{
	GrantedOri.Remove(OriType);
	OnManaTypeChangedDelegate.Broadcast();
}
