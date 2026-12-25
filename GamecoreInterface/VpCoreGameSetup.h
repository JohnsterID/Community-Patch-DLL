#pragma once
#ifndef INCLUDED_VP_CORE_GAME_SETUP
#define INCLUDED_VP_CORE_GAME_SETUP

// IGameSetup: brings a game into being, from the pregame settings (IPregame) or from a save, and ends it.
//
// No other thread may use the game, not even to read it, from the first of these functions until doGameStarted has
// returned, and again when the game is ended. The functions neither take nor check a lock. initGame, readGame and the
// uninit functions end the game that was there before, and with it every pointer and handle.
//
// New game: initGame, initPlayersAndMap, laterInitPlayer for all players.
// Loaded game: the parts of the save in the order below, recalculateLandmasses between 5 and 6, then validateMap,
// initScoreCalculation, setFinalInitialized(true) and laterInitPlayer for all players. laterInitPlayer computes what no
// save has, such as the danger of the plots: without it the game runs, but the AI moves differently.
// Both then: CoreSettings::graphicsInitialized = true, setupPlayerGraphical for all players, doGameStarted. After that
// the engine may call IGameUnsafe::update.
//
// A save holds these parts, without a mark or a size in between. The same order for writing and reading:
//   1. the pregame settings   IPregame::write                        IPregame::read
//   2. the game               IGameUnsafe::writeGame                 IGameSetup::readGame
//      then data of the engine, which the gamecore does not see: the size (uint32, may be 0), then the bytes
//   3. the map                IMap::write                            IGameSetup::readMap
//   4. all teams, by id       ITeam::write, all MAX_TEAMS            IGameSetup::readTeam
//   5. all players, by id     IPlayer::write, all MAX_PLAYERS        IGameSetup::readPlayer
//   6. supporting data        IGame::writeSupportingClassData        IGameSetup::readSupportingClassData
//
// player: 0 <= player < MAX_PLAYERS. team: 0 <= team < MAX_TEAMS.

#include "!VpBasicTypes.h"

struct IGameSetup {
	// New game
	//! Resets the game and its random generators. handicap: HandicapTypes.
	virtual void initGame(VpInterface::int32 handicap) = 0;
	//! Creates the players, runs the map script, then diplomacy, initial units, scores. Slow (seconds).
	//! false: there is no map, the game cannot be played.
	virtual bool initPlayersAndMap() = 0;
	virtual void laterInitPlayer(VpInterface::int32 player) = 0;
	//! Only an empty map, without a game. For the World Builder (IWorldBuilderMaps::initMap); initPlayersAndMap makes
	//! the map of a new game itself. The latitudes: of the top and the bottom row, -90 to 90.
	virtual void initMap(VpInterface::int32 width, VpInterface::int32 height, VpInterface::int32 topLatitude,
		VpInterface::int32 bottomLatitude, bool wrapX, bool wrapY) = 0;
	//! The same with the world size of the pregame settings, for IWorldBuilderMaps::generateRandomMap. It wraps in x; the
	//! latitudes stay as they were.
	virtual void initMapFromPregame() = 0;

	// Loaded game
	//! Ends the game (IEngine::exitGame) if the save was made with another number of major civilizations.
	virtual void readGame(VpStreamBase* stream) = 0;
	virtual void readMap(VpStreamBase* stream) = 0;
	virtual void readTeam(VpInterface::int32 team, VpStreamBase* stream) = 0;
	//! The last player completes data that depends on all players.
	virtual void readPlayer(VpInterface::int32 player, VpStreamBase* stream) = 0;
	//! Without it no plot knows whether it is next to water.
	virtual void recalculateLandmasses() = 0;
	//! Barbarians and goody huts.
	virtual void readSupportingClassData(VpStreamBase* stream) = 0;
	//! Repairs what is broken in the save: trade connections without a city, units listed at the wrong plot. Returns
	//! what it found, for a log. 0: all units were right, 1: some were at the wrong plot, 2: and some are off the map.
	virtual VpInterface::int32 validateMap() = 0;

	// Done by initPlayersAndMap for a new game; for a loaded one the engine calls them.
	virtual void initScoreCalculation() = 0;
	virtual void setFinalInitialized(bool finalInitialized) = 0;

	// Start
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
