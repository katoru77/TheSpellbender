// Copyright Blade Afire Studio - All Rights Reserved.


#include "GA_BaseAttack.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Animation/NotifyCPP_SendGameplayTag.h"
#include "AnimNotifies/AnimNotify_PlayMontageNotify.h"
#include "GAS/AttributeSet/QyAttributeSet.h"
#include "GAS/GameplayEffect/GE_DynamicGiveGameplayTag.h"
#include "Header/QyGameplayTag.h"
#include "Header/QyMacro.h"
#include "Logging/StructuredLog.h"

void UGA_BaseAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	K2_CommitAbilityCost();

	if (!AttackMontage) { return; }

	// Find the first notify with EndWindupNotifyTag
	FAnimNotifyEvent* FoundNotifyEvent = AttackMontage->Notifies.FindByPredicate(
	[&](const FAnimNotifyEvent& Event)
	{
		if (UNotifyCPP_SendGameplayTag* Notify = Cast<UNotifyCPP_SendGameplayTag>(Event.Notify))
		{
			return Notify->TagToSend == EndWindupNotifyTag;
		}
		return false;
	});
	
	// Don't attack if there isn't a notify event
	if (!FoundNotifyEvent)
	{
		UE_LOGFMT(QyLog, Error, "{Class}, {Line}: EndWindupNotifyTag not found in AttackMontage.", GetClass()->GetName(), __LINE__);
		return;
	}

	// Calculate the montage play rate so that the notify trigger at real windup time
	float NotifyPlacedTime = FoundNotifyEvent->GetTriggerTime();
	float AttackSpeed = GetAttributeSet()->GetAttackSpeed();
	float AttackWindup = GetAttributeSet()->GetAttackWindup();
	float RealWindupTime = (1 / AttackSpeed) * AttackWindup;
	float MontagePlayRate = NotifyPlacedTime / RealWindupTime;
	
	// Play montage
	UAbilityTask_PlayMontageAndWait* PlayMontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, AttackMontage, MontagePlayRate,
		StartSection, false, 1, 0, true);
	PlayMontageTask->Activate();

	// Apply casting gameplay effect
	EffectApplyWhenCastingHandle = BP_ApplyGameplayEffectToOwner(EffectApplyWhenCasting);
	
	// Wait for montage notify
	UAbilityTask_WaitGameplayEvent* WaitGameplayEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, EndWindupNotifyTag, nullptr, true, true);
	WaitGameplayEventTask->EventReceived.AddDynamic(this, &UGA_BaseAttack::OnAttack);
	WaitGameplayEventTask->Activate();
}

void UGA_BaseAttack::OnAttack(FGameplayEventData Payload)
{
	float AttackSpeed = GetAttributeSet()->GetAttackSpeed();
	float AttackWindup = GetAttributeSet()->GetAttackWindup();
	float AttackTimerDuration = (1 / AttackSpeed) * (1 - AttackWindup);
	
	UGE_DynamicGiveGameplayTag* GE_GiveTag = UGE_DynamicGiveGameplayTag::MakeGameplayEffect(this, AttackTimerTag, EGameplayEffectDurationType::HasDuration, AttackTimerDuration);
	GetASC()->ApplyGameplayEffectToSelf(GE_GiveTag, 1.f, {});
	
	K2_OnAttack();
}

void UGA_BaseAttack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	BP_RemoveGameplayEffectFromOwnerWithHandle(EffectApplyWhenCastingHandle);
}