#pragma once
#ifndef INCLUDED_VP_CORE_GAME_SETUP
#define INCLUDED_VP_CORE_GAME_SETUP

// DRAFT for review.
//
// IGameSetup: brings a game into being, from the pregame settings (IPregame) or from a save, and ends it.
//
// No other thread may use the game, not even to read it, from the first of these functions until doGameStarted has
// returned, and again when the game is ended. The functions neither take nor check a lock. initGame, readGame and the
// uninit functions end the game that was there before, and with it every pointer and handle.
//
// New game: initGame, initPlayersAndMap, laterInitPlayer for all players.
// Loaded game: the parts of the save in the order below, recalculateLandmasses between 5 and 6, then validateMap.
// Both then: setGraphicsInitialized(true), setupPlayerGraphical for all players, doGameStarted. After that the engine
// may call IGameUnsafe::update.
//
// A save holds these parts, without a mark or a size in between. The same order for writing and reading:
//   1. the pregame settings   IPregame::write                        IPregame::read
//   2. the game               IGameUnsafe::writeGame                 IGameSetup::readGame
//   3. the map                IMap::write                            IGameSetup::readMap
//   4. all teams, by id       ITeam::write, all MAX_TEAMS            IGameSetup::readTeam
//   5. all players, by id     IPlayer::write, all MAX_PLAYERS        IGameSetup::readPlayer
//   6. supporting data        IGame::writeSupportingClassData        IGameSetup::readSupportingClassData
//
// player: 0 <= player < MAX_PLAYERS. team: 0 <= team < MAX_TEAMS.

#include "!VpBasicTypes.h"
#include "!VpStreamBase.h"

struct IGameSetup {
	// New game
	//! Resets the game and its random generators. handicap: HandicapTypes.
	virtual void initGame(VpInterface::int32 handicap) = 0;
	//! Legacy: Init2. Creates the players, runs the map script, then diplomacy, initial units, scores. Slow (seconds).
	//! false: there is no map, the game cannot be played.
	virtual bool initPlayersAndMap() = 0;
	virtual void laterInitPlayer(VpInterface::int32 player) = 0;

	// Loaded game
	//! Ends the process, after a message, if the save was made with another number of major civilizations.
	virtual void readGame(VpStreamBase* stream) = 0;
	virtual void readMap(VpStreamBase* stream) = 0;
	virtual void readTeam(VpInterface::int32 team, VpStreamBase* stream) = 0;
	//! The last player completes data that depends on all players.
	virtual void readPlayer(VpInterface::int32 player, VpStreamBase* stream) = 0;
	//! Without it no plot knows whether it is next to water.
	virtual void recalculateLandmasses() = 0;
	//! Barbarians and goody huts.
	virtual void readSupportingClassData(VpStreamBase* stream) = 0;
	//! Removes trade connections that are broken in the save.
	virtual void validateMap() = 0;

	// Done by initPlayersAndMap for a new game; for a loaded one the engine calls them.
	virtual void initScoreCalculation() = 0;
	virtual void setFinalInitialized(bool finalInitialized) = 0;

	// Start
	//! From true on, the gamecore sends gameplay events (IEngineGameplayEvents). Set it once the engine has built the
	//! map, and back to false before it takes the map down.
	virtual void setGraphicsInitialized(bool initialized) = 0;
	//! Sends the gameplay events that show the player's cities and units.
	virtual void setupPlayerGraphical(VpInterface::int32 player) = 0;
	virtual void doGameStarted() = 0;

	// End
	virtual void uninitGame() = 0;
	virtual void uninitMap() = 0;
	virtual void uninitTeam(VpInterface::int32 team) = 0;
	virtual void uninitPlayer(VpInterface::int32 player) = 0;
};

#endif
