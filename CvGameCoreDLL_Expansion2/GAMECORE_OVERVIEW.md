# How does all of this work?

The Gamecore has multiple purposes:

1. Load configuration from the game database
2. Implement the game logic
3. Implement AI player logic
4. Provide hooks for the lua-based UI (running on a separate thread)

Below some comments about the most important pieces and how they work. The "Cv" prefix used by all classes is omitted. The code base has a long history, so unfortunately there are many inconsistencies and design oddities.

## Game

The game is processed in turns. Within each turn there are "slices" for each player. The game object is a singleton which holds references to everything else. There is a shorthand macro "GC" for looking up items in the gamecore.

The turn logic is unfortunately quite complex in order to allow for singleplayer, multiplayer, simultaneous multiplayer modes. The most important method is CvGame::CheckPlayerTurnDeactivate().

In networked games, each client holds state for the complete game. For human players, messages for actions are sent over the network which update the state. However, AI actions are generated locally on each machine!
Unfortunately this can easily lead to "out of sync" errors if the AI logic gives different results on different machines. Therefore it's important to avoid eg iterating a std::map with pointers as keys because the memory layout is different on both ends.
Another critical issue are lua hooks being called from the UI. These hooks must not change any state in the gamecore, otherwise a desync may occur.

## Map and Pathfinder

The map consists of hex plots (also called tiles). See [here](https://www.redblobgames.com/grids/hexagons/) for details on the handling of coordinates. Iterating over the neighborhood of a given plot is a very common problem solved by the iterateRingPlots() function.

The map also groups contiguous sets of land/water plots into landmasses; this name is misleading as oceans are also "landmasses"! A landmass may be made up of multiple "areas" which are connected by an isthmus or a channel.

Pathfinding is based on the well-known A* algorithm. In fact there are multiple pathfinders with different rulesets. The unit pathfinder is the most complex because the movement rules (where can a unit end the turn etc) are complex. Often it's important to know where a unit can go before generating a path to go there, this is supported by the GetReachablePlots() method.

Since pathfinding is also used for visual feedback in the UI, there are separate pathfinder instance for gamecore and UI to avoid interference and desyncs.

## Players and AI players

Player are organized in teams, but most of the time there is only a single player per team. Technologies and visibility are shared between team members but each player has separate policies and traits. 

There is an AI subsystem for each area of the game:

* Grand Strategy sets the victory conditions to pursue
* Military AI handles the selection of cities to attack or defend
* Religion AI selects beliefs and targets for missionaries
* Diplomacy AI handles the approach towards other players depending on their past observed behavior
* Deal AI determines which deals to offer to other players or to accept from other players
* Trade AI selects targets for trade units
* Espionage AI handles spies (obviously)
* Policy AI selects policies to adopt
* Tech AI selects technologies to research
* League AI handles world congress resolutions
* MinorCiv AI tracks friendship etc

AI unit movement is managed by the following subsystems:

* Homeland AI handles civilians and also combat units in peacetime
	* Automated human units are also handled by homeland AI
	* Worker logic is in BuilderTaskingAI
* Operational AI sets up armies (which can also be civilians, eg a settler with escort)
* Army AI handles multi-turn movement of units across the map
* Tactical AI handles unit combat behavior for the current turn
	* the core function is ProcessDominanceZones()
	* visible tactical targets (eg enemy units and cities) are prioritized
	* the map is broken up into "tactical dominanace zones" around each city
	* for each zone, the friendly/enemy strength is estimated
	* depending on the ratio, the AI uses different "postures" which determine how aggressively they behave
	* friendly units which can theoretically reach a target this turn are recruited for a combat simulation
	* if the simulation yields a good result, the moves are executed

Note that both homeland AI and tactical AI have a hardcoded order of moves to try and greedily assign the first possible move without checking alternatives. 

Each AI player also maintains a cache of "dangerplots", ie they track which plots can be attacked by the enemy and avoid them as much as possible.

## Difficulty and Flavors

Difficulty level impacts the decision making: Typically the AI logic will score multiple alternatives and then pick from the top N choices. 
In higher difficulties N is lower, meaning the AI players will only pick the subjectively better options; but of course the scoring is not perfect.
All difficulty settings are encapsulated in HandicapInfo.

AI players also have personality flavors which influence the decisions they make. The flavors can be temporarily modified by "strategies".
There are economic and military strategies, which are re-evaluated after a configurable amount of turns. This is supposed to create long-term consistency in the AI player behavior.

## Units

Units have extremely many attributes to track their various abilities. These abilities can be modified by applying promotions. There is also an AI subsystem to select promotions.

## Cities

Cities have citizens which work plots to generate yields. Building also generate yields, sometimes depending on the presence of specialist citizens or great works. Policies and traits set yield modifiers on top.

The governor tries to optimize the yields by assigning citizens to work plots or specialist slots. Human players can constrain the governor by "forcing" certain plots or slots to be worked.

Cities also have AI subsystems:

* Specialization AI determines where world wonders should be built
* Strategy AI decides which units or building to produce
	* the scoring of options is delegated to unit / building / project production AI

## Database

Many constants are not hardcoded but loaded from the database at startup. They can be defined and accessed with the GD_INT_* respectively MOD_OPT_* macros.

In particular the gamecore defines many "open enums" as placeholders. The actual numeric values come from the database via getInfoTypeForString().

## Lua Interface

The gamecore does not know Lua. It hands its script functions and events to the bridge through a scripting interface (`GameCoreInterface/!VPScripting.h`), and the bridge connects them to the game's Lua. See the [interface README](../GameCoreInterface/README.md) for the big picture.

### Script functions

Many C++ classes have a related class in `Lua/` (`CvLuaCity`, `CvLuaPlayer`, ...) whose static methods can be called from Lua. To add one, declare it in the header, register it and write it:

```cpp
// CvLuaCity.h
static int lCountWorkedPlots(ScriptCall* call);

// CvLuaCity.cpp, in CvLuaCity::Register
ReadOnlyMethod(CountWorkedPlots);

// city:CountWorkedPlots([includeWater = true])
int CvLuaCity::lCountWorkedPlots(ScriptCall* call)
{
	CvCity* pkCity = GetInstance(call); // argument 0: the city itself
	const bool bIncludeWater = call->argCount() > 1 ? call->argBoolean(1) : true;

	int iCount = 0;
	for (int iI = 0; iI < pkCity->GetNumWorkablePlots(); iI++)
	{
		CvPlot* pPlot = pkCity->GetCityCitizens()->GetCityPlotFromIndex(iI);
		if (pPlot && pkCity->GetCityCitizens()->IsWorkingPlot(pPlot) && (bIncludeWater || !pPlot->isWater()))
			iCount++;
	}

	call->pushInteger(iCount);
	return 1;
}
```

* `ReadOnlyMethod` is for functions that never change the state of the game, not even a cache. If in doubt, use `Method`. Nothing uses the difference yet.
* Arguments are read with `argInteger`, `argNumber`, `argBoolean`, `argString` and `argIsNil`. They count from 0, and in a method argument 0 is the object itself.
* Results are pushed with `pushInteger`, `pushNumber`, `pushBoolean`, `pushString`, or `push` for nil.
* Everything you push is a result. You can't pop it or read it back. Return the number of results.
* Other objects are read with `CvLuaUnit::GetInstance(call, 2)` and pushed with `CvLuaUnit::Push(call, pUnit)`. `GetInstance` counts from 1.
* `throwError` ends the function and raises an error in the script.

Most existing functions still use `lua_State` and functions such as `lua_tointeger`, `luaL_optbool` or `luaEx_toUnit`. That is not real Lua: `lua_State` is another name for `ScriptCall` there, and `Lua/!CvLuaApiBase.h` and `Lua/!CvLuaApi.h` translate the calls. This stand-in will be removed eventually, so don't use it in new code.

Structured results are built with three helpers:

```cpp
// A record: { Name = "...", Population = 5 }
ScriptCall::Record info = call->pushCreateRecord();
info.setField("Name", pkCity->getNameKey());
info.setField("Population", pkCity->getPopulation());

// A list: { 3, 7, 12 }
ScriptCall::List ids = call->pushCreateList();
ids.add(iID);

// A table: a list of records with the same fields: { { X = 1, Y = 2 }, { X = 3, Y = 4 } }
enum { colX, colY, colCount };
static const char* const columns[colCount] = { "X", "Y" };
ScriptCall::Table<colCount> plots = call->pushCreateTable(columns);
plots.beginNextRow(); // before every row, also the first one
plots.set<colX>(pPlot->getX());
plots.set<colY>(pPlot->getY());
```

A record, list or table can't contain another one, and the gamecore can't read tables that a script passes in. If the Lua side needs either, register a plain function under another name and add an adapter with the final name in `(1) Community Patch/Gamecore/GamecorePostAdapters.lua`. Its existing adapters show both cases. Functions written entirely in Lua go into `GamecorePostExtras.lua`.

Please also describe new functions in `LuaCATS/`, where editors take their code completion from.

Functions called from the UI must not change any state in the gamecore (see [Game](#game)).

### Script events

In the other direction the gamecore notifies scripts, or asks them, with events (`GameEvents.<Name>` in Lua). All of them are declared in `Interface/VPScriptingEventList.h`:

```cpp
SCRIPT_HOOK_3(CityStarved, PlayerTypes, playerID, CvCity, cityID, int, lostPopulation)
SCRIPT_EVENT_2(TestAll, true, CityCanStarve, PlayerTypes, playerID, CvCity, cityID)
```

The number in the macro is the number of arguments. Each argument is a type and the name that scripts see. After that the event can be fired anywhere in the gamecore:

```cpp
if (ScriptingEvents.CityCanStarve.TestAll(getOwner(), this))
	ScriptingEvents.CityStarved.Hook(getOwner(), this, 1);
```

| Kind | Result |
|---|---|
| `Hook` | none, it only notifies |
| `TestAll` | true if every listener returns true |
| `TestAny` | true if at least one listener returns true |
| `Accumulate` | the sum of what the listeners return |

* The second argument of `SCRIPT_EVENT_n` (`true` above) is the result if no script listens.
* Cities, units, players and teams are declared by class and passed as a pointer. Scripts receive the ID. The compiler checks number and types of the arguments.
* Don't rename an event or change its arguments: mods listen to it.
* If the event has a `MOD_EVENTS_*` option, check it where you fire the event.
* Another thread may run while scripts do. The locks of the gamecore are released during an event, so don't rely on pointers you looked up before it. The rules are at the top of `!VPThreading.h`.

These events replace the `GAMEEVENTINVOKE_*` macros. They also replace the older way with `gDLL->GetScriptSystem()`, `CvLuaArgsHandle` and `LuaSupport::Call*`, which has the same four kinds (`CallHook`, `CallTestAll`, `CallTestAny`, `CallAccumulator`):

| Before | Now |
|---|---|
| `GAMEEVENTINVOKE_HOOK(GAMEEVENT_X, a, b)` | `ScriptingEvents.X.Hook(a, b)` |
| `GAMEEVENTINVOKE_TESTALL(GAMEEVENT_X, a, b) == GAMEEVENTRETURN_FALSE` | `!ScriptingEvents.X.TestAll(a, b)` |
| `GAMEEVENTINVOKE_TESTANY(GAMEEVENT_X, a, b) == GAMEEVENTRETURN_TRUE` | `ScriptingEvents.X.TestAny(a, b)` |
| `GAMEEVENTINVOKE_VALUE(iValue, GAMEEVENT_X, a, b)` | `iValue = ScriptingEvents.X.Accumulate(a, b)` |

Unfortunately, lua events are a source of instability. If there are no active mods which rely on them, they can be turned off with the `API_DISABLE_LUA_HOOKS` option in `NewCustomModOptions.xml`.

## Performance

Most of the time is ultimately spent for pathfinding and combat simulation.

## Serialization

The gamecore uses a brittle approach to binary serialization for generating savegames. Any change to the memory layout or database layout will break the format, leading to crashes during deserialization.
