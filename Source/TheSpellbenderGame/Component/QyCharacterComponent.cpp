// Copyright Blade Afire Studio - All Rights Reserved.


#include "QyCharacterComponent.h"

#include "Character/QyCharacter.h"
#include "Character/QyPlayerController.h"
#include "GameFramework/Character.h"
#include "Runtime/AIModule/Classes/AIController.h"

class AQyGameMode;

UQyCharacterComponent::UQyCharacterComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

AController* UQyCharacterComponent::GetController() const
{
	if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
	{
		return Character->GetController();
	}
	if (AController* Controller = Cast<AController>(GetOwner()))
	{
		return Controller;
	}
	return nullptr;
}

APlayerController* UQyCharacterComponent::GetPlayerController() const
{
	return Cast<APlayerController>(GetController());
}

AAIController* UQyCharacterComponent::GetAIController() const
{
	return Cast<AAIController>(GetController());
}

AQyCharacter* UQyCharacterComponent::GetQyCharacter() const
{
	if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
	{
		return Cast<AQyCharacter>(Character);
	}
	if (AController* Controller = Cast<AController>(GetOwner()))
	{
		return Cast<AQyCharacter>(Controller->GetPawn());
	}
	return nullptr;
}

AQyPlayerController* UQyCharacterComponent::GetQyPlayerController() const
{
	return Cast<AQyPlayerController>(GetController());
}
