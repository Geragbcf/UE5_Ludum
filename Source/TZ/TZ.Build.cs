// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TZ : ModuleRules
{
	public TZ(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"TZ",
			"TZ/Variant_Platforming",
			"TZ/Variant_Platforming/Animation",
			"TZ/Variant_Combat",
			"TZ/Variant_Combat/AI",
			"TZ/Variant_Combat/Animation",
			"TZ/Variant_Combat/Gameplay",
			"TZ/Variant_Combat/Interfaces",
			"TZ/Variant_Combat/UI",
			"TZ/Variant_SideScrolling",
			"TZ/Variant_SideScrolling/AI",
			"TZ/Variant_SideScrolling/Gameplay",
			"TZ/Variant_SideScrolling/Interfaces",
			"TZ/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
