// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMeshActor.h"
#include "GameFramework/Actor.h"
#include "EarthActor.generated.h"

UCLASS()
class THESPELLBENDERGAME_API AEarthActor : public AStaticMeshActor
{
	GENERATED_BODY()
public:

	AEarthActor();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
};