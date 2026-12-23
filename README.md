# RockRarity

Item rarities for Unreal Engine 5.8, written as text. Each rarity has a gameplay tag, a display name, a color and a sort order. Items store the tag; UI looks the rest up by it.

The rarities are [Lithos](https://github.com/brokenrockstudios/Lithos) records, so there are no data assets and nothing loads asynchronously. In the editor, a saved record file shows at the next lookup.

## Install

1. Put this repository in `Plugins/RockRarity` and [Lithos](https://github.com/brokenrockstudios/Lithos) in `Plugins/Lithos` of your project (a C++ project, UE 5.8).
2. Enable `RockRarity`; it enables Lithos.
3. Lithos leaves the first load to the game. In your game module's `StartupModule`:

   ```cpp
   FCoreDelegates::GetOnPostEngineInit().AddLambda([] { FLithosRegistry::Get().Rebuild(); });
   ```

4. To ship the records in a packaged build, add this under `[/Script/UnrealEd.ProjectPackagingSettings]` in `DefaultGame.ini`:

   ```ini
   +DirectoriesToAlwaysStageAsUFS=(Path="Data")
   ```

## Add a rarity

One file per rarity in `Content/Data/Rarities/`. The file name is the record's ID. `Content/Data/Rarities/Rare.jsonc`:

```jsonc
{
	"RarityTag": "Item.Rarity.Rare", // must be a registered gameplay tag, used by one rarity only
	"SortOrder": 2,                  // lower comes first in lists
	"Color": "4A90D9",               // sRGB, RRGGBB or RRGGBBAA
}
```

The display name is localized text, so it goes in `Content/Data/Text/en.jsonc` (one file per language):

```jsonc
{
	"Rarity.Rare.DisplayName": "Rare",
}
```

## Look one up

Add `RockRarity` to your module's dependencies.

```cpp
#include "RockRarity.h"

const FRockRarity Rarity = URockRarityLibrary::GetRarityOrDefault(ItemRarityTag);
Text->SetText(Rarity.DisplayName);
Text->SetColorAndOpacity(FSlateColor(Rarity.Color));
```

| Function | Gives |
|---|---|
| `FindRarity(Tag, OutRarity)` | The rarity with exactly this tag; false when there is none |
| `GetRarityOrDefault(Tag)` | The rarity, or the fallback for an unknown tag |
| `GetAllRarities()` | Every rarity, by sort order, then by ID |

All three are Blueprint pure nodes too. The fallback is a white "Default"; to use your own, add a record with a negative `SortOrder`.

## License

MIT, see [LICENSE](LICENSE).
