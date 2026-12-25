#pragma once
#ifndef INCLUDED_VP_ENGINE_SESSION
#define INCLUDED_VP_ENGINE_SESSION

// DRAFT for review.
//
// IEngineSession: turn scheduling and saving, the part of the engine that drives the game session. Kept apart from
// IEngineNetwork so that the planned redesign of turn processing replaces this interface alone.
// Reached through IEngine::get*(), queried in oneTimeInit. Valid from then until the dll is unloaded; gamecore
// thread.

#include "!VPBasicTypes.h"

struct IEngineSession {
	// Turn processing
	//! Lets the engine run its part of a turn change.
	virtual void doTurn() = 0;
	virtual bool canAdvanceTurn() = 0;
	virtual float getSecsPerTurn() = 0;
	virtual VPInterface::int32 getTurnsPerMinute() = 0;
	virtual void publishNewGameTurn(VPInterface::int32 gameTurn) = 0;
	virtual void publishActivePlayer(VPInterface::int32 player, VPInterface::int32 oldPlayer) = 0;
	//! The session is an autoplay started from the command line: no human takes turns.
	virtual bool getAutorun() = 0;

	// Turn completion of the local player and of the others
	virtual void sendTurnComplete() = 0;
	//! Reopens the local player's turn. The gamecore acts only on true (meaning not documented in the legacy API).
	virtual bool sendTurnUnready() = 0;
	virtual void sendAutoMoves() = 0;
	virtual bool hasSentTurnComplete() = 0;
	virtual bool hasReceivedTurnComplete(VPInterface::int32 player) = 0;
	virtual bool hasReceivedTurnAllComplete(VPInterface::int32 player) = 0;
	virtual bool hasReceivedTurnAllCompleteFromAllPlayers() = 0;

	// AI turn processing (simultaneous turns)
	virtual void sendPlayerInitialAIProcessed() = 0;
	virtual bool allAICivsProcessedThisTurn() = 0;
	virtual void sendAICivsProcessed() = 0;

	// Reminders (play by email, hotseat)
	virtual void sendTurnReminder(VPInterface::int32 toPlayer) = 0;
	virtual void flushTurnReminders() = 0;
	virtual void sendPbemTurn(VPInterface::int32 player) = 0;

	// Map
	//! The map has been created or reset (plotCount plots).
	virtual void doMapSetup(VPInterface::int32 plotCount) = 0;

	// Saving and loading
	//! The game was loaded from a save rather than started new.
	virtual bool isLoadedGame() = 0;
	virtual void saveGame(VPInterface::int32 saveGameType) = 0;
	virtual void loadGame() = 0;
	virtual void autoSave(bool initial = false, bool postTurn = false) = 0;
	virtual void quickSave() = 0;
	virtual void quickLoad() = 0;
	virtual bool saveReplay() = 0;
	virtual void restartGame() = 0;
};

#endif
