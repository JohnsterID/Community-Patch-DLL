#pragma once
#ifndef INCLUDED_VP_CORE
#define INCLUDED_VP_CORE

#include "VPEngine.h"
#include "!VPGameObjects.h"
#include "!VPScripting.h"
#include "!VPScriptEvents.h"
#include "!VPSettings.h"

struct IPregame;
struct IWorldBuilderMaps;
struct INetworkResponses;

struct IGameCore {
	//! Sets the gamecore up. Must be called exactly once after the gamecore dll has been loaded, before everything else
	//! except getSettings. The engine must be ready for use: the gamecore takes its services and the game database from
	//! it (IEngine::getGameDatabase). cacheGameData comes next.
	virtual void oneTimeInit(IEngine* engine) = 0;
	//! Loads the game data from the game database (GameDataInfoContract.md). Always assumes that the database has
	//! changed: drops the data of an earlier call, completes the database (this writes to it) and loads everything. Slow
	//! (seconds), so the engine calls it only when it is needed: once after oneTimeInit, and again when the contents of
	//! the database have changed (e.g. other mods). The database must not change afterwards. No game may exist and no
	//! other thread may use the gamecore meanwhile. false: failed.
	virtual bool cacheGameData() = 0;
	//! The settings shared with the engine (!VPSettings.h), to read and write directly. Never NULL; valid from the
	//! moment the dll is loaded, also before oneTimeInit.
	virtual CoreSettings* getSettings() = 0;
	// The parts of the gamecore. Each is always the same object, never NULL, valid from oneTimeInit until the dll is
	// unloaded. Which functions may be called when, and with which lock: see the header of each.
	virtual IPregame* getPregame() = 0;                          //!< VPCorePregame.h
	virtual IWorldBuilderMaps* getWorldBuilderMaps() = 0;        //!< VPCoreWorldBuilder.h
	virtual IGameSetup* getGameSetup() = 0;                      //!< VPCoreGameSetup.h
	virtual IGame* getGame() = 0;                                //!< VPCoreGame.h
	virtual IGameUnsafe* getGameUnsafe() = 0;                    //!< VPCoreGameUnsafe.h
	virtual INetworkResponses* getNetworkResponses() = 0;        //!< VPCoreNetwork.h

	//! The scripting API (!VPScripting.h). Valid from oneTimeInit until the dll is unloaded.
	virtual IScriptApi* getScriptApi() = 0;
	//! The registry of all script events the gamecore fires (!VPScriptEvents.h): *count entries, indexed by event id.
	//! Valid from oneTimeInit until the dll is unloaded; it never changes in between.
	virtual const ScriptEventDesc* getScriptEvents(VPInterface::uint32* count) = 0;

	// Threading. The gamecore owns the locks on the game state. Both are recursive and belong to the calling thread.
	// Release every successful acquire, on the same thread. Never call into scripts while holding one.

	//! Shared access, needed to read game state. Waits for a writer. Always succeeds.
	virtual void acquireReadLock() = 0;
	virtual void releaseReadLock() = 0;
	//! Exclusive access, needed to change game state. Waits for the writer and all readers. False, and nothing to
	//! release, if the calling thread holds only the read lock, or if another thread is updating the game.
	virtual bool acquireWriteLock() = 0;
	virtual void releaseWriteLock() = 0;
	//! Does the calling thread hold the read lock? The write lock includes it.
	virtual bool hasReadLock() = 0;
	virtual bool hasWriteLock() = 0;
	//! Is the game being updated, on any thread? A snapshot: it can change right after the call.
	virtual bool isUpdating() = 0;
	//! Is the game being updated on the calling thread?
	virtual bool isUpdateThread() = 0;

	//! Frees the game data and objects. Call it once, last, before the dll is unloaded, when no other thread uses the
	//! gamecore. The engine's services must still work: this fires script events. Afterwards nothing of it may be used.
	virtual void uninit() = 0;
};

#ifdef BUILD_VP_GAMECORE
//! The only exports of the new interface. Link using GetProcAddress!

//! Call it first: can an engine use this gamecore that was built with the interface version engineVersion
//! (VP_INTERFACE_VERSION) and the build number engineBuild (getInterfaceBuildNumber, both in !VPVersion.h)? If not, it
//! must not call getGameCore. This function never changes. A gamecore without it is older than version 1.
extern "C" __declspec(dllexport) bool isGameCoreInterfaceCompatible(VPInterface::uint32 engineVersion,
	VPInterface::uint32 engineBuild);
extern "C" __declspec(dllexport) IGameCore* getGameCore();
#endif

#endif