#pragma once
#ifndef INCLUDED_VP_CORE_CITY
#define INCLUDED_VP_CORE_CITY

// ICity: a city, read-only. Rules for all game objects (lifetime, locks, handles): !VpGameObjects.h.

#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"

struct ISyncArchive; // VpCoreNetwork.h

struct ICity {
	// Identity
	//! The raw value of the city's handle.
	virtual vp_uint64 getUID() const = 0;
	CityHandle getHandle() const { return CityHandle::fromUID(getUID()); }
	//! Unique among the cities of its owner. Owner and id identify the city in saves and network commands.
	virtual vp_int32 getId() const = 0;
	virtual vp_int32 getOwner() const = 0; //!< PlayerTypes
	virtual vp_int32 getTeam() const = 0;  //!< TeamTypes
	//! A text key, or the name itself if a player chose it.
	virtual const char* getNameKey() const = 0;

	// Position and plots
	virtual vp_int32 getPlotIndex() const = 0;
	virtual vp_int32 getX() const = 0;
	virtual vp_int32 getY() const = 0;
	//! The plot at position index of the city's work area (0: the city itself); -1: none.
	virtual vp_int32 getCityPlot(vp_int32 index) const = 0;
	//! The positions of the work area the city can use now: 0 <= index < getNumWorkablePlots().
	virtual vp_int32 getNumWorkablePlots() const = 0;
	virtual bool isWorkingPlot(vp_int32 plot) const = 0;
	virtual bool canWork(vp_int32 plot) const = 0;
	//! ignoreCost: also if the owner cannot afford it.
	virtual bool canBuyPlot(vp_int32 plot, bool ignoreCost = false) const = 0;

	// State
	virtual vp_int32 getPopulation() const = 0;
	virtual vp_int32 getCitySizeType() const = 0;  //!< CitySizeTypes
	virtual bool isPuppet() const = 0;
	virtual vp_int32 getMaxHitPoints() const = 0;
	virtual vp_int32 getDamage() const = 0;
	virtual vp_int32 getStrengthValue(bool forRangeStrike = false) const = 0;
	//! The effect of the city's ranged attack.
	virtual const char* getCityBombardEffectTag() const = 0;

	// Yields
	//! Per turn, rounded towards 0. yield: YieldTypes. Food is the surplus after consumption.
	virtual vp_int32 getYieldRate(vp_int32 yield) const = 0;
	virtual vp_int32 getFoodTurnsLeft() const = 0;

	//! For received sync checks (network multiplayer).
	virtual ISyncArchive* getSyncArchive() const = 0;
};

#endif
