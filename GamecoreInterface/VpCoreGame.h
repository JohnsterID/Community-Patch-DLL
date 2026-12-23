#pragma once
#ifndef INCLUDED_VP_CORE_GAME
#define INCLUDED_VP_CORE_GAME

// DRAFT for review.
//
// IGame: the game, read-only, and the way to all other game objects. Everything that changes the game: IGameUnsafe.
// Rules for all game objects (lifetime, locks, handles): !VpGameObjects.h.
//
// Not here: the pregame settings (IPregame); setup and loading (IGameSetup).

#include "!VpArray.h"
#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"
#include "!VpStreamBase.h"

//! One step of a path (IGame::getPathPreview).
struct PathPreviewStep {
	VpInterface::int32 plot;
	//! What to show on the plot, encoded for the user interface: turns to get there * 100 + the unit's moves per turn
	//! (0-9) * 10 + moves left there (0-9); negative if a turn ends there. With the option for precise movement
	//! points: turns * 10 * MOVE_DENOMINATOR + moves left.
	VpInterface::int32 turnNumber;
};
VP_ASSERT_SIZE(PathPreviewStep, 8, 8);

struct IGame {
	//==================================================================================================================
	// Simple values. These may be read without a lock, also while the game is updated; they can be outdated at once.

	virtual VpInterface::int32 getActivePlayer() const = 0;                 //!< PlayerTypes
	virtual VpInterface::int32 getActiveTeam() const = 0;                   //!< TeamTypes
	virtual VpInterface::int32 getGameTurn() const = 0;
	virtual VpInterface::int32 getGameState() const = 0;                    //!< GameStateTypes
	virtual bool isFinalInitialized() const = 0;
	virtual bool isDebugMode() const = 0;
	//! Whether a debug tool (FireTuner) was ever connected during this game, also before it was saved and loaded.
	virtual bool wasTunerEverConnected() const = 0;
	virtual bool isPaused() const = 0;
	virtual bool isGameMultiPlayer() const = 0;
	virtual bool isNetworkMultiPlayer() const = 0;
	virtual bool isHotSeat() const = 0;
	virtual bool isPbem() const = 0;
	virtual bool isOption(VpInterface::int32 gameOption) const = 0;         //!< GameOptionTypes
	virtual bool isMPOption(VpInterface::int32 multiplayerOption) const = 0; //!< MultiplayerOptionTypes

	//==================================================================================================================
	// Objects

	// Always the same object for the same id, until the dll is unloaded. Never NULL for a valid id.
	virtual IMap* getMap() const = 0;
	virtual IGameDeals* getGameDeals() const = 0;
	virtual IPlayer* getPlayer(VpInterface::int32 player) const = 0;        //!< 0 <= player < MAX_PLAYERS
	virtual ITeam* getTeam(VpInterface::int32 team) const = 0;              //!< 0 <= team < MAX_TEAMS

	// The object a handle stands for. NULL if it no longer exists.
	virtual IUnit* resolveUnit(UnitHandle unit) const = 0;
	virtual ICity* resolveCity(CityHandle city) const = 0;
	virtual IDeal* resolveDeal(DealHandle deal) const = 0;

	//==================================================================================================================
	// State

	// Turns
	virtual VpInterface::int32 getElapsedGameTurns() const = 0;
	virtual VpInterface::int32 getMaxTurns() const = 0;
	virtual VpInterface::int32 getNumGameTurnActive() const = 0;
	virtual VpInterface::int32 countNumHumanGameTurnActive() const = 0;
	virtual VpInterface::int32 getPausePlayer() const = 0;                  //!< NO_PLAYER: not paused
	virtual bool getPbemTurnSent() const = 0;
	//! Both in seconds.
	virtual void getTurnTimerData(float* curTurnTime, float* turnStartTime) const = 0;
	//! The date of gameTurn. save: in the form used in file names. buffer receives as much as fits, zero-terminated
	//! (UTF-8); returns the length of the whole text without the terminator.
	virtual VpInterface::uint32 getDateString(VpInterface::int32 gameTurn, bool save,
		const Array<char>& buffer) const = 0;

	// Victory
	virtual VpInterface::int32 getWinner() const = 0;                       //!< TeamTypes
	virtual VpInterface::int32 getVictory() const = 0;                      //!< VictoryTypes
	virtual VpInterface::int32 getWinningTurn() const = 0;
	virtual VpInterface::int32 getVotesNeededForDiploVictory() const = 0;

	// User interface
	virtual bool isFOW() const = 0;                          //!< fog of war is shown
	virtual bool isCityScreenBlocked() const = 0;
	virtual bool canOpenCityScreen(VpInterface::int32 player, CityHandle city) const = 0;
	//! The action (an index into the action infos) bound to a key that can be done now; -1: none.
	virtual VpInterface::int32 getAction(VpInterface::int32 keyStroke, bool alt, bool shift, bool ctrl) const = 0;
	//! For combat previews: the selected unit (without one: the best land unit) ignores defensive buildings.
	virtual bool selectionListIgnoreBuildingDefense() const = 0;
	//! Runs the pathfinder: slow, and waits for other threads that use it.
	virtual bool canMoveUnitTo(UnitHandle unit, VpInterface::int32 plot) const = 0;
	//! The path the unit would take to plot, for display. Fills steps as far as it reaches; returns how many the path
	//! has, 0: there is none. Runs the pathfinder.
	virtual VpInterface::uint32 getPathPreview(UnitHandle unit, VpInterface::int32 plot,
		const Array<PathPreviewStep>& steps) const = 0;
	//! The plots the unit can reach this turn; attack: only those with an enemy it can see, in reach of an attack.
	//! Fills plots as far as it reaches; returns how many there are. Runs the pathfinder.
	virtual VpInterface::uint32 getReachablePlots(UnitHandle unit, bool attack,
		const Array<VpInterface::int32>& plots) const = 0;
	//! The size class of a city with this population: 0 (none) to 9.
	virtual VpInterface::uint32 getVariableCitySizeFromPopulation(VpInterface::uint32 population) const = 0;
	//! The sound of a great work. buffer receives as much as fits, zero-terminated; returns the length of the whole tag
	//! without the terminator, 0: none.
	virtual VpInterface::uint32 getGreatWorkAudio(VpInterface::int32 greatWork, const Array<char>& buffer) const = 0;

	// Debug layers: a text for every plot (IGameUnsafe::getHexDebugLayerString)
	virtual VpInterface::uint32 getNumHexDebugLayers() const = 0;
	virtual const char* getHexDebugLayerName(VpInterface::uint32 index) const = 0;
	virtual float getHexDebugLayerScale(const char* layer) const = 0;

	// Logs
	//! Writes the state of the game to the AI logs, if they are enabled.
	virtual void logGameState(bool logHeaders = false) const = 0;

	// Saving
	//! Writes the barbarians and goody huts: the last part of a save (order of the parts: VpCoreGameSetup.h). The game's
	//! own part is IGameUnsafe::writeGame.
	virtual void writeSupportingClassData(VpStreamBase* stream) const = 0;
};

#endif
