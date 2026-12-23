// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

using UnrealBuildTool;

// Automation tests for RockRarity. Developer module: not built for Shipping, so CQTest never leaks into a shipped target.
public class RockRarityTests : ModuleRules
{
	public RockRarityTests(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"GameplayTags",
				"CQTest",
				"Lithos",
				"RockRarity",
			}
		);
	}
}
