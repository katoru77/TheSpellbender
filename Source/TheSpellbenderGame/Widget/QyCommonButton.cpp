// Copyright Blade Afire Studio - All Rights Reserved.


#include "QyCommonButton.h"

void UQyCommonButton::SetHoveringState(EButtonHoveringState HoveringState)
{
	FSlateBrush BrushToSet;
	switch (HoveringState)
	{
	case EButtonHoveringState::Normal:
		GetStyleCDO()->GetNormalBaseBrush(BrushToSet);
		GetStyle()->NormalBase = BrushToSet;
		break;
	case EButtonHoveringState::Hovered:
		GetStyleCDO()->GetNormalHoveredBrush(BrushToSet);
		GetStyle()->NormalBase = BrushToSet;
		break;
	case EButtonHoveringState::Pressed:
		GetStyleCDO()->GetNormalPressedBrush(BrushToSet);
		GetStyle()->NormalBase = BrushToSet;
		break;
	default:
		break;
	}
}
