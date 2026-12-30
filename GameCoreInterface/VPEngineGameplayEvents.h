#pragma once
#ifndef INCLUDED_VP_ENGINE_GAMEPLAY_EVENTS
#define INCLUDED_VP_ENGINE_GAMEPLAY_EVENTS

// IEngineGameplayEvents: what happened in the game, for the engine's presentation (unit animations, city and plot
// art, effects, the trade route overlay). The engine only shows these: nothing it does in response may change the game.
// Optional: the engine may provide none (the IEngine getter returns NULL). The gamecore then uses a stand-in of its own
// whose isPresent() is false, whose methods do nothing and whose getters return the neutral value given (a combat event
// id of 0).
// Reached through IEngine::get*(), queried in oneTimeInit. Valid from then until the dll is unloaded; gamecore
// thread.
// Objects: !VPGameObjects.h. Every object passed exists for the duration of the call.

#include "!VPBasicTypes.h"
#include "!VPGameObjects.h"

//! A unit or city hit in a combat (one of unit and city is set).
struct CombatMember {
	UnitHandle unit;
	CityHandle city;
	vp_int32 combatType;    //!< UnitCombatTypes
	vp_int32 era;           //!< EraTypes
	vp_uint32 weaponType;   //!< cities only
	float weaponOption;     //!< cities only
	vp_int16 damage;        //!< damage of this combat
	vp_int16 finalDamage;   //!< total damage after it
	vp_int16 maxHitPoints;
	vp_int16 x;
	vp_int16 y;
};
VP_ASSERT_SIZE(CombatMember, 48, 48);

//! One combat, for its visualization. The engine reads it during the call and keeps nothing.
struct CombatInfo {
	enum { SIDE_COUNT = 3 };            //!< indexed by BattleUnitTypes: attacker, defender, interceptor

	UnitHandle units[SIDE_COUNT];
	CityHandle cities[SIDE_COUNT];
	vp_int32 damageInflicted[SIDE_COUNT];
	vp_int32 finalDamage[SIDE_COUNT];
	vp_int32 plot;               //!< the target plot
	vp_int32 nuclearDamageLevel; //!< > 0: a nuclear attack of this level
	//! Units and cities damaged by an area attack (nuclear), including the primary defenders; empty otherwise.
	//! At most MAX_DAMAGE_MEMBER_COUNT.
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
	virtual void unitMoved(UnitHandle unit, const ConstArray<vp_int32>& plots) = 0;
	virtual void unitTeleported(UnitHandle unit, vp_int32 plot) = 0;
	virtual void unitRebased(UnitHandle unit, vp_int32 oldPlot, vp_int32 plot) = 0;
	virtual void unitParadrop(UnitHandle unit) = 0;
	virtual void unitActivate(UnitHandle unit) = 0;
	virtual void unitMissionEnd(UnitHandle unit) = 0;
	virtual void unitSetDamage(UnitHandle unit, vp_int32 damage, vp_int32 previousDamage) = 0;
	virtual void unitFortify(UnitHandle unit, bool fortify) = 0;
	virtual void unitWork(UnitHandle unit, vp_int32 workType) = 0;
	virtual void unitEmbark(UnitHandle unit, bool embark) = 0;
	virtual void unitGarrison(UnitHandle unit, bool garrison) = 0;
	virtual void unitShouldDimFlag(UnitHandle unit, bool dim) = 0;
	virtual void unitVisibility(UnitHandle unit, bool visible, bool changeInvisibility = false,
		float blendTime = 0.5f) = 0;
	virtual void unitResetAnimationState(UnitHandle unit) = 0;

	// Combat. Returns the id of the engine's combat event; messages about the combat name it as their parent event.
	virtual vp_uint32 unitCombat(const CombatInfo& info) = 0;
	virtual vp_uint32 cityCombat(const CombatInfo& info) = 0;

	// Cities
	virtual void cityCreated(CityHandle city, vp_int32 currentEra) = 0;
	virtual void cityDestroyed(CityHandle city, vp_int32 newOwner) = 0;
	virtual void cityCaptured(CityHandle city, vp_int32 newOwner) = 0;
	virtual void citySetDamage(CityHandle city, vp_int32 damage, vp_int32 previousDamage) = 0;
	virtual void cityPopulationChanged(CityHandle city, vp_int32 newPopulation) = 0;

	// Plots and map
	virtual void plotStateChange(vp_int32 plot, vp_int32 revealedResource,
		vp_int32 revealedImprovement, vp_int32 revealedImprovementState,
		vp_int32 revealedRoute, vp_int32 routeState) = 0;
	virtual void featureChanged(vp_int32 plot, vp_int32 newFeature) = 0;
	virtual void yieldMightHaveChanged(vp_int32 plot) = 0;
	virtual void naturalWonderRevealed(vp_int32 plot) = 0;
	virtual void wallCreated(vp_int32 plot) = 0;
	//! plot: -1 for none.
	virtual void doFX(vp_int32 plot, vp_int32 fxType = -1) = 0;
	virtual void fowChanged(vp_int32 x, vp_int32 y, vp_int32 fowType, bool setAll) = 0;
	virtual void worldAnchor(vp_int32 anchor, bool add, vp_int32 x, vp_int32 y,
		vp_int32 data1) = 0;
	virtual void bridgeChanged(bool bridge, vp_uint8 newBridgeStyle) = 0;

	// Wonders and spaceship
	virtual void wonderCreated(vp_int32 player, vp_int32 plot, vp_int32 building,
		vp_int32 state) = 0;
	virtual void spaceshipCreated(vp_int32 plot, vp_int32 state) = 0;
	virtual void spaceshipEdited(vp_int32 plot, vp_int32 state) = 0;
	virtual void spaceshipRemoved(vp_int32 plot) = 0;

	// Trade route overlay: the paths of trade routes drawn on the map, one of which can be highlighted (the route of the
	// trade unit under the mouse, or a route previewed before it is established). route: an id chosen by the gamecore
	// (today the trade connection index, and a reserved id for the preview).
	//! plots: the path, plot indices in order.
	virtual void tradeRouteOverlayAdd(vp_int32 route, vp_int32 player,
		vp_int32 connectionType, const ConstArray<vp_int32>& plots) = 0;
	//! Which way the trade unit travels along the path.
	virtual void tradeRouteOverlaySetDirection(vp_int32 route, bool forwards) = 0;
	virtual void tradeRouteOverlayRemove(vp_int32 route, vp_int32 player) = 0;
	//! Highlights one route; any earlier highlight ends.
	virtual void tradeRouteOverlayHighlight(vp_int32 route) = 0;
	virtual void tradeRouteOverlayClearHighlight() = 0;

	// Players, teams and the game
	virtual void eraChanged(vp_int32 player, vp_int32 newEra) = 0;
	virtual void techAcquired(vp_int32 team, vp_int32 tech) = 0;
	virtual void metTeam(vp_int32 myTeam, vp_int32 theirTeam) = 0;
	virtual void warStateChanged(vp_int32 team1, vp_int32 team2, bool war) = 0;
	virtual void goldenAgeStarted() = 0;
	virtual void goldenAgeEnded() = 0;
	virtual void turnChanged(vp_int32 newTurn) = 0;
	virtual void activePlayerChanged(vp_int32 newPlayer) = 0;
};

#endif
