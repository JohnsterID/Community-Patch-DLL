#pragma once
#ifndef INCLUDED_VP_CORE_CITY
#define INCLUDED_VP_CORE_CITY

// DRAFT for review.
//
// ICity: a city, read-only. Rules for all game objects (lifetime, locks, handles): !VPGameObjects.h.

#include "!VPBasicTypes.h"
#include "!VPGameObjects.h"
#include "VPCoreSyncArchive.h"

struct ICity {
	// Identity
	//! The raw value of the city's handle.
	virtual VPInterface::uint64 getUID() const = 0;
	CityHandle getHandle() const { return CityHandle::fromUID(getUID()); }
	//! Unique among the cities of its owner. Owner and id identify the city in saves and network commands.
	virtual VPInterface::int32 getId() const = 0;
	virtual VPInterface::int32 getOwner() const = 0; //!< PlayerTypes
	virtual VPInterface::int32 getTeam() const = 0;  //!< TeamTypes
	//! A text key, or the name itself if a player chose it.
	virtual const char* getNameKey() const = 0;

	// Position and plots
	virtual VPInterface::int32 getPlotIndex() const = 0;
	virtual VPInterface::int32 getX() const = 0;
	virtual VPInterface::int32 getY() const = 0;
	//! The plot at position index of the city's work area (0: the city itself); -1: none.
	virtual VPInterface::int32 getCityPlot(VPInterface::int32 index) const = 0;
	//! The positions of the work area the city can use now: 0 <= index < getNumWorkablePlots().
	virtual VPInterface::int32 getNumWorkablePlots() const = 0;
	virtual bool isWorkingPlot(VPInterface::int32 plot) const = 0;
	virtual bool canWork(VPInterface::int32 plot) const = 0;
	//! ignoreCost: also if the owner cannot afford it.
	virtual bool canBuyPlot(VPInterface::int32 plot, bool ignoreCost = false) const = 0;

	// State
	virtual VPInterface::int32 getPopulation() const = 0;
	virtual VPInterface::int32 getCitySizeType() const = 0;  //!< CitySizeTypes
	virtual bool isPuppet() const = 0;
	virtual VPInterface::int32 getMaxHitPoints() const = 0;
	virtual VPInterface::int32 getStrengthValue(bool forRangeStrike = false) const = 0;
	//! The effect of the city's ranged attack.
	virtual const char* getCityBombardEffectTag() const = 0;

	// Yields
	//! Per turn, rounded towards 0. yield: YieldTypes. Food is the surplus after consumption.
	virtual VPInterface::int32 getYieldRate(VPInterface::int32 yield) const = 0;
	virtual VPInterface::int32 getFoodTurnsLeft() const = 0;

	//! For received sync checks (network multiplayer).
	virtual ISyncArchive* getSyncArchive() const = 0;
};

#endif
