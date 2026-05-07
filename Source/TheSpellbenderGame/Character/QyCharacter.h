// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "EMSActorSaveInterface.h"

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Character.h"
#include "Header/QyGameplayTag.h"
#include "QyCharacter.generated.h"

class AAIController;
class AQyAICharacter;
class UStorageComponent;
class UResourceComponent;
class AQyPlayerController;
class UCharacterData;
class UComponentManager;
class UCharacterExtensionComponent;
class UAttributeDelegateComponent;
class UAimComponent;
class UQyAttributeSet;
class UCharacterASC;
class UCharacterGASData;

UCLASS()
class THESPELLBENDERGAME_API AQyCharacter : public ACharacter, public IEMSActorSaveInterface
{
	GENERATED_BODY()
public:

	AQyCharacter();
	virtual void Restart() override;
	
	// Scene component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	UCapsuleComponent* Capsule = nullptr;

	// Equipment
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	USkeletalMeshComponent* Helmet = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	USkeletalMeshComponent* Armor = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	USkeletalMeshComponent* Pant = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	USkeletalMeshComponent* Boot = nullptr;

	// Abstract component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	UCharacterASC* CharacterASC = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	UAimComponent* AimComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	UCharacterExtensionComponent* CharacterExtensionComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	UStorageComponent* StorageComponent;

	UFUNCTION(BlueprintCallable)
	AQyPlayerController* GetQyPlayerController() const;
	UFUNCTION(BlueprintCallable)
	AAIController* GetAIController() const;
	UFUNCTION(BlueprintCallable)
	UCharacterASC* GetCharacterASC() const;
	UFUNCTION(BlueprintCallable)
	FGameplayTag GetCharacterType() const;

	// This function exist because I was trying to destroy widget components, but actor components
	// can't be destroyed unless the parent is doing that
	UFUNCTION(BlueprintCallable)
	bool TryDestroyChildComponent(UActorComponent* Component);
};
