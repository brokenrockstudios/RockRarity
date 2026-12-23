// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#include "RockRarityTestTags.h"

#include "GameplayTagsManager.h"
#include "Modules/ModuleManager.h"

namespace RockRarityTestTags
{
	const FName Common = TEXT("Test.RockRarity.Common");
	const FName Rare = TEXT("Test.RockRarity.Rare");
	const FName Epic = TEXT("Test.RockRarity.Epic");
	const FName Unregistered = TEXT("Test.RockRarity.Unregistered");
}

// FNativeGameplayTag ensures when defined outside a Runtime module, so the test rarity tags use the legacy AddNativeGameplayTag path.
class FRockRarityTestsModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		UGameplayTagsManager& Manager = UGameplayTagsManager::Get();
		const FString Comment = TEXT("RockRarityTests rarity");
		Manager.AddNativeGameplayTag(RockRarityTestTags::Common, Comment);
		Manager.AddNativeGameplayTag(RockRarityTestTags::Rare, Comment);
		Manager.AddNativeGameplayTag(RockRarityTestTags::Epic, Comment);
		Manager.AddNativeGameplayTag(RockRarityTestTags::Unregistered, Comment);
	}
};

IMPLEMENT_MODULE(FRockRarityTestsModule, RockRarityTests)
