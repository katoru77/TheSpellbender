// Copyright Blade Afire Studio - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "Header/QyEnum.h"
#include "QyCommonButton.generated.h"


// This C++ class exist mainly to switch hovering state
// UE doesn't support manually changing the hovering state
// I needed this because when adding button to a widget, drag and drop operation failed

// I don't use this anymore, this doesn't even work man, it keep modify the CDO of the style and read straight from it
UCLASS()
class THESPELLBENDERGAME_API UQyCommonButton : public UCommonButtonBase
{
	GENERATED_BODY()
public:

	UFUNCTION(BlueprintCallable, Category="CPP")
	void SetHoveringState(EButtonHoveringState HoveringState);
};
