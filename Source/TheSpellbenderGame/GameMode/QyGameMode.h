// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "EMSActorSaveInterface.h"

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "QyGameMode.generated.h"

class AQyCharacter;
class UCharacterData;

UCLASS()
class THESPELLBENDERGAME_API AQyGameMode : public AGameMode, public IEMSActorSaveInterface
{
	GENERATED_BODY()
public:

	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="QyClasses")
	UCharacterData* CharacterData = nullptr;

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SaveGame();
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void LoadGame();
	// This event is used to set die behavior in each GameMode (if there is multiple)
	UFUNCTION(BlueprintImplementableEvent)
	void OnCharacterDie(AQyCharacter* DiedCharacter);
};
