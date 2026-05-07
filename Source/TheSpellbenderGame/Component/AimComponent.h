// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "QyCharacterComponent.h"
#include "Components/ActorComponent.h"
#include "AimComponent.generated.h"


class AQyAICharacter;
class UCameraComponent;
class AQyPlayerCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInteractableActorChangedSignature, AActor*, OldActor, AActor*, NewActor);

// Must initialize using InitializeOnChild() on any blueprint subclass.
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class THESPELLBENDERGAME_API UAimComponent : public UQyCharacterComponent
{
	GENERATED_BODY()
public:
	
	UAimComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable)
	void InitializeOnChild(UCameraComponent* InCameraComponent);
	void InteractWithCurrentActor();

	UPROPERTY(BlueprintAssignable)
	FOnInteractableActorChangedSignature OnInteractableActorChangedDelegate;
	
	UPROPERTY(BlueprintReadOnly, Category="CPP")
	UCameraComponent* CameraComponent = nullptr;
	UPROPERTY(BlueprintReadOnly)
	AActor* CurrentInteractableActor = nullptr;

	UFUNCTION(BlueprintCallable)
	bool TryGetLockOnEnemy(TArray<TEnumAsByte<EObjectTypeQuery>> TraceObjectTypes, float SphereRadius, AQyCharacter*& OutLockOnEnemy) const;
	
	UFUNCTION(BlueprintCallable)
	FVector GetAimForwardVector() const;
	UFUNCTION(BlueprintCallable)
	FVector GetAimStartNearPlayer() const;
	UFUNCTION(BlueprintCallable)
	FVector GetAimEndVeryFar() const;
    UFUNCTION(BlueprintCallable)
    FVector GetDirectionAimEndVeryFar() const;
	
	UFUNCTION(BlueprintCallable)
	FRotator GetProjectileRotation(FVector ProjectileBegin) const;
};
