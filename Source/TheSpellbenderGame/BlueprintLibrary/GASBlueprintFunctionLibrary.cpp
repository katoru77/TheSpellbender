// Copyright Blade Afire Studio - All Rights Reserved.


#include "GASBlueprintFunctionLibrary.h"

#include "Animation/NotifyCPP_SendGameplayTag.h"
#include "GAS/AbilitySystemComponent/CharacterASC.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "Header/QyGameplayTag.h"
#include "Header/QyMacro.h"
#include "Logging/StructuredLog.h"

void UGASBlueprintFunctionLibrary::GetTrioAttributeByTag(FGameplayTag AttributeTag, FGameplayAttribute& Attribute, FGameplayAttribute& MaxAttribute, FGameplayAttribute& RegenAttribute)
{
	// hardcoded
	if (AttributeTag == QyTag::TAG_AttributeType_Health)
	{
		Attribute = UQyAttributeSet::GetHealthAttribute();
		MaxAttribute = UQyAttributeSet::GetMaxHealthAttribute();
		RegenAttribute = UQyAttributeSet::GetHealthRegenAttribute();
		return;
	}
	if (AttributeTag == QyTag::TAG_OriType_Ori)	
	{
		Attribute = UQyAttributeSet::GetOriAttribute();
		MaxAttribute = UQyAttributeSet::GetMaxOriAttribute();
		RegenAttribute = UQyAttributeSet::GetOriRegenAttribute();
		return;
	}
	if (AttributeTag == QyTag::TAG_OriType_Fire)
	{
		Attribute = UQyAttributeSet::GetFireOriAttribute();
		MaxAttribute = UQyAttributeSet::GetMaxFireOriAttribute();
		RegenAttribute = UQyAttributeSet::GetFireOriRegenAttribute();
		return;
	}
	if (AttributeTag == QyTag::TAG_OriType_Earth)
	{
		Attribute = UQyAttributeSet::GetEarthOriAttribute();
		MaxAttribute = UQyAttributeSet::GetMaxEarthOriAttribute();
		RegenAttribute = UQyAttributeSet::GetEarthOriRegenAttribute();
		return;
	}
	if (AttributeTag == QyTag::TAG_OriType_Air)
	{
		Attribute = UQyAttributeSet::GetAirOriAttribute();
		MaxAttribute = UQyAttributeSet::GetMaxAirOriAttribute();
		RegenAttribute = UQyAttributeSet::GetAirOriRegenAttribute();
		return;
	}
	if (AttributeTag == QyTag::TAG_OriType_Dark)
	{
		Attribute = UQyAttributeSet::GetDarkOriAttribute();
		MaxAttribute = UQyAttributeSet::GetMaxDarkOriAttribute();
		RegenAttribute = UQyAttributeSet::GetDarkOriRegenAttribute();
		return;
	}
}

FGameplayTag UGASBlueprintFunctionLibrary::GetTagByAttribute(const FGameplayAttribute& Attribute)
{
	// hardcoded
	if (Attribute == UQyAttributeSet::GetHealthAttribute()) { return QyTag::TAG_AttributeType_Health; }
	if (Attribute == UQyAttributeSet::GetMaxHealthAttribute()) { return QyTag::TAG_AttributeType_Health; }
	if (Attribute == UQyAttributeSet::GetHealthRegenAttribute()) { return QyTag::TAG_AttributeType_Health; }
	
	if (Attribute == UQyAttributeSet::GetOriAttribute()) { return QyTag::TAG_OriType_Ori; }
	if (Attribute == UQyAttributeSet::GetMaxOriAttribute()) { return QyTag::TAG_OriType_Ori; }
	if (Attribute == UQyAttributeSet::GetOriRegenAttribute()) { return QyTag::TAG_OriType_Ori; }
	
	if (Attribute == UQyAttributeSet::GetFireOriAttribute()) { return QyTag::TAG_OriType_Fire; }
	if (Attribute == UQyAttributeSet::GetMaxFireOriAttribute()) { return QyTag::TAG_OriType_Fire; }
	if (Attribute == UQyAttributeSet::GetFireOriRegenAttribute()) { return QyTag::TAG_OriType_Fire; }
	
	if (Attribute == UQyAttributeSet::GetEarthOriAttribute()) { return QyTag::TAG_OriType_Earth; }
	if (Attribute == UQyAttributeSet::GetMaxEarthOriAttribute()) { return QyTag::TAG_OriType_Earth; }
	if (Attribute == UQyAttributeSet::GetEarthOriRegenAttribute()) { return QyTag::TAG_OriType_Earth; }
	
	if (Attribute == UQyAttributeSet::GetAirOriAttribute()) { return QyTag::TAG_OriType_Air; }
	if (Attribute == UQyAttributeSet::GetMaxAirOriAttribute()) { return QyTag::TAG_OriType_Air; }
	if (Attribute == UQyAttributeSet::GetAirOriRegenAttribute()) { return QyTag::TAG_OriType_Air; }

	if (Attribute == UQyAttributeSet::GetDarkOriAttribute()) { return QyTag::TAG_OriType_Dark; }
	if (Attribute == UQyAttributeSet::GetMaxDarkOriAttribute()) { return QyTag::TAG_OriType_Dark; }
	if (Attribute == UQyAttributeSet::GetDarkOriRegenAttribute()) { return QyTag::TAG_OriType_Dark; }
	
	return FGameplayTag();
}

FGameplayTagContainer UGASBlueprintFunctionLibrary::GetAllManaTypes()
{
	TArray<FGameplayTag> AllManaTypesArray = {
		QyTag::TAG_OriType_Ori,
		QyTag::TAG_OriType_Fire,
		QyTag::TAG_OriType_Earth,
		QyTag::TAG_OriType_Air,
		QyTag::TAG_OriType_Dark
	};
	return FGameplayTagContainer::CreateFromArray(AllManaTypesArray);
}

void UGASBlueprintFunctionLibrary::AddOnAttributeChangedDelegate(UObject* EventOwner, UCharacterASC* CharacterASC, FGameplayAttribute GameplayAttribute, FMyOnAttributeChangedSignature BlueprintEvent)
{
	if (GameplayAttribute == FGameplayAttribute())
	{
		UE_LOG(LogTemp, Error, TEXT("GameplayAttribute is not set in %s"), *CharacterASC->GetName());
		return;
	}
	
	auto debug = CharacterASC->GetGameplayAttributeValueChangeDelegate(GameplayAttribute);
	FDelegateHandle DelegateHandle = CharacterASC->GetGameplayAttributeValueChangeDelegate(GameplayAttribute).AddWeakLambda(EventOwner, [BlueprintEvent](const FOnAttributeChangeData& Data)
	 {
		 BlueprintEvent.Execute(Data.OldValue, Data.NewValue);
	});

	// Set attribute with its own value, so the widget would be updated
	if (CharacterASC->QyAttributeSet)
	{
		CharacterASC->SetNumericAttributeBase(GameplayAttribute, CharacterASC->GetNumericAttributeBase(GameplayAttribute));
	}
}

void UGASBlueprintFunctionLibrary::RemoveOnAttributeChangedDelegate(UObject* EventOwner, UCharacterASC* CharacterASC, FGameplayAttribute GameplayAttribute)
{
	auto debug = CharacterASC->GetGameplayAttributeValueChangeDelegate(GameplayAttribute).RemoveAll(EventOwner);
	return;
}

bool UGASBlueprintFunctionLibrary::TryGetAnimNotifyTimeByTag(UAnimMontage* Montage, FGameplayTag NotifyTag, float& NotifyTime)
{
	NotifyTime = 0.f;
	
	// Find the first notify with EndWindupNotifyTag
	FAnimNotifyEvent* FoundNotifyEvent = Montage->Notifies.FindByPredicate(
	[&](const FAnimNotifyEvent& Event)
	{
		if (UNotifyCPP_SendGameplayTag* Notify = Cast<UNotifyCPP_SendGameplayTag>(Event.Notify))
		{
			return Notify->TagToSend == NotifyTag;
		}
		return false;
	});
	
	// Don't attack if there isn't a notify event
	if (!FoundNotifyEvent)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: NotifyTag not found in Montage.", ThisClass::StaticClass()->GetName(), __LINE__);
		return false;
	}

	NotifyTime = FoundNotifyEvent->GetTriggerTime();
	return true;
}
