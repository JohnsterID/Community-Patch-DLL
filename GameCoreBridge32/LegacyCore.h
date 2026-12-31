#pragma once
#ifndef INCLUDED_LEGACY_CORE
#define INCLUDED_LEGACY_CORE

// How the wrappers of the exe's ICv* interfaces (GameCoreBridge32/CvDll) reach the gamecore: through the parts of IGameCore.
// For the bridge sources only.

#include "VPCore.h"
#include "VPCoreDeal.h"
#include "VPCoreGame.h"
#include "VPCoreGameSetup.h"
#include "VPCoreGameUnsafe.h"
#include "VPCoreMap.h"
#include "VPCoreNetwork.h"
#include "VPCorePregame.h"
#include "VPCoreWorldBuilder.h"
#include "VPEngine.h"

//! The gamecore, from its own dll. NULL before loadGameCore and after unloadGameCore.
IGameCore* getGameCore();

namespace Legacy
{
	//! Loads the gamecore dll from the folder of this dll, unless it is loaded already. Ends the game if the dll cannot
	//! be used.
	void loadGameCore();
	//! Unloads the gamecore dll. Call IGameCore::uninit before.
	void unloadGameCore();
	//! Shows the message (UTF-8), unless the user has turned off error popups (LegacyAssert.cpp).
	void showError(const char* message);
	//! The same, then ends the game.
	void exitGame(const char* message);
	//! IEngine::showErrorBox (LegacyAssert.cpp).
	vp_int32 showErrorBox(const char* title, const char* message, vp_int32 buttons);

	//! Holds the gamecore's read lock for its lifetime. CvDllGame and CvDllPlayer have one: the exe keeps them for as long
	//! as it reads the game, and the other wrappers rely on that.
	class ReadLock
	{
	public:
		ReadLock() { if (getGameCore()) getGameCore()->acquireReadLock(); }
		~ReadLock() { if (getGameCore()) getGameCore()->releaseReadLock(); }

	private:
		ReadLock(const ReadLock&);
		ReadLock& operator=(const ReadLock&);
	};

	//! Releases every level of the read lock that the calling thread has through its ReadLocks, and takes them again at
	//! the end. Not for a thread with the write lock.
	class ReadLockLift
	{
	public:
		ReadLockLift() : m_depth(0)
		{
			for (; getGameCore()->hasReadLock(); ++m_depth)
				getGameCore()->releaseReadLock();
		}
		~ReadLockLift()
		{
			for (; m_depth > 0; --m_depth)
				getGameCore()->acquireReadLock();
		}

	private:
		ReadLockLift(const ReadLockLift&);
		ReadLockLift& operator=(const ReadLockLift&);

		int m_depth;
	};

	inline IPregame* pregame() { return getGameCore()->getPregame(); }
	inline IWorldBuilderMaps* worldBuilderMaps() { return getGameCore()->getWorldBuilderMaps(); }
	inline IGameSetup* gameSetup() { return getGameCore()->getGameSetup(); }
	inline IGame* game() { return getGameCore()->getGame(); }
	inline IGameUnsafe* gameUnsafe() { return getGameCore()->getGameUnsafe(); }
	inline INetworkResponses* networkResponses() { return getGameCore()->getNetworkResponses(); }
	inline IMap* map() { return game()->getMap(); }
	inline IGameDeals* gameDeals() { return game()->getGameDeals(); }
}

//! The body of a function of the ICv* interfaces that no caller is known for. It has no counterpart in the new
//! interface; it stays because the exe's function tables are fixed.
#define LEGACY_UNUSED_FUNCTION() ASSERT(false, "The game was not expected to call this function")

#endif
