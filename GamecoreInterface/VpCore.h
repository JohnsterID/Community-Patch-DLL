#pragma once
#ifndef INCLUDED_VP_CORE
#define INCLUDED_VP_CORE

#include "VpEngine.h"
#include "!VpScripting.h"
#include "!VpScriptEvents.h"

// TODO: getters for ILifecycle, IPregame, IWorldBuilderMaps, IGameSetup, IGame, IGameUnsafe and INetworkResponses, once
// they are implemented.

struct IGamecore {
	//! Must be called exactly once immediately after the gamecore dll has been loaded.
	virtual void oneTimeInit(IEngine* engine) = 0;
	//! The scripting API (!VpScripting.h). Valid from oneTimeInit until the dll is unloaded.
	virtual IScriptApi* getScriptApi() = 0;
	//! The registry of all script events the gamecore fires (!VpScriptEvents.h): *count entries, indexed by event id.
	//! Valid from oneTimeInit until the dll is unloaded; it never changes in between.
	virtual const ScriptEventDesc* getScriptEvents(VpInterface::uint32* count) = 0;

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
};

#ifdef FXS_IS_DLL
//! The only export in the new interface. Link using GetProcAddress!
extern "C" __declspec(dllexport) IGamecore* getGamecore();
#endif

#endif