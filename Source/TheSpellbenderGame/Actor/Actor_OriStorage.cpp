// Copyright Blade Afire Studio - All Rights Reserved.


#include "Actor_OriStorage.h"

#include "Character/QyCharacter.h"
#include "Component/InteractableComponent.h"
#include "Component/CharacterExtensionComponent.h"
#include "GAS/AbilitySystemComponent/ObjectASC.h"

AActor_OriStorage::AActor_OriStorage()
{
	PrimaryActorTick.bCanEverTick = true;

	ObjectASC = CreateDefaultSubobject<UObjectASC>(TEXT("ObjectASC"));
}

void AActor_OriStorage::BeginPlay()
{
	Super::BeginPlay();
}