# Game data: the shared database schema contract

## Purpose

Three parties read the same static game data from the game database:
- the engine (`CivilizationV.exe`);
- Lua, through `GameInfo` and through ids it passes around;
- the gamecore.

They exchange only ids and `Type` strings with each other. So what actually holds them together is a set of
assumptions about the database:
- which tables exist;
- how their rows are numbered;
- which columns exist, with what type and meaning.

This document writes those assumptions down. It is the minimal set of **primary tables** and **mandatory
columns** that all three parties depend on. It is not a contract between the database and the gamecore
alone. Mods have to keep to it too, since they change the database. So does any implementation of the
interface that serves the engine.

### Why the interface has no info classes

The game executable reads infos through `ICvGameContext::Get*Info(id)` and the `ICv*Info1` objects those calls
return. Before the DLL was split, these objects forwarded to the `CvInfos` objects of the gamecore.

The interface has **no counterpart** for these classes. Whatever serves the engine builds its info objects
straight from the database: `GameCoreBridge32` for the 32-bit build (`LegacyInfoData.cpp`, `LegacyInfoTypes.h`),
the 64-bit layer for 64-bit. The same goes for the lookups by type name, the defines and the notification types.
This loses nothing, because the rest of the system already fixes the shape of the infos:

- **Ids are fixed by the database and the Lua paths.**
  - UI Lua reads `GameInfo.X[...].ID` directly and passes it unchanged to the gamecore, through
    `Network.Send*`, pregame and the gamecore's Lua API.
  - It also takes ids from the gamecore (for example `player:GetCivilizationType()`) and looks them up in
    `GameInfo`.
  - So "info index = database `ID`" already has to hold everywhere, or the UI would show and send the wrong
    things. S1 only writes this down.
- **Values are fixed by the database.** `GameInfo` and the gamecore read the same database after all mod
  SQL has run. The UI already trusts `GameInfo` for the same columns (`Type`, `Playable`, art and audio
  keys, …).
- **The method set is fixed by the engine.** The `ICv*Info1` vtables are compiled into the exe. Any
  implementation has to provide exactly those methods. A second, gamecore-side interface would only copy
  them.

**The price: derived values.** Some engine-facing values are not raw columns but are computed while loading:
- localized text, with the `Text` → `Description` fallback;
- the resolved civilization buildings;
- `BarbarianSpawnDelay + BarbSpawnMod`;
- type references resolved to ids;
- the player color join;
- movement rates.

The gamecore and the implementation that serves the engine each compute them on their own, so both have to do it the
same way. That makes them part of this contract (S4). They are marked **derived** below.

## Rules

**S1: Ids are dense and start at 0.**
- In every primary table, `ID` is the primary key and runs from 0 to N-1 with no gaps. N is the row count.
- Every party uses `ID` as the index: the engine, `GameInfo`, the gamecore and the network or savegame
  traffic between them.
- `GetNum*Infos` is therefore N. A row count and `MAX(ID) + 1` are the same, so it doesn't matter which one
  an implementation uses.
- The gamecore enforces this itself. `CvGameDataLoader::DatabaseRemapper` renumbers `ID` for every table
  listed in the `Remapper` table. It runs at the start of `IGameCore::cacheGameData`, which the engine calls
  after all mods have been applied. So the engine, `GameInfo` and the gamecore all see the renumbered ids, as
  long as nobody else keeps ids from before that call.
  - CP fills `Remapper` from `sqlite_sequence`, that is, with every table that has an `AUTOINCREMENT` id and
    at least one row.
  - It leaves out `GreatWorkClasses`, `MultiplayerOptions`, `ReplayDataSets`, `HistoricRankings` and
    `FakeFeatures`. None of them is a primary table here.
  - The gamecore's loader (`PrefetchCollection`) still tolerates gaps by padding with NULL entries. Under S1
    that path is never taken.

**S2: `Type` is unique.**
- Within a table, `Type` is unique by schema.
- Across tables it is unique by naming convention: every table uses its own prefix (`UNIT_`, `BUILDING_`,
  `PROMOTION_`, …).
- That is what makes the global name → id lookup (`GetInfoTypeForString`) and the hash lookup
  (`GetInfoTypeForHash`) unambiguous.

**S3: Read-only after load.**
- The database is final once `IGameCore::cacheGameData` returns. It does the post-processing: the remapper,
  `PostDefines`, some constants in `Defines`, `ResourceUsage` of `Resources`. So an implementation reads the
  database only after that call.
- No party edits a primary table or a mandatory column at runtime, and no cached copy is modified.
- Verified for the gamecore: every write to an info field listed here happens inside a `CacheResults`
  function.
- The only exception is the pregame's current world (`setCustomWorldSize`). It is not a database row and is
  out of scope.

**S4: Derived values are part of the contract.**
- Every engine-facing value is either a raw column or a pure function of the database, the localization and
  the engine's audio tag lookup. The tables below spell out which and how.
- A change to one of these derivations has to be mirrored in every implementation.
- The same goes for renaming, retyping or removing a mandatory column.

**S5: Lifetime.**
- The data is valid until the game data is reloaded, for example when mods or DLC are activated.
- Implementations may cache per id and must drop the cache on reload.
- Strings returned to the engine stay valid until the next reload.
- The info objects themselves stay valid until the DLL is unloaded, because the engine can release one after a reload.
  In `GameCoreBridge32` they are not reference counted: there is one object per row, and a reload only gives it new contents.

## Conventions

Column types:
- `int`, `bool`, `float` and `text` are what the column holds and how it is read.
- `key` is a text key that is localized before the engine sees it.
- `ref(T)` is a `Type` string of table `T`.

Derivations:
- **Localized(col)** is the text of the column's key in the current language, or the key itself if it has no text.
- **TypeId(T, col)** is the `ID` of the row in `T` whose `Type` equals the column's value, or `-1` if there is
  no such row. Because of S2 an implementation may look in all tables at once.
- **AudioTag(col)** is the engine's `GetAudioTagIndex(value, AUDIOTAG_SOUNDSCAPE)`, or `-1` if the column is
  NULL.
- **Exists(link table, …)** is a boolean array indexed by the target table's `ID`. An entry is true if a row
  of the link table links the two types.
- A NULL `text` column is returned to the engine as `""`, unless noted otherwise.

### Base columns (every primary table)

| column | type | engine method | value |
|---|---|---|---|
| `ID` | int | (the index) | S1 |
| `Type` | text | `GetType()` | raw |
| `Description` | key | `GetDescription()` | Localized; the literal `"unknown"` if NULL (some `Missions`) |
| `Text` | key | `GetText()` | **derived:** Localized(`Text`). If `Text` is NULL or empty: the value of `GetDescription()`. If that is empty: **NULL** (not `""`). |

`GetDescription` and `GetText` are only listed below where the engine interface declares them.

## Primary tables

| table | engine interface |
|---|---|
| `Builds` | `ICvBuildInfo1` |
| `Buildings` | `ICvBuildingInfo1` |
| `Civilizations` | `ICvCivilizationInfo1` |
| `Colors` | `ICvColorInfo1` |
| `Eras` | `ICvEraInfo1` |
| `Features` | `ICvFeatureInfo1` |
| `GameOptions` | `ICvGameOptionInfo1` |
| `GameSpeeds` | `ICvGameSpeedInfo1` |
| `HandicapInfos` | `ICvHandicapInfo1` |
| `Improvements` | `ICvImprovementInfo1` |
| `InterfaceModes` | `ICvInterfaceModeInfo1` |
| `Leaders` | `ICvLeaderHeadInfo1` |
| `MinorCivilizations` | `ICvMinorCivInfo1` |
| `Missions` | `ICvMissionInfo1` |
| `PlayerColors` | `ICvPlayerColorInfo1` |
| `PlayerOptions` | `ICvPlayerOptionInfo1` |
| `Policies` | `ICvPolicyInfo1` |
| `UnitPromotions` | `ICvPromotionInfo1` |
| `Resources` | `ICvResourceInfo1` |
| `Technologies` | `ICvTechInfo1` |
| `Terrains` | `ICvTerrainInfo1` |
| `UnitCombatInfos` | `ICvUnitCombatClassInfo1` |
| `Units` | `ICvUnitInfo1` |
| `Victories` | `ICvVictoryInfo1` |
| `Worlds`, `Climates`, `SeaLevels` | none: only counted (`GetNum*Infos`); `Worlds` feeds the pregame's world |

These tables are referenced by the columns below, so S1 and S2 apply to them too: `BuildingClasses`,
`Routes`, `ResourceClasses`, `Domains`, `ArtStyleTypes`.

### Mandatory columns

**`Builds`**
| column | type | engine method | value |
|---|---|---|---|
| `ImprovementType` | ref(`Improvements`) | `GetImprovement` | TypeId |
| `RouteType` | ref(`Routes`) | `GetRoute` | TypeId |

**`Buildings`** (`GetType`, `GetText`)
| column | type | engine method | value |
|---|---|---|---|
| `DisplayPosition` | int | `GetPreferredDisplayPosition` | raw (the column name differs from the method name) |
| `BorderObstacle` | bool | `IsBorderObstacle` | raw |
| `PlayerBorderObstacle` | bool | `IsPlayerBorderObstacle` | raw |
| `ArtDefineTag` | text | `GetArtDefineTag` | raw |
| `ArtInfoCulturalVariation`, `ArtInfoEraVariation`, `ArtInfoRandomVariation` | bool | `GetArtInfo*Variation` | raw |
| `WonderSplashAudio` | text | `GetWonderSplashAudio` | raw |

**`Civilizations`** (`GetType`, `GetDescription`)
| column | type | engine method | value |
|---|---|---|---|
| `Playable`, `AIPlayable` | bool | `IsPlayable`, `IsAIPlayable` | raw |
| `ShortDescription` | key | `GetShortDescription` | Localized |
| `DefaultPlayerColor` | ref(`PlayerColors`) | `GetDefaultPlayerColor` | TypeId |
| `ArtStyleType` | ref(`ArtStyleTypes`) | `GetArtStyleType` | TypeId |
| `ArtStylePrefix`, `ArtStyleSuffix` | text | `GetArtStylePrefix`, `GetArtStyleSuffix` | raw |
| `DawnOfManAudio` | text | `GetDawnOfManAudio` | raw |
| `SoundtrackTag` | text | `GetSoundtrackKey` | raw (the column name differs from the method name) |

Related tables:
- `Civilization_CityNames` (`CivilizationType`, `CityName`: key) → `GetNumCityNames`, `GetCityNames(i)`.
  - **Derived:** the rows of `select CityName … where CivilizationType = ?`, with no explicit order. The key
    is not localized.
  - For `i < 0` it returns the literal `"vilanova"`.
- `Civilization_Leaders` (`CivilizationType`, `LeaderheadType`) → `IsLeaders(i)`: Exists over `Leaders`.
- `Civilization_BuildingClassOverrides` (`CivilizationType`, `BuildingClassType`, `BuildingType`) together
  with `BuildingClasses.DefaultBuilding` → `GetCivilizationBuildings(i)`. **Derived:**
  - The result is indexed by `BuildingClasses.ID`.
  - The default is the `Buildings.ID` of the class's `DefaultBuilding`, else `-1`.
  - The civ's overrides then replace it with `coalesce(Buildings.ID, -1)`, so an override with a NULL
    building means "none".

**`Colors`** (`GetType`)
| column | type | engine method | value |
|---|---|---|---|
| `Red`, `Green`, `Blue`, `Alpha` | float | `GetColor` | `CvColorA(Red, Green, Blue, Alpha)` |

**`Eras`** (`GetType`, `GetDescription`)
| column | type | engine method | value |
|---|---|---|---|
| `ArtPrefix` | text | `GetArtPrefix` | raw |

Related table: `Era_NewEraVOs` (`EraType`, `VOScript`: text) → `GetNumEraVOs`, `GetEraVO(i)`. These are the
rows for the era, with no explicit order.

**`Features`** (`GetType`, `GetDescription`)
| column | type | engine method | value |
|---|---|---|---|
| `NoCoast`, `NoRiver`, `NoAdjacent` | bool | `IsNoCoast`, `IsNoRiver`, `IsNoAdjacent` | raw |
| `RequiresFlatlands`, `RequiresRiver` | bool | `IsRequiresFlatlands`, `IsRequiresRiver` | raw |
| `NaturalWonder` | bool | `IsNaturalWonder` | raw (pseudo natural wonders do not count here) |
| `ArtDefineTag` | text | `GetArtDefineTag` | raw |
| `WorldSoundscapeAudioScript` | text | `GetWorldSoundscapeScriptId` | AudioTag |
| `EffectTypeTag` | text | `GetEffectTypeTag` | raw |

Related table: `Feature_TerrainBooleans` (`FeatureType`, `TerrainType`) → `IsTerrain(i)`: Exists over
`Terrains`.

**`GameOptions`** (`GetType`, `GetDescription`) and **`PlayerOptions`**
| column | type | engine method | value |
|---|---|---|---|
| `Default` | bool | `GetDefault` | raw |

**`GameSpeeds`** (`GetType`, `GetDescription`)
| column | type | engine method | value |
|---|---|---|---|
| `BarbPercent` | int | `GetBarbPercent` | raw |

**`HandicapInfos`** (`GetType`, `GetDescription`)
| column | type | engine method | value |
|---|---|---|---|
| `BarbarianSpawnDelay`, `BarbSpawnMod` | int | `GetBarbSpawnMod` | **derived:** `BarbarianSpawnDelay + BarbSpawnMod`. VP returns its barbarian spawn delay here, not the raw column the method name suggests. |

**`Improvements`** (`GetType`, `GetText`)
| column | type | engine method | value |
|---|---|---|---|
| `Water`, `DestroyedWhenPillaged`, `Goody` | bool | `IsWater`, `IsDestroyedWhenPillaged`, `IsGoody` | raw |
| `ArtDefineTag` | text | `GetArtDefineTag` | raw |
| `BuildableOnResources` | bool | `GetImprovementUsage` | **derived:** `IMPROVEMENTUSAGE_LANDMARK` if true, else `IMPROVEMENTUSAGE_BASIC` |
| `WorldSoundscapeAudioScript` | text | `GetWorldSoundscapeScriptId` | AudioTag |

Related tables:
- `Improvement_ValidTerrains` (`ImprovementType`, `TerrainType`) → `GetTerrainMakesValid(i)`: Exists over
  `Terrains`.
- `Improvement_ResourceTypes` (`ImprovementType`, `ResourceType`, `ResourceMakesValid`: bool) →
  `IsImprovementResourceMakesValid(i)`. This is indexed by `Resources.ID`: the row's `ResourceMakesValid`,
  or false if there is no row.

**`InterfaceModes`**
| column | type | engine method | value |
|---|---|---|---|
| `Mission` | ref(`Missions`) | `GetMissionType` | TypeId |

**`Leaders`** (`GetDescription`)
| column | type | engine method | value |
|---|---|---|---|
| `ArtDefineTag` | text | `GetArtDefineTag` | raw |

**`MinorCivilizations`** (`GetType`, `GetDescription`)
| column | type | engine method | value |
|---|---|---|---|
| `DefaultPlayerColor` | ref(`PlayerColors`) | `GetDefaultPlayerColor` | TypeId |
| `ArtStyleType` | ref(`ArtStyleTypes`) | `GetArtStyleType` | TypeId |
| `ArtStylePrefix`, `ArtStyleSuffix` | text | `GetArtStylePrefix`, `GetArtStyleSuffix` | raw |

Related table: `MinorCivilization_CityNames` (`MinorCivType`, `CityName`: key) → `GetNumCityNames`,
`GetCityNames(i)`. These are the rows for the minor civ, with no explicit order. Unlike the civilization
version, there is no `i < 0` fallback.

**`Missions`, `Policies`, `UnitPromotions`, `UnitCombatInfos`, `Victories`**: base columns only (`GetType`,
`GetDescription`).

**`PlayerColors`** (`GetType`)
| column | type | engine method | value |
|---|---|---|---|
| `PrimaryColor` | ref(`Colors`) | `GetColorTypePrimary` | **derived**, see below |
| `SecondaryColor` | ref(`Colors`) | `GetColorTypeSecondary` | **derived**, see below |
| `TextColor` | ref(`Colors`) | none | needed by the join |

All three colors are resolved by a single inner join. If any of the three is missing, both values are
`NO_COLOR` (`-1`).

**`Resources`** (`GetType`, `GetDescription`)
| column | type | engine method | value |
|---|---|---|---|
| `ResourceClassType` | ref(`ResourceClasses`) | `GetResourceClassType` | TypeId |
| `ResourceUsage` | int | `GetResourceUsage` | raw (`ResourceUsageTypes`), but `cacheGameData` rewrites the column, see below |
| `IconString` | text | `GetIconString` | raw |
| `ArtDefineTag`, `ArtDefineTagHeavy` | text | `GetArtDefineTag`, `GetArtDefineTagHeavy` | raw |
| `AltArtDefineTag`, `AltArtDefineTagHeavy` | text | `GetAltArtDefineTag`, `GetAltArtDefineTagHeavy` | raw |

`cacheGameData` sets `ResourceUsage` to 1 (strategic) for resources that a unit or building requires
(`Unit_ResourceQuantityRequirements`, `Building_ResourceQuantityRequirements`), then to 2 (luxury) for those with
`Happiness > 0`.

Related tables:
- `Resource_TerrainBooleans` (`ResourceType`, `TerrainType`) → `IsTerrain(i)`: Exists over `Terrains`.
- `Resource_FeatureBooleans` (`ResourceType`, `FeatureType`) → `IsFeature(i)`: Exists over `Features`.
- `Resource_FeatureTerrainBooleans` (`ResourceType`, `TerrainType`) → `IsFeatureTerrain(i)`: Exists over
  `Terrains`.

**`Technologies`** (`GetType`, `GetDescription`, `GetText`)
| column | type | engine method | value |
|---|---|---|---|
| `Era` | ref(`Eras`) | `GetEra` | TypeId |
| `AudioIntro` | text | `GetSound` | raw (the column name differs from the method name) |
| `AudioIntroHeader` | text | `GetSoundMP` | raw (the column name differs from the method name) |

**`Terrains`** (`GetType`, `GetDescription`)
| column | type | engine method | value |
|---|---|---|---|
| `Water` | bool | `IsWater` | raw |
| `ArtDefineTag` | text | `GetArtDefineTag` | raw |
| `WorldSoundscapeAudioScript` | text | `GetWorldSoundscapeScriptId` | AudioTag |
| `EffectTypeTag` | text | `GetEffectTypeTag` | raw |

**`Units`** (`GetType`, `GetText`)
| column | type | engine method | value |
|---|---|---|---|
| `Combat` | int | `GetCombat` | raw |
| `Domain` | ref(`Domains`) | `GetDomainType` | TypeId |
| `UnitArtInfo` | text | `GetUnitArtInfoTag` | raw |
| `UnitArtInfoCulturalVariation`, `UnitArtInfoEraVariation` | bool | `GetUnitArtInfoCulturalVariation`, `GetUnitArtInfoEraVariation` | raw |
| `UnitFlagIconOffset` | int | `GetUnitFlagIconOffset` | raw |
| `MoveRate` | ref(`MovementRates`) | `GetMoveRate(n)` | **derived**, see below |

`GetMoveRate(n)`:
- `n` is clamped to 0..11.
- It returns the `MovementRates` row with `Type = MoveRate` and `NumHexes = n + 1`. The fields are
  `TotalTime`, `EaseIn`, `EaseOut`, `IndividualOffset`, `RowOffset` and `CurveRoll` (float) and
  `PathSubdivision` (int).
- Without such a row it returns the defaults: total 1.0, the other floats 0, subdivision 1.

## Counts and lookups

- **`GetNum*Infos`** is N for the table (S1). All of them are determined once per load, also those of
  `Worlds`, `Climates` and `SeaLevels`, and are 0 before the first one.
- **`GetNumPlayableCivilizationInfos`, `GetNumAIPlayableCivilizationInfos`**: **derived**, the number of
  `Civilizations` rows with `Playable` (or `AIPlayable`) true.
- **`GetNumPlayableMinorCivs`**: the number of `MinorCivilizations` rows. Despite the name, no playability
  column is involved.
- **`GetInfoTypeForString`, `GetCivilizationInfoIndex`**: `Type` → `ID` across all tables (S2), or only in
  `Civilizations`.
- **`GetInfoTypeForHash`**: `FStringHash(Type)` → `ID`, across all tables.
  - `FStringHash` is a table-driven CRC32 (start value `0xFFFFFFFF`, no final XOR). Every party must use the same
    function, so it is part of the contract.
  - `PlayerOptionTypes` values are such hashes (for example `PLAYEROPTION_QUICK_SELECTION_ADVANCE = 0xDFA69818`), not
    ids. They are resolved to an id with this lookup.
  - An implementation hashes every `Type` once per load.

## Defines

The table `Defines` (`Name`: text, `Value`) holds named numbers. The engine asks for these through
`ICvGameContext::Get<Name>()`:

| kind | names |
|---|---|
| rules | `MOVE_DENOMINATOR`, `MAX_CITY_HIT_POINTS`, `DEFICIT_UNIT_DISBANDING_THRESHOLD`, `HEAVY_RESOURCE_THRESHOLD` |
| camera (float) | `CITY_ZOOM_OFFSET`, `CITY_ZOOM_LEVEL_1`, `CITY_ZOOM_LEVEL_2`, `CITY_ZOOM_LEVEL_3` |
| ids | `RUINS_IMPROVEMENT`, `SHALLOW_WATER_TERRAIN`, `LAST_UNIT_ART_ERA`, `LAST_EMBARK_ART_ERA`, `LAST_BRIDGE_ART_ERA`, `STANDARD_HANDICAP`, `STANDARD_GAMESPEED`, `BARBARIAN_CIVILIZATION`, `MINOR_CIVILIZATION`, `BARBARIAN_HANDICAP`, `BARBARIAN_LEADER`, `MINOR_CIV_HANDICAP`, `WALLS_BUILDINGCLASS`, `AI_HANDICAP` |

- `GetDefineSTRING(name)` gives any row of the table as text.
- The gamecore writes to this table in `IGameCore::cacheGameData`: the ids, which it resolves from `PostDefines`, and some
  of its own constants. So it may only be read after that.
- Before that, and for a name without a row, the engine gets a default. The defaults must be the same as those in the
  gamecore's `CvGlobals.cpp`; the bridge has its copy in `LegacyInfoData.h`.
- `GetNUM_CITY_PLOTS` is not a define: it is the number of plots the selected city can work, or 37 without one.

## Other data the engine asks for

- **`GetNotificationType(id)`**: `NotificationType` of the row of `Notifications` with this `ID`. NULL if there is none.
- **`GetPlotDirectionX/Y`, `GetCityPlotX/Y`**: fixed geometry, not data. The offsets of the six neighbors by
  `DirectionTypes`, and of the plots around a city ring by ring, each ring from the northeast clockwise. In hex space.
  The gamecore numbers the plots of a city the same way, so neither side may change the order alone.

## Out of scope

These engine interfaces carry data, but not database rows:

| engine interface | why |
|---|---|
| `ICvWorldInfo1` (`ICvPreGame::GetWorldInfo`) | The pregame's current world. It starts from a `Worlds` row, but `setCustomWorldSize` can override grid size, `DefaultPlayers` and `DefaultMinorCivs`, and it is stored in savegames. It is part of `IPregame`. |
| `ICvCombatInfo1` | Runtime combat data passed to the engine for visualization. |
| `ICvDlcPackageInfo1` and its list | Runtime pregame state (allowed and available DLC). |
| `ICvNetInitInfo1`, `ICvNetLoadGameInfo1` | Behavior (`Read`/`Write`/`Commit` on a stream), not data. |

## Consequences

- **For mods:** the mandatory columns may not be dropped, renamed or retyped, and primary tables must keep a
  dense `ID` (S1). Mods can't skip the remapper, because the DLL runs it. Its exclusion list must not grow to
  include a primary table.
- **For the gamecore:** it still caches columns that only the engine needs, although it no longer passes them on.
  They can be removed. Check first that neither the gamecore nor its Lua API uses a column (`GetUnitFlagIconOffset`,
  for example, is a script function). Candidates:
  - art define tags and art variation flags;
  - audio keys and soundscape ids;
  - effect tags, the soundtrack key;
  - Dawn of Man audio, era VOs, movement rates.
- **For everyone:** editing primary tables at runtime is not allowed (S3). If that is ever needed, it has to
  go into the interface.
