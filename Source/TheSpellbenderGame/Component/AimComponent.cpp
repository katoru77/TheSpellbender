// Copyright Blade Afire Studio - All Rights Reserved.


#include "AimComponent.h"

#include "InteractableComponent.h"
#include "KismetTraceUtils.h"
#include "Animation/AnimInstanceProxy.h"
#include "BlueprintLibrary/GenericBlueprintFunctionLibrary.h"
#include "Camera/CameraComponent.h"
#include "Character/QyCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Data/CharacterData.h"
#include "Header/QyMacro.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Logging/StructuredLog.h"
#include "CollisionQueryParams.h"

UAimComponent::UAimComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UAimComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UAimComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (GETCHARACTERDATA()->Debugging)
	{
		DrawDebugPoint(GetWorld(), GetAimEndVeryFar(), 10.f, FColor::Red, false);
	}

	if (!CameraComponent && GetPlayerController())
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: CameraComponent is nullptr.", GetClass()->GetName(), __LINE__);
		return;
	}

	if (!GetPlayerController())
	{
		return;
	}

	// Line trace param
	FVector CameraLocation = CameraComponent->GetComponentLocation();
	FVector CameraForwardVector = CameraComponent->GetForwardVector();
	FVector TraceEnd = CameraLocation + CameraForwardVector * GETCHARACTERDATA()->InteractRange;
	FHitResult HitResult;
	// Param
	ETraceTypeQuery TraceType = UEngineTypes::ConvertToTraceType(GETCHARACTERDATA()->InteractableTraceChannel);
	static const FName LineTraceSingleName(TEXT("LineTraceSingle"));
	TArray<AActor*> ActorsToIgnore = {};
	UKismetSystemLibrary::LineTraceSingle(
		this,
		CameraLocation,
		TraceEnd,
		TraceType,
		true,
		ActorsToIgnore,
		GETCHARACTERDATA()->Debugging ? EDrawDebugTrace::ForOneFrame : EDrawDebugTrace::None,
		HitResult,
		true);
		// GetWorld()->LineTraceSingleByChannel(HitResult, CameraLocation, TraceEnd, GETCHARACTERDATA()->InteractableTraceChannel, Params);

	// Check if the hit actor is an interactable actor
	AActor* NewInteractableActor = nullptr;
	if (auto debug = HitResult.GetActor())
	{
		if (HitResult.GetActor()->GetComponentByClass<UInteractableComponent>() && HitResult.GetActor() != GetQyCharacter())
		{
			NewInteractableActor = HitResult.GetActor();
		}
	}
	// Notify the UI if the interactable actor changes
	if (NewInteractableActor != CurrentInteractableActor)
    {
		OnInteractableActorChangedDelegate.Broadcast(CurrentInteractableActor, NewInteractableActor);
    }
	// Then set CurrentInteractableActor
	CurrentInteractableActor = NewInteractableActor;
	
}

bool UAimComponent::TryGetLockOnEnemy(TArray<TEnumAsByte<EObjectTypeQuery>> TraceObjectTypes, float SphereRadius, AQyCharacter*& OutLockOnEnemy) const
{
	// Sphere multi trace
	TArray<FHitResult> HitResults;
	TArray<AActor*> ActorsToIgnore = {};
	UKismetSystemLibrary::SphereTraceMultiForObjects(
		this,
		GetAimStartNearPlayer(),
		GetAimEndVeryFar(),
		SphereRadius,
		TraceObjectTypes,
		false,
		ActorsToIgnore,
		GETCHARACTERDATA()->Debugging ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None,
		HitResults,
		true);

	// Add all hit enemy and distance to a map
	TMap<AQyCharacter*, float> EnemyCharacterWithDistanceMap;
	for (const FHitResult& HitResult : HitResults)
	{
		auto debug = HitResult.GetActor();
		if (AQyCharacter* QyCharacter = Cast<AQyCharacter>(HitResult.GetActor()))
		{
			// Use distance from center of the hit sphere to the impact point
			EnemyCharacterWithDistanceMap.Add(QyCharacter, FVector::Distance(HitResult.Location, HitResult.ImpactPoint));
		}
	}
	
	// Get enemy with the closest distance
	AQyCharacter* ClosestEnemy = nullptr;
	float ClosestDistance = FLT_MAX;
	for (const TPair<AQyCharacter*, float>& Pair : EnemyCharacterWithDistanceMap)
	{
		if (Pair.Value < ClosestDistance)
		{
			ClosestEnemy = Pair.Key;
			ClosestDistance = Pair.Value;
		}
	}

	// Return
	if (ClosestEnemy)
	{
		OutLockOnEnemy = ClosestEnemy;
		return true;
	}
	return false;
}

void UAimComponent::InitializeOnChild(UCameraComponent* InCameraComponent)
{
	CameraComponent = InCameraComponent;
}

void UAimComponent::InteractWithCurrentActor()
{
	if (!CameraComponent)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: CameraComponent is nullptr.", GetClass()->GetName(), __LINE__);
		return;
	}

	if (CurrentInteractableActor)
	{
		CurrentInteractableActor->GetComponentByClass<UInteractableComponent>()->OnInteract(GetQyCharacter());
	}
}



FVector UAimComponent::GetAimForwardVector() const
{
	return CameraComponent ? CameraComponent->GetForwardVector() : FVector::ZeroVector;
}

FVector UAimComponent::GetAimStartNearPlayer() const
{
	if (!CameraComponent)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: CameraComponent is nullptr.", GetClass()->GetName(), __LINE__);
		return FVector();
	}

	FVector CameraLocation = CameraComponent->GetComponentLocation();
	FVector CharacterTopLocation = UGenericBlueprintFunctionLibrary::GetCapsuleTopPoint(GetQyCharacter()->GetCapsuleComponent());
	float DistanceToCharacter = FVector::Distance(CameraLocation, CharacterTopLocation);

	// Only estimate, because the top of the character capsule is only close, but not in the camera line
	return CameraComponent->GetComponentLocation() + CameraComponent->GetForwardVector() * DistanceToCharacter;
}

FVector UAimComponent::GetAimEndVeryFar() const
{
	if (GetAIController())
	{
		FVector AimStart = GetQyCharacter()->GetCapsuleComponent()->GetComponentLocation() + FVector(0, 0, 60.f);
		// FVector AimEnd = AimStart + GetQyAICharacter()->GetCapsuleComponent()->GetForwardVector() * VeryFarAwayAimDistance;
		if (GetWorld()->GetFirstPlayerController()->GetPawn())
		{
			FVector AimEnd = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation()+ FVector(0, 0, 60.f);
			return AimEnd;
		}
		return FVector();
	}
	
	if (!CameraComponent)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: CameraComponent is nullptr.", GetClass()->GetName(), __LINE__);
		return FVector();
	}
	
	if (GetPlayerController())
	{
		FVector CameraLocation = CameraComponent->GetComponentLocation();
		FVector CameraForwardVector = CameraComponent->GetForwardVector();
		FVector VeryFarAwayAimPoint = CameraLocation + CameraForwardVector * GETCHARACTERDATA()->VeryFarAwayAimDistance;
		FHitResult HitResult;
		GetWorld()->LineTraceSingleByChannel(HitResult, CameraLocation, VeryFarAwayAimPoint, ECC_Visibility);

		if (HitResult.bBlockingHit)
		{
			return HitResult.Location;
		}
		return VeryFarAwayAimPoint;
	}

	return FVector();
}

FVector UAimComponent::GetDirectionAimEndVeryFar() const
{
	if (!CameraComponent)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: CameraComponent is nullptr.", GetClass()->GetName(), __LINE__);
		return FVector();
	}
	
	if (GetPlayerController())
	{
		FVector CameraLocation = CameraComponent->GetComponentLocation();
		FVector CameraForwardVector = CameraComponent->GetForwardVector();
		FVector VeryFarAwayAimPoint = CameraLocation + CameraForwardVector * GETCHARACTERDATA()->VeryFarAwayAimDistance;
		return VeryFarAwayAimPoint;
	}
	
	if (GetAIController())
	{
		FVector AimStart = GetQyCharacter()->GetCapsuleComponent()->GetComponentLocation() + FVector(0, 0, 60.f);
		// FVector AimEnd = AimStart + GetQyAICharacter()->GetCapsuleComponent()->GetForwardVector() * VeryFarAwayAimDistance;
		FVector AimEnd = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation()+ FVector(0, 0, 60.f);
		return AimEnd;
	}

	return FVector();
}

FRotator UAimComponent::GetProjectileRotation(FVector ProjectileBegin) const
{
	return UKismetMathLibrary::FindLookAtRotation(ProjectileBegin, GetAimEndVeryFar());
}