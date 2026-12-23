// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#include "RockRarity.h"

#include "LithosRegistry.h"
#include "LithosTypeRegistrar.h"
#include "Modules/ModuleManager.h"
#include "NativeGameplayTags.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RockRarity)

IMPLEMENT_MODULE(FDefaultModuleImpl, RockRarity)

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_RockRarity_DefaultFallback, "Item.Rarity.DefaultFallback");

namespace RockRarity
{
	const FName TypeName(TEXT("Rarity"));

	namespace RockRarityPrivate
	{
		void Bake(const FLithosRegistry& Registry, const FLithosRecord& /*Record*/, void* Definition, FLithosBakeErrors& Errors)
		{
			const FRockRarityRecord& Rarity = *static_cast<const FRockRarityRecord*>(Definition);
			if (!Rarity.RarityTag.IsValid())
			{
				Errors.Add(TEXT("RarityTag: not set"));
				return;
			}
			// Records build in ID order, so this sees the ones before it: the first ID keeps the tag.
			for (const FName OtherID : Registry.GetIDs(TypeName))
			{
				const FRockRarityRecord* Other = Registry.FindDefinition<FRockRarityRecord>(TypeName, OtherID);
				if (Other && Other->RarityTag == Rarity.RarityTag)
				{
					Errors.Add(FString::Printf(TEXT("RarityTag: %s is already used by %s"), *Rarity.RarityTag.ToString(), *OtherID.ToString()));
				}
			}
		}

		void Describe(const void* Definition, FString& /*OutName*/, FString& OutDetail)
		{
			const FRockRarityRecord& Rarity = *static_cast<const FRockRarityRecord*>(Definition);
			OutDetail = FString::Printf(TEXT("%s, order %d"), *Rarity.RarityTag.ToString(), Rarity.SortOrder);
		}

		FRockRarity Resolve(const FLithosRegistry& Registry, FName ID, const FRockRarityRecord& Record)
		{
			FRockRarity Rarity;
			static_cast<FRockRarityRecord&>(Rarity) = Record;
			Rarity.DisplayName = Registry.FindText(Registry.GetTextKey(TypeName, ID, TEXT("DisplayName")));
			return Rarity;
		}
	}

	bool Find(const FLithosRegistry& Registry, FGameplayTag RarityTag, FRockRarity& OutRarity)
	{
		if (!RarityTag.IsValid())
		{
			return false;
		}
		for (const FName ID : Registry.GetIDs(TypeName))
		{
			const FRockRarityRecord* Record = Registry.FindDefinition<FRockRarityRecord>(TypeName, ID);
			if (Record && Record->RarityTag == RarityTag)
			{
				OutRarity = RockRarityPrivate::Resolve(Registry, ID, *Record);
				return true;
			}
		}
		return false;
	}

	FRockRarity GetOrDefault(const FLithosRegistry& Registry, FGameplayTag RarityTag)
	{
		FRockRarity Rarity;
		if (Find(Registry, RarityTag, Rarity))
		{
			return Rarity;
		}
		const TArray<FRockRarity> All = GetAll(Registry);
		if (All.Num() > 0 && All[0].SortOrder < 0)
		{
			return All[0];
		}
		Rarity.RarityTag = TAG_RockRarity_DefaultFallback;
		Rarity.SortOrder = -1;
		Rarity.DisplayName = NSLOCTEXT("RockRarity", "Default", "Default");
		return Rarity;
	}

	TArray<FRockRarity> GetAll(const FLithosRegistry& Registry)
	{
		TArray<FRockRarity> All;
		for (const FName ID : Registry.GetIDs(TypeName))
		{
			if (const FRockRarityRecord* Record = Registry.FindDefinition<FRockRarityRecord>(TypeName, ID))
			{
				All.Add(RockRarityPrivate::Resolve(Registry, ID, *Record));
			}
		}
		// GetIDs is sorted, so equal orders stay in ID order.
		All.StableSort([](const FRockRarity& A, const FRockRarity& B) { return A.SortOrder < B.SortOrder; });
		return All;
	}

	LITHOS_DEFINE_TYPE(FRockRarityRecord, "Rarity", "Rarities", "DisplayName", &RockRarityPrivate::Bake, &RockRarityPrivate::Describe)
}

bool URockRarityLibrary::FindRarity(FGameplayTag RarityTag, FRockRarity& OutRarity)
{
	return RockRarity::Find(FLithosRegistry::Get(), RarityTag, OutRarity);
}

FRockRarity URockRarityLibrary::GetRarityOrDefault(FGameplayTag RarityTag)
{
	return RockRarity::GetOrDefault(FLithosRegistry::Get(), RarityTag);
}

TArray<FRockRarity> URockRarityLibrary::GetAllRarities()
{
	return RockRarity::GetAll(FLithosRegistry::Get());
}
