# Changelog

Version format `YYMM.DDRR` (year, month, day, revision of that day). Newest first. Keep entries to one line where possible.

## 2612.2301

- T-1380 (breaking): renamed the plugin from RockClassification to RockRarity. Rarities are Lithos records (`Content/Data/Rarities/<ID>.jsonc`, type `Rarity`) instead of `URockRarityData` assets, looked up through `URockRarityLibrary` (`FindRarity`, `GetRarityOrDefault`, `GetAllRarities`), which return `FRockRarity` values. `URockRarityData` and the `URockRarityRegistry` subsystem are gone. A missing or duplicate tag is a load error.
- Added `README.md`, `LICENSE` (MIT) and `.gitignore`.

## 2612.2101

- T-1343: set `CanContainContent` to `false` and remove unused `Slate`/`SlateCore` private dependencies.

## 2612.2001

- `URockRarityRegistry` now retains its `FStreamableHandle` and strong `TObjectPtr` references to loaded rarity assets (released in `RebuildCache`/`Deinitialize`) so GC cannot silently evict them, drops the redundant synchronous `LoadPrimaryAssets`/`WaitUntilComplete` in `OnRarityLoaded`, and null-checks `GetWorld()` while initializing `BuiltInDefault` unconditionally (T-1331).

## 2610.0901

- Tests module is `UncookedOnly` instead of `DeveloperTool`, so the staged game target no longer links it (T-220).

## 2610.0301
- Added initial unit tests (`RockClassificationTests`).
