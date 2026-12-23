// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#include "RockRarity.h"

#include "LithosRegistry.h"
#include "RockRarityTestTags.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "CQTest.h"

/** Rarity records and the lookups over them (T-1380). Records come from strings in a registry of their own. */
TEST_CLASS(RockRarityTests, "BRS.RockRarity")
{
	FLithosRegistry Records;

	BEFORE_EACH()
	{
		const FLithosTypeDesc* Desc = FLithosRegistry::Get().FindType(RockRarity::TypeName);
		ASSERT_THAT(IsTrue(Desc != nullptr));
		FString Error;
		ASSERT_THAT(IsTrue(Records.RegisterType(*Desc, Error)));
		Records.AddRoot(TEXT("Game"), 0);
	}

	static FGameplayTag Tag(FName Name) { return FGameplayTag::RequestGameplayTag(Name); }

	void Add(const TCHAR* ID, FName TagName, int32 SortOrder, const TCHAR* Color = TEXT("FFFFFF"))
	{
		Records.AddSource(TEXT("Game"), FString::Printf(TEXT("Rarities/%s.jsonc"), ID),
			FString::Printf(TEXT(R"({ "RarityTag": "%s", "SortOrder": %d, "Color": "%s" })"), *TagName.ToString(), SortOrder, Color));
	}

	void AddText(const TCHAR* Text) { Records.AddSource(TEXT("Game"), TEXT("Text/en.jsonc"), Text); }

	bool HasError(const TCHAR* Substring) const
	{
		return Records.GetErrors().ContainsByPredicate([Substring](const FLithosError& E) { return E.ToString().Contains(Substring); });
	}

	TEST_METHOD(Find_KnownTag_GivesEveryField)
	{
		Add(TEXT("Common"), RockRarityTestTags::Common, 0);
		Add(TEXT("Rare"), RockRarityTestTags::Rare, 7, TEXT("FF6A00"));
		AddText(TEXT(R"({ "Rarity.Rare.DisplayName": "Very rare" })"));
		ASSERT_THAT(IsTrue(Records.Build()));

		FRockRarity Rarity;
		ASSERT_THAT(IsTrue(RockRarity::Find(Records, Tag(RockRarityTestTags::Rare), Rarity)));
		ASSERT_THAT(IsTrue(Rarity.RarityTag == Tag(RockRarityTestTags::Rare)));
		ASSERT_THAT(AreEqual(7, Rarity.SortOrder));
		ASSERT_THAT(AreEqual(FString(TEXT("Very rare")), Rarity.DisplayName.ToString()));
		ASSERT_THAT(IsTrue(Rarity.Color.ToFColorSRGB() == FColor(0xFF, 0x6A, 0x00)));
	}

	TEST_METHOD(Find_UnknownOrInvalidTag_IsFalseAndLeavesTheOutputAlone)
	{
		Add(TEXT("Rare"), RockRarityTestTags::Rare, 1);
		ASSERT_THAT(IsTrue(Records.Build()));

		FRockRarity Rarity;
		Rarity.SortOrder = 42;
		ASSERT_THAT(IsFalse(RockRarity::Find(Records, Tag(RockRarityTestTags::Unregistered), Rarity)));
		ASSERT_THAT(IsFalse(RockRarity::Find(Records, FGameplayTag(), Rarity)));
		ASSERT_THAT(AreEqual(42, Rarity.SortOrder));
	}

	TEST_METHOD(Defaults_AreAWhiteRarityAtSortOrderZero)
	{
		Records.AddSource(TEXT("Game"), TEXT("Rarities/Rare.jsonc"), FString::Printf(TEXT(R"({ "RarityTag": "%s" })"), *RockRarityTestTags::Rare.ToString()));
		ASSERT_THAT(IsTrue(Records.Build()));

		FRockRarity Rarity;
		ASSERT_THAT(IsTrue(RockRarity::Find(Records, Tag(RockRarityTestTags::Rare), Rarity)));
		ASSERT_THAT(AreEqual(0, Rarity.SortOrder));
		ASSERT_THAT(IsTrue(Rarity.Color == FLinearColor::White));
	}

	TEST_METHOD(MissingDisplayName_ShowsItsKeyAndIsReported)
	{
		Add(TEXT("Rare"), RockRarityTestTags::Rare, 1);
		ASSERT_THAT(IsTrue(Records.Build()));

		ASSERT_THAT(AreEqual(FString(TEXT("[Rarity.Rare.DisplayName]")), RockRarity::GetOrDefault(Records, Tag(RockRarityTestTags::Rare)).DisplayName.ToString()));
		ASSERT_THAT(IsTrue(Records.GetMissingText().Contains(FName(TEXT("Rarity.Rare.DisplayName")))));
	}

	TEST_METHOD(GetOrDefault_KnownTag_IsThatRarityNotTheFallback)
	{
		Add(TEXT("Fallback"), RockRarityTestTags::Common, -1);
		Add(TEXT("Rare"), RockRarityTestTags::Rare, 1);
		ASSERT_THAT(IsTrue(Records.Build()));

		ASSERT_THAT(IsTrue(RockRarity::GetOrDefault(Records, Tag(RockRarityTestTags::Rare)).RarityTag == Tag(RockRarityTestTags::Rare)));
	}

	TEST_METHOD(GetOrDefault_UnknownTag_IsTheRecordWithTheLowestNegativeSortOrder)
	{
		Add(TEXT("A"), RockRarityTestTags::Common, -1);
		Add(TEXT("B"), RockRarityTestTags::Rare, -5);
		Add(TEXT("C"), RockRarityTestTags::Epic, 0);
		ASSERT_THAT(IsTrue(Records.Build()));

		ASSERT_THAT(IsTrue(RockRarity::GetOrDefault(Records, Tag(RockRarityTestTags::Unregistered)).RarityTag == Tag(RockRarityTestTags::Rare)));
		ASSERT_THAT(IsTrue(RockRarity::GetOrDefault(Records, FGameplayTag()).RarityTag == Tag(RockRarityTestTags::Rare)));
	}

	TEST_METHOD(GetOrDefault_WithoutAFallbackRecord_IsTheBuiltInWhiteDefault)
	{
		Add(TEXT("Common"), RockRarityTestTags::Common, 0, TEXT("FF0000"));
		ASSERT_THAT(IsTrue(Records.Build()));

		const FRockRarity Fallback = RockRarity::GetOrDefault(Records, Tag(RockRarityTestTags::Unregistered));
		ASSERT_THAT(AreEqual(-1, Fallback.SortOrder));
		ASSERT_THAT(AreEqual(FString(TEXT("Item.Rarity.DefaultFallback")), Fallback.RarityTag.ToString()));
		ASSERT_THAT(AreEqual(FString(TEXT("Default")), Fallback.DisplayName.ToString()));
		ASSERT_THAT(IsTrue(Fallback.Color == FLinearColor::White));
	}

	TEST_METHOD(GetAll_IsBySortOrderThenByID)
	{
		Add(TEXT("C"), RockRarityTestTags::Epic, 5);
		Add(TEXT("B"), RockRarityTestTags::Rare, 5);
		Add(TEXT("D"), RockRarityTestTags::Common, -1);
		Add(TEXT("A"), RockRarityTestTags::Unregistered, 20);
		ASSERT_THAT(IsTrue(Records.Build()));

		const TArray<FRockRarity> All = RockRarity::GetAll(Records);
		ASSERT_THAT(AreEqual(4, All.Num()));
		ASSERT_THAT(IsTrue(All[0].RarityTag == Tag(RockRarityTestTags::Common)));
		ASSERT_THAT(IsTrue(All[1].RarityTag == Tag(RockRarityTestTags::Rare)));
		ASSERT_THAT(IsTrue(All[2].RarityTag == Tag(RockRarityTestTags::Epic)));
		ASSERT_THAT(IsTrue(All[3].RarityTag == Tag(RockRarityTestTags::Unregistered)));
	}

	TEST_METHOD(GetAll_NoRecords_IsEmpty)
	{
		ASSERT_THAT(IsTrue(Records.Build()));
		ASSERT_THAT(AreEqual(0, RockRarity::GetAll(Records).Num()));
	}

	TEST_METHOD(Record_WithoutATag_IsAnErrorAndLeftOut)
	{
		Records.AddSource(TEXT("Game"), TEXT("Rarities/NoTag.jsonc"), TEXT(R"({ "SortOrder": 3 })"));
		ASSERT_THAT(IsFalse(Records.Build()));
		ASSERT_THAT(IsTrue(HasError(TEXT("RarityTag: not set"))));
		ASSERT_THAT(AreEqual(0, RockRarity::GetAll(Records).Num()));
	}

	TEST_METHOD(Records_WithTheSameTag_KeepTheFirstIDAndReportTheOther)
	{
		Add(TEXT("Second"), RockRarityTestTags::Common, 2);
		Add(TEXT("First"), RockRarityTestTags::Common, 1);
		ASSERT_THAT(IsFalse(Records.Build()));
		ASSERT_THAT(IsTrue(HasError(TEXT("is already used by First"))));

		const TArray<FRockRarity> All = RockRarity::GetAll(Records);
		ASSERT_THAT(AreEqual(1, All.Num()));
		ASSERT_THAT(AreEqual(1, All[0].SortOrder));
	}

	TEST_METHOD(Library_ReadsTheGameRegistry)
	{
		const FLithosRegistry& Game = FLithosRegistry::Get();
		ASSERT_THAT(AreEqual(Game.GetIDs(RockRarity::TypeName).Num(), URockRarityLibrary::GetAllRarities().Num()));
		FRockRarity Rarity;
		ASSERT_THAT(IsFalse(URockRarityLibrary::FindRarity(Tag(RockRarityTestTags::Unregistered), Rarity)));
		ASSERT_THAT(IsTrue(URockRarityLibrary::GetRarityOrDefault(Tag(RockRarityTestTags::Unregistered)).SortOrder < 0));
	}
};

#endif // WITH_DEV_AUTOMATION_TESTS
