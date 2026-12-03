// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Kinstead : ModuleRules
{
	public Kinstead(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			"NetCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Kinstead",
			"Kinstead/Variant_Platforming",
			"Kinstead/Variant_Platforming/Animation",
			"Kinstead/Variant_Combat",
			"Kinstead/Variant_Combat/AI",
			"Kinstead/Variant_Combat/Animation",
			"Kinstead/Variant_Combat/Gameplay",
			"Kinstead/Variant_Combat/Interfaces",
			"Kinstead/Variant_Combat/UI",
			"Kinstead/Variant_SideScrolling",
			"Kinstead/Variant_SideScrolling/AI",
			"Kinstead/Variant_SideScrolling/Gameplay",
			"Kinstead/Variant_SideScrolling/Interfaces",
			"Kinstead/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
