#pragma once
#ifndef INCLUDED_VP_CORE_PLAYER
#define INCLUDED_VP_CORE_PLAYER

// IPlayer: a player, read-only. Rules for all game objects (lifetime, locks): !VpGameObjects.h.

#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"

struct ISyncArchive; // VpCoreNetwork.h

struct IPlayer {
	// Identity
	virtual vp_int32 getId() const = 0;               //!< PlayerTypes
	virtual vp_int32 getTeam() const = 0;             //!< TeamTypes
	virtual const char* getName() const = 0;
	virtual const char* getNickName() const = 0;
	virtual vp_int32 getCivilizationType() const = 0; //!< CivilizationTypes
	virtual vp_int32 getMinorCivType() const = 0;     //!< MinorCivTypes; NO_MINORCIV for other players
	virtual vp_int32 getLeaderType() const = 0;       //!< LeaderHeadTypes
	//! The Type string of the leader; of the minor civ for a minor civ.
	virtual const char* getLeaderTypeKey() const = 0;
	virtual vp_int32 getPlayerColor() const = 0;      //!< PlayerColorTypes
	virtual vp_int32 getArtStyleType() const = 0;     //!< ArtStyleTypes
	//! The art of embarked units; empty: the default.
	virtual const char* getEmbarkedGraphicOverride() const = 0;

	virtual bool isHuman() const = 0;
	virtual bool isMinorCiv() const = 0;
	virtual bool isBarbarian() const = 0;
	virtual bool isAlive() const = 0;
	virtual bool isEverAlive() const = 0;
	//! playerOption: PlayerOptionTypes.
	virtual bool isOption(vp_int32 playerOption) const = 0;

	// Turn
	virtual bool isTurnActive() const = 0;
	virtual bool isSimultaneousTurns() const = 0;
	virtual bool hasBusyUnit() const = 0;
	virtual bool hasBusyUnitOrCity() const = 0;
	virtual bool hasUnitsThatNeedAIUpdate() const = 0;

	// Progress
	virtual vp_int32 getScore(bool final = false, bool victory = false) const = 0;
	virtual vp_int32 getCurrentEra() const = 0;       //!< EraTypes
	virtual vp_int32 getGold() const = 0;
	//! Income minus expenses per turn.
	virtual vp_int32 calculateBaseNetGold() const = 0;
	virtual vp_int32 getNumPolicyBranchesFinished() const = 0;
	//! The player cannot annex cities.
	virtual bool mayNotAnnex() const = 0;

	// Cities
	virtual vp_int32 getNumCities() const = 0;
	//! 0 <= index < getNumCities(), otherwise NULL. An index is only good for a loop: it changes with the list.
	virtual ICity* getCityByIndex(vp_int32 index) const = 0;
	//! By ICity::getId. NULL: no such city.
	virtual ICity* getCity(vp_int32 id) const = 0;
	virtual ICity* getCapitalCity() const = 0;   //!< NULL: none
	virtual bool hasLostCapital() const = 0;
	virtual vp_int32 getStartingPlot() const = 0;     //!< -1: none
	virtual vp_int32 getCityDistanceHighwaterMark() const = 0;

	// Units
	virtual vp_int32 getNumUnits() const = 0;
	//! 0 <= index < getNumUnits(), otherwise NULL. An index is only good for a loop: it changes with the list.
	virtual IUnit* getUnitByIndex(vp_int32 index) const = 0;
	//! By IUnit::getId. NULL: no such unit.
	virtual IUnit* getUnit(vp_int32 id) const = 0;
	//! The first unit that can still move and has not been dealt with this turn; NULL: none.
	virtual IUnit* getFirstReadyUnit() const = 0;

	// Notifications
	//! Whether the user may close the notification; some stay until the matter is settled.
	virtual bool mayUserDismissNotification(vp_int32 notification) const = 0;

	//! Writes the player with all cities and units, for a save (order of the parts: VpCoreGameSetup.h).
	virtual void write(VPStreamBase* stream) const = 0;

	//! For received sync checks (network multiplayer).
	virtual ISyncArchive* getSyncArchive() const = 0;
};

#endif
