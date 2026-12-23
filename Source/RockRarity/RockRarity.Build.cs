// Copyright Broken Rock Studios LLC. All Rights Reserved.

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
