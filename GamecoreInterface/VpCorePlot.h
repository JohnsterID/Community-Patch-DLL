#pragma once
#ifndef INCLUDED_VP_CORE_PLOT
#define INCLUDED_VP_CORE_PLOT

// IPlot: a plot of the map, read-only. Rules for all game objects (lifetime, locks): !VpGameObjects.h.
//
// Plots have no handle: the plot index does that job. Functions take and return plots as an index;
// IMap::getPlot gives the object. Only scripts know a plot by its UID (getUID, IMap::resolvePlot).

#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"

struct ISyncArchive; // VpCoreNetwork.h

struct IPlot {
	// Position
	virtual VpInterface::int32 getPlotIndex() const = 0;
	//! The UID scripts know the plot by (ScriptType::UID).
	virtual VpInterface::uint64 getUID() const = 0;
	virtual VpInterface::int32 getX() const = 0;
	virtual VpInterface::int32 getY() const = 0;
	virtual VpInterface::int32 getContinentType() const = 0;
	//! Is plot (a plot index) one of the up to six neighbors?
	virtual bool isAdjacent(VpInterface::int32 plot) const = 0;

	// Terrain
	virtual VpInterface::int32 getPlotType() const = 0;    //!< PlotTypes
	virtual VpInterface::int32 getTerrainType() const = 0; //!< TerrainTypes
	virtual VpInterface::int32 getFeatureType() const = 0; //!< FeatureTypes
	virtual bool isWater() const = 0;
	virtual bool isHills() const = 0;
	virtual bool isMountain() const = 0;
	//! For the team that owns the plot; for the barbarians if nobody does.
	virtual bool isImpassable() const = 0;

	// Rivers
	virtual bool isRiver() const = 0;
	virtual bool isNEOfRiver() const = 0;
	virtual bool isWOfRiver() const = 0;
	virtual bool isNWOfRiver() const = 0;
	virtual VpInterface::int32 getRiverEFlowDirection() const = 0;  //!< FlowDirectionTypes
	virtual VpInterface::int32 getRiverSEFlowDirection() const = 0; //!< FlowDirectionTypes
	virtual VpInterface::int32 getRiverSWFlowDirection() const = 0; //!< FlowDirectionTypes

	// Resource, improvement and route
	//! ResourceTypes. team: only if this team can see the resource; NO_TEAM (-1): in any case.
	virtual VpInterface::int32 getResourceType(VpInterface::int32 team = -1) const = 0;
	virtual VpInterface::int32 getNumResource() const = 0;
	virtual VpInterface::int32 getImprovementType() const = 0;      //!< ImprovementTypes
	virtual VpInterface::int32 getRouteType() const = 0;            //!< RouteTypes
	virtual bool isImprovementPillaged() const = 0;
	virtual bool isRoutePillaged() const = 0;
	//! Part of a city connection of player; NO_PLAYER (-1): of anyone.
	virtual bool isCityConnection(VpInterface::int32 player = -1) const = 0;
	virtual VpInterface::int32 getWorldAnchor() const = 0;          //!< GenericWorldAnchorTypes
	virtual VpInterface::int32 getWorldAnchorData() const = 0;
	//! build: BuildTypes.
	virtual VpInterface::int32 getBuildTime(VpInterface::int32 build, VpInterface::int32 player) const = 0;
	virtual VpInterface::int32 getBuildProgress(VpInterface::int32 build) const = 0;

	// Ownership and visibility
	virtual VpInterface::int32 getOwner() const = 0; //!< PlayerTypes
	virtual VpInterface::int32 getTeam() const = 0;  //!< TeamTypes
	virtual bool isVisible(VpInterface::int32 team, bool debug) const = 0;
	virtual bool isRevealed(VpInterface::int32 team, bool debug) const = 0;
	//! What team saw here last; it may have changed since. NO_PLAYER, NO_IMPROVEMENT, NO_ROUTE (-1): nothing.
	virtual VpInterface::int32 getRevealedOwner(VpInterface::int32 team) const = 0;           //!< PlayerTypes
	virtual VpInterface::int32 getRevealedImprovementType(VpInterface::int32 team) const = 0; //!< ImprovementTypes
	virtual VpInterface::int32 getRevealedRouteType(VpInterface::int32 team) const = 0;       //!< RouteTypes
	//! FogOfWarModeTypes, for the active team.
	virtual VpInterface::int32 getActiveFogOfWarMode() const = 0;

	// City and units
	virtual bool isCity() const = 0;
	//! The city on this plot; NULL: none.
	virtual ICity* getCity() const = 0;
	virtual bool isEnemyCity(UnitHandle unit) const = 0;
	virtual bool isFighting() const = 0;
	//! The unit shown on top; NULL: none.
	virtual IUnit* getCenterUnit() const = 0;
	//! Without units on other map layers (trade units).
	virtual VpInterface::int32 getNumUnits() const = 0;
	//! 0 <= index < getNumUnits(). NULL if the plot lists a unit that no longer exists (out of sync).
	virtual IUnit* getUnitByIndex(VpInterface::int32 index) const = 0;

	//! For received sync checks (network multiplayer).
	virtual ISyncArchive* getSyncArchive() const = 0;
};

#endif
