#pragma once
#ifndef INCLUDED_VP_ENGINE_GAMEPLAY_EVENTS
#define INCLUDED_VP_ENGINE_GAMEPLAY_EVENTS

// DRAFT for review.
//
// IEngineGameplayEvents: what happened in the game, for the engine's presentation (unit animations, city and plot
// art, effects, the trade route overlay). The engine only shows these: nothing it does in response may change the game.
// Optional: the engine may provide none (the IEngine getter returns NULL). The gamecore then uses a stand-in of its own
// whose isPresent() is false, whose methods do nothing and whose getters return the neutral value given (a combat event
// id of 0).
// Reached through IEngine::get*(), queried in oneTimeInit. Valid from then until the dll is unloaded; gamecore
// thread.
// Objects: !VpGameObjects.h. Every object passed exists for the duration of the call.

#include "!VpArray.h"
#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"

//! A unit or city hit in a combat (one of unit and city is set).
struct CombatMember {
	UnitHandle unit;
	CityHandle city;
	VpInterface::int32 combatType;    //!< UnitCombatTypes
	VpInterface::int32 era;           //!< EraTypes
	VpInterface::uint32 weaponType;   //!< cities only
	float weaponOption;               //!< cities only
	VpInterface::int16 damage;        //!< damage of this combat
	VpInterface::int16 finalDamage;   //!< total damage after it
	VpInterface::int16 maxHitPoints;
	VpInterface::int16 x;
	VpInterface::int16 y;
};
VP_ASSERT_SIZE(CombatMember, 48, 48);

//! One combat, for its visualization. The engine reads it during the call and keeps nothing.
struct CombatInfo {
	enum { SIDE_COUNT = 3 };            //!< indexed by BattleUnitTypes: attacker, defender, interceptor
	enum { MAX_DAMAGE_MEMBERS = 32 };   //!< the engine shows at most this many damage members

	UnitHandle units[SIDE_COUNT];
	CityHandle cities[SIDE_COUNT];
	VpInterface::int32 damageInflicted[SIDE_COUNT];
	VpInterface::int32 finalDamage[SIDE_COUNT];
	VpInterface::int32 plot;               //!< the target plot
	VpInterface::int32 nuclearDamageLevel; //!< > 0: a nuclear attack of this level
	//! Units and cities damaged by an area attack (nuclear), including the primary defenders; empty otherwise.
	ConstArray<CombatMember> damageMembers;
	bool attackerAdvances;
	bool visualize;
	bool defenderRetaliates;
	bool attackIsRanged;
	bool attackIsBombingMission;
	bool attackIsAirSweep;
	bool defenderCaptured;
};
VP_ASSERT_SIZE(CombatInfo, 96, 104);

struct IEngineGameplayEvents {
	//! true for the engine's implementation, false for the gamecore's stand-in. Lets call sites skip preparing
	//! expensive arguments (texts, paths, combat data) when nothing would receive them.
	virtual bool isPresent() = 0;

	// Units
	virtual void unitCreated(UnitHandle unit) = 0;
	virtual void unitDestroyed(UnitHandle unit) = 0;
	virtual void unitDestroyedInCombat(UnitHandle unit) = 0;
	//! The unit moved along plots (plot indices, in order).
	virtual void unitMoved(UnitHandle unit, const ConstArray<VpInterface::int32>& plots) = 0;
	virtual void unitTeleported(UnitHandle unit, VpInterface::int32 plot) = 0;
	virtual void unitRebased(UnitHandle unit, VpInterface::int32 oldPlot, VpInterface::int32 plot) = 0;
	virtual void unitParadrop(UnitHandle unit) = 0;
	virtual void unitActivate(UnitHandle unit) = 0;
	virtual void unitMissionEnd(UnitHandle unit) = 0;
	virtual void unitSetDamage(UnitHandle unit, VpInterface::int32 damage, VpInterface::int32 previousDamage) = 0;
	virtual void unitFortify(UnitHandle unit, bool fortify) = 0;
	virtual void unitWork(UnitHandle unit, VpInterface::int32 workType) = 0;
	virtual void unitEmbark(UnitHandle unit, bool embark) = 0;
	virtual void unitGarrison(UnitHandle unit, bool garrison) = 0;
	virtual void unitShouldDimFlag(UnitHandle unit, bool dim) = 0;
	virtual void unitVisibility(UnitHandle unit, bool visible, bool changeInvisibility = false,
		float blendTime = 0.5f) = 0;
	virtual void unitResetAnimationState(UnitHandle unit) = 0;

	// Combat. Returns the id of the engine's combat event; messages about the combat name it as their parent event.
	virtual VpInterface::uint32 unitCombat(const CombatInfo& info) = 0;
	virtual VpInterface::uint32 cityCombat(const CombatInfo& info) = 0;

	// Cities
	virtual void cityCreated(CityHandle city, VpInterface::int32 currentEra) = 0;
	virtual void cityDestroyed(CityHandle city, VpInterface::int32 newOwner) = 0;
	virtual void cityCaptured(CityHandle city, VpInterface::int32 newOwner) = 0;
	virtual void citySetDamage(CityHandle city, VpInterface::int32 damage, VpInterface::int32 previousDamage) = 0;
	virtual void cityPopulationChanged(CityHandle city, VpInterface::int32 newPopulation) = 0;

	// Plots and map
	virtual void plotStateChange(VpInterface::int32 plot, VpInterface::int32 revealedResource,
		VpInterface::int32 revealedImprovement, VpInterface::int32 revealedImprovementState,
		VpInterface::int32 revealedRoute, VpInterface::int32 routeState) = 0;
	virtual void featureChanged(VpInterface::int32 plot, VpInterface::int32 newFeature) = 0;
	virtual void yieldMightHaveChanged(VpInterface::int32 plot) = 0;
	virtual void naturalWonderRevealed(VpInterface::int32 plot) = 0;
	virtual void wallCreated(VpInterface::int32 plot) = 0;
	//! plot: -1 for none.
	virtual void doFX(VpInterface::int32 plot, VpInterface::int32 fxType = -1) = 0;
	virtual void fowChanged(VpInterface::int32 x, VpInterface::int32 y, VpInterface::int32 fowType, bool setAll) = 0;
	virtual void worldAnchor(VpInterface::int32 anchor, bool add, VpInterface::int32 x, VpInterface::int32 y,
		VpInterface::int32 data1) = 0;
	virtual void bridgeChanged(bool bridge, VpInterface::uint8 newBridgeStyle) = 0;

	// Wonders and spaceship
	virtual void wonderCreated(VpInterface::int32 player, VpInterface::int32 plot, VpInterface::int32 building,
		VpInterface::int32 state) = 0;
	virtual void spaceshipCreated(VpInterface::int32 plot, VpInterface::int32 state) = 0;
	virtual void spaceshipEdited(VpInterface::int32 plot, VpInterface::int32 state) = 0;
	virtual void spaceshipRemoved(VpInterface::int32 plot) = 0;

	// Trade route overlay: the paths of trade routes drawn on the map, one of which can be highlighted (the route of the
	// trade unit under the mouse, or a route previewed before it is established). route: an id chosen by the gamecore
	// (today the trade connection index, and a reserved id for the preview).
	//! plots: the path, plot indices in order.
	virtual void tradeRouteOverlayAdd(VpInterface::int32 route, VpInterface::int32 player,
		VpInterface::int32 connectionType, const ConstArray<VpInterface::int32>& plots) = 0;
	//! Which way the trade unit travels along the path.
	virtual void tradeRouteOverlaySetDirection(VpInterface::int32 route, bool forwards) = 0;
	virtual void tradeRouteOverlayRemove(VpInterface::int32 route, VpInterface::int32 player) = 0;
	//! Highlights one route; any earlier highlight ends.
	virtual void tradeRouteOverlayHighlight(VpInterface::int32 route) = 0;
	virtual void tradeRouteOverlayClearHighlight() = 0;

	// Players, teams and the game
	virtual void eraChanged(VpInterface::int32 player, VpInterface::int32 newEra) = 0;
	virtual void techAcquired(VpInterface::int32 team, VpInterface::int32 tech) = 0;
	virtual void metTeam(VpInterface::int32 myTeam, VpInterface::int32 theirTeam) = 0;
	virtual void warStateChanged(VpInterface::int32 team1, VpInterface::int32 team2, bool war) = 0;
	virtual void goldenAgeStarted() = 0;
	virtual void goldenAgeEnded() = 0;
	virtual void turnChanged(VpInterface::int32 newTurn) = 0;
	virtual void activePlayerChanged(VpInterface::int32 newPlayer) = 0;
};

#endif
