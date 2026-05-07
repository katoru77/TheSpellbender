// Copyright Blade Afire Studio - All Rights Reserved.


#include "ObjectASC.h"

#include "GAS/AttributeSet/QyAttributeSet.h"
#include "GAS/GameplayEffect/GE_OriRegen.h"

class UDataSubsystem;
class UGE_OriRegen;

UObjectASC::UObjectASC()
{
	PrimaryComponentTick.bCanEverTick = true;

	
}

void UObjectASC::BeginPlay()
{
	Super::BeginPlay();
}

void UObjectASC::Reset()
{
	Super::Reset();

	// Set base attribute values
	for (const TPair<FGameplayAttribute, float>& AttributePair : AttributeValues)
	{
		FGameplayAttribute Attribute = AttributePair.Key;
		float AttributeValue = AttributePair.Value;
		if (HasAttributeSetForAttribute(Attribute))
		{
			SetNumericAttributeBase(Attribute, AttributeValue);
		}
	}
}
