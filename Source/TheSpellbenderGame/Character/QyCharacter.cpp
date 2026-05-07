// Fill out your copyright notice in the Description page of Project Settings.


#include "QyCharacter.h"

#include "AIController.h"
#include "QyPlayerController.h"
#include "Component/AimComponent.h"
#include "Component/CharacterExtensionComponent.h"
#include "Component/StorageComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/AbilitySystemComponent/CharacterASC.h"
#include "Header/QyMacro.h"
#include "Logging/StructuredLog.h"

AQyCharacter::AQyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	// Most of the stuff from here was copied from Third Person project

	// Set size for collision capsule
	Capsule = GetCapsuleComponent();
	Capsule->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->GravityScale = 1.75f;
	GetCharacterMovement()->MaxAcceleration = 1500.f;
	GetCharacterMovement()->BrakingFrictionFactor = 1.f;
	GetCharacterMovement()->bUseSeparateBrakingFriction = true;
	GetCharacterMovement()->BrakingFriction = 0.f;
	
	//GetCharacterMovement()->bUseControllerDesiredRotation = true;
	//GetCharacterMovement()->bOrientRotationToMovement = false;

	CharacterASC = CreateDefaultSubobject<UCharacterASC>(TEXT("AbilitySystemComponent"));
	AimComponent = CreateDefaultSubobject<UAimComponent>(TEXT("AimComponent"));
	CharacterExtensionComponent = CreateDefaultSubobject<UCharacterExtensionComponent>(TEXT("CharacterExtensionComponent"));
	StorageComponent = CreateDefaultSubobject<UStorageComponent>(TEXT("StorageComponent"));

	// Equipment
	Helmet = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Helmet"));
	Armor = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Armor"));
	Pant = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Pant"));
	Boot = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Boot"));
	
	Helmet->SetupAttachment(GetMesh());
	Armor->SetupAttachment(GetMesh());
	Pant->SetupAttachment(GetMesh());
	Boot->SetupAttachment(GetMesh());
	
	Helmet->SetLeaderPoseComponent(GetMesh());
	Armor->SetLeaderPoseComponent(GetMesh());
	Pant->SetLeaderPoseComponent(GetMesh());
	Boot->SetLeaderPoseComponent(GetMesh());
}

void AQyCharacter::Restart()
{
	Super::Restart();

	CharacterASC->Reset();
}

AQyPlayerController* AQyCharacter::GetQyPlayerController() const
{
	return Cast<AQyPlayerController>(GetController());
}

AAIController* AQyCharacter::GetAIController() const
{
	return Cast<AAIController>(GetController());
}

UCharacterASC* AQyCharacter::GetCharacterASC() const
{
	return CharacterASC;
}

FGameplayTag AQyCharacter::GetCharacterType() const
{
	if (GetQyPlayerController())
	{
		return QyTag::TAG_CharacterType_Player;
	}
	if (GetAIController())
	{
		return QyTag::TAG_CharacterType_AI;
	}
	return QyTag::TAG_CharacterType_None;
}

bool AQyCharacter::TryDestroyChildComponent(UActorComponent* Component)
{
	auto debug = Component->GetOwner();
	if (this == Component->GetOwner())
	{
		Component->DestroyComponent();
		return true;
	}
	UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: Can't destroy component because it is not a child.", GetClass()->GetName(), __LINE__);
	return false;
}
