// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "GameplayEffectTypes.h"

#include "CoreMinimal.h"
#include "GameplayAbilitySpecHandle.h"
#include "QyUserWidget.h"
#include "Component/SkillInputComponent.h"
#include "MainWidget.generated.h"

class UQyGameplayAbility;
class USkill;

UCLASS()
class THESPELLBENDERGAME_API UMainWidget : public UQyUserWidget
{
	GENERATED_BODY()
public:
	
	virtual void NativeOnInitialized() override;
	
	UFUNCTION(BlueprintImplementableEvent)
	void BP_RefreshFromBackendData();
};
