// Copyright Blade Afire Studio - All Rights Reserved.


#include "QyGameMode.h"

#include "Character/QyCharacter.h"

void AQyGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	// FWorldDelegates::OnWorldBeginTearDown.AddLambda([this](UWorld* World)
	// {
	// 	this->SaveGame();
	// 	FWorldDelegates::OnWorldBeginTearDown.RemoveAll(this);
	// });

	LoadGame();
}