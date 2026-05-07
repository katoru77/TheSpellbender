// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "EMSCompSaveInterface.h"

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "QyCharacterComponent.generated.h"


class AQyPlayerController;
class AAIController;
class UCharacterData;
class AQyCharacter;
class AQyPlayerCharacter;
class AQyAICharacter;

// Character component is a base class with some getter function
// Those functions work in both situations where the component is attached to a character or a controller
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class THESPELLBENDERGAME_API UQyCharacterComponent : public UActorComponent
{
	GENERATED_BODY()
public:

	UQyCharacterComponent();

	AController* GetController() const;
	APlayerController* GetPlayerController() const;
	AAIController* GetAIController() const;
	
	AQyCharacter* GetQyCharacter() const;
	AQyPlayerController* GetQyPlayerController() const;
};
