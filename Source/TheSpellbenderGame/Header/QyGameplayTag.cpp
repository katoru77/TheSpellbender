#include "QyGameplayTag.h"

namespace QyTag
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_CharacterType_Player, "CharacterType.Player", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_CharacterType_AI, "CharacterType.AI", "")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_CharacterType_None, "CharacterType.None", "");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AttributeType_Health, "AttributeType.Health", "");

	// AI data
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AI_Data_SmartLevel_1, "AI.Data.SmartLevel.1", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AI_Data_SmartLevel_2, "AI.Data.SmartLevel.2", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AI_Data_SmartLevel_3, "AI.Data.SmartLevel.3", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AI_Data_SmartLevel_4, "AI.Data.SmartLevel.4", "");
	
	// Ori type
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_OriType, "OriType", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_OriType_Ori, "OriType.Ori", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_OriType_Dark, "OriType.Dark", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_OriType_Fire, "OriType.Fire", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_OriType_Earth, "OriType.Earth", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_OriType_Air, "OriType.Air", "");

	// Damage type
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_DamageType_Physical, "DamageType.Physical", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_DamageType_Magical, "DamageType.Magical", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_DamageType_Pure, "DamageType.Pure", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_DamageType_Fire, "DamageType.Fire", "");
	
	// Casting state
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_CastingState_NotCasting, "CastingState.NotCasting", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_CastingState_Casting, "CastingState.Casting", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_CastingState_ChainCasting, "CastingState.ChainCasting", "");

	// Attack state
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AttackState_AttackTimer, "AttackState.AttackTimer", "");

	// Status effect
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_StatusEffect_LockMovement, "StatusEffect.LockMovement", "");
	
	// Input
	// Input Mapping Context state
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_IMCState_Global, "Input.IMCState.Global", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_IMCState_Gameplay, "Input.IMCState.Gameplay", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_IMCState_Inventory, "Input.IMCState.Inventory", "");
	
	// Primary input action
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Primary_Look, "Input.Primary.Look", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Primary_Move, "Input.Primary.Move", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Primary_Interact, "Input.Primary.Interact", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Primary_Close, "Input.Primary.Close", "");

	// Widget input action
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Widget_Inventory, "Input.Widget.Inventory", "")

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Skill_1, "Input.Skill.1", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Skill_2, "Input.Skill.2", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Skill_3, "Input.Skill.3", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Skill_4, "Input.Skill.4", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Skill_5, "Input.Skill.5", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Skill_Cancel, "Input.Skill.Cancel", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Skill_MainAttack, "Input.Skill.MainAttack", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Input_Skill_SecondaryAttack, "Input.Skill.SecondaryAttack", "");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AnimNotify, "AnimNotify", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AnimNotify_SkillCast, "AnimNotify.SkillCast", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AnimNotify_ParryStart, "AnimNotify.ParryStart", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AnimNotify_ParryStop, "AnimNotify.ParryStop", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AnimNotify_KickStart, "AnimNotify.KickStart", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AnimNotify_KickEnd, "AnimNotify.KickEnd", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AnimNotify_SummonRock, "AnimNotify.SummonRock", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AnimNotify_Lift, "AnimNotify.Lift", "")

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Inventory_Resource_OriShard, "Inventory.Resource.OriShard", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Inventory_Resource_Gold, "Inventory.Resource.Gold", "");
	
	// Item rarity
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Rarity_Common, "Item.Rarity.Common", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Rarity_Rare, "Item.Rarity.Rare", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Rarity_Epic, "Item.Rarity.Epic", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Rarity_Legendary, "Item.Rarity.Legendary", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Rarity_Mythic, "Item.Rarity.Mythic", "");

	// Item type
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Type_Equipment_Weapon, "Item.Type.Equipment.Weapon", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Type_Equipment_Helmet, "Item.Type.Equipment.Helmet", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Type_Equipment_Armor, "Item.Type.Equipment.Armor", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Type_Equipment_Pant, "Item.Type.Equipment.Pant", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Type_Equipment_Boot, "Item.Type.Equipment.Boot", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Item_Type_Equipment_None, "Item.Type.Equipment.None", "");

	// UI
	// Main widget state
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UI_MainWidgetTabType_Gameplay, "UI.MainWidgetTabType.Gameplay", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UI_MainWidgetTabType_Inventory, "UI.MainWidgetTabType.Inventory", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UI_MainWidgetTabType_Setting, "UI.MainWidgetTabType.Setting", "");

	// Data table row tag
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UI_MainWidgetSlot, "UI.MainWidgetSlot", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UI_Icon, "UI.Icon", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UI_WidgetFloatValue, "UI.WidgetFloatValue", "");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_AbilityActivation_Death, "AbilityActivation.Death", "");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_GameplayMessage_Death, "GameplayMessage.Death", "");
}