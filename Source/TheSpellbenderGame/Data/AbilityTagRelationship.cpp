// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityTagRelationship.h"

void UAbilityTagRelationship::GetAbilityTagsToBlockAndCancel(const FGameplayTagContainer& AbilityTags, FGameplayTagContainer* OutTagsToBlock, FGameplayTagContainer* OutTagsToCancel) const
{
	for (const FAbilityTagRelationshipItem& Relationship : AbilityTagRelationshipItems)
	{
		if (AbilityTags.HasTag(Relationship.AbilityTag))
		{
			if (OutTagsToBlock)
				OutTagsToBlock->AppendTags(Relationship.AbilityTagsToBlock);
			if (OutTagsToCancel)
				OutTagsToCancel->AppendTags(Relationship.AbilityTagsToCancel);
		}
	}
}

void UAbilityTagRelationship::GetActivationRequiredAndBlockedTags(const FGameplayTagContainer& AbilityTags, FGameplayTagContainer* OutActivationRequired, FGameplayTagContainer* OutActivationBlocked) const
{
	for (const FGameplayTag& AbilityTag : AbilityTags)
	{
		for (const FAbilityTagRelationshipItem& Relationship : AbilityTagRelationshipItems)
		{
			if (Relationship.AbilityTagsToBlock.HasTag(AbilityTag))
			{
				OutActivationBlocked->AddTag(Relationship.AbilityTag);
			}
		}
	}
	
	for (const FAbilityTagRelationshipItem& Relationship : AbilityTagRelationshipItems)
	{
		if (AbilityTags.HasTag(Relationship.AbilityTag))
		{
			if (OutActivationRequired)
			{
				OutActivationRequired->AppendTags(Relationship.ActivationRequiredTags);
			}
			if (OutActivationBlocked)
			{
				OutActivationBlocked->AppendTags(Relationship.ActivationBlockedTags);
			}
		}
	}
}
