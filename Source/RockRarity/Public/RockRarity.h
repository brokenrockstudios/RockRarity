// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RockRarity.generated.h"

class FLithosRegistry;

/**
 * One rarity as a Lithos record (`Content/Data/Rarities/<ID>.jsonc`). The display name is not a member: it comes from the text files
 * by key `Rarity.<ID>.DisplayName`. Code reads FRockRarity, which has it.
 */
USTRUCT(BlueprintType)
struct ROCKRARITY_API FRockRarityRecord
{
	GENERATED_BODY()

	/** The tag items name this rarity by, e.g. Item.Rarity.Common. Required, and unique among the rarities. */
	UPROPERTY(BlueprintReadOnly, Category = "Rarity")
	FGameplayTag RarityTag;

	/** Lower values come first in lists. A negative value marks the fallback shown for unknown tags; normal rarities start at 0. */
	UPROPERTY(BlueprintReadOnly, Category = "Rarity")
	int32 SortOrder = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Rarity")
	FLinearColor Color = FLinearColor::White;
};

/** A rarity with its display name. A copy, so it stays valid when the records are reloaded; look it up again to see new values. */
USTRUCT(BlueprintType)
struct ROCKRARITY_API FRockRarity : public FRockRarityRecord
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Rarity")
	FText DisplayName;
};

/** Rarity lookup over the game's Lithos records. They are loaded before the first world exists, so there is nothing to wait for. */
UCLASS()
class ROCKRARITY_API URockRarityLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** The rarity with this exact tag. False, with OutRarity untouched, when there is none. */
	UFUNCTION(BlueprintPure, Category = "Rarity")
	static bool FindRarity(FGameplayTag RarityTag, FRockRarity& OutRarity);

	/**
	 * The rarity with this exact tag, else the fallback: the record with the lowest negative SortOrder, or without one a built-in
	 * white "Default" tagged Item.Rarity.DefaultFallback.
	 */
	UFUNCTION(BlueprintPure, Category = "Rarity")
	static FRockRarity GetRarityOrDefault(FGameplayTag RarityTag);

	/** Every rarity record, by SortOrder, then by record ID. */
	UFUNCTION(BlueprintPure, Category = "Rarity")
	static TArray<FRockRarity> GetAllRarities();
};

/** The same lookups over a given registry, for tests and tools. */
namespace RockRarity
{
	/** The Lithos type name of a rarity record. */
	ROCKRARITY_API extern const FName TypeName;

	ROCKRARITY_API bool Find(const FLithosRegistry& Registry, FGameplayTag RarityTag, FRockRarity& OutRarity);
	ROCKRARITY_API FRockRarity GetOrDefault(const FLithosRegistry& Registry, FGameplayTag RarityTag);
	ROCKRARITY_API TArray<FRockRarity> GetAll(const FLithosRegistry& Registry);
}
