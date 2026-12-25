#pragma once
#ifndef INCLUDED_VP_CORE_MAP
#define INCLUDED_VP_CORE_MAP

// DRAFT for review.
//
// IMap: the map, read-only. Rules for all game objects (lifetime, locks): !VpGameObjects.h.

#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"
#include "!VpStreamBase.h"

struct IMap {
	//! 0 as long as there is no map.
	virtual VpInterface::int32 getNumPlots() const = 0;
	virtual VpInterface::int32 getGridWidth() const = 0;
	virtual VpInterface::int32 getGridHeight() const = 0;
	virtual bool isWrapX() const = 0;
	virtual bool isWrapY() const = 0;

	//! y * width + x, without wrapping or a range check; -1 if x or y is INVALID_PLOT_COORD.
	virtual VpInterface::int32 getPlotIndex(VpInterface::int32 x, VpInterface::int32 y) const = 0;
	//! NULL if there is no such plot.
	virtual IPlot* getPlot(VpInterface::int32 plot) const = 0;
	//! Wraps the coordinates where the map does. NULL if there is no such plot.
	virtual IPlot* getPlotAt(VpInterface::int32 x, VpInterface::int32 y) const = 0;
	//! The plot with this UID (IPlot::getUID). NULL if it no longer exists, or if the UID is not one of a plot.
	virtual IPlot* resolvePlot(VpInterface::uint64 uid) const = 0;

	//! Writes the map with all plots, for a save (order of the parts: VpCoreGameSetup.h).
	virtual void write(VpStreamBase* stream) const = 0;
};

#endif
