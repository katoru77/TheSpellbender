// Copyright Blade Afire Studio - All Rights Reserved.


#include "SkillGameplayAbility.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "GAS/GameplayEffect/GE_Cooldown.h"
#include "GAS/GameplayEffect/GE_ManaCost.h"
#include "Header/QyGameplayTag.h"
#include "Header/QyMacro.h"
#include "Logging/StructuredLog.h"

void USkillGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	// if (!CastMontage)
	// {
	// 	UE_LOGFMT(QyLog, Error, "{Class}, {Line}: CastMontage is nullptr.", GetClass()->GetName(), __LINE__);
	// 	return;
	// }
	//
	// K2_CommitAbilityCost();
	//
	// // Play montage
	// UAbilityTask_PlayMontageAndWait* PlayMontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, CastMontage, 1.f, StartSection, true);
	// PlayMontageTask->Activate();
	//
	// // Apply casting gameplay effect
	// EffectApplyWhenCastingHandle = BP_ApplyGameplayEffectToOwner(EffectApplyWhenCasting);
	//
	// // Wait for montage notify
	// UAbilityTask_WaitGameplayEvent* WaitGameplayEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, QyTag::TAG_AnimNotify_SkillCast, nullptr, true, true);
	// WaitGameplayEventTask->EventReceived.AddDynamic(this, &USkillGameplayAbility::OnMontageNotifyReceived);
	// WaitGameplayEventTask->Activate();
}

float USkillGameplayAbility::GetFloatStat_Implementation(const FName& FloatStatName)
{
	return 0.f;
}

float USkillGameplayAbility::GetBaseOriCost(FGameplayTag OriType) const
{
	float debug =  OriCost.Contains(OriType) ? OriCost[OriType] : 0;
	return OriCost.Contains(OriType) ? OriCost[OriType] : 0;
}

float USkillGameplayAbility::GetOriCost(FGameplayTag OriType) const
{
	if (GetAttributeSet())
	{
		float debug = GetBaseOriCost(OriType) * GetAttributeSet()->GetOriMultiplier();
		return GetBaseOriCost(OriType) * GetAttributeSet()->GetOriMultiplier();
	}
	return 404.f;
}

FGameplayTag USkillGameplayAbility::GetBaseDominantOriType() const
{
	// ChatGPT ah code
	FGameplayTag MaxType = QyTag::TAG_OriType_Ori; // Default value, change to a valid default if needed
	float MaxValue = -FLT_MAX; // Minimum possible value

	for (const auto& Pair : OriCost)
	{
		if (Pair.Value > MaxValue)
		{
			MaxValue = Pair.Value;
			MaxType = Pair.Key;
		}
	}
	return MaxType;
}

UGameplayEffect* USkillGameplayAbility::GetCostGameplayEffect() const
{
	UGE_ManaCost* GE_ManaCost = NewObject<UGE_ManaCost>();
	GE_ManaCost->Initialize(this);
	
	return GE_ManaCost;
}

void USkillGameplayAbility::ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
	if (UGameplayEffect* CostGE = GetCostGameplayEffect())
	{
		// Always use ApplyGameplayEffect from ASC, because if not, look at the mess below
		GetASC()->ApplyGameplayEffectToSelf(CostGE, 1.f, {});
		
		// // Create the GESpec here to avoid the behavior of ASC to create GESpecs from the GE class default object.
		// // Since we have a dynamic GE here, this would create a GESpec with the base GameplayEffect class, so we
		// // would lose our modifiers. Attention: It is unknown, if this "hack" done here can have drawbacks!
		// // The spec prevents the GE object being collected by the GarbageCollector, since the GE is a UPROPERTY on the spec.
		// FGameplayEffectSpec* GESpec = new FGameplayEffectSpec(CostGE, {}); // "new", since lifetime is managed by a shared ptr within the handle
		// // Wrap it in a handle (the handle owns a shared ptr internally):
		// ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, FGameplayEffectSpecHandle(GESpec));
	}
}

void USkillGameplayAbility::ApplyCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
	UGE_Cooldown* GE_Cooldown = NewObject<UGE_Cooldown>();
	GE_Cooldown->Initialize(CooldownDuration);
	CooldownHandle = ApplyDynamicGameplayEffectToOwner(GE_Cooldown);
}

bool USkillGameplayAbility::CheckCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (const FActiveGameplayEffect* ActiveGameplayEffect = GetASC()->GetActiveGameplayEffect(CooldownHandle))
	{
		return false;
	}
	return true;
}

void USkillGameplayAbility::OnInputTriggered()
{
	GetASC()->TryActivateAbilityByClass(GetClass());
	if (GetCurrentAbilitySpec()->IsActive())
	{
		K2_OnInputTriggered();
	}
}

void USkillGameplayAbility::OnInputPressed()
{
	if (GetCurrentAbilitySpec()->IsActive())
	{
		K2_OnInputPressed();
	}
}

void USkillGameplayAbility::OnInputReleased()
{
	if (GetCurrentAbilitySpec()->IsActive())
	{
		K2_OnInputReleased();
	}
}
