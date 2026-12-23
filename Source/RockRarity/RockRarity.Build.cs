// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

using UnrealBuildTool;

public class RockRarity : ModuleRules
{
	public RockRarity(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"GameplayTags",
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Lithos",
			}
		);
	}
}
