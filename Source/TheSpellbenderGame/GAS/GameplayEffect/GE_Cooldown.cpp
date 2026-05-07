// Copyright Blade Afire Studio - All Rights Reserved.


#include "GE_Cooldown.h"

void UGE_Cooldown::Initialize(float CooldownDuration)
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FScalableFloat(CooldownDuration);
}
