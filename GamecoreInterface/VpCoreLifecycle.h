#pragma once
#ifndef INCLUDED_VP_CORE_LIFECYCLE
#define INCLUDED_VP_CORE_LIFECYCLE

// DRAFT for review.
//
// ILifecycle: what the engine does once per dll load or change of mods, not per game. Creating and loading a game:
// IGameSetup.
//
// Order: IGamecore::oneTimeInit, init, setGameDatabase, postProcessDatabase, cacheGameData. After that the pregame
// settings, the setup and the game can be used. When the mods change: flushGameData, then again from setGameDatabase.
// At the end: uninit.
//
// No game may exist and no other thread may use the gamecore during these functions, except for the switches at the
// end.

#include "!VpBasicTypes.h"
#include "VpEngineDatabase.h"

struct ILifecycle {
	virtual void init() = 0;
	virtual void uninit() = 0;

	// Game database (contract between engine, scripts and gamecore: GameDataInfoContract.md)
	//! The connection the gamecore reads the game data from; NULL: none. The gamecore takes the connection over and
	//! releases it when it gets another one.
	virtual void setGameDatabase(IDbConnection* database) = 0;
	//! Completes the data after all mods have been applied, also if the database came from the engine's cache. Changes
	//! the database; it must not change any more afterwards. false: failed.
	virtual bool postProcessDatabase() = 0;
	//! Loads the game data from the database. true if it is loaded, also from an earlier call; false: failed.
	virtual bool cacheGameData() = 0;
	//! Drops the loaded game data. false: failed.
	virtual bool flushGameData() = 0;

	// Switches, from the engine's settings. They may be changed at any time; no lock is needed.
	virtual void setLogging(bool enable) = 0;
	virtual void setRandLogging(VpInterface::int32 flags) = 0;                           //!< RandLoggingFlags
	virtual void setAILogging(bool enable) = 0;
	virtual void setAIPerfLogging(bool enable) = 0;
	virtual void setBuilderAILogging(bool enable) = 0;
	//! Separate log files for each player and city.
	virtual void setPlayerAndCityAILogSplit(bool enable) = 0;
	virtual void setTutorialLogging(bool enable) = 0;
	virtual void setTutorialDebugging(bool enable) = 0;
	virtual void setOutOfSyncDebuggingEnabled(bool enable) = 0;
	virtual void setAllowRClickMovementWhileScrolling(bool allow) = 0;
	virtual void setPostTurnAutosaves(bool enable) = 0;
};

#endif
