// Fill out your copyright notice in the Description page of Project Settings.


#include "EarthActor_GAS.h"

#include "GAS/AbilitySystemComponent/CharacterASC.h"

AEarthActor_GAS::AEarthActor_GAS()
{
	PrimaryActorTick.bCanEverTick = true;
	
	QyAbilitySystemComponent = CreateDefaultSubobject<UCharacterASC>(TEXT("AbilitySystemComponent"));
}

void AEarthActor_GAS::BeginPlay()
{
	Super::BeginPlay();
}