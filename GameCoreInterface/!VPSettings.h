#pragma once
#ifndef INCLUDED_VP_SETTINGS
#define INCLUDED_VP_SETTINGS

// DRAFT for review.
//
// CoreSettings: the plain settings and switches the engine and the gamecore share. The gamecore has one static instance
// (IGameCore::getSettings); both sides read and write its fields directly, at any time and without a lock.
//
// What belongs here: a primitive value that needs no reaction when it changes, is not part of a savegame and is not
// reset with a game. Anything else keeps its functions (IPregame, IGameUnsafe).

#include "!VPBasicTypes.h"

struct CoreSettings {
	// Logging
	bool logging;                         //!< the main switch: no gamecore log without it
	bool aiLogging;
	bool aiPerfLogging;
	bool builderAILogging;
	bool playerAndCityAILogSplit;         //!< separate log files for each player and city
	bool tutorialLogging;
	bool tutorialDebugging;
	bool outOfSyncDebugging;              //!< the gamecore's debug build also sets it when a multiplayer game starts
	VPInterface::int32 randLogging;       //!< RandLoggingFlags; 0: off

	// Application
	bool allowRClickMovementWhileScrolling;
	bool postTurnAutosaves;
	bool persistSettings;                 //!< the engine keeps the pregame settings for the next game
	bool multiplayerAIEnabled;            //!< true by default; IPregame::loadFromIni also sets it
	//! From true on, the gamecore sends gameplay events (IEngineGameplayEvents). Set it once the engine has built the
	//! map, and back to false before it takes the map down.
	bool graphicsInitialized;
	//! The engine may use its binary patches (IEngineBinaryPatches; CustomModOptions BIN_HOOKS). Set by
	//! IGameCore::cacheGameData; false before.
	bool binaryPatches;
};
VP_ASSERT_SIZE(CoreSettings, 20, 20);

#endif
