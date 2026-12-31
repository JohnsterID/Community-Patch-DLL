# The gamecore interface

The mod's DLL is split in two. This folder is the contract between them: headers that both sides use.

```mermaid
flowchart TB
    exe["CivilizationV.exe and the Firaxis libraries<br/>(Lua, database, localization, FirePlace, ...)"]
    subgraph bridge["CvGameCore_Expansion2.dll"]
        cvdll["GameCoreBridge32/CvDll/<br/>answers the calls of the exe"]
        legacy["GameCoreBridge32/Legacy*, Exe/<br/>services for the gamecore"]
    end
    subgraph interface["GameCoreInterface/"]
        core["VPCore*.h"]
        engine["VPEngine*.h"]
    end
    gamecore["vpcore32.dll<br/>CvGameCoreDLL_Expansion2/<br/>game rules, AI, script functions"]
    exe ---|"calls"| cvdll
    exe ---|"is used by"| legacy
    cvdll ---|"calls"| core
    legacy ---|"implements"| engine
    core ---|"is implemented by"| gamecore
    engine ---|"is called by"| gamecore
```

The game loads the bridge. The bridge loads `vpcore32.dll` from its own folder and checks that the two fit together. Only the bridge uses the Firaxis headers and libraries. The gamecore needs nothing but Windows and the C++ runtime.

In the interface, "the engine" is whatever is on the other side of the gamecore: here the bridge together with the exe.

## Where does my code go?

> **If the gamecore could in theory be compiled without it, it belongs in the bridge.**

| What you want to change | Where |
|---|---|
| Game rules, AI, combat, saves, script functions, script events | `CvGameCoreDLL_Expansion2/` |
| Code that needs a Firaxis header or library, or real Lua (`lua.h`) | `GameCoreBridge32/` |
| Patches and hooks in the memory of the exe | `GameCoreBridge32/Exe/` |
| How the exe's own calls into the DLL are answered (`ICv*`, `CvDll*`) | `GameCoreBridge32/CvDll/` |
| Something the gamecore needs from the engine, or the engine from the gamecore, that the interface does not have yet | the interface and both sides, see below |

Most changes only touch the gamecore. The bridge cannot include gamecore headers, and the gamecore cannot include bridge headers: they only meet here.

## What is in this folder

| Files | Content |
|---|---|
| `VPCore*.h` | What the gamecore provides. It starts at `IGameCore` in `VPCore.h`. The implementations are in `CvGameCoreDLL_Expansion2/Interface/VPCore*.cpp`. |
| `VPEngine*.h` | What the engine provides. It starts at `IEngine` in `VPEngine.h`. The implementations are in `GameCoreBridge32/Legacy*.cpp`. |
| `!VP*.h` | Definitions that both sides share: basic types, enums, constants, object handles, scripting, settings, World Builder maps. |
| `!!VPInterfaceVersioning.cpp` | The version of the interface and the check that both sides fit. |
| `GameDataInfoContract.md` | What both sides expect of the game database. There are no info classes in the interface: each side reads the database itself. |

The comments in the headers are the reference: who may call a function, when, with which lock, and how long a pointer stays valid.

In the gamecore, the services of the engine are reached through short names (`Interface/VPInterfaceGlobals.h`):

| Name | Service |
|---|---|
| `gEngine` | `IEngine`: files, logs, database, localization, mods, error messages |
| `gSession` | turns, saving and loading |
| `gNetwork` | network messages and connections |
| `gUI` | the user interface |
| `gEvents` | what the map shows: units, combat, cities, plots |
| `gAchievements`, `gBinaryPatches` | achievements, patches of the exe |

Old spellings such as `gDLL->...`, `DLLUI->...` and `FDataStream` still compile in the gamecore. `Interface/!LegacyCallShims.h` and `Interface/MigrationWorkarounds.h` translate them. They are temporary, so please use the new names in new code.

## Adding something to the interface

**The gamecore needs a new service of the engine**

1. Declare the function in the matching `VPEngine*.h` and say in a comment what it does.
2. Implement it in the matching `GameCoreBridge32/Legacy*.cpp`.
3. The user interface, gameplay events, achievements and binary patches are optional for an engine. For these, also add the function to the stand-in in `CvGameCoreDLL_Expansion2/Interface/VPEngineStandIns.h`.
4. Raise the version (see below).

**The engine needs something new from the gamecore**

1. Declare the function in the matching `VPCore*.h`. Functions that change the state of the game go into `VPCoreGameUnsafe.h`.
2. Implement it in `CvGameCoreDLL_Expansion2/Interface/VPCore*.cpp`.
3. Call it from the bridge, usually from a `CvDll*` class.
4. Raise the version (see below).

New script functions and script events need no change here, see [Lua Interface](../CvGameCoreDLL_Expansion2/GAMECORE_OVERVIEW.md#lua-interface).

### Rules for the headers

The two sides may be built with different compilers and, later, for 64 bits. Therefore:

- A header compiles on its own. It includes only headers of this folder and C headers such as `stddef.h`.
- No types of the standard library, no exceptions and no RTTI across the boundary.
- Enums cross as `vp_int32`.
- Units, cities, deals and plots: from the gamecore to the engine as a reference (`IUnit&`), or as a handle (`UnitHandle`, for plots the index) if there may be none. From the engine to the gamecore always as a handle. `!VPGameObjects.h` has the details and the one exception.
- No overloaded virtual functions and no virtual destructors: compilers lay them out differently.
- Never return structs by value. Never pass non-primitive structs by value.
- A struct that crosses gets a `VP_ASSERT_SIZE(type, size32, size64)`.
- Texts are UTF-8.
- The code must compile as C++03 with Visual C++ 2008 and with clang.

## Version

`VP_INTERFACE_VERSION` in `!!VPInterfaceVersioning.cpp` has to go up with every change to the interface: a new or changed function, struct or enum value, or a new meaning of an existing one. The file explains the details, also for forks.

If the two DLLs do not fit together, the game shows a message with both versions and ends. That usually means that only one of them was copied. **Always copy both DLLs, from the same build.**

## More

- [How the gamecore works](../CvGameCoreDLL_Expansion2/GAMECORE_OVERVIEW.md)
- [Building and debugging](../DEVELOPMENT.md)
- [What both sides expect of the game database](GameDataInfoContract.md)
