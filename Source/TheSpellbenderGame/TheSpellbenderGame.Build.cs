// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TheSpellbenderGame : ModuleRules
{
	public TheSpellbenderGame(ReadOnlyTargetRules Target) : base(Target)
	{
		// Turn of Unity
		bUseUnity = false;
		
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// Public include paths
		PublicIncludePaths.AddRange(new string[] { "TheSpellbenderGame" });
		
		// Base public dependency
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
		
		// Private dependency
		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"EnhancedInput",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			"AnimGraphRuntime",
			"NavigationSystem",
			"UMG",
			"RHI",
			"RenderCore",
			"Slate",
			"SlateCore",
			"CommonUI",
			"AIModule",
			"EasyMultiSave",
			"DeveloperSettings",
			"InputCore"
		});
	}
}