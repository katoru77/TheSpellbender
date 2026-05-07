// Copyright Blade Afire Studio - All Rights Reserved.


#include "InputConfiguration.h"

#include "Header/QyGameplayTag.h"

UInputAction* UInputConfiguration::FindActionFromTag(const FGameplayTag& Tag)
{
	// Need a check if tag doesn't give any action here
	return *InputActionMap.Find(Tag);
}

UInputAction* UInputConfiguration::FindActionFromSkillIndex(int SkillIndex) const
{
	switch (SkillIndex)
	{
	case 1:
		return *InputActionMap.Find(QyTag::TAG_Input_Skill_1);
	case 2:
		return *InputActionMap.Find(QyTag::TAG_Input_Skill_2);
	case 3:
		return *InputActionMap.Find(QyTag::TAG_Input_Skill_3);
	case 4:
		return *InputActionMap.Find(QyTag::TAG_Input_Skill_4);
	case 5:
		return *InputActionMap.Find(QyTag::TAG_Input_Skill_5);
	default:
		return nullptr;
	}
}
