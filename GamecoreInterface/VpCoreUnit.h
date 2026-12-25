#pragma once
#ifndef INCLUDED_VP_CORE_UNIT
#define INCLUDED_VP_CORE_UNIT

// DRAFT for review.
//
// IUnit: a unit, read-only. Rules for all game objects (lifetime, locks, handles): !VpGameObjects.h.

#include "!VpArray.h"
#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"
#include "VpCoreSyncArchive.h"

//! The mission at the head of a unit's queue.
struct UnitMission {
	VpInterface::int32 mission;  //!< MissionTypes
	VpInterface::int32 data1;
	VpInterface::int32 data2;
	VpInterface::int32 flags;
	VpInterface::int32 pushTurn; //!< the game turn it was queued in
};
VP_ASSERT_SIZE(UnitMission, 20, 20);

struct IUnit {
	// Identity
	//! The raw value of the unit's handle.
	virtual VpInterface::uint64 getUID() const = 0;
	UnitHandle getHandle() const { return UnitHandle::fromUID(getUID()); }
	//! Unique among the units of its owner. Owner and id identify the unit in saves and network commands.
	virtual VpInterface::int32 getId() const = 0;
	virtual VpInterface::int32 getOwner() const = 0;            //!< PlayerTypes
	virtual VpInterface::int32 getTeam() const = 0;             //!< TeamTypes
	virtual VpInterface::int32 getUnitType() const = 0;         //!< UnitTypes
	virtual VpInterface::int32 getUnitCombatType() const = 0;   //!< UnitCombatTypes
	virtual VpInterface::int32 getDomainType() const = 0;       //!< DomainTypes
	virtual VpInterface::int32 getCivilizationType() const = 0; //!< CivilizationTypes
	//! The localized name (UTF-8). buffer receives as much as fits, zero-terminated; returns the length of the whole
	//! name without the terminator.
	virtual VpInterface::uint32 getName(const Array<char>& buffer) const = 0;

	// Position
	virtual VpInterface::int32 getPlotIndex() const = 0; //!< -1: not on the map
	virtual VpInterface::int32 getX() const = 0;
	virtual VpInterface::int32 getY() const = 0;
	//! DirectionTypes. checkLineOfSight: the direction the unit's sight is limited to (NO_DIRECTION: none).
	virtual VpInterface::int32 getFacingDirection(bool checkLineOfSight) const = 0;

	// State
	virtual VpInterface::int32 getDamage() const = 0;
	virtual VpInterface::int32 getMaxHitPoints() const = 0;
	//! In 1/MOVE_DENOMINATOR moves. Can be negative.
	virtual VpInterface::int32 getMoves() const = 0;
	virtual bool isEmbarked() const = 0;
	virtual bool isGarrisoned() const = 0;
	virtual bool isBusy() const = 0;
	//! The unit is dead for the game, but is kept until its death has been shown.
	virtual bool isDelayedDeathExported() const = 0;
	virtual bool isInvisible(VpInterface::int32 team, bool debug) const = 0;
	//! false, and mission is left alone, if the queue is empty.
	virtual bool getHeadMission(UnitMission* mission) const = 0;

	// Kind
	virtual bool isBarbarian() const = 0;
	virtual bool isCombatUnit() const = 0;
	virtual bool isHoveringUnit() const = 0;
	virtual bool isTrade() const = 0;
	virtual bool canFound() const = 0;           //!< can found cities at all, not: here and now
	virtual bool canWork() const = 0;            //!< can build improvements at all, not: here and now
	virtual bool canMoveImpassable() const = 0;

	// Selection
	virtual bool isSelected() const = 0;
	virtual bool isFirstTimeSelected() const = 0;
	virtual bool readyToSelect() const = 0;

	// Actions
	//! moveFlags: CvUnit::MOVEFLAG_*. For a whole path: IGame::canMoveUnitTo.
	virtual bool canMoveInto(VpInterface::int32 plot, VpInterface::int32 moveFlags = 0) const = 0;
	//! Whether the unit could swap places with a unit on plot this turn. Runs the pathfinder: slow, and waits for other
	//! threads that use it.
	virtual bool canSwapWithUnitHere(VpInterface::int32 plot) const = 0;
	//! Whether a step from one plot to the next would embark the unit. ignoreEmbarked: also if it is embarked now,
	//! for a later step of a path.
	virtual bool canEmbarkOnto(VpInterface::int32 fromPlot, VpInterface::int32 toPlot,
		bool ignoreEmbarked = false) const = 0;
	//! The same for disembarking; without ignoreEmbarked only if the unit is embarked now.
	virtual bool canDisembarkOnto(VpInterface::int32 fromPlot, VpInterface::int32 toPlot,
		bool ignoreEmbarked = false) const = 0;
	//! The team this unit's owner would have to declare war on to move to plot; NO_TEAM: none. Human units only.
	virtual VpInterface::int32 getDeclareWarMove(VpInterface::int32 plot) const = 0;
	//! interfaceMode: InterfaceModeTypes, not NO_INTERFACEMODE.
	virtual bool canDoInterfaceMode(VpInterface::int32 interfaceMode, bool testVisibility = false) const = 0;

	//! For received sync checks (network multiplayer).
	virtual ISyncArchive* getSyncArchive() const = 0;
};

#endif
